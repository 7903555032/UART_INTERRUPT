#include"stm32f4xx.h"
#include<stdint.h>

#ifndef UART_INTERRUPT_TX_H_
#define UART_INTERRUPT_TX_H_

void uart_interrupt_Tx(void);

void uart_write_string_interrupt(const char *str);
extern const char *tx_buffer;

#endif /* UART_INTERRUPT_TX_H_ */
