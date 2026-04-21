#include "stm32f4xx.h"
#include <stdint.h>
#include <stdio.h>

#include "usart.h"
#include "systick.h"
#include "timer.h"


#define GPIOAEN    (1<<0)
#define PIN5       (1<<5)
#define LED_PIN    PIN5



int main (void )
{


    RCC->AHB1ENR |= GPIOAEN;

    GPIOA->MODER |= (1<<10);
    GPIOA->MODER &= ~(1<<11);
    Usart2_Init_Funct();
    timer_init_function();

	while(1)
	{
		// wait wfor uif
		while(!(TIM2->SR & SR_UIF)){}

		//clear uif
		TIM2->SR &=~ SR_UIF;
		printf("timer value per second \n\r ");
	   	GPIOA->ODR ^=(1U<<5);
	}
}

