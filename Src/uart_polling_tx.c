#include"uart_polling_tx.h"
#include "stm32f4xx.h"

#define AHB1EN    (1U<<0)
#define USART2EN  (1U<<17)
#define CR1_TE    (1U<<3)
#define CR1_UE    (1U<<13)

#define SR_TXE    (1U << 7)

#define baud         115200U
#define Fclk        16000000U

static uint16_t uart_compute_brr(uint32_t periph_clk, uint32_t baudrate);



void uart_polling_tx(void)
{
	/*Enable Clock to GPIOA*/
	RCC->AHB1ENR |= AHB1EN;

	/*Set PA2 as Alternative function*/
	GPIOA->MODER |= (1U<<5);
	GPIOA->MODER &= ~(1U<<4);

	/*Set AF07*/
	GPIOA->AFR[0] &= ~(1U<<11);
	GPIOA->AFR[0] |=  (1U<<10);
	GPIOA->AFR[0] |=  (1U<<9);
	GPIOA->AFR[0] |=  (1U<<8);

	/*Enable the clock access to usart2 peripheral*/
	RCC->APB1ENR |= USART2EN;

	/*Set Baud Rate*/
    USART2->BRR = uart_compute_brr(Fclk, baud);

	/*Configure transfer direction*/
    USART2->CR1 |= CR1_TE;

	/*Enable uart module*/
    USART2->CR1 |= CR1_UE;

}

static uint16_t uart_compute_brr(uint32_t periph_clk, uint32_t baudrate)
{
    uint32_t usartdiv;
    uint32_t mantissa;
    uint32_t fraction;
    uint32_t brr;

    /* Calculate USARTDIV multiplied by 16
       (to preserve the fractional part using integer arithmetic) */
    usartdiv = (periph_clk + (baudrate / 2U)) / baudrate;

    /* Extract Mantissa */
    mantissa = usartdiv / 16U;

    /* Extract Fraction */
    fraction = usartdiv - (mantissa * 16U);

    /* Form the BRR register value */
    brr = (mantissa << 4) | (fraction & 0x0F);

    return (uint16_t)brr;
}

 void uart_send_char(char ch)
 {
	 while (!(USART2->SR & SR_TXE))
	 {
	     /*wait until TXE not 1 its tells data is transmit to the shift register*/
	 }

	 USART2->DR = ch;
 }

 void uart_send_string(const char *str)
 {
	 while(*str)
	 {
		 uart_send_char(*str);
		 str++;
	 }
 }


