#include "stm32f4xx.h"
#include <stdint.h>
#include <stdio.h>

#include "usart.h"
#include "systick.h"
#include "timer.h"


int timer_stamp =0;


#define GPIOAEN    (1<<0)
#define PIN5       (1<<5)
#define LED_PIN    PIN5

//SET UP THE PA5 TO PAE 6 BY USING BOARD

int main (void )
{


	 timer2_output_compare();
	  timer3_pa6input_capture();

	while(1)
	{


//WEIGHT UNTILL EDGE IS CAPTURE
		while(!(TIM3->SR & SR_CC1IF)){}

		//read value


		 timer_stamp =TIM3->CCR1;
	}
}

