/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : usbd_cdc_if.c
  * @version        : v2.0_Cube
  * @brief          : Usb device for Virtual Com Port.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "usbd_cdc_if.h"

/* USER CODE BEGIN INCLUDE */
#include <string.h>
#include "usart.h"
/* USER CODE END INCLUDE */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/

/* USER CODE BEGIN PV */
/* Private variables ---------------------------------------------------------*/

/* USER CODE END PV */

/** @addtogroup STM32_USB_OTG_DEVICE_LIBRARY
  * @brief Usb device library.
  * @{
  */

/** @addtogroup USBD_CDC_IF
  * @{
  */

/** @defgroup USBD_CDC_IF_Private_TypesDefinitions USBD_CDC_IF_Private_TypesDefinitions
  * @brief Private types.
  * @{
  */

/* USER CODE BEGIN PRIVATE_TYPES */

/* USER CODE END PRIVATE_TYPES */

/**
  * @}
  */

/** @defgroup USBD_CDC_IF_Private_Defines USBD_CDC_IF_Private_Defines
  * @brief Private defines.
  * @{
  */

/* USER CODE BEGIN PRIVATE_DEFINES */
/* USER CODE END PRIVATE_DEFINES */

/**
  * @}
  */

/** @defgroup USBD_CDC_IF_Private_Macros USBD_CDC_IF_Private_Macros
  * @brief Private macros.
  * @{
  */

/* USER CODE BEGIN PRIVATE_MACRO */

/* USER CODE END PRIVATE_MACRO */

/**
  * @}
  */

/** @defgroup USBD_CDC_IF_Private_Variables USBD_CDC_IF_Private_Variables
  * @brief Private variables.
  * @{
  */
/* Create buffer for reception and transmission           */
/* It's up to user to redefine and/or remove those define */
/** Received data over USB are stored in this buffer      */
uint8_t UserRxBufferFS_CDC1[APP_RX_DATA_SIZE] = {0};
uint8_t UserRxBufferFS_CDC2[APP_RX_DATA_SIZE] = {0};
uint8_t UserRxBufferFS_CDC3[APP_RX_DATA_SIZE] = {0};

/** Data to send over USB CDC are stored in this buffer   */
uint8_t UserTxBufferFS_CDC1[APP_TX_DATA_SIZE] = {0};
uint8_t UserTxBufferFS_CDC2[APP_TX_DATA_SIZE] = {0};
uint8_t UserTxBufferFS_CDC3[APP_TX_DATA_SIZE] = {0};

/* USER CODE BEGIN PRIVATE_VARIABLES */

/* USER CODE END PRIVATE_VARIABLES */

/**
  * @}
  */

/** @defgroup USBD_CDC_IF_Exported_Variables USBD_CDC_IF_Exported_Variables
  * @brief Public variables.
  * @{
  */

extern USBD_HandleTypeDef hUsbDeviceFS;

/* USER CODE BEGIN EXPORTED_VARIABLES */

/* USER CODE END EXPORTED_VARIABLES */

/**
  * @}
  */

/** @defgroup USBD_CDC_IF_Private_FunctionPrototypes USBD_CDC_IF_Private_FunctionPrototypes
  * @brief Private functions declaration.
  * @{
  */

static int8_t CDC_Init_FS(void);
static int8_t CDC_DeInit_FS(void);
static int8_t CDC_Control_FS(uint8_t cdc_idx, uint8_t cmd, uint8_t* pbuf, uint16_t length);
static int8_t CDC_Receive_FS(uint8_t cdc_idx, uint8_t* Buf, uint32_t *Len);

/* USER CODE BEGIN PRIVATE_FUNCTIONS_DECLARATION */

/* USER CODE END PRIVATE_FUNCTIONS_DECLARATION */

/**
  * @}
  */

USBD_CDC_ItfTypeDef USBD_Interface_fops_FS =
{
  CDC_Init_FS,
  CDC_DeInit_FS,
  CDC_Control_FS,
  CDC_Receive_FS
};

