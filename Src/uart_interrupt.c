#include "stm32f4xx.h"
#include "uart_interrupt_Tx.h"
#include "uart_interrupt_Rx.h"
#include "uart_interrupt.h"
#include <stdint.h>
#include <stddef.h>


void USART2_IRQHandler(void)
{
    if ((USART2->SR & SR_TXE) &&
        (USART2->CR1 & CR1_TXEIE))
    {
        if (tx_buffer == NULL)
        {
            USART2->CR1 &= ~CR1_TXEIE;
            return;
        }

        if (*tx_buffer == '\0')
        {
            USART2->CR1 &= ~CR1_TXEIE;
            tx_buffer = NULL;
        }
        else
        {
            USART2->DR = (uint8_t)(*tx_buffer);
            tx_buffer++;
        }
    }

    if ((USART2->SR & SR_RXNE) && (USART2->CR1 & CR1_RXNEIE))
       {
           char ch = (char)USART2->DR;

           if (ch == '\r' || ch == '\n')
           {
               rx_buffer[rx_index] = '\0';
               rx_complete = 1;
               rx_index = 0;
           }
           else
           {
               if (rx_index < (Rx_buffer_size - 1))
               {
                   rx_buffer[rx_index] = ch;
                   rx_index++;
               }
           }
       }
}
