#include "stm32f4xx.h"

void delay(volatile uint32_t t)
{
    while(t--);
}

void GPIO_Init_Custom(void)
{
    // Enable GPIOA clock
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    // Set PA0–PA5 as output
    GPIOA->MODER &= ~(0xFFF);   // Clear
    GPIOA->MODER |=  (0x555);   // Output

    // Optional: Push-pull (default)
    GPIOA->OTYPER &= ~(0x3F);

    // High speed (optional)
    GPIOA->OSPEEDR |= (0xFFF);
}

void all_off()
{
    GPIOA->ODR &= ~(0x3F);
}

// 6-step commutation
void step1(){ all_off(); GPIOA->ODR |= (1<<0)|(1<<3); } // U+ V-
void step2(){ all_off(); GPIOA->ODR |= (1<<0)|(1<<5); } // U+ W-
void step3(){ all_off(); GPIOA->ODR |= (1<<2)|(1<<5); } // V+ W-
void step4(){ all_off(); GPIOA->ODR |= (1<<2)|(1<<1); } // V+ U-
void step5(){ all_off(); GPIOA->ODR |= (1<<4)|(1<<1); } // W+ U-
void step6(){ all_off(); GPIOA->ODR |= (1<<4)|(1<<3); } // W+ V-

int main(void)
{
    GPIO_Init_Custom();

    while(1)
    {
        step1(); delay(200000);
        step2(); delay(200000);
        step3(); delay(200000);
        step4(); delay(200000);
        step5(); delay(200000);
        step6(); delay(200000);
    }
}