/* Private functions ---------------------------------------------------------*/
/**
  * @brief  Initializes the CDC media low layer over the FS USB IP
  * @retval USBD_OK if all operations are OK else USBD_FAIL
  */
static int8_t CDC_Init_FS(void)
{
  /* USER CODE BEGIN 3 */
  /* Set Application Buffers */
  USBD_CDC_SetTxBuffer(&hUsbDeviceFS, 0, UserTxBufferFS_CDC1, 0);
  USBD_CDC_SetRxBuffer(&hUsbDeviceFS, 0, UserRxBufferFS_CDC1);
  
  USBD_CDC_SetTxBuffer(&hUsbDeviceFS, 1, UserTxBufferFS_CDC2, 0);
  USBD_CDC_SetRxBuffer(&hUsbDeviceFS, 1, UserRxBufferFS_CDC2);
  
  USBD_CDC_SetTxBuffer(&hUsbDeviceFS, 2, UserTxBufferFS_CDC3, 0);
  USBD_CDC_SetRxBuffer(&hUsbDeviceFS, 2, UserRxBufferFS_CDC3);
  return (USBD_OK);
  /* USER CODE END 3 */
}

/**
  * @brief  DeInitializes the CDC media low layer
  * @retval USBD_OK if all operations are OK else USBD_FAIL
  */
static int8_t CDC_DeInit_FS(void)
{
  /* USER CODE BEGIN 4 */
  return (USBD_OK);
  /* USER CODE END 4 */
}

/**
  * @brief  Manage the CDC class requests
  * @param  cmd: Command code
  * @param  pbuf: Buffer containing command data (request parameters)
  * @param  length: Number of data to be sent (in bytes)
  * @retval Result of the operation: USBD_OK if all operations are OK else USBD_FAIL
  */
// static int8_t CDC_Control_FS(uint8_t cdc_idx, uint8_t cmd, uint8_t* pbuf, uint16_t length)
// {
//   /* USER CODE BEGIN 5 */
//   switch(cmd)
//   {
//     case CDC_SEND_ENCAPSULATED_COMMAND:

//     break;

//     case CDC_GET_ENCAPSULATED_RESPONSE:

//     break;

//     case CDC_SET_COMM_FEATURE:

//     break;

//     case CDC_GET_COMM_FEATURE:

//     break;

//     case CDC_CLEAR_COMM_FEATURE:

//     break;

//   /*******************************************************************************/
//   /* Line Coding Structure                                                       */
//   /*-----------------------------------------------------------------------------*/
//   /* Offset | Field       | Size | Value  | Description                          */
//   /* 0      | dwDTERate   |   4  | Number |Data terminal rate, in bits per second*/
//   /* 4      | bCharFormat |   1  | Number | Stop bits                            */
//   /*                                        0 - 1 Stop bit                       */
//   /*                                        1 - 1.5 Stop bits                    */
//   /*                                        2 - 2 Stop bits                      */
//   /* 5      | bParityType |  1   | Number | Parity                               */
//   /*                                        0 - None                             */
//   /*                                        1 - Odd                              */
//   /*                                        2 - Even                             */
//   /*                                        3 - Mark                             */
//   /*                                        4 - Space                            */
//   /* 6      | bDataBits  |   1   | Number Data bits (5, 6, 7, 8 or 16).          */
//   /*******************************************************************************/
//     case CDC_SET_LINE_CODING:

//     break;

//     case CDC_GET_LINE_CODING:

//     break;

//     case CDC_SET_CONTROL_LINE_STATE:

//     break;

//     case CDC_SEND_BREAK:

//     break;

//   default:
//     break;
//   }

//   return (USBD_OK);
//   /* USER CODE END 5 */
// }

