#include <stdio.h>
#include <stdint.h>
#include "stm32f4xx.h"
#include "usart.h"
#include "adc.h"
volatile uint32_t Sensor_value = 0;

static void adc_callback(void);

int main(void)
{
    usart2_rxtx_init_funct();
     pa_1_adc_interruptinit ();

 	start_conversion ();


    while(1)
    {


    }
}
static void adc_callback(void)
{
    Sensor_value = ADC1->DR;
    printf("Sensor value : %d \n\n\r", (int)Sensor_value);
}

void ADC_IRQHandler(void)
{
    /*Check for eoc in SR*/
    if((ADC1->SR & ADC_SR_EOC) !=0)
    {
        /*Clear EOC*/
        ADC1->SR &=~ADC_SR_EOC;

        //Do something
        adc_callback();
    }
}
