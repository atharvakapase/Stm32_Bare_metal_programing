#include "stm32f4xx.h"

#define APB1_EN_TIMER2  (1U<<0)
#define TIM2_CEN_ENABLE (1U<<0)
#define DIER_UAE (1U<<0)

void timer_init_function(void)
{

	/* enable clock access for timer 2*/
	RCC->APB1ENR |=APB1_EN_TIMER2;
	/*set prescaller value */
	TIM2->PSC =1600-1; //16 000 000 /1600=10 000
	/*set auto reload value*/
	TIM2->ARR= 10000-1; //10000/10000=1
	// clear counter
	 TIM2->CNT =0;
	 /*  enable timer*/
	 TIM2->CR1 =TIM2_CEN_ENABLE ;
}



void timer_init_inteerupt(void)
{

	/* enable clock access for timer 2*/
	RCC->APB1ENR |=APB1_EN_TIMER2;
	/*set prescaller value */
	TIM2->PSC =1600-1; //16 000 000 /1600=10 000
	/*set auto reload value*/
	TIM2->ARR= 10000-1; //10000/10000=1
	// clear counter
	 TIM2->CNT =0;
	 /*  enable timer*/
	 TIM2->CR1 =TIM2_CEN_ENABLE ;
	 //enable inteerupt for timer
	 TIM2->DIER|=DIER_UAE;
	 //enable timer interrupt in nvic
	 NVIC_EnableIRQ(TIM2_IRQn);

}
