#include "stm32f4xx.h"

#define RCC_EN_GPIOA (1U<<0)
#define RCC_EN_GPIOC (1U<<2)

#define PIN_5 (1U<<5)
#define LED_PIN   PIN_5
#define PIN_13 (1U<<13)
#define BTN_PIN PIN_13

int main(void){

	// ENABLE CLOCK FOR GPIOA OR GPIOC
	RCC->AHB1ENR |=RCC_EN_GPIOA;
	RCC->AHB1ENR |=RCC_EN_GPIOC;

	// PA5 OUTPUT MODE
	GPIOA->MODER |= (1U<<10);
	GPIOA->MODER &=~(1U<<11);

	// PC13 INPUT MODE
	GPIOC->MODER &=~(1U<<26);
	GPIOC->MODER &=~(1U<<27);

	while (1)
	{
		if(GPIOC->IDR & BTN_PIN)
		{
			// TURN OFF LED USING BSRR
			GPIOA->BSRR = (1U<<21);
			for(int i=0;i<10000;i++);
		}
		else
		{
			// TURN ON LED USING BSRR
			GPIOA->BSRR = (1U<<5);
			for(int i=0;i<10000;i++);
		}
	}
}
