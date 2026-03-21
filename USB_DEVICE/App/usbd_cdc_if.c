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
uint8_t UserRxBufferFS_CDC1[APP_RX_DATA_SIZE] = {0};
uint8_t UserRxBufferFS_CDC2[APP_RX_DATA_SIZE] = {0};
uint8_t UserRxBufferFS_CDC3[APP_RX_DATA_SIZE] = {0};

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
void CDC_ProcessLineCoding(uint8_t cdc_idx, uint8_t *line_coding);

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

/* USER CODE BEGIN PRIVATE_FUNCTIONS */
static UART_HandleTypeDef *CDC_GetUart(uint8_t cdc_idx)
{
  switch (cdc_idx)
  {
    case 0:
      return &huart1;
    case 1:
      return &huart2;
    case 2:
      return &huart3;
    default:
      return NULL;
  }
}

static uint8_t *CDC_GetTxBuffer(uint8_t cdc_idx)
{
  switch (cdc_idx)
  {
    case 0:
      return UserTxBufferFS_CDC1;
    case 1:
      return UserTxBufferFS_CDC2;
    case 2:
      return UserTxBufferFS_CDC3;
    default:
      return NULL;
  }
}

/* USER CODE END PRIVATE_FUNCTIONS */

/**
  * @brief  Initializes the CDC media low layer over the FS USB IP
  * @retval USBD_OK if all operations are OK else USBD_FAIL
  */
static int8_t CDC_Init_FS(void)
{
  /* USER CODE BEGIN 3 */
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
static int8_t CDC_Control_FS(uint8_t cdc_idx, uint8_t cmd, uint8_t* pbuf, uint16_t length)
{
  UART_HandleTypeDef *huart = CDC_GetUart(cdc_idx);
  (void)length;

  /* USER CODE BEGIN 5 */
  switch (cmd)
  {
    case CDC_SET_LINE_CODING:
      CDC_ProcessLineCoding(cdc_idx, pbuf);
      break;

    case CDC_GET_LINE_CODING:
      if (huart != NULL)
      {
        uint32_t baudrate = huart->Init.BaudRate;
        pbuf[0] = (uint8_t)(baudrate & 0xFFU);
        pbuf[1] = (uint8_t)((baudrate >> 8) & 0xFFU);
        pbuf[2] = (uint8_t)((baudrate >> 16) & 0xFFU);
        pbuf[3] = (uint8_t)((baudrate >> 24) & 0xFFU);
        pbuf[4] = (huart->Init.StopBits == UART_STOPBITS_2) ? 0x02U : 0x00U;

        if (huart->Init.Parity == UART_PARITY_ODD)
        {
          pbuf[5] = 0x01U;
        }
        else if (huart->Init.Parity == UART_PARITY_EVEN)
        {
          pbuf[5] = 0x02U;
        }
        else
        {
          pbuf[5] = 0x00U;
        }

        pbuf[6] = (huart->Init.WordLength == UART_WORDLENGTH_9B) ? 0x09U : 0x08U;
      }
      break;

    case CDC_SET_CONTROL_LINE_STATE:
    case CDC_SEND_ENCAPSULATED_COMMAND:
    case CDC_GET_ENCAPSULATED_RESPONSE:
    case CDC_SET_COMM_FEATURE:
    case CDC_GET_COMM_FEATURE:
    case CDC_CLEAR_COMM_FEATURE:
    case CDC_SEND_BREAK:
    default:
      break;
  }

  return (USBD_OK);
  /* USER CODE END 5 */
}

/**
  * @brief  Data received over USB OUT endpoint are sent over CDC interface
  *         through this function.
  */
static int8_t CDC_Receive_FS(uint8_t cdc_idx, uint8_t* Buf, uint32_t *Len)
{
  uint8_t status;

  /* USER CODE BEGIN 6 */
  status = UART_Bridge_HandleUsbData(cdc_idx, Buf, (uint16_t)(*Len));
  if (status != USBD_BUSY)
  {
    CDC_ResumeReceive_FS(cdc_idx);
  }
  return (USBD_OK);
  /* USER CODE END 6 */
}

/**
  * @brief  CDC_Transmit_FS
  *         Data to send over USB IN endpoint are sent over CDC interface
  *         through this function.
  * @param  Buf: Buffer of data to be sent
  * @param  Len: Number of data to be sent (in bytes)
  * @retval USBD_OK if all operations are OK else USBD_FAIL or USBD_BUSY
  */
uint8_t CDC_Transmit_FS(uint8_t cdc_idx, uint8_t* Buf, uint16_t Len)
{
  uint8_t result = USBD_OK;
  USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef*)hUsbDeviceFS.pClassData;
  uint8_t *tx_buffer = CDC_GetTxBuffer(cdc_idx);

  /* USER CODE BEGIN 7 */
  if ((hcdc == NULL) || (Buf == NULL) || (Len == 0U) || (tx_buffer == NULL))
  {
    return USBD_FAIL;
  }

  if (Len > APP_TX_DATA_SIZE)
  {
    Len = APP_TX_DATA_SIZE;
  }

  switch (cdc_idx)
  {
    case 0:
      if (hcdc->TxState1 != 0U)
      {
        return USBD_BUSY;
      }
      break;

    case 1:
      if (hcdc->TxState2 != 0U)
      {
        return USBD_BUSY;
      }
      break;

    case 2:
      if (hcdc->TxState3 != 0U)
      {
        return USBD_BUSY;
      }
      break;

    default:
      return USBD_FAIL;
  }

  memcpy(tx_buffer, Buf, Len);
  USBD_CDC_SetTxBuffer(&hUsbDeviceFS, cdc_idx, tx_buffer, Len);
  result = USBD_CDC_TransmitPacket(&hUsbDeviceFS, cdc_idx);

  /* USER CODE END 7 */
  return result;
}

