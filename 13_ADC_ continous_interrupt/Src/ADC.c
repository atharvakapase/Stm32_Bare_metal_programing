#include "stm32f4xx.h"
#include "adc.h"
#define APB2ER_ADC1 (1U<<8)
#define ADC_CH1_SER (1U<<0)
#define ADC_SEQ_LEN  0x00
#define ADC_ONCR2    (1U<<0)
#define ADC_SWSTART  (1U<<30)
#define CR_2CON  (1U<<1)

void pa_1_adc_interruptinit (void)
{   //congigure gpio a//

	// ENABLE CLOCK ACCES TO GPIOA
	RCC->AHB1ENR |=(1U<<0);
	//ENABLE THE ANALOG MODE OF THE PIN
	GPIOA->MODER |=(1U<<2);
	GPIOA->MODER |=(1U<<3);
	//CONFIGURING ADC MODULE
	//ENABLE CLOCK ACCES FOR ADC1
	RCC->APB2ENR |=APB2ER_ADC1;
    //CONFIGURE ADC PARAMETRE
	///CONVERSION SEQ START
	ADC1->CR1 |= EOCIE;

	NVIC_EnableIRQ(ADC_IRQn);
	ADC1->SQR3 |=ADC_CH1_SER;
	//CONVERSION SEQ LEN
	ADC1->SQR1 &= ~(0xF<<20);   // Sequence length = 1 conversion

	//EMABLE ADC MOD
	ADC1->CR2 |= ADC_ONCR2;

}
void pa_1_adc_init (void)
{   //congigure gpio a//

	// ENABLE CLOCK ACCES TO GPIOA
	RCC->AHB1ENR |=(1U<<0);
	//ENABLE THE ANALOG MODE OF THE PIN
	GPIOA->MODER |=(1U<<2);
	GPIOA->MODER |=(1U<<3);
	//CONFIGURING ADC MODULE
	//ENABLE CLOCK ACCES FOR ADC1
	RCC->APB2ENR |=APB2ER_ADC1;
    //CONFIGURE ADC PARAMETRE
	///CONVERSION SEQ START
	ADC1->SQR3 |=ADC_CH1_SER;
	//CONVERSION SEQ LEN
	ADC1->SQR1 &= ~(0xF<<20);   // Sequence length = 1 conversion

	//EMABLE ADC MOD
	ADC1->CR2 |= ADC_ONCR2;








}
void start_conversion (void)
	{

	 //ENABLE CONTINOUS CONVERSION
	ADC1->CR2 |=CR_2CON ;
	 //start adc conversion
	ADC1->CR2 |=ADC_SWSTART;
	}


uint32_t adc_read(void)
{
	//wait or conversion complet
while(!(ADC1->SR & ADC_SR_EOC)){}


	//read converted result
	return(ADC1->DR);


}


