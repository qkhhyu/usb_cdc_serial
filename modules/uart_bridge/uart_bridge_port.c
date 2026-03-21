#include "uart_bridge_core.h"

#include "usbd_def.h"
#include "usart.h"

extern void uart_bridge_usb_resume_rx(uint8_t cdc_idx);

static uint8_t uart1_rx_dma[UART_BRIDGE_PORT1_RX_DMA_SIZE];
static uint8_t uart2_rx_dma[UART_BRIDGE_PORT2_RX_DMA_SIZE];
static uint8_t uart3_rx_dma[UART_BRIDGE_PORT3_RX_DMA_SIZE];

static uint8_t uart1_to_usb_ring[UART_BRIDGE_PORT1_UART_TO_USB_RING_SIZE];
static uint8_t uart2_to_usb_ring[UART_BRIDGE_PORT2_UART_TO_USB_RING_SIZE];
static uint8_t uart3_to_usb_ring[UART_BRIDGE_PORT3_UART_TO_USB_RING_SIZE];

static uint8_t usb_to_uart1_ring[UART_BRIDGE_PORT1_USB_TO_UART_RING_SIZE];
static uint8_t usb_to_uart2_ring[UART_BRIDGE_PORT2_USB_TO_UART_RING_SIZE];
static uint8_t usb_to_uart3_ring[UART_BRIDGE_PORT3_USB_TO_UART_RING_SIZE];

struct uart_bridge_port bridge_ports[] =
{
  {
    &huart1,
    0U,
    uart1_rx_dma,
    uart1_to_usb_ring,
    usb_to_uart1_ring,
    UART_BRIDGE_PORT1_RX_DMA_SIZE,
    UART_BRIDGE_PORT1_UART_TO_USB_RING_SIZE,
    UART_BRIDGE_PORT1_USB_TO_UART_RING_SIZE,
    0U,
    0U,
    0U,
    0U,
    0U,
    0U,
    0U
  },
  {
    &huart2,
    1U,
    uart2_rx_dma,
    uart2_to_usb_ring,
    usb_to_uart2_ring,
    UART_BRIDGE_PORT2_RX_DMA_SIZE,
    UART_BRIDGE_PORT2_UART_TO_USB_RING_SIZE,
    UART_BRIDGE_PORT2_USB_TO_UART_RING_SIZE,
    0U,
    0U,
    0U,
    0U,
    0U,
    0U,
    0U
  },
  {
    &huart3,
    2U,
    uart3_rx_dma,
    uart3_to_usb_ring,
    usb_to_uart3_ring,
    UART_BRIDGE_PORT3_RX_DMA_SIZE,
    UART_BRIDGE_PORT3_UART_TO_USB_RING_SIZE,
    UART_BRIDGE_PORT3_USB_TO_UART_RING_SIZE,
    0U,
    0U,
    0U,
    0U,
    0U,
    0U,
    0U
  }
};

const uint32_t uart_bridge_port_count = sizeof(bridge_ports) / sizeof(bridge_ports[0]);

HAL_StatusTypeDef uart_bridge_start(UART_HandleTypeDef *huart)
{
  struct uart_bridge_port *port = uart_bridge_find_by_uart(huart);

  if ((port == NULL) || (huart == NULL))
  {
    return HAL_ERROR;
  }

  port->uart_to_usb_head = 0U;
  port->uart_to_usb_tail = 0U;
  port->usb_to_uart_head = 0U;
  port->usb_to_uart_tail = 0U;
  port->usb_to_uart_dma_len = 0U;
  port->usb_rx_paused = 0U;

  return uart_bridge_restart_rx(port);
}

void uart_bridge_handle_idle(UART_HandleTypeDef *huart)
{
  struct uart_bridge_port *port = uart_bridge_find_by_uart(huart);

  if (port == NULL)
  {
    return;
  }

  __HAL_UART_CLEAR_IDLEFLAG(huart);
  uart_bridge_service_rx(port);
}

