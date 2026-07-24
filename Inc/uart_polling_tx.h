
#ifndef UART_POLLING_TX_H_
#define UART_POLLING_TX_H_

#include<stdint.h>

void uart_polling_tx(void);
void uart_send_char(char ch);
void uart_send_string(const char *str);


#endif /* UART_POLLING_TX_H_ */
