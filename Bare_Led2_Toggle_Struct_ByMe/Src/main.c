#include <stdint.h>
#define PERIPH_BASE  (0x40000000UL)
#define AHB1OFSET (0x00020000UL)
#define AHB1BASE   (PERIPH_BASE +AHB1OFSET  )
#define GPIOAOFSET (0x0000UL)

#define GPIOABASE   (GPIOAOFSET + AHB1BASE )
#define RCCOFSET (0x3800UL)
#define RCCBASE (AHB1BASE  + RCCOFSET)


#define RCC_AHB1ENR   (1U<<0)
 //(1U<<10)//set bit 10 to 1
 //* & =~(1U<<11) //set bit 11 to 1
 //*/
#define  ODR_LED (1U<<5)


typedef struct
{

	    volatile uint32_t  DUMMY[12];/* Reserved                                Offset: 0x28–0x2C */
	    volatile uint32_t AHB1ENR;     /* AHB1 peripheral clock enable register   Offset: 0x30 */


}RCC_TypeDef;


typedef struct
{



	        volatile uint32_t MODER;     /* GPIO port mode register        Offset: 0x00 */
	        volatile uint32_t DUMMY[4];
	        volatile uint32_t ODR;       /* GPIO port output data register Offset: 0x14 */


	} GPIO_TypeDef;


# define  RCC    ((RCC_TypeDef* )RCCBASE)
# define GPIOA       ((GPIO_TypeDef*) GPIOABASE)


	int main (void)
	{
       RCC->AHB1ENR |=(1U<<0);
       GPIOA->MODER |=(1U<<10);//set bit 10 to 1
       GPIOA->MODER &=~(1U<<11); //set bit 11 to 1

       while(1)
       {
    	   GPIOA->ODR |=ODR_LED;
       }
	}




