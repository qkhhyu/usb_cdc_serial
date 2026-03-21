#include "uart_bridge_core.h"

#include <string.h>

#include "usbd_def.h"

extern uint8_t uart_bridge_usb_tx(uint8_t cdc_idx, uint8_t *buf, uint16_t len);

struct uart_bridge_port *uart_bridge_find_by_uart(UART_HandleTypeDef *huart)
{
  uint32_t i;

  for (i = 0U; i < uart_bridge_port_count; ++i)
  {
    if (bridge_ports[i].huart == huart)
    {
      return &bridge_ports[i];
    }
  }

  return NULL;
}

struct uart_bridge_port *uart_bridge_find_by_cdc(uint8_t cdc_idx)
{
  uint32_t i;

  for (i = 0U; i < uart_bridge_port_count; ++i)
  {
    if (bridge_ports[i].cdc_idx == cdc_idx)
    {
      return &bridge_ports[i];
    }
  }

  return NULL;
}

uint32_t uart_bridge_irq_save(void)
{
  uint32_t primask = __get_PRIMASK();

  __disable_irq();
  return primask;
}

void uart_bridge_irq_restore(uint32_t primask)
{
  if (primask == 0U)
  {
    __enable_irq();
  }
}

uint16_t uart_bridge_ring_free(uint16_t head, uint16_t tail, uint16_t size)
{
  if (head >= tail)
  {
    return (uint16_t)(size - (head - tail) - 1U);
  }

  return (uint16_t)(tail - head - 1U);
}

HAL_StatusTypeDef uart_bridge_restart_rx(struct uart_bridge_port *port)
{
  if ((port == NULL) || (port->huart == NULL))
  {
    return HAL_ERROR;
  }

  memset(port->rx_dma_buf, 0, port->rx_dma_size);
  port->rx_dma_pos = 0U;

  return HAL_UART_Receive_DMA(port->huart, port->rx_dma_buf, port->rx_dma_size);
}

void uart_bridge_start_uart_tx(struct uart_bridge_port *port)
{
  uint32_t primask;
  uint16_t head;
  uint16_t tail;
  uint16_t chunk_len;
  uint8_t *chunk_buf;

  if ((port == NULL) || (port->huart == NULL) || (port->huart->hdmatx == NULL))
  {
    return;
  }

  primask = uart_bridge_irq_save();
  if ((port->usb_to_uart_dma_len != 0U) ||
      (port->usb_to_uart_head == port->usb_to_uart_tail))
  {
    uart_bridge_irq_restore(primask);
    return;
  }

  head = port->usb_to_uart_head;
  tail = port->usb_to_uart_tail;
  if (head > tail)
  {
    chunk_len = (uint16_t)(head - tail);
  }
  else
  {
    chunk_len = (uint16_t)(port->usb_to_uart_ring_size - tail);
  }

  port->usb_to_uart_dma_len = chunk_len;
  chunk_buf = &port->usb_to_uart_ring[tail];
  uart_bridge_irq_restore(primask);

  if (HAL_UART_Transmit_DMA(port->huart, chunk_buf, chunk_len) != HAL_OK)
  {
    primask = uart_bridge_irq_save();
    port->usb_to_uart_dma_len = 0U;
    uart_bridge_irq_restore(primask);
  }
}

void uart_bridge_push_uart_to_usb(struct uart_bridge_port *port,
                                  const uint8_t *data, uint16_t len)
{
  uint32_t primask;
  uint16_t next_head;

  if ((port == NULL) || (data == NULL) || (len == 0U))
  {
    return;
  }

  primask = uart_bridge_irq_save();

  while (len > 0U)
  {
    next_head = (uint16_t)((port->uart_to_usb_head + 1U) %
                           port->uart_to_usb_ring_size);
    if (next_head == port->uart_to_usb_tail)
    {
      break;
    }

    port->uart_to_usb_ring[port->uart_to_usb_head] = *data++;
    port->uart_to_usb_head = next_head;
    --len;
  }

  uart_bridge_irq_restore(primask);
}

void uart_bridge_kick_usb_tx(struct uart_bridge_port *port)
{
  uint32_t primask;
  uint16_t head;
  uint16_t tail;
  uint16_t chunk_len;
  uint8_t *chunk_buf;

  if (port == NULL)
  {
    return;
  }

  for (;;)
  {
    primask = uart_bridge_irq_save();
    head = port->uart_to_usb_head;
    tail = port->uart_to_usb_tail;

    if (head == tail)
    {
      uart_bridge_irq_restore(primask);
      return;
    }

    if (head > tail)
    {
      chunk_len = (uint16_t)(head - tail);
    }
    else
    {
      chunk_len = (uint16_t)(port->uart_to_usb_ring_size - tail);
    }

    if (chunk_len > UART_BRIDGE_USB_TX_CHUNK_SIZE)
    {
      chunk_len = UART_BRIDGE_USB_TX_CHUNK_SIZE;
    }

    chunk_buf = &port->uart_to_usb_ring[tail];
    uart_bridge_irq_restore(primask);

    if (uart_bridge_usb_tx(port->cdc_idx, chunk_buf, chunk_len) != USBD_OK)
    {
      return;
    }

    primask = uart_bridge_irq_save();
    port->uart_to_usb_tail = (uint16_t)((port->uart_to_usb_tail + chunk_len) %
                                        port->uart_to_usb_ring_size);
    uart_bridge_irq_restore(primask);
  }
}

void uart_bridge_service_rx(struct uart_bridge_port *port)
{
  uint16_t dma_pos;
  uint16_t last_pos;

  if ((port == NULL) || (port->huart == NULL) || (port->huart->hdmarx == NULL))
  {
    return;
  }

  dma_pos = (uint16_t)(port->rx_dma_size -
                       __HAL_DMA_GET_COUNTER(port->huart->hdmarx));
  if (dma_pos >= port->rx_dma_size)
  {
    dma_pos = 0U;
  }

  last_pos = port->rx_dma_pos;
  if (dma_pos == last_pos)
  {
    return;
  }

  if (dma_pos > last_pos)
  {
    uart_bridge_push_uart_to_usb(port, &port->rx_dma_buf[last_pos],
                                 (uint16_t)(dma_pos - last_pos));
  }
  else
  {
    uart_bridge_push_uart_to_usb(port, &port->rx_dma_buf[last_pos],
                                 (uint16_t)(port->rx_dma_size - last_pos));
    if (dma_pos > 0U)
    {
      uart_bridge_push_uart_to_usb(port, &port->rx_dma_buf[0], dma_pos);
    }
  }

  port->rx_dma_pos = dma_pos;
  uart_bridge_kick_usb_tx(port);
}
