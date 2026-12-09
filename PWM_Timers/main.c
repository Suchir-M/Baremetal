#include "stm32g0xx.h"

#define CPU_HZ 16000000u

static void pwm_gpio_init(void)
{
    RCC->IOPENR |= RCC_IOPENR_GPIOAEN;
    (void)RCC->IOPENR;

    RCC->APBENR1 |= RCC_APBENR1_TIM2EN;
    (void)RCC->APBENR1;

    RCC->APBRSTR1 |= RCC_APBRSTR1_TIM2RST;
    RCC->APBRSTR1 &= ~RCC_APBRSTR1_TIM2RST;

    GPIOA->OTYPER &= ~(1u << 5);
    GPIOA->OSPEEDR &= ~(3u << 10);
    GPIOA->PUPDR &= ~(3u << 10);

    GPIOA->AFR[0] = (GPIOA->AFR[0] & ~(15u << 20)) | (2u << 20);

    GPIOA->MODER = (GPIOA->MODER & ~(3u << 10)) | (2u << 10);

    TIM2->CR1 = TIM_CR1_ARPE;

    TIM2->PSC = 15u;
    TIM2->ARR = 999u;
    TIM2->CCR1 = 0u;

    TIM2->CCMR1 = (6u << TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE;

    TIM2->EGR = TIM_EGR_UG;

    TIM2->SR = 0u;

    TIM2->CCER = TIM_CCER_CC1E;
    TIM2->CR1 |= TIM_CR1_CEN;
}

static void delay_ms(uint32_t milliseconds)
{
    SysTick->CTRL = 0u;
    SysTick->LOAD = (CPU_HZ / 1000u) - 1u;
    SysTick->VAL = 0u;

    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

    while (milliseconds != 0u)
    {
        while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0u);
        --milliseconds;
    }
    SysTick->CTRL = 0;
}

int main(void)
{
    pwm_gpio_init();

    for (;;)
    {
        int i = 0;
        for (; i < 1000; i++)
        {
            TIM2->CCR1 = i;
            delay_ms(1);
        }
        for (; i > 0; i--)
        {
            TIM2->CCR1 = i;
            delay_ms(1);
        }
    }
}