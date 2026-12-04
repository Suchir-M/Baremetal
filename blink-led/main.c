#include "stm32g0xx.h"

#define LED_PIN  5u          /* External LED on PA5 */
#define CPU_HZ   16000000u   /* Default clock after reset */
#define DELAY1   1000u       /*Delay*/

static void delay_ms(uint32_t milliseconds)
{
    SysTick->CTRL = 0u;
    SysTick->LOAD = (CPU_HZ / 1000u) - 1u;
    SysTick->VAL  = 0u;

    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk
                  | SysTick_CTRL_ENABLE_Msk;

    while (milliseconds != 0u) {
        while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0u) {
            /* Wait for the timer to finish one countdown. */
        }

        --milliseconds;
    }

    SysTick->CTRL = 0u;
}

int main(void)
{
    /* Enable GPIOA clock. */
    RCC->IOPENR |= RCC_IOPENR_GPIOAEN;
    (void)RCC->IOPENR;

    /* Preload PA5 low. */
    GPIOA->BSRR = 1u << (LED_PIN + 16u);

    /* Push-pull, low speed, no pull-up or pull-down. */
    GPIOA->OTYPER  &= ~(1u << LED_PIN);
    GPIOA->OSPEEDR &= ~(3u << (LED_PIN * 2u));
    GPIOA->PUPDR   &= ~(3u << (LED_PIN * 2u));

    /* Configure PA5 as an output. */
    GPIOA->MODER =
        (GPIOA->MODER & ~(3u << (LED_PIN * 2u)))
        | (1u << (LED_PIN * 2u));

    for (;;) {
        GPIOA->BSRR = 1u << LED_PIN;
        delay_ms(DELAY1);

        GPIOA->BSRR = 1u << (LED_PIN + 16u);
        delay_ms(DELAY1);
    }
}