/* USER CODE BEGIN PRIVATE_FUNCTIONS_IMPLEMENTATION */
void CDC_ResumeReceive_FS(uint8_t cdc_idx)
{
  USBD_CDC_ReceivePacket(&hUsbDeviceFS, cdc_idx);
}

void CDC_ProcessLineCoding(uint8_t cdc_idx, uint8_t *line_coding)
{
  UART_HandleTypeDef *huart = CDC_GetUart(cdc_idx);
  uint32_t baudrate;
  uint32_t word_length;
  uint32_t stop_bits;
  uint32_t parity;

  if ((huart == NULL) || (line_coding == NULL))
  {
    return;
  }

  baudrate = (uint32_t)(line_coding[0] |
                        (line_coding[1] << 8) |
                        (line_coding[2] << 16) |
                        (line_coding[3] << 24));

  switch (line_coding[6])
  {
    case 9:
      word_length = UART_WORDLENGTH_9B;
      break;
    case 8:
    default:
      word_length = UART_WORDLENGTH_8B;
      break;
  }

  switch (line_coding[4])
  {
    case 2:
      stop_bits = UART_STOPBITS_2;
      break;
    default:
      stop_bits = UART_STOPBITS_1;
      break;
  }

  switch (line_coding[5])
  {
    case 1:
      parity = UART_PARITY_ODD;
      break;
    case 2:
      parity = UART_PARITY_EVEN;
      break;
    default:
      parity = UART_PARITY_NONE;
      break;
  }

  if ((huart->Init.BaudRate == baudrate) &&
      (huart->Init.WordLength == word_length) &&
      (huart->Init.StopBits == stop_bits) &&
      (huart->Init.Parity == parity))
  {
    return;
  }

  HAL_UART_DMAStop(huart);

  huart->Init.BaudRate = baudrate;
  huart->Init.WordLength = word_length;
  huart->Init.StopBits = stop_bits;
  huart->Init.Parity = parity;

  if (HAL_UART_Init(huart) == HAL_OK)
  {
    UART_Bridge_StartReception(huart);
  }
}
/* USER CODE END PRIVATE_FUNCTIONS_IMPLEMENTATION */

/**
  * @}
  */

/**
  * @}
  */
