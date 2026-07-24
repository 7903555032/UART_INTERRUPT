#ifndef UART_INTERRUPT_H_
#define UART_INTERRUPT_H_

#define SR_TXE        (1U << 7)
#define CR1_TXEIE     (1U << 7)

#define SR_RXNE       (1U << 5)
#define CR1_RXNEIE    (1U << 5)

#endif
