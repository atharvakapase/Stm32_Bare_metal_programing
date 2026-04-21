#include "stm32f4xx.h"
#include <stdint.h>
#include <stdio.h>

#include "usart.h"
#include "systick.h"




#define GPIOAEN    (1<<0)
#define PIN5       (1<<5)
#define LED_PIN    PIN5



int main (void )
{


    RCC->AHB1ENR |= GPIOAEN;

    GPIOA->MODER |= (1<<10);
    GPIOA->MODER &= ~(1<<11);
    Usart2_Init_Funct();

	while(1)
	{
		printf("a second passed \n\r ");
	   	GPIOA->ODR ^=(1U<<5);
		 systickDelayMs(1000);


	}
}

