# usb_cdc_serial

STM32F103 三路 USB CDC 转 UART 桥接固件。

当前版本：1.0.0。

## 适配硬件

当前开发基于立创·地阔星 STM32F103C8T6 开发板。

本固件在这块开发板上可以直接运行，一般不需要额外做硬件适配。

开发板官网页面：

- https://lckfb.com/project/detail/lckfb-dkx-stm32f103c8t6?param=baseInfo

官方资料图：

资源标注图：
[![立创·地阔星 STM32F103C8T6 资源标注图](docs/images/board-resource-map.png)](https://lckfb.com/project/detail/lckfb-dkx-stm32f103c8t6?param=baseInfo)

## 项目功能
这个固件会在 USB 侧暴露三个虚拟串口，并分别桥接到：


## USB 映射关系

```text
物理 USB 接口
      |
      +-- USB 复合设备
              |
              +-- CDC1  <->  USART1
              |    IN  0x81
              |    OUT 0x01
              |    CMD 0x82
              |
              +-- CDC2  <->  USART2
              |    IN  0x83
              |    OUT 0x03
              |    CMD 0x84
              |
              +-- CDC3  <->  USART3
                   IN  0x85
                   OUT 0x05
                   CMD 0x86
```
桥接链路使用了：

- UART RX 循环 DMA
- UART 和 USB 之间的软件环形缓冲区
- USB 到 UART 方向的 UART TX DMA
- UART 出口跟不上时的 USB 背压控制
- USB CDC 行编码到实际 UART 参数的同步
- UART 出错后的 RX DMA 自动恢复

## 工程结构

为了尽量不影响 CubeMX 重新生成，CubeMX 文件现在只保留薄适配层，可复用的桥接逻辑放在独立模块里：

- `Core/Src/usart.c`
  只保留 CubeMX 生成的 UART、DMA、IRQ 初始化
- `Core/Src/main.c`
  启动每一路桥接
- `Core/Src/stm32f1xx_it.c`
  把 UART IDLE 中断转交给桥接模块处理
- `USB_DEVICE/App/usbd_cdc_if.c`
  作为 USB CDC 和桥接模块之间的薄适配层
- `modules/uart_bridge/uart_bridge.h`
  对外公开的桥接接口和配置宏
- `modules/uart_bridge/uart_bridge_core.h`
  模块内部共享类型和辅助函数声明
- `modules/uart_bridge/uart_bridge_core.c`
  通用 ring、DMA、收发辅助逻辑
- `modules/uart_bridge/uart_bridge_port.c`
  端口表、缓冲区归属、对外 API、HAL 回调

这样的拆分更接近常见驱动代码结构，后面把模块搬到别的项目里会更方便。

## 如何复用 uart_bridge 模块

把这套桥接搬到别的 STM32 工程时，建议这样接：

1. 复制整个 `modules/uart_bridge/` 目录。
2. 把 `uart_bridge_core.c` 和 `uart_bridge_port.c` 加进构建系统。
3. 把模块头文件目录加入 include path。
4. 在 USB 层提供两个很薄的封装函数：

```c
uint8_t uart_bridge_usb_tx(uint8_t cdc_idx, uint8_t *buf, uint16_t len)
{
  return CDC_Transmit_FS(cdc_idx, buf, len);
}

void uart_bridge_usb_resume_rx(uint8_t cdc_idx)
{
  CDC_ResumeReceive_FS(cdc_idx);
}
```

5. 在 UART 和 USB 初始化完成后调用 `uart_bridge_start(&huartX)`。
6. 在 UART 中断里把 IDLE 事件转给 `uart_bridge_handle_idle(&huartX)`。
7. 保留 HAL UART 回调入口，这样模块才能接收 DMA 半满、满、TX 完成和错误回调。

## 缓冲区配置

模块同时支持全局默认值和按端口单独覆盖。

全局默认值：

```c
#define UART_BRIDGE_RX_DMA_SIZE             256U
#define UART_BRIDGE_UART_TO_USB_RING_SIZE  1024U
#define UART_BRIDGE_USB_TO_UART_RING_SIZE  1024U
#define UART_BRIDGE_USB_TX_CHUNK_SIZE        64U
```

按端口覆盖：

```c
#define UART_BRIDGE_PORT1_RX_DMA_SIZE              256U
#define UART_BRIDGE_PORT1_UART_TO_USB_RING_SIZE   1024U
#define UART_BRIDGE_PORT1_USB_TO_UART_RING_SIZE   1024U

#define UART_BRIDGE_PORT2_RX_DMA_SIZE              128U
#define UART_BRIDGE_PORT2_UART_TO_USB_RING_SIZE    512U
#define UART_BRIDGE_PORT2_USB_TO_UART_RING_SIZE    512U

#define UART_BRIDGE_PORT3_RX_DMA_SIZE              128U
#define UART_BRIDGE_PORT3_UART_TO_USB_RING_SIZE    512U
#define UART_BRIDGE_PORT3_USB_TO_UART_RING_SIZE    512U
```

如果你想全工程统一配置，可以把这些宏放进项目公共头文件或者编译选项里。

## 如何裁成单路或双路版本

如果新项目只需要一路或两路桥接，不一定要保留三路完全相同的资源配置。

推荐做法：

- 未使用的端口把缓冲区压到很小
- `main.c` 里只启动真正需要的 `huart`
- USB 描述符和 CDC 适配层里只保留需要的 CDC 接口

一个比较实用的轻量配置示例：

```c
#define UART_BRIDGE_PORT1_RX_DMA_SIZE              256U
#define UART_BRIDGE_PORT1_UART_TO_USB_RING_SIZE   1024U
#define UART_BRIDGE_PORT1_USB_TO_UART_RING_SIZE   1024U

#define UART_BRIDGE_PORT2_RX_DMA_SIZE               64U
#define UART_BRIDGE_PORT2_UART_TO_USB_RING_SIZE     64U
#define UART_BRIDGE_PORT2_USB_TO_UART_RING_SIZE     64U

#define UART_BRIDGE_PORT3_RX_DMA_SIZE               64U
#define UART_BRIDGE_PORT3_UART_TO_USB_RING_SIZE     64U
#define UART_BRIDGE_PORT3_USB_TO_UART_RING_SIZE     64U
```

如果目标产品本身就只需要单路或双路，后面还可以继续裁：

- 去掉不用的 CDC 接口描述符
- 删掉对应的 USB buffer
- 删掉不用的 `uart_bridge_start()` 调用

这样 RAM 和代码体积都会再下来一截。

## 错误恢复

模块内部实现了 `HAL_UART_ErrorCallback()`。

当 UART 出现帧错误、噪声错误、奇偶校验错误、溢出错误时，模块会：

- 清 UART 错误标志
- 只中止 RX
- 重启对应端口的 RX DMA
- 尽量不影响当前已经排队的 TX 链路

这样长时间运行时，遇到偶发串口干扰不容易直接把整条链路拖死。

## CubeMX 重新生成时的建议

为了尽量稳妥地和 CubeMX 共存：

- `modules/uart_bridge/` 保持在 CubeMX 生成目录之外
- 自定义逻辑只放在 `USER CODE` 区域
- 不要再把桥接状态机塞回 `Core/Src/usart.c`
- CubeMX 文件尽量只做薄适配，真正逻辑都留在模块里

## 构建

这个工程当前通过顶层 `CMakeLists.txt` 把下面这些文件加入构建：

- `modules/uart_bridge/uart_bridge_core.c`
- `modules/uart_bridge/uart_bridge_port.c`
- `${CMAKE_CURRENT_SOURCE_DIR}/modules/uart_bridge`

构建完成后会在输出目录生成：

- `usb_cdc_serial.hex`
- `usb_cdc_serial.bin`
- `usb_cdc_serial-v1.0.0.hex`
- `usb_cdc_serial-v1.0.0.bin`

当前版本号在顶层 `CMakeLists.txt` 里通过 `set(CMAKE_PROJECT_VERSION 1.0.0)` 维护。

如果后面重新生成 CubeMX 文件，这部分顶层 CMake 追加项一般还能保留下来。