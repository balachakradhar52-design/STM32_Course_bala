/*
 * uart.h
 *
 *  Created on: Dec 21, 2026
 *      Author: balac
 */

#ifndef UART_H_
#define UART_H_

#include <stm32f446xx.h>
#include <stdint.h>

void uart_rx_tx_init(void);
void write_sentence(char sentence[30]);
void uart2_write(int ch);
char uart2_read(void);
void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t Periphclk, uint32_t BaudRate);
uint16_t compute_uart_div(uint32_t Periphclk, uint32_t BaudRate);
int __io_putchar(int ch);
uint32_t uart2_read_integer(void);

#endif /* UART_H_ */
