# usb_cdc_serial

STM32F103 USB CDC to UART bridge with three virtual COM ports.

Current release: `v1.0.0`.

## Hardware target

Current development is based on the LCKFB DKX STM32F103C8T6 development board.

This firmware can run directly on that board without hardware adaptation.

Official board page:

- https://lckfb.com/project/detail/lckfb-dkx-stm32f103c8t6?param=baseInfo

Official reference diagram:

Resource map:
[![LCKFB DKX STM32F103C8T6 resource map](docs/images/board-resource-map.png)](https://lckfb.com/project/detail/lckfb-dkx-stm32f103c8t6?param=baseInfo)

## What this project does

This firmware exposes three USB CDC interfaces and bridges them to:

- `CDC1 <-> USART1`
- `CDC2 <-> USART2`
- `CDC3 <-> USART3`

## USB mapping

```text
Physical USB port
        |
        +-- USB device (composite)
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

The bridge uses:

- UART RX DMA in circular mode
- software ring buffers between UART and USB
- UART TX DMA for the USB-to-UART path
- USB backpressure when the UART side cannot drain fast enough
- line coding propagation from USB CDC to the matching UART
- UART error recovery with RX DMA restart

## Project layout

The CubeMX-generated files are kept thin, and the reusable bridge logic lives in its own module:

- `Core/Src/usart.c`
  CubeMX UART, DMA and IRQ setup only
- `Core/Src/main.c`
  starts the bridge for each UART
- `Core/Src/stm32f1xx_it.c`
  forwards UART IDLE handling into the bridge module
- `USB_DEVICE/App/usbd_cdc_if.c`
  thin USB CDC adapter for the bridge
- `modules/uart_bridge/uart_bridge.h`
  public bridge configuration and API
- `modules/uart_bridge/uart_bridge_core.h`
  internal shared types and helpers
- `modules/uart_bridge/uart_bridge_core.c`
  shared ring, DMA and transfer helpers
- `modules/uart_bridge/uart_bridge_port.c`
  port table, buffer ownership, public API and HAL callbacks

This split keeps future CubeMX regeneration manageable while letting the bridge module move into other projects with minimal changes.

## Reusing the bridge module

To reuse `uart_bridge` in another STM32 project:

1. Copy the full `modules/uart_bridge/` directory.
2. Add `uart_bridge_core.c` and `uart_bridge_port.c` to your build system.
3. Add the module include path to your project.
4. Expose thin wrappers for USB TX and USB RX resume:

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

5. Call `uart_bridge_start(&huartX)` after UART and USB initialization.
6. Forward UART IDLE interrupts to `uart_bridge_handle_idle(&huartX)`.
7. Keep the HAL UART callbacks linked so the module can receive DMA half, full, TX complete and error callbacks.

## Buffer configuration

The module supports both shared defaults and per-port overrides.

Shared defaults:

```c
#define UART_BRIDGE_RX_DMA_SIZE             256U
#define UART_BRIDGE_UART_TO_USB_RING_SIZE  1024U
#define UART_BRIDGE_USB_TO_UART_RING_SIZE  1024U
#define UART_BRIDGE_USB_TX_CHUNK_SIZE        64U
```

Per-port overrides:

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

Define these before including `uart_bridge.h`, or place them in your project-wide compiler definitions if you want one configuration shared across builds.

## Building single-port or dual-port variants

If you only need one or two bridge channels in a new project, you do not need to keep all three at the same size.

Recommended approach:

- keep the unused ports at small buffer sizes
- only start the ports you actually use in `main.c`
- only expose the CDC interfaces you actually need in the USB descriptor and CDC glue layer

Example lightweight layout:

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

For a true single-port or dual-port product, you can go one step further and trim the unused CDC interface descriptors and remove the corresponding `huart` start calls.

## Error handling

The bridge provides a `HAL_UART_ErrorCallback()` implementation.

When the UART reports framing, noise, parity or overrun errors, the module:

- clears the UART error flags
- aborts only the RX side
- restarts RX DMA on the affected port
- keeps the existing buffered TX path running

This makes long-running bridge sessions more tolerant of transient line errors.

## CubeMX notes

To keep regeneration safe:

- leave `modules/uart_bridge/` outside the CubeMX-generated tree
- keep custom logic in `USER CODE` regions only
- avoid putting bridge state machines back into `Core/Src/usart.c`
- prefer thin adapters in CubeMX files and keep the actual bridge logic in the module

## Build

This project builds with the generated CMake flow. In this repository the top-level `CMakeLists.txt` adds:

- `modules/uart_bridge/uart_bridge_core.c`
- `modules/uart_bridge/uart_bridge_port.c`
- `${CMAKE_CURRENT_SOURCE_DIR}/modules/uart_bridge`

Post-build artifacts are generated in the build directory:

- `usb_cdc_serial.hex`
- `usb_cdc_serial.bin`
- `usb_cdc_serial-v1.0.0.hex`
- `usb_cdc_serial-v1.0.0.bin`

The version number is currently managed in the top-level `CMakeLists.txt` via `set(CMAKE_PROJECT_VERSION 1.0.0)`.

If you regenerate CubeMX files, those top-level user additions should remain intact.