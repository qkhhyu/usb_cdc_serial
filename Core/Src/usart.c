/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.c
  * @brief   This file provides code for the configuration
  *          of the USART instances.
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
#include "usart.h"

/* USER CODE BEGIN INCLUDE */
#include "usbd_cdc_if.h"
#include <string.h>
/* USER CODE END INCLUDE */

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;
UART_HandleTypeDef huart3;

/* DMA handles for USART RX */
DMA_HandleTypeDef hdma_usart1_rx;
DMA_HandleTypeDef hdma_usart2_rx;
DMA_HandleTypeDef hdma_usart3_rx;
DMA_HandleTypeDef hdma_usart1_tx;
DMA_HandleTypeDef hdma_usart2_tx;
DMA_HandleTypeDef hdma_usart3_tx;

/* USART1 init function */

void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}
/* USART2 init function */

void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}
/* USART3 init function */

void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 115200;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

}

void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();
  if (uartHandle->Instance == USART1)
  {
  /* USER CODE BEGIN USART1_MspInit 0 */

  /* USER CODE END USART1_MspInit 0 */
    /* USART1 clock enable */
    __HAL_RCC_USART1_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN USART1_MspInit 1 */
    /* USART1 DMA TX Init */
    hdma_usart1_tx.Instance = DMA1_Channel4;
    hdma_usart1_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_usart1_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_tx.Init.Mode = DMA_NORMAL;
    hdma_usart1_tx.Init.Priority = DMA_PRIORITY_MEDIUM;
    if (HAL_DMA_Init(&hdma_usart1_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle, hdmatx, hdma_usart1_tx);

    /* USART1 DMA RX Init */
    hdma_usart1_rx.Instance = DMA1_Channel5;
    hdma_usart1_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart1_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_rx.Init.Mode = DMA_CIRCULAR;
    hdma_usart1_rx.Init.Priority = DMA_PRIORITY_MEDIUM;
    if (HAL_DMA_Init(&hdma_usart1_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle, hdmarx, hdma_usart1_rx);

    /* USART1 interrupt Init */
    HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);

    /* DMA1_Channel4 interrupt Init */
    HAL_NVIC_SetPriority(DMA1_Channel4_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel4_IRQn);

    /* DMA1_Channel5 interrupt Init */
    HAL_NVIC_SetPriority(DMA1_Channel5_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel5_IRQn);

    /* Enable USART1 IDLE interrupt for detecting reception completion */
    __HAL_UART_ENABLE_IT(uartHandle, UART_IT_IDLE);
  /* USER CODE END USART1_MspInit 1 */
  }
  else if (uartHandle->Instance == USART2)
  {
  /* USER CODE BEGIN USART2_MspInit 0 */

  /* USER CODE END USART2_MspInit 0 */
    /* USART2 clock enable */
    __HAL_RCC_USART2_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART2 GPIO Configuration
    PA2     ------> USART2_TX
    PA3     ------> USART2_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN USART2_MspInit 1 */
    /* USART2 DMA TX Init */
    hdma_usart2_tx.Instance = DMA1_Channel7;
    hdma_usart2_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_usart2_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart2_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart2_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart2_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart2_tx.Init.Mode = DMA_NORMAL;
    hdma_usart2_tx.Init.Priority = DMA_PRIORITY_MEDIUM;
    if (HAL_DMA_Init(&hdma_usart2_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle, hdmatx, hdma_usart2_tx);

    /* USART2 DMA RX Init */
    hdma_usart2_rx.Instance = DMA1_Channel6;
    hdma_usart2_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart2_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart2_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart2_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart2_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart2_rx.Init.Mode = DMA_CIRCULAR;
    hdma_usart2_rx.Init.Priority = DMA_PRIORITY_MEDIUM;
    if (HAL_DMA_Init(&hdma_usart2_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle, hdmarx, hdma_usart2_rx);

    /* USART2 interrupt Init */
    HAL_NVIC_SetPriority(USART2_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART2_IRQn);

    /* DMA1_Channel7 interrupt Init */
    HAL_NVIC_SetPriority(DMA1_Channel7_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel7_IRQn);

    /* DMA1_Channel6 interrupt Init */
    HAL_NVIC_SetPriority(DMA1_Channel6_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel6_IRQn);

    /* Enable USART2 IDLE interrupt for detecting reception completion */
    __HAL_UART_ENABLE_IT(uartHandle, UART_IT_IDLE);
  /* USER CODE END USART2_MspInit 1 */
  }
  else if (uartHandle->Instance == USART3)
  {
  /* USER CODE BEGIN USART3_MspInit 0 */

  /* USER CODE END USART3_MspInit 0 */
    /* USART3 clock enable */
    __HAL_RCC_USART3_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**USART3 GPIO Configuration
    PB10     ------> USART3_TX
    PB11     ------> USART3_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_11;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN USART3_MspInit 1 */
    /* USART3 DMA TX Init */
    hdma_usart3_tx.Instance = DMA1_Channel2;
    hdma_usart3_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_usart3_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart3_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart3_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart3_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart3_tx.Init.Mode = DMA_NORMAL;
    hdma_usart3_tx.Init.Priority = DMA_PRIORITY_MEDIUM;
    if (HAL_DMA_Init(&hdma_usart3_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle, hdmatx, hdma_usart3_tx);

    /* USART3 DMA RX Init */
    hdma_usart3_rx.Instance = DMA1_Channel3;
    hdma_usart3_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart3_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart3_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart3_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart3_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart3_rx.Init.Mode = DMA_CIRCULAR;
    hdma_usart3_rx.Init.Priority = DMA_PRIORITY_MEDIUM;
    if (HAL_DMA_Init(&hdma_usart3_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle, hdmarx, hdma_usart3_rx);

    /* USART3 interrupt Init */
    HAL_NVIC_SetPriority(USART3_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART3_IRQn);

    /* DMA1_Channel2 interrupt Init */
    HAL_NVIC_SetPriority(DMA1_Channel2_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel2_IRQn);

    /* DMA1_Channel3 interrupt Init */
    HAL_NVIC_SetPriority(DMA1_Channel3_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel3_IRQn);

    /* Enable USART3 IDLE interrupt for detecting reception completion */
    __HAL_UART_ENABLE_IT(uartHandle, UART_IT_IDLE);
  /* USER CODE END USART3_MspInit 1 */
  }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle)
{

  if (uartHandle->Instance == USART1)
  {
  /* USER CODE BEGIN USART1_MspDeInit 0 */

  /* USER CODE END USART1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART1_CLK_DISABLE();

    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_9 | GPIO_PIN_10);

  /* USER CODE BEGIN USART1_MspDeInit 1 */

  /* USER CODE END USART1_MspDeInit 1 */
  }
  else if (uartHandle->Instance == USART2)
  {
  /* USER CODE BEGIN USART2_MspDeInit 0 */

  /* USER CODE END USART2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART2_CLK_DISABLE();

    /**USART2 GPIO Configuration
    PA2     ------> USART2_TX
    PA3     ------> USART2_RX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_2 | GPIO_PIN_3);

  /* USER CODE BEGIN USART2_MspDeInit 1 */

  /* USER CODE END USART2_MspDeInit 1 */
  }
  else if (uartHandle->Instance == USART3)
  {
  /* USER CODE BEGIN USART3_MspDeInit 0 */

  /* USER CODE END USART3_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART3_CLK_DISABLE();

    /**USART3 GPIO Configuration
    PB10     ------> USART3_TX
    PB11     ------> USART3_RX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_10 | GPIO_PIN_11);

  /* USER CODE BEGIN USART3_MspDeInit 1 */

  /* USER CODE END USART3_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

#define UART_DMA_RX_BUFFER_SIZE    256U
#define UART_USB_RING_BUFFER_SIZE 1024U
#define UART_TX_RING_BUFFER_SIZE  1024U
#define UART_USB_TX_CHUNK_SIZE      64U
#define USB_FS_MAX_PACKET_SIZE      64U

uint8_t uart1_rx_buffer[UART_DMA_RX_BUFFER_SIZE];
uint8_t uart2_rx_buffer[UART_DMA_RX_BUFFER_SIZE];
uint8_t uart3_rx_buffer[UART_DMA_RX_BUFFER_SIZE];

static uint8_t uart1_usb_ring[UART_USB_RING_BUFFER_SIZE];
static uint8_t uart2_usb_ring[UART_USB_RING_BUFFER_SIZE];
static uint8_t uart3_usb_ring[UART_USB_RING_BUFFER_SIZE];
static uint8_t uart1_tx_ring[UART_TX_RING_BUFFER_SIZE];
static uint8_t uart2_tx_ring[UART_TX_RING_BUFFER_SIZE];
static uint8_t uart3_tx_ring[UART_TX_RING_BUFFER_SIZE];

typedef struct
{
  UART_HandleTypeDef *huart;
  uint8_t cdc_idx;
  uint8_t *dma_buffer;
  uint8_t *usb_ring;
  uint8_t *uart_tx_ring;
  volatile uint16_t dma_last_pos;
  volatile uint16_t usb_head;
  volatile uint16_t usb_tail;
  volatile uint16_t uart_tx_head;
  volatile uint16_t uart_tx_tail;
  volatile uint16_t uart_tx_dma_len;
  volatile uint8_t usb_rx_paused;
  volatile uint32_t dropped_bytes;
} UART_BridgeContext;

static UART_BridgeContext uart_bridge_ctx[] =
{
  { &huart1, 0U, uart1_rx_buffer, uart1_usb_ring, uart1_tx_ring, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U },
  { &huart2, 1U, uart2_rx_buffer, uart2_usb_ring, uart2_tx_ring, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U },
  { &huart3, 2U, uart3_rx_buffer, uart3_usb_ring, uart3_tx_ring, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U },
};

static UART_BridgeContext *UART_Bridge_GetByHandle(UART_HandleTypeDef *huart)
{
  uint32_t i;

  for (i = 0U; i < (sizeof(uart_bridge_ctx) / sizeof(uart_bridge_ctx[0])); ++i)
  {
    if (uart_bridge_ctx[i].huart == huart)
    {
      return &uart_bridge_ctx[i];
    }
  }

  return NULL;
}

static UART_BridgeContext *UART_Bridge_GetByCdc(uint8_t cdc_idx)
{
  uint32_t i;

  for (i = 0U; i < (sizeof(uart_bridge_ctx) / sizeof(uart_bridge_ctx[0])); ++i)
  {
    if (uart_bridge_ctx[i].cdc_idx == cdc_idx)
    {
      return &uart_bridge_ctx[i];
    }
  }

  return NULL;
}

static uint32_t UART_Bridge_EnterCritical(void)
{
  uint32_t primask = __get_PRIMASK();
  __disable_irq();
  return primask;
}

static void UART_Bridge_ExitCritical(uint32_t primask)
{
  if (primask == 0U)
  {
    __enable_irq();
  }
}

static uint16_t UART_Bridge_GetRingFree(uint16_t head, uint16_t tail, uint16_t size)
{
  if (head >= tail)
  {
    return (uint16_t)(size - (head - tail) - 1U);
  }

  return (uint16_t)(tail - head - 1U);
}

static void UART_Bridge_StartUartTx(UART_BridgeContext *ctx)
{
  uint32_t primask;
  uint16_t tail;
  uint16_t head;
  uint16_t chunk_len;
  uint8_t *chunk_ptr;

  if ((ctx == NULL) || (ctx->huart == NULL) || (ctx->huart->hdmatx == NULL))
  {
    return;
  }

  primask = UART_Bridge_EnterCritical();
  if ((ctx->uart_tx_dma_len != 0U) || (ctx->uart_tx_tail == ctx->uart_tx_head))
  {
    UART_Bridge_ExitCritical(primask);
    return;
  }

  tail = ctx->uart_tx_tail;
  head = ctx->uart_tx_head;
  if (head > tail)
  {
    chunk_len = (uint16_t)(head - tail);
  }
  else
  {
    chunk_len = (uint16_t)(UART_TX_RING_BUFFER_SIZE - tail);
  }

  ctx->uart_tx_dma_len = chunk_len;
  chunk_ptr = &ctx->uart_tx_ring[tail];
  UART_Bridge_ExitCritical(primask);

  if (HAL_UART_Transmit_DMA(ctx->huart, chunk_ptr, chunk_len) != HAL_OK)
  {
    primask = UART_Bridge_EnterCritical();
    ctx->uart_tx_dma_len = 0U;
    UART_Bridge_ExitCritical(primask);
  }
}

static void UART_Bridge_PushToUsbRing(UART_BridgeContext *ctx, const uint8_t *data, uint16_t len)
{
  uint32_t primask;
  uint16_t next_head;

  if ((ctx == NULL) || (data == NULL) || (len == 0U))
  {
    return;
  }

  primask = UART_Bridge_EnterCritical();

  while (len > 0U)
  {
    next_head = (uint16_t)((ctx->usb_head + 1U) % UART_USB_RING_BUFFER_SIZE);

    if (next_head == ctx->usb_tail)
    {
      ctx->dropped_bytes += len;
      break;
    }

    ctx->usb_ring[ctx->usb_head] = *data++;
    ctx->usb_head = next_head;
    --len;
  }

  UART_Bridge_ExitCritical(primask);
}

static void UART_Bridge_KickUsbTx(UART_BridgeContext *ctx)
{
  uint32_t primask;
  uint16_t tail;
  uint16_t head;
  uint16_t chunk_len;
  uint8_t *chunk_ptr;

  if (ctx == NULL)
  {
    return;
  }

  for (;;)
  {
    primask = UART_Bridge_EnterCritical();
    tail = ctx->usb_tail;
    head = ctx->usb_head;

    if (tail == head)
    {
      UART_Bridge_ExitCritical(primask);
      return;
    }

    if (head > tail)
    {
      chunk_len = (uint16_t)(head - tail);
    }
    else
    {
      chunk_len = (uint16_t)(UART_USB_RING_BUFFER_SIZE - tail);
    }

    if (chunk_len > UART_USB_TX_CHUNK_SIZE)
    {
      chunk_len = UART_USB_TX_CHUNK_SIZE;
    }

    chunk_ptr = &ctx->usb_ring[tail];
    UART_Bridge_ExitCritical(primask);

    if (CDC_Transmit_FS(ctx->cdc_idx, chunk_ptr, chunk_len) != USBD_OK)
    {
      return;
    }

    primask = UART_Bridge_EnterCritical();
    ctx->usb_tail = (uint16_t)((ctx->usb_tail + chunk_len) % UART_USB_RING_BUFFER_SIZE);
    UART_Bridge_ExitCritical(primask);
  }
}

static void UART_Bridge_ServiceRx(UART_BridgeContext *ctx)
{
  uint16_t dma_pos;
  uint16_t last_pos;

  if ((ctx == NULL) || (ctx->huart == NULL) || (ctx->huart->hdmarx == NULL))
  {
    return;
  }

  dma_pos = (uint16_t)(UART_DMA_RX_BUFFER_SIZE - __HAL_DMA_GET_COUNTER(ctx->huart->hdmarx));

  if (dma_pos >= UART_DMA_RX_BUFFER_SIZE)
  {
    dma_pos = 0U;
  }

  last_pos = ctx->dma_last_pos;
  if (dma_pos == last_pos)
  {
    return;
  }

  if (dma_pos > last_pos)
  {
    UART_Bridge_PushToUsbRing(ctx, &ctx->dma_buffer[last_pos], (uint16_t)(dma_pos - last_pos));
  }
  else
  {
    UART_Bridge_PushToUsbRing(ctx, &ctx->dma_buffer[last_pos], (uint16_t)(UART_DMA_RX_BUFFER_SIZE - last_pos));

    if (dma_pos > 0U)
    {
      UART_Bridge_PushToUsbRing(ctx, &ctx->dma_buffer[0], dma_pos);
    }
  }

  ctx->dma_last_pos = dma_pos;
  UART_Bridge_KickUsbTx(ctx);
}

HAL_StatusTypeDef UART_Bridge_StartReception(UART_HandleTypeDef *huart)
{
  UART_BridgeContext *ctx = UART_Bridge_GetByHandle(huart);

  if ((ctx == NULL) || (huart == NULL))
  {
    return HAL_ERROR;
  }

  memset(ctx->dma_buffer, 0, UART_DMA_RX_BUFFER_SIZE);
  ctx->dma_last_pos = 0U;
  ctx->usb_head = 0U;
  ctx->usb_tail = 0U;
  ctx->uart_tx_head = 0U;
  ctx->uart_tx_tail = 0U;
  ctx->uart_tx_dma_len = 0U;
  ctx->usb_rx_paused = 0U;
  ctx->dropped_bytes = 0U;

  return HAL_UART_Receive_DMA(huart, ctx->dma_buffer, UART_DMA_RX_BUFFER_SIZE);
}

uint8_t UART_Bridge_HandleUsbData(uint8_t cdc_idx, const uint8_t *data, uint16_t len)
{
  UART_BridgeContext *ctx = UART_Bridge_GetByCdc(cdc_idx);
  uint32_t primask;
  uint16_t free_space;

  if ((ctx == NULL) || (data == NULL) || (len == 0U))
  {
    return USBD_FAIL;
  }

  primask = UART_Bridge_EnterCritical();
  free_space = UART_Bridge_GetRingFree(ctx->uart_tx_head, ctx->uart_tx_tail, UART_TX_RING_BUFFER_SIZE);
  if (free_space < len)
  {
    ctx->usb_rx_paused = 1U;
    UART_Bridge_ExitCritical(primask);
    UART_Bridge_StartUartTx(ctx);
    return USBD_BUSY;
  }

  while (len > 0U)
  {
    ctx->uart_tx_ring[ctx->uart_tx_head] = *data++;
    ctx->uart_tx_head = (uint16_t)((ctx->uart_tx_head + 1U) % UART_TX_RING_BUFFER_SIZE);
    --len;
  }

  free_space = UART_Bridge_GetRingFree(ctx->uart_tx_head, ctx->uart_tx_tail, UART_TX_RING_BUFFER_SIZE);
  ctx->usb_rx_paused = (free_space < USB_FS_MAX_PACKET_SIZE) ? 1U : 0U;
  UART_Bridge_ExitCritical(primask);

  UART_Bridge_StartUartTx(ctx);
  return (ctx->usb_rx_paused != 0U) ? USBD_BUSY : USBD_OK;
}

void UART_Bridge_HandleIdle(UART_HandleTypeDef *huart)
{
  UART_BridgeContext *ctx = UART_Bridge_GetByHandle(huart);

  if (ctx == NULL)
  {
    return;
  }

  __HAL_UART_CLEAR_IDLEFLAG(huart);
  UART_Bridge_ServiceRx(ctx);
}

void HAL_UART_RxHalfCpltCallback(UART_HandleTypeDef *huart)
{
  UART_Bridge_ServiceRx(UART_Bridge_GetByHandle(huart));
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  UART_Bridge_ServiceRx(UART_Bridge_GetByHandle(huart));
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
  UART_BridgeContext *ctx = UART_Bridge_GetByHandle(huart);
  uint32_t primask;
  uint16_t free_space;
  uint8_t should_resume = 0U;

  if (ctx == NULL)
  {
    return;
  }

  primask = UART_Bridge_EnterCritical();
  ctx->uart_tx_tail = (uint16_t)((ctx->uart_tx_tail + ctx->uart_tx_dma_len) % UART_TX_RING_BUFFER_SIZE);
  ctx->uart_tx_dma_len = 0U;
  free_space = UART_Bridge_GetRingFree(ctx->uart_tx_head, ctx->uart_tx_tail, UART_TX_RING_BUFFER_SIZE);
  if ((ctx->usb_rx_paused != 0U) && (free_space >= USB_FS_MAX_PACKET_SIZE))
  {
    ctx->usb_rx_paused = 0U;
    should_resume = 1U;
  }
  UART_Bridge_ExitCritical(primask);

  UART_Bridge_StartUartTx(ctx);
  if (should_resume != 0U)
  {
    CDC_ResumeReceive_FS(ctx->cdc_idx);
  }
}

void CDC_TxComplete_Callback(uint8_t cdc_idx)
{
  UART_Bridge_KickUsbTx(UART_Bridge_GetByCdc(cdc_idx));
}

/* USER CODE END 1 */
