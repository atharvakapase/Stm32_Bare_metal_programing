#include "stm32f4xx.h"

int main(void)
{
    // Enable GPIOA clock
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    // Set PA14 as output
    GPIOA->MODER &= ~(3 << (14*2));   // clear mode
    GPIOA->MODER |=  (1 << (14*2));   // output mode

    // Set PA14 LOW
    GPIOA->BSRR = (1 << (14 + 16));

    while(1)
    {
        // keep LOW
    }
}



