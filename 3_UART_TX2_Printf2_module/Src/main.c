#include "stm32f4xx.h"
#include <stdint.h>
#include <stdio.h>

#include "usart.h"



int main (void )
{

	Usart2_Init_Funct();

	while(1)
	{
		printf("hellow from stm32....\n\r ");
	}
}

