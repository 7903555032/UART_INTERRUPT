#ifndef UART_POLLING_RX_H_
#define UART_POLLING_RX_H_

#include<stdint.h>

void uart_polling_Rx(void);
char uart_read_char(void);
void uart_read_string(char *buffer);




#endif /* UART_POLLING_RX_H_ */
