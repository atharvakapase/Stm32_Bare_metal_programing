#include "stm32f4xx.h"
#include <stdint.h>
#include <stdio.h>

#include "usart.h"
#include "systick.h"
#include "timer.h"
#include "interrupt.h"
static void exti_callback();

#define GPIOAEN    (1<<0)
#define PIN5       (1<<5)
#define LED_PIN    PIN5



int timer_stamp =0;

//SET UP THE PA5 TO PAE 6 BY USING BOARD

int main (void )
{
	// Enable GPIOA clock
	RCC->AHB1ENR |= (1U<<0);

	// Set PA5 as output
	GPIOA->MODER &= ~(3U << 10);  // Clear bits
	GPIOA->MODER |=  (1U << 10);  // Set as output

	// Optional: Push-pull (default)
	GPIOA->OTYPER &= ~(1U<<5);

	// Optional: High speed
	GPIOA->OSPEEDR |= (3U << 10);

	 pc13_exti_init();
	 Usart2_Init_Funct();

	while(1)
	{


	}


	}






static void exti_callback(void)
{
    GPIOA->ODR ^= (1U<<5);   // Toggle PA5 LED
    printf("BTN Pressed...\n\r");
}


void EXTI15_10_IRQHandler(void) {
    if((EXTI->PR & LINE13)!=0)
    {
        /*clear PR flag*/
        EXTI->PR |=LINE13;
        //Do something...
        exti_callback();
        }
}

