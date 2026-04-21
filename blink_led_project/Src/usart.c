
#include "usart.h"


#define RCC_EN_GPIOA (1U<<0)

#define RCC_EN_USART  (1U<<17)
#define SYS_FREQ  16000000
#define APB1_CLK  SYS_FREQ
#define BAUDRATE   115200

#define CR_TE (1U<<3)
#define CR_RE (1U<<2)
#define CR_UE (1U<<13)
#define SR_TX  (1U<<7)


#define AHB1DMA1  (1U<<21)

#define CHSEL4    (1U<<27)
#define MEMINC    (1U<<10)
#define DIRN_MEM_TO_PERIF      (1U<<6)
#define DMACIE    (1U<<4)
#define  DMA_CTR_ENA         (1U<<0)
#define  UART_CR3       (1U<<7)


#define CR1_RXNEIE (1U<<5)

static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t PeriphClk,uint32_t Baudrate);
static uint16_t compute_uart_bd(uint32_t PeriphClk,uint32_t Baudrate);
void usart_write(int ch);
void usart2_rxtx_init_funct(void);
int __io_putchar(int ch);


int __io_putchar(int ch)
{
    usart_write(ch);
    return ch;
}

void usart_tx_dma_str6_channel4 (uint32_t scr ,uint32_t des ,uint32_t len)
		{
	//enable clock access to dma
	RCC->AHB1ENR |=AHB1DMA1;
	//disable dma1 stream6
	DMA1_Stream6->CR &=~  DMA_CTR_ENA ;


	while(DMA1_Stream6->CR &   DMA_CTR_ENA )
	{}
	//clear all interupt flag for stream6
	DMA1->HIFCR |=(1U<<16);
	DMA1->HIFCR |=(1U<<18);
	DMA1->HIFCR |=(1U<<19);
	DMA1->HIFCR |=(1U<<20);
	DMA1->HIFCR |=(1U<<21);
	//set the destenation buffre
	DMA1_Stream6->PAR =des;
	//set the source buffer
	DMA1_Stream6->M0AR =scr;
	//set the length
	DMA1_Stream6->NDTR =len;
	//set stream 6 ch4
	DMA1_Stream6->CR=CHSEL4 ;
	//enable memory incriment

	DMA1_Stream6->CR |=MEMINC ;
	//configure the transfer direction
	DMA1_Stream6->CR |=DIRN_MEM_TO_PERIF;
	//ENABLE DMA TX COMPLET INTTERUPT
	DMA1_Stream6->CR |=DMACIE ;

	//enable direct mode and dissable fifo
	DMA1_Stream6->FCR =0;
	//enable the stream 6 and channel 4
	DMA1_Stream6->CR |= DMA_CTR_ENA ;

	//enable uart tr mode in  dma
	USART2->CR3|=UART_CR3;

	///enable dmA INTEERUPT
	NVIC_EnableIRQ(DMA1_Stream6_IRQn);


		}

void usart2_rxtx_init_funct(void)
{

	//congiguring  uart gpio pin
	//enable clock acces to gpioa
	RCC->AHB1ENR |=RCC_EN_GPIOA;
	//set  pa2 ulternate fun mode
	GPIOA->MODER  &=~(1U<<4);
	GPIOA->MODER  |=(1U<<5);
	//SET PA2 ALTERNATEFUNCTION TYPE(AF07)
	GPIOA->AFR[0] |=(1U<<8);
	GPIOA->AFR[0] |=(1U<<9);
	GPIOA->AFR[0] |=(1U<<10);
	GPIOA->AFR[0] &=~(1U<<11);





	//SET PA3 as alternat function mode


	GPIOA->MODER &=~(1U<<6);
	GPIOA->MODER |=(1U<<7);
	// set pa3 as alternate function type
	GPIOA->AFR[0] |=(1U<<12);
		GPIOA->AFR[0] |=(1U<<13);
		GPIOA->AFR[0] |=(1U<<14);
		GPIOA->AFR[0] &=~(1U<<15);


	//configuration uart module
	//enable clock access to the uart2
	RCC->APB1ENR |=RCC_EN_USART;
	//configuration of baudrate
	uart_set_baudrate(USART2,APB1_CLK,BAUDRATE );
	//configuration direction using usart ccp1
	USART2->CR1 =(CR_TE|CR_RE);

	// ENABLE  UART MODULE
	USART2->CR1 |=CR_UE;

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


void usart2_rx_initinterrupt_funct(void)
{

	//congiguring  uart gpio pin
	//enable clock acces to gpioa
	RCC->AHB1ENR |=RCC_EN_GPIOA;
	//set  pa2 ulternate fun mode
	GPIOA->MODER  &=~(1U<<4);
	GPIOA->MODER  |=(1U<<5);
	//SET PA2 ALTERNATEFUNCTION TYPE(AF07)
	GPIOA->AFR[0] |=(1U<<8);
	GPIOA->AFR[0] |=(1U<<9);
	GPIOA->AFR[0] |=(1U<<10);
	GPIOA->AFR[0] &=~(1U<<11);





	//SET PA3 as alternat function mode


	GPIOA->MODER &=~(1U<<6);
	GPIOA->MODER |=(1U<<7);
	// set pa3 as alternate function type
	GPIOA->AFR[0] |=(1U<<12);
		GPIOA->AFR[0] |=(1U<<13);
		GPIOA->AFR[0] |=(1U<<14);
		GPIOA->AFR[0] &=~(1U<<15);


	//configuration uart module
	//enable clock access to the uart2
	RCC->APB1ENR |=RCC_EN_USART;
	//configuration of baudrate
	uart_set_baudrate(USART2,APB1_CLK,BAUDRATE );
	//configuration direction using usart ccp1
	USART2->CR1 =(CR_TE|CR_RE);
    USART2->CR1 |=CR1_RXNEIE;
    //ENABLE INTERRUPT IN INVIC
    NVIC_EnableIRQ(USART2_IRQn);
	// ENABLE  UART MODULE
	USART2->CR1 |=CR_UE;

}
char usart_read(void)
{
	while(!(USART2->SR & SR_rXNE)){}
	return USART2->DR;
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

