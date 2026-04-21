#include <stdio.h>
#include <stdint.h>
#include "stm32f4xx.h"
#include "usart.h"

#define GPIOAEN        (1U<<0)
#define GPIOA_5        (1U<<5)



#define LED_PIN        GPIOA_5

char key;

int main(void)
{
	char message[31] = "hallow from dma memory tx\n\r";
    /* 1. Enable clock access to GPIOA */
    RCC->AHB1ENR |= GPIOAEN;

    /* 2. Set PA5 as output pin */
    GPIOA->MODER |= (1U<<10);
    GPIOA->MODER &= ~(1U<<11);

     Usart2_Init_Funct();
     usart_tx_dma_str6_channel4 ((uint32_t) message ,(uint32_t) & USART2->DR ,31);

    while(1)
    {

    }
}


static void dma_callback(void)
{
    GPIOA->ODR |= LED_PIN;
}

void DMA1_Stream6_IRQHandler(void)
{
    /*Check for transfer complete interrupt*/
    if(DMA1->HISR & HISR_TCIF6)
    {
        /*Clear flag*/
        DMA1->HIFCR |= HIFRC_CTCIF6 ;

        /*Do something*/
        dma_callback();
    }
}


