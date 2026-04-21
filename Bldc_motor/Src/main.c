#include "stm32f4xx.h"

void delay(volatile uint32_t d){
    while(d--);
}

void GPIO_Init()
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN |
                    RCC_AHB1ENR_GPIOCEN;

    // PB0 PB1 PB2 → HIN outputs
    GPIOB->MODER |= (1<<0) | (1<<2) | (1<<4);

    // PC0 PC1 PC2 → LIN outputs
    GPIOC->MODER |= (1<<0) | (1<<2) | (1<<4);
}

void ALL_OFF()
{
    GPIOB->BSRR = (1<<(0+16)) | (1<<(1+16)) | (1<<(2+16));
    GPIOC->BSRR = (1<<(0+16)) | (1<<(1+16)) | (1<<(2+16));
}

void step(uint8_t s)
{
    ALL_OFF();
    delay(2000);   // dead time

    switch(s)
    {
        case 0: // U+ V-
            GPIOB->BSRR = (1<<0);
            GPIOC->BSRR = (1<<(1+16));
            break;

        case 1: // U+ W-
            GPIOB->BSRR = (1<<0);
            GPIOC->BSRR = (1<<(2+16));
            break;

        case 2: // V+ W-
            GPIOB->BSRR = (1<<1);
            GPIOC->BSRR = (1<<(2+16));
            break;

        case 3: // V+ U-
            GPIOB->BSRR = (1<<1);
            GPIOC->BSRR = (1<<(0+16));
            break;

        case 4: // W+ U-
            GPIOB->BSRR = (1<<2);
            GPIOC->BSRR = (1<<(0+16));
            break;

        case 5: // W+ V-
            GPIOB->BSRR = (1<<2);
            GPIOC->BSRR = (1<<(1+16));
            break;
    }
}

int main()
{
    GPIO_Init();

    while(1)
    {
        step(0); delay(90000);
        step(1); delay(90000);
        step(2); delay(90000);
        step(3); delay(90000);
        step(4); delay(90000);
        step(5); delay(90000);
    }
}