static int8_t CDC_Control_FS(uint8_t cdc_idx, uint8_t cmd, uint8_t* pbuf, uint16_t length)
{
  /* USER CODE BEGIN 5 */
  // 注意：对于SET_LINE_CODING等命令，pbuf直接包含数据，不是请求结构体
  // 只有在SET_CONTROL_LINE_STATE等命令中才需要访问请求结构体
  USBD_SetupReqTypedef *req = NULL;
  
  switch(cmd)
  {
    case CDC_SEND_ENCAPSULATED_COMMAND:
      // 处理封装命令
      break;

    case CDC_GET_ENCAPSULATED_RESPONSE:
      // 获取封装响应
      break;

    case CDC_SET_COMM_FEATURE:
      // 设置通信特性
      break;

    case CDC_GET_COMM_FEATURE:
      // 获取通信特性
      break;

    case CDC_CLEAR_COMM_FEATURE:
      // 清除通信特性
      break;

    /*******************************************************************************/
    /* Line Coding Structure                                                       */
    /*******************************************************************************/
    case CDC_SET_LINE_CODING:
      // 设置线路编码（波特率、数据位、停止位、校验位）
      // 这个非常重要！主机打开串口时会发送这个请求
      {
        // pbuf 直接包含 7 字节的线路编码数据（不是请求结构体）
        // 0-3: dwDTERate (波特率，小端序)
        // 4: bCharFormat (停止位: 0=1, 1=1.5, 2=2)
        // 5: bParityType (校验位: 0=None, 1=Odd, 2=Even, 3=Mark, 4=Space)
        // 6: bDataBits (数据位: 5,6,7,8,16)
        
        // 波特率（小端序，4字节）
        // uint32_t baudrate = (uint32_t)(pbuf[0] | (pbuf[1] << 8) | (pbuf[2] << 16) | (pbuf[3] << 24));
        // uint8_t stop_bits = pbuf[4];
        // uint8_t parity = pbuf[5];
        // uint8_t data_bits = pbuf[6];
        
        // // 配置对应的 USART 硬件
        // UART_HandleTypeDef *huart = NULL;
        
        // switch(cdc_idx)
        // {
        //   case 0:
        //     huart = &huart1;  // CDC0 -> USART1
        //     break;
        //   case 1:
        //     huart = &huart2;  // CDC1 -> USART2
        //     break;
        //   case 2:
        //     huart = &huart3;  // CDC2 -> USART3
        //     break;
        //   default:
        //     break;
        // }
        
        // if (huart != NULL)
        // {
        //   // 停止当前DMA接收
        //   HAL_UART_DMAStop(huart);
          
        //   // 先反初始化，确保配置被清除
        //   HAL_UART_DeInit(huart);
          
        //   // 更新波特率
        //   huart->Init.BaudRate = baudrate;
          
        //   // 更新数据位（STM32F1 只支持 8 位或 9 位）
        //   switch(data_bits)
        //   {
        //     case 9:
        //       huart->Init.WordLength = UART_WORDLENGTH_9B;
        //       break;
        //     case 8:
        //     default:
        //       huart->Init.WordLength = UART_WORDLENGTH_8B;
        //       break;
        //   }
          
        //   // 更新停止位（STM32F1 只支持 1 位或 2 位）
        //   switch(stop_bits)
        //   {
        //     case 2:
        //       huart->Init.StopBits = UART_STOPBITS_2;
        //       break;
        //     case 0:
        //     case 1:
        //     default:
        //       huart->Init.StopBits = UART_STOPBITS_1;
        //       break;
        //   }
          
        //   // 更新校验位
        //   switch(parity)
        //   {
        //     case 1:
        //       huart->Init.Parity = UART_PARITY_ODD;
        //       break;
        //     case 2:
        //       huart->Init.Parity = UART_PARITY_EVEN;
        //       break;
        //     case 0:
        //     default:
        //       huart->Init.Parity = UART_PARITY_NONE;
        //       break;
        //   }
          
        //   // 重新初始化 USART
        //   if (HAL_UART_Init(huart) == HAL_OK)
        //   {
        //     // 重新启动 DMA 接收
        //     extern uint8_t uart1_rx_buffer[];
        //     extern uint8_t uart2_rx_buffer[];
        //     extern uint8_t uart3_rx_buffer[];
        //     uint8_t *rx_buffer = NULL;
            
        //     if (cdc_idx == 0)
        //       rx_buffer = uart1_rx_buffer;
        //     else if (cdc_idx == 1)
        //       rx_buffer = uart2_rx_buffer;
        //     else if (cdc_idx == 2)
        //       rx_buffer = uart3_rx_buffer;
            
        //     if (rx_buffer != NULL)
        //     {
        //       HAL_UART_Receive_DMA(huart, rx_buffer, 256);
        //     }
        //   }
        // }
      }
      break;

    case CDC_GET_LINE_CODING:
    {
      // 获取线路编码 - 需要返回当前配置
      // 注意：这里应该填充 7 字节的线路编码数据到 pbuf
      UART_HandleTypeDef *huart = NULL;
      
      switch(cdc_idx)
      {
          case 0: huart = &huart1; break;
          case 1: huart = &huart2; break;
          case 2: huart = &huart3; break;
          default: break;
      }
      
      if (huart != NULL)
      {
          uint32_t baudrate = huart->Init.BaudRate;
          // 波特率（小端序）
          pbuf[0] = (uint8_t)(baudrate & 0xFF);
          pbuf[1] = (uint8_t)((baudrate >> 8) & 0xFF);
          pbuf[2] = (uint8_t)((baudrate >> 16) & 0xFF);
          pbuf[3] = (uint8_t)((baudrate >> 24) & 0xFF);
          
          // 停止位
          if (huart->Init.StopBits == UART_STOPBITS_2)
              pbuf[4] = 0x02;
          else
              pbuf[4] = 0x00;  // 1停止位
          
          // 校验位
          if (huart->Init.Parity == UART_PARITY_ODD)
              pbuf[5] = 0x01;
          else if (huart->Init.Parity == UART_PARITY_EVEN)
              pbuf[5] = 0x02;
          else
              pbuf[5] = 0x00;  // 无校验
          
          // 数据位
          if (huart->Init.WordLength == UART_WORDLENGTH_9B)
              pbuf[6] = 0x09;
          else
              pbuf[6] = 0x08;  // 8数据位
      }
      else
      {
          // 默认值：115200, 8N1
          uint32_t baudrate = 115200;
          pbuf[0] = (uint8_t)(baudrate & 0xFF);
          pbuf[1] = (uint8_t)((baudrate >> 8) & 0xFF);
          pbuf[2] = (uint8_t)((baudrate >> 16) & 0xFF);
          pbuf[3] = (uint8_t)((baudrate >> 24) & 0xFF);
          pbuf[4] = 0x00;  // 1停止位
          pbuf[5] = 0x00;  // 无校验
          pbuf[6] = 0x08;  // 8数据位
      }
      break;
    }

    case CDC_SET_CONTROL_LINE_STATE:
      // 设置控制线状态（DTR/RTS）
      // 这个也非常重要！主机打开/关闭串口时会发送这个请求
      {
        // 对于SET_CONTROL_LINE_STATE，pbuf是请求结构体
        // wValue 包含控制线状态
        // bit0: DTR (Data Terminal Ready)
        // bit1: RTS (Request To Send)
        req = (USBD_SetupReqTypedef *)pbuf;
        
        uint8_t dtr = (req->wValue & 0x01) ? 1 : 0;
        uint8_t rts = (req->wValue & 0x02) ? 1 : 0;
        
        #ifdef DEBUG
          printf("CDC%d SET_CONTROL_LINE_STATE: DTR=%d, RTS=%d\n", cdc_idx, dtr, rts);
        #endif
        
        // 这里可以处理串口打开/关闭事件
        if (dtr == 1) {
          // 串口被打开
          // 例如：UART_Enable(cdc_idx, 1);
        } else {
          // 串口被关闭
          // 例如：UART_Enable(cdc_idx, 0);
        }
      }
      break;

    case CDC_SEND_BREAK:
      // 发送Break信号
      break;

    default:
      break;
  }

  return (USBD_OK);
  /* USER CODE END 5 */
}

