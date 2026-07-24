#include"stm32f4xx.h"
#include"uart_interrupt_Rx.h"
#include<stdint.h>
#include"uart_interrupt.h"

#define AHB1EN       (1U<<0)
#define USART2EN     (1U<<17)
#define CR1_RE       (1U<<2)
#define CR1_UE       (1U<<13)


#define Fclk          16000000U
#define baud          115200U



volatile char rx_buffer[Rx_buffer_size];

/* Buffer Index */
volatile uint8_t rx_index = 0;

/* Flag indicating a complete string has been received */
volatile uint8_t rx_complete = 0;

static uint16_t compute_baudrate(uint32_t periph_clk, uint32_t baudrate);

void uart_interrupt_Rx(void)
{
	/*Enable clock to GPIOA*/
	RCC->AHB1ENR |= AHB1EN;

	/*Set mode to PA3 as AF*/
	GPIOA->MODER &= ~(1U<<7);
	GPIOA->MODER |=  (1U<<6);

	/*Set AF07 to PA3  0111*/
	GPIOA->AFR[0]  &= ~(1U<<15);
	GPIOA->AFR[0]  |=  (1U<<14);
	GPIOA->AFR[0]  |=  (1U<<13);
	GPIOA->AFR[0]  |=  (1U<<12);

	/*Enable CLock to USART2*/
	RCC->APB1ENR |= USART2EN;

	/*set Baudrate */
	 USART2->BRR = compute_baudrate(Fclk,baud);

	/*uart RX Enable*/
	 USART2->CR1 |= CR1_RE;

	 /*Enable RXNE Interrupt*/
	 USART2->CR1 |= CR1_RXNEIE;

 	/*Enable NVIC USART*/
 	NVIC_EnableIRQ(USART2_IRQn);

	/*uart enable*/
	USART2->CR1  |= CR1_UE;



}

static uint16_t compute_baudrate(uint32_t periph_clk, uint32_t baudrate)
{
    uint32_t usartdiv;
    uint32_t mantissa;
    uint32_t fraction;
    uint32_t brr;

    /*Calculate usartdiv*/
    usartdiv = (periph_clk +(baudrate/2U))/baudrate;

    /*Separate the mantissa*/
    mantissa = usartdiv / 16U;

    /*Separated fraction*/
    fraction = usartdiv - (mantissa * 16U);

    /*set brr*/

    brr = (mantissa <<4 ) | (fraction & 0x0F);

    return(uint16_t)brr;
}






