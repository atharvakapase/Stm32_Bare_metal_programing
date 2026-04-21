#include "stm32f4xx.h"
#include <stdint.h>
#include <stdio.h>

#include "usart.h"
#include "systick.h"




#define GPIOAEN    (1<<0)
#define PIN5       (1<<5)
#define LED_PIN    PIN5
static	void systick_callback(void);


int main (void )
{


    RCC->AHB1ENR |= GPIOAEN;

    GPIOA->MODER |= (1<<10);
    GPIOA->MODER &= ~(1<<11);
    Usart2_Init_Funct();
     systick_1hz_inteerupt();

	while(1)
	{


	}

	}
 static	void systick_callback(void)
	{
		printf("a second passed \n\r ");
			   	GPIOA->ODR ^=(1U<<5);
	}

void SysTick_Handler()
{
	systick_callback();
	}