/**
  * @brief  Data received over USB OUT endpoint are sent over CDC interface
  *         through this function.
  *
  *         @note
  *         This function will issue a NAK packet on any OUT packet received on
  *         USB endpoint until exiting this function. If you exit this function
  *         before transfer is complete on CDC interface (ie. using DMA controller)
  *         it will result in receiving more data while previous ones are still
  *         not sent.
  *
  * @param  Buf: Buffer of data to be received
  * @param  Len: Number of data received (in bytes)
  * @retval Result of the operation: USBD_OK if all operations are OK else USBD_FAIL
  */
/**
  * @brief  Data received over USB OUT endpoint are sent over CDC interface
  *         through this function.
  */
static int8_t CDC_Receive_FS(uint8_t cdc_idx, uint8_t* Buf, uint32_t *Len)
{
  /* USER CODE BEGIN 6 */
  // Buf 是驱动层的接收缓冲区内容，*Len 是接收的数据长度
  // 将数据转发到对应的 USART
  if (*Len > 0)
  {
    UART_HandleTypeDef *huart = NULL;
    
    // 根据 CDC 索引选择对应的 USART
    switch(cdc_idx)
    {
      case 0:
        huart = &huart1;  // CDC0 -> USART1
        break;
      case 1:
        huart = &huart2;  // CDC1 -> USART2
        break;
      case 2:
        huart = &huart3;  // CDC2 -> USART3
        break;
      default:
        break;
    }
    
    // 转发数据到 USART
    if (huart != NULL)
    {
      HAL_UART_Transmit(huart, Buf, *Len, HAL_MAX_DELAY);
    }
  }
  
  // 重新准备下一次接收（使用原始的接收缓冲区）
  USBD_CDC_ReceivePacket(&hUsbDeviceFS, cdc_idx);
  
  return (USBD_OK);
  /* USER CODE END 6 */
}

