#include "stm32f4xx.h"

#define APB1_EN_TIMER2  (1U<<0)
#define APB1_EN_TIMER3  (1U<<1)
#define TIM2_CEN_ENABLE (1U<<0)
#define oc_toggle  (1U<<4) |(1U<<5)
#define  CC1E    (1U<<0)
#define AFR5_TIM (1U<<20)
#define AFR6_TIM (1U<<25)
#define GPIOAEN   (1U<<0)
#define  CCER_CC1S  (1U<<0)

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




void timer2_output_compare(void)
{

	RCC->AHB1ENR |= GPIOAEN;

	    GPIOA->MODER &= ~(1<<10);
	    GPIOA->MODER |= (1<<11);

	    GPIOA->AFR[0]|=AFR5_TIM;

	/* enable clock access for timer 2*/
	RCC->APB1ENR |=APB1_EN_TIMER2;
	/*set prescaller value */
	TIM2->PSC =1600-1; //16 000 000 /1600=10 000
	/*set auto reload value*/
	TIM2->ARR= 10000-1; //10000/10000=1
	/*set op compare toggle mode*/
	TIM2->CCMR1 |=oc_toggle;

	//wnable timer 2 channel cimpare mode
	TIM2->CCER |=CC1E ;
	// clear counter
	 TIM2->CNT =0;
	 /*  enable timer*/
	 TIM2->CR1 =TIM2_CEN_ENABLE ;
}


void timer3_pa6input_capture(void)
{//enable the ahb1 clock register
	RCC->AHB1ENR |= GPIOAEN;
//enable pa6 as a alternate function mode
		    GPIOA->MODER &= ~(1<<12);
		    GPIOA->MODER |= (1<<13);
	 //define alternate function type
		    GPIOA->AFR[0]|=AFR6_TIM;
		    //enableclockaccess for timer three

		    RCC->APB1ENR |=APB1_EN_TIMER3;
		    //set presceellar
		    TIM3->PSC =1600-1;
		    //set channel 1 to INPUT MODE
		    TIM3->CCMR1=CCER_CC1S;
		    //set the channel 1 to capture at EVERY RISING  EDGE
		    TIM3->CCER |=CC1E;
		    //ENABLE TIMER THREE
		    TIM3->CR1 |=TIM2_CEN_ENABLE;

}
