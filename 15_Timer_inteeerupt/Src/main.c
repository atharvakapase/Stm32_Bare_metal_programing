#include "stm32f4xx.h"
#include <stdint.h>
#include <stdio.h>

#include "usart.h"
#include "systick.h"
#include "timer.h"


#define GPIOAEN    (1<<0)
#define PIN5       (1<<5)
#define LED_PIN    PIN5
static void tim2_callback(void);


int main (void )
{


    RCC->AHB1ENR |= GPIOAEN;

    GPIOA->MODER |= (1<<10);
    GPIOA->MODER &= ~(1<<11);
    Usart2_Init_Funct();
     timer_init_inteerupt();


	while(1)
	{

	}
}

static void tim2_callback(void)
{
    printf("A second passed !! \n\r");
    GPIOA->ODR ^= PIN5;
}

void TIM2_IRQHandler(void) {

    /*Clear update interrupt flag*/
    TIM2->SR &= ~SR_UIF;

    //Do something...
    tim2_callback();
}