/**
  * @brief  CDC_Transmit_FS
  *         Data to send over USB IN endpoint are sent over CDC interface
  *         through this function.
  *         @note
  *
  *
  * @param  Buf: Buffer of data to be sent
  * @param  Len: Number of data to be sent (in bytes)
  * @retval USBD_OK if all operations are OK else USBD_FAIL or USBD_BUSY
  */
uint8_t CDC_Transmit_FS(uint8_t cdc_idx, uint8_t* Buf, uint16_t Len)
{
  uint8_t result = USBD_OK;
  /* USER CODE BEGIN 7 */
  USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef*)hUsbDeviceFS.pClassData;
  
  if (hcdc == NULL || Buf == NULL || Len == 0) {
    return USBD_FAIL;
  }
  
  // 限制长度不超过缓冲区大小
  if (Len > APP_TX_DATA_SIZE) {
    Len = APP_TX_DATA_SIZE;
  }
  
  // 检查相应CDC的发送状态，并复制数据到内部缓冲区
  switch(cdc_idx) {
    case 0:
      if (hcdc->TxState1 != 0) {
        return USBD_BUSY;
      }
      // 复制数据到内部缓冲区
      memcpy(UserTxBufferFS_CDC1, Buf, Len);
      USBD_CDC_SetTxBuffer(&hUsbDeviceFS, 0, UserTxBufferFS_CDC1, Len);
      result = USBD_CDC_TransmitPacket(&hUsbDeviceFS, 0);
      break;
    case 1:
      if (hcdc->TxState2 != 0) {
        return USBD_BUSY;
      }
      // 复制数据到内部缓冲区
      memcpy(UserTxBufferFS_CDC2, Buf, Len);
      USBD_CDC_SetTxBuffer(&hUsbDeviceFS, 1, UserTxBufferFS_CDC2, Len);
      result = USBD_CDC_TransmitPacket(&hUsbDeviceFS, 1);
      break;
    case 2:
      if (hcdc->TxState3 != 0) {
        return USBD_BUSY;
      }
      // 复制数据到内部缓冲区
      memcpy(UserTxBufferFS_CDC3, Buf, Len);
      USBD_CDC_SetTxBuffer(&hUsbDeviceFS, 2, UserTxBufferFS_CDC3, Len);
      result = USBD_CDC_TransmitPacket(&hUsbDeviceFS, 2);
      break;
  }
  
  /* USER CODE END 7 */
  return result;
}

