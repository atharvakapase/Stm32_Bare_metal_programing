#include "stm32f4xx.h"
#include <stdint.h>
#include <stdio.h>


#define RCC_EN_GPIOA (1U<<0)

#define RCC_EN_USART  (1U<<17)
#define SYS_FREQ  16000000
#define APB1_CLK  SYS_FREQ
#define BAUDRATE   115200

#define CR_TE (1U<<3)
#define CR_UE (1U<<13)
#define SR_TX  (1U<<7)

static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t PeriphClk,uint32_t Baudrate);
static uint16_t compute_uart_bd(uint32_t PeriphClk,uint32_t Baudrate);
void usart_write(int ch);
void Usart2_Init_Funct(void);


int __io_putchar(int ch)
{
    usart_write(ch);
    return ch;
}



int main (void )
{

	Usart2_Init_Funct();

	while(1)
	{
		printf("hellow from stm32....\n\r ");
	}
}


void Usart2_Init_Funct(void)
{

	//congiguring  uart gpio pin
	//enable clock acces to gpioa
	RCC->AHB1ENR |=RCC_EN_GPIOA;
	//set ulternate fun mode
	GPIOA->MODER  &=~(1U<<4);
	GPIOA->MODER  |=(1U<<5);
	//SET PA2 ALTERNATEFUNCTION TYPE(AF07)
	GPIOA->AFR[0] |=(1U<<8);
	GPIOA->AFR[0] |=(1U<<9);
	GPIOA->AFR[0] |=(1U<<10);
	GPIOA->AFR[0] &=~(1U<<11);

	//configuration uart module
	//enable clock access to the uart2
	RCC->APB1ENR |=RCC_EN_USART;
	//configuration of baudrate
	uart_set_baudrate(USART2,APB1_CLK,BAUDRATE );
	//configuration direction using usart ccp1
	USART2->CR1 =CR_TE;
	// ENABLE  UART MODULE
	USART2->CR1 |=CR_UE;

}

void usart_write(int ch)
{
	//make sure the tx data tegister is empty
	while(!(USART2->SR & SR_TX)){}
	 //write to tx data register
	USART2->DR =(ch &0xFF);


}

static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t PeriphClk,uint32_t Baudrate)

{
    USARTx->BRR = compute_uart_bd(PeriphClk, Baudrate);
}

static uint16_t compute_uart_bd(uint32_t PeriphClk,uint32_t Baudrate)
{
    return ((PeriphClk + (Baudrate / 2U)) / Baudrate);
}

