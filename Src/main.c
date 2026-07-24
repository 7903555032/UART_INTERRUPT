#include "stm32f4xx.h"
#include "uart_interrupt_Tx.h"
#include "uart_interrupt_Rx.h"

int main(void)
{
    /* Initialize UART2 TX Interrupt */
    uart_interrupt_Tx();

    /* Initialize UART2 RX Interrupt */
    uart_interrupt_Rx();

    /* Send Welcome Message */
    uart_write_string_interrupt("UART TX & RX Interrupt Demo\r\n");

    while (1)
    {
        if (rx_complete)
        {
            uart_write_string_interrupt("Received : ");
            uart_write_string_interrupt((char *)rx_buffer);
            uart_write_string_interrupt("\r\n");

            /* Clear receive complete flag */
            rx_complete = 0;
        }

        /* Other application code can run here */
    }
}
