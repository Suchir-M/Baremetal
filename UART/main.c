#include "stm32g0xx.h"

static void uart_init(void)
{
    /* Enable GPIOA clock. */
    RCC->IOPENR |= RCC_IOPENR_GPIOAEN;
    (void)RCC->IOPENR;

    /* Enable USART2 clock. */
    RCC->APBENR1 |= RCC_APBENR1_USART2EN;
    (void)RCC->APBENR1;

    /* Disable USART2 and select basic UART settings. */
    USART2->CR1 = 0u;
    USART2->CR2 = 0u;
    USART2->CR3 = 0u;

    /* USART2 clock = PCLK, 16 MHz in our reset-clock setup. */
    RCC->CCIPR &= ~RCC_CCIPR_USART2SEL;

    /* PA2 TX: push-pull, low speed. */
    GPIOA->OTYPER &= ~(1u << 2);
    GPIOA->OSPEEDR &= ~(3u << 4);

    /* PA2: no pull. PA3 RX: pull-up. */
    GPIOA->PUPDR =
        (GPIOA->PUPDR & ~((3u << 4) | (3u << 6)))
        | (1u << 6);

    /* Select AF1: PA2 = USART2_TX, PA3 = USART2_RX. */
    GPIOA->AFR[0] =
        (GPIOA->AFR[0] & ~((15u << 8) | (15u << 12)))
        | (1u << 8)
        | (1u << 12);

    /* PA2 and PA3: alternate-function mode. */
    GPIOA->MODER =
        (GPIOA->MODER & ~((3u << 4) | (3u << 6)))
        | (2u << 4)
        | (2u << 6);

    /* 115200 baud at 16 MHz, oversampling by 16. */
    USART2->PRESC = 0u;
    USART2->BRR = 139u;

    /* Enable transmitter, receiver, and USART. */
    USART2->CR1 = USART_CR1_TE | USART_CR1_RE;
    USART2->CR1 |= USART_CR1_UE;

    while ((USART2->ISR & USART_ISR_TEACK) == 0u) {
    }

    while ((USART2->ISR & USART_ISR_REACK) == 0u) {
    }
}

static void uart_send_char(char character)
{
    /* Wait until we can write a byte. */
    while ((USART2->ISR & USART_ISR_TXE_TXFNF) == 0u) {
    }

    USART2->TDR = (uint8_t)character;
}

static char uart_receive_char(void)
{
    /* Wait until a byte arrives. */
    while ((USART2->ISR & USART_ISR_RXNE_RXFNE) == 0u) {
    }

    return (char)(USART2->RDR & 0xFFu);
}

int main(void)
{
    uart_init();

    for (;;) {
        char character = uart_receive_char();
        uart_send_char(character);
    }
}