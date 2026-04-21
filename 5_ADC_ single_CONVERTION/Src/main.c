#include <stdio.h>
#include <stdint.h>
#include "stm32f4xx.h"
#include "usart.h"
#include "adc.h"



int main(void)
{
    usart2_rxtx_init_funct();
     pa_1_adc_init ();



    while(1)
    {
    	start_conversion ();
       int  Senser_value =adc_read();
        printf("sensors value %d \n\r",(int)Senser_value);
    }
}