uint8_t uart_bridge_handle_usb_data(uint8_t cdc_idx, const uint8_t *data, uint16_t len)
{
  struct uart_bridge_port *port = uart_bridge_find_by_cdc(cdc_idx);
  uint32_t primask;
  uint16_t free_space;

  if ((port == NULL) || (data == NULL) || (len == 0U))
  {
    return USBD_FAIL;
  }

  primask = uart_bridge_irq_save();
  free_space = uart_bridge_ring_free(port->usb_to_uart_head,
                                     port->usb_to_uart_tail,
                                     port->usb_to_uart_ring_size);
  if (free_space < len)
  {
    port->usb_rx_paused = 1U;
    uart_bridge_irq_restore(primask);
    uart_bridge_start_uart_tx(port);
    return USBD_BUSY;
  }

  while (len > 0U)
  {
    port->usb_to_uart_ring[port->usb_to_uart_head] = *data++;
    port->usb_to_uart_head = (uint16_t)((port->usb_to_uart_head + 1U) %
                                        port->usb_to_uart_ring_size);
    --len;
  }

  free_space = uart_bridge_ring_free(port->usb_to_uart_head,
                                     port->usb_to_uart_tail,
                                     port->usb_to_uart_ring_size);
  port->usb_rx_paused = (free_space < UART_BRIDGE_USB_TX_CHUNK_SIZE) ? 1U : 0U;
  uart_bridge_irq_restore(primask);

  uart_bridge_start_uart_tx(port);
  return (port->usb_rx_paused != 0U) ? USBD_BUSY : USBD_OK;
}

void uart_bridge_apply_line_coding(uint8_t cdc_idx, const uint8_t *line_coding)
{
  struct uart_bridge_port *port = uart_bridge_find_by_cdc(cdc_idx);
  uint32_t baudrate;
  uint32_t word_length;
  uint32_t stop_bits;
  uint32_t parity;

  if ((port == NULL) || (port->huart == NULL) || (line_coding == NULL))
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

  if ((port->huart->Init.BaudRate == baudrate) &&
      (port->huart->Init.WordLength == word_length) &&
      (port->huart->Init.StopBits == stop_bits) &&
      (port->huart->Init.Parity == parity))
  {
    return;
  }

  HAL_UART_AbortReceive(port->huart);
  port->huart->Init.BaudRate = baudrate;
  port->huart->Init.WordLength = word_length;
  port->huart->Init.StopBits = stop_bits;
  port->huart->Init.Parity = parity;

  if (HAL_UART_Init(port->huart) == HAL_OK)
  {
    (void)uart_bridge_restart_rx(port);
  }
}

void HAL_UART_RxHalfCpltCallback(UART_HandleTypeDef *huart)
{
  uart_bridge_service_rx(uart_bridge_find_by_uart(huart));
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  uart_bridge_service_rx(uart_bridge_find_by_uart(huart));
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
  struct uart_bridge_port *port = uart_bridge_find_by_uart(huart);
  uint32_t primask;
  uint16_t free_space;
  uint8_t resume_usb_rx = 0U;

  if (port == NULL)
  {
    return;
  }

  primask = uart_bridge_irq_save();
  port->usb_to_uart_tail = (uint16_t)((port->usb_to_uart_tail +
                                       port->usb_to_uart_dma_len) %
                                      port->usb_to_uart_ring_size);
  port->usb_to_uart_dma_len = 0U;
  free_space = uart_bridge_ring_free(port->usb_to_uart_head,
                                     port->usb_to_uart_tail,
                                     port->usb_to_uart_ring_size);
  if ((port->usb_rx_paused != 0U) && (free_space >= UART_BRIDGE_USB_TX_CHUNK_SIZE))
  {
    port->usb_rx_paused = 0U;
    resume_usb_rx = 1U;
  }
  uart_bridge_irq_restore(primask);

  uart_bridge_start_uart_tx(port);
  if (resume_usb_rx != 0U)
  {
    uart_bridge_usb_resume_rx(port->cdc_idx);
  }
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
  struct uart_bridge_port *port = uart_bridge_find_by_uart(huart);

  if (port == NULL)
  {
    return;
  }

  __HAL_UART_CLEAR_PEFLAG(huart);
  (void)HAL_UART_AbortReceive(huart);
  (void)uart_bridge_restart_rx(port);
  uart_bridge_start_uart_tx(port);
  uart_bridge_kick_usb_tx(port);
}

void CDC_TxComplete_Callback(uint8_t cdc_idx)
{
  uart_bridge_kick_usb_tx(uart_bridge_find_by_cdc(cdc_idx));
}
