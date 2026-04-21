#include "interrupt.h"
#include "stm32f4xx.h"
#define GPIOCEN        (1U<<2)
#define SYSCFGEN       (1U<<14)

void pc13_exti_init(void)
{
    __disable_irq();

    RCC->AHB1ENR |= (1U<<2);     // GPIOC clock
    RCC->APB2ENR |= (1U<<14);    // SYSCFG clock

    // PC13 input
    GPIOC->MODER &= ~(3U << 26);

    // Enable pull-up
    GPIOC->PUPDR &= ~(3U << 26);
    GPIOC->PUPDR |=  (1U << 26);

    // Select Port C for EXTI13
    SYSCFG->EXTICR[3] &= ~(0xF << 4);
    SYSCFG->EXTICR[3] |=  (0x2 << 4);

    EXTI->IMR  |= (1U<<13);
    EXTI->FTSR |= (1U<<13);

    EXTI->PR |= (1U<<13);   // clear pending

    NVIC_EnableIRQ(EXTI15_10_IRQn);

    __enable_irq();
}

