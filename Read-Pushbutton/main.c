#include "stm32g0xx.h"

#define LEDPIN 5u
#define BUTTONPIN 4u
#define CPU_HZ 16000000u

static void delay_ms(uint32_t milliseconds)
{
	SysTick->CTRL = 0u;
	SysTick->LOAD = (CPU_HZ / 1000u) - 1u;
	SysTick->VAL = 0u;

	SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

	while (milliseconds != 0u)
	{
		while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0u)
		{
			
		}
		--milliseconds;
	}
	SysTick->CTRL = 0u;
}

int main(void)
{
	RCC->IOPENR |= RCC_IOPENR_GPIOAEN;
	(void)RCC->IOPENR;

	GPIOA->BSRR = 1u << (LEDPIN + 16u);

	GPIOA->OTYPER &= ~(1u << LEDPIN);
	GPIOA->OSPEEDR &= ~(3u << (LEDPIN * 2u));
	GPIOA->PUPDR &= ~(3u << (LEDPIN * 2u));
	GPIOA->PUPDR = (GPIOA->PUPDR & ~(3u << (BUTTONPIN * 2u))) | (2u << (BUTTONPIN * 2u));

	GPIOA->MODER = (GPIOA->MODER & ~(3u << (LEDPIN * 2u))) | (1u << (LEDPIN * 2u));
	GPIOA->MODER = (GPIOA->MODER & ~(3u << (BUTTONPIN * 2u)));

	for (;;)
	{
		if ((GPIOA->IDR & (1u << BUTTONPIN)) != 0u)
		{
			GPIOA->BSRR = (1u << LEDPIN);
			delay_ms(50);
		}
		else
		{
			GPIOA->BSRR = (1u << (LEDPIN + 16u));
			delay_ms(50);
		}
	}
}