/* USER CODE BEGIN PRIVATE_FUNCTIONS_IMPLEMENTATION */
/**
  * @brief  处理线路编码设置
  * @param  cdc_idx: CDC 索引
  * @param  line_coding: 指向 7 字节线路编码数据的指针
  * @retval None
  */
void CDC_ProcessLineCoding(uint8_t cdc_idx, uint8_t *line_coding)
{
    // 解析线路编码
    uint32_t baudrate = (uint32_t)(line_coding[0] | (line_coding[1] << 8) | 
                                   (line_coding[2] << 16) | (line_coding[3] << 24));
    uint8_t stop_bits = line_coding[4];
    uint8_t parity = line_coding[5];
    uint8_t data_bits = line_coding[6];
    
    // 配置对应的 USART 硬件
    UART_HandleTypeDef *huart = NULL;
    
    switch(cdc_idx)
    {
        case 0: huart = &huart1; break;
        case 1: huart = &huart2; break;
        case 2: huart = &huart3; break;
        default: return;
    }
    
    if (huart != NULL)
    {
        // 停止当前 DMA 接收
        HAL_UART_DMAStop(huart);
        
        // 重新配置 USART
        huart->Init.BaudRate = baudrate;
        
        // 配置数据位
        switch(data_bits)
        {
            case 9:
                huart->Init.WordLength = UART_WORDLENGTH_9B;
                break;
            case 8:
            default:
                huart->Init.WordLength = UART_WORDLENGTH_8B;
                break;
        }
        
        // 配置停止位
        switch(stop_bits)
        {
            case 2:
                huart->Init.StopBits = UART_STOPBITS_2;
                break;
            case 0:
            case 1:
            default:
                huart->Init.StopBits = UART_STOPBITS_1;
                break;
        }
        
        // 配置校验位
        switch(parity)
        {
            case 1:
                huart->Init.Parity = UART_PARITY_ODD;
                break;
            case 2:
                huart->Init.Parity = UART_PARITY_EVEN;
                break;
            case 0:
            default:
                huart->Init.Parity = UART_PARITY_NONE;
                break;
        }
        
        // 重新初始化 USART
        if (HAL_UART_Init(huart) == HAL_OK)
        {
            // 重新启动 DMA 接收
            extern uint8_t uart1_rx_buffer[];
            extern uint8_t uart2_rx_buffer[];
            extern uint8_t uart3_rx_buffer[];
            uint8_t *rx_buffer = NULL;
            
            if (cdc_idx == 0)
                rx_buffer = uart1_rx_buffer;
            else if (cdc_idx == 1)
                rx_buffer = uart2_rx_buffer;
            else if (cdc_idx == 2)
                rx_buffer = uart3_rx_buffer;
            
            if (rx_buffer != NULL)
            {
                HAL_UART_Receive_DMA(huart, rx_buffer, 256);
            }
        }
    }
}
/* USER CODE END PRIVATE_FUNCTIONS_IMPLEMENTATION */

/**
  * @}
  */

/**
  * @}
  */
