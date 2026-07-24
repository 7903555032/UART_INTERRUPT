#include"stm32f4xx.h"
#include"uart_interrupt_Tx.h"
#include<stdint.h>
#include<stdio.h>
#include"uart_interrupt.h"

#define AHB1EN      (1U<<0)
#define USART2EN    (1U<<17)

#define CR1_TE   (1U << 3)
#define CR1_UE   (1U << 13)

#define Fclk        16000000U
#define baud        115200U



static uint16_t compute_brr(uint32_t periph_clk, uint32_t baudrate);

const char *tx_buffer = NULL;

void uart_interrupt_Tx(void)
{
	RCC->AHB1ENR |= AHB1EN;

	GPIOA->MODER |= (1U<<5);
	GPIOA->MODER &= ~(1U<<4);

	GPIOA->AFR[0]  &= ~(1U<<11);
	GPIOA->AFR[0]  |=  (1U<<10);
	GPIOA->AFR[0]  |=  (1U<<9);
	GPIOA->AFR[0]  |=  (1U<<8);

	RCC->APB1ENR |= USART2EN;

	USART2->BRR = compute_brr(Fclk, baud);

	USART2->CR1 |= CR1_TE;

	USART2->CR1 |= CR1_UE;

	/*Enable the USART2 NVIC Handler*/
	NVIC_EnableIRQ(USART2_IRQn);

}

static uint16_t compute_brr(uint32_t periph_clk, uint32_t baudrate)
{
	uint32_t usartdiv;
	uint32_t mantissa;
	uint32_t fraction;
	uint32_t brr;

	usartdiv = (periph_clk + (baudrate/2U))/ baudrate;
	mantissa = usartdiv / 16U;
	fraction = usartdiv - (mantissa * 16U);

	brr = (mantissa << 4) | (fraction & 0x0F);

	return (uint16_t)brr;
}

/*Store Pointer and enable usart interrupt and then return*/
void uart_write_string_interrupt(const char *str)
{
	if(str == NULL)
	{
		return;
	}

	tx_buffer = str;

	USART2->CR1 |= CR1_TXEIE;
}

