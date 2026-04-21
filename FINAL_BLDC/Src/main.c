#include "stm32f4xx.h"

void delay(volatile uint32_t d){ while(d--); }

int main()
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN | RCC_AHB1ENR_GPIOCEN;

    GPIOB->MODER |= (1<<0);   // PB0 output
    GPIOC->MODER |= (1<<0);   // PC0 output

    while(1)
    {
        GPIOB->BSRR = (1<<0);      // HIGH ON
        GPIOC->BSRR = (1<<(0+16)); // LOW ON
        delay(500000);

        GPIOB->BSRR = (1<<(0+16));
        GPIOC->BSRR = (1<<0);
        delay(500000);
    }
}
