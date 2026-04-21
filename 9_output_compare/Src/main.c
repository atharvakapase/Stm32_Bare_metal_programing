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


	 timer2_output_compare();

	while(1)
	{




	}
}

