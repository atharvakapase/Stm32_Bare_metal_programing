#include "stm32f4xx.h"


#define GPIOA_CKEN_VALUE    (1U<<0)

#define BSRR_SET    (1U<<5)
#define BSRR_RESET   (1U<<21)


int main(void)
{
  RCC->AHB1ENR |=GPIOA_CKEN_VALUE;
  GPIOA->MODER |=(1U <<10);
  GPIOA->MODER &=~(1U<<11);
 while(1){
  GPIOA->BSRR =BSRR_SET;
 for(int i=0;i<100000;i++);
 GPIOA->BSRR =BSRR_RESET;
 for(int i=0;i<100000;i++);
 }
	}
