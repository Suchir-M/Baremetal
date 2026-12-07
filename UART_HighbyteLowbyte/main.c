#include "stm32g0xx.h"

static void uart_init(void)
{
	RCC->IOPENR |= RCC_IOPENR_GPIOAEN;
	(void)RCC->IOPENR;

	RCC->APBENR1 |= RCC_APBENR1_USART2EN;
	(void)RCC->APBENR1;

	USART2->CR1 = 0u;
	USART2->CR2 = 0u;
	USART2->CR3 = 0u;

	RCC->CCIPR &= ~RCC_CCIPR_USART2SEL;

	GPIOA->OTYPER &= ~(1u << 2);
	GPIOA->OSPEEDR &= ~(3u << 4);
	GPIOA->PUPDR = ((GPIOA->PUPDR) & ~((3u << 4) | (3u << 6))) | (1u << 6);

	GPIOA->AFR[0] = ((GPIOA->AFR[0]) & ~((15u << 8) | (15u << 12))) | (1u << 8) | (1u << 12);

	GPIOA->MODER = ((GPIOA->MODER) & ~((3u << 4) | (3u << 6))) | (2u << 4) | (2u << 6);

	USART2->PRESC = 0u;
	USART2->BRR = 139u;

	USART2->CR1 = USART_CR1_TE | USART_CR1_RE;
	USART2->CR1 |= USART_CR1_UE;

	while ((USART2->ISR & USART_ISR_TEACK) == 0u)
	{
	} //WAIT
	while ((USART2->ISR & USART_ISR_REACK) == 0u)
	{
	} //WAIT
}

static void uart_send_char(char character)
{
	while ((USART2->ISR & USART_ISR_TXE_TXFNF) == 0u); // WAIT
	USART2->TDR = (uint8_t)character;
}

static char uart_receive_char(void)
{
	while ((USART2->ISR & USART_ISR_RXNE_RXFNE) == 0u);
	return (char)(USART2->RDR & 0xFFu);
}

int main(void)
{
	uart_init();

	for (;;)
	{
		uint8_t uart_low_byte = (uint8_t)uart_receive_char();
		uint8_t uart_high_byte = (uint8_t)uart_receive_char();

		uint16_t number = uart_low_byte | (uart_high_byte << 8);

		uart_send_char((char)((number >> 8) & 0xFFu));
		uart_send_char((char)(number & 0xFFu));
	}
}
