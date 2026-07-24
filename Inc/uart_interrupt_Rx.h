#ifndef UART_INTERRUPT_RX_H_
#define UART_INTERRUPT_RX_H_

#include <stdint.h>

#define Rx_buffer_size 100U

extern volatile char rx_buffer[Rx_buffer_size];
extern volatile uint8_t rx_index;
extern volatile uint8_t rx_complete;

void uart_interrupt_Rx(void);

#endif
