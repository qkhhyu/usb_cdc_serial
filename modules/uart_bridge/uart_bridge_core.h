#ifndef UART_BRIDGE_CORE_H
#define UART_BRIDGE_CORE_H

#include <stdint.h>

#include "uart_bridge.h"

struct uart_bridge_port
{
  UART_HandleTypeDef *huart;
  uint8_t cdc_idx;
  uint8_t *rx_dma_buf;
  uint8_t *uart_to_usb_ring;
  uint8_t *usb_to_uart_ring;
  uint16_t rx_dma_size;
  uint16_t uart_to_usb_ring_size;
  uint16_t usb_to_uart_ring_size;
  volatile uint16_t rx_dma_pos;
  volatile uint16_t uart_to_usb_head;
  volatile uint16_t uart_to_usb_tail;
  volatile uint16_t usb_to_uart_head;
  volatile uint16_t usb_to_uart_tail;
  volatile uint16_t usb_to_uart_dma_len;
  volatile uint8_t usb_rx_paused;
};

extern struct uart_bridge_port bridge_ports[];
extern const uint32_t uart_bridge_port_count;

struct uart_bridge_port *uart_bridge_find_by_uart(UART_HandleTypeDef *huart);
struct uart_bridge_port *uart_bridge_find_by_cdc(uint8_t cdc_idx);
uint32_t uart_bridge_irq_save(void);
void uart_bridge_irq_restore(uint32_t primask);
uint16_t uart_bridge_ring_free(uint16_t head, uint16_t tail, uint16_t size);
HAL_StatusTypeDef uart_bridge_restart_rx(struct uart_bridge_port *port);
void uart_bridge_start_uart_tx(struct uart_bridge_port *port);
void uart_bridge_push_uart_to_usb(struct uart_bridge_port *port,
                                  const uint8_t *data, uint16_t len);
void uart_bridge_kick_usb_tx(struct uart_bridge_port *port);
void uart_bridge_service_rx(struct uart_bridge_port *port);

#endif
