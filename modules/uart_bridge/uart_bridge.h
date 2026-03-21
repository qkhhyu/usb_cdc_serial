#ifndef UART_BRIDGE_H
#define UART_BRIDGE_H

#include "stm32f1xx_hal.h"
#include "uart_bridge_cfg.h"

HAL_StatusTypeDef uart_bridge_start(UART_HandleTypeDef *huart);
void uart_bridge_handle_idle(UART_HandleTypeDef *huart);
uint8_t uart_bridge_handle_usb_data(uint8_t cdc_idx, const uint8_t *data, uint16_t len);
void uart_bridge_apply_line_coding(uint8_t cdc_idx, const uint8_t *line_coding);

#endif
