
#define PERIPHERAL_BASE        (0x40000000UL)
#define AHB1OFFSET             (0x00020000UL)
#define AHB1BASE               (PERIPHERAL_BASE +AHB1OFFSET)
#define GPIOAOFFSET            (0x00000000UL)
#define GPIOABASE              (AHB1BASE+GPIOAOFFSET )
#define  RCCOFFSET             (0x00003800UL)
#define RCCBASE                (AHB1BASE + RCCOFFSET)


#define AHB1EN_R_OFFSET       (0x30UL)
#define RCC_AHB1EN_R          (*(volatile unsigned int *)  (RCCBASE+AHB1EN_R_OFFSET ))


#define GPIOAEN   (1U << 0)

#define GPIOx_MODER_OFFSET    (0x00)
#define GPIOA_MODER_R         (* (volatile unsigned int *)  (GPIOABASE+GPIOx_MODER_OFFSET))



#define GPIOx_ODR_OFFSET      (0x14)
#define GPIOA_ODR_R           (*(volatile unsigned int *) (GPIOABASE+GPIOx_ODR_OFFSET))

#define PA5   (1U <<5)



int main (void)
{
	RCC_AHB1EN_R |=GPIOAEN;

	GPIOA_MODER_R |=(1U<<10);
	GPIOA_MODER_R	&=~(1U<<11);

		while(1)
		{
			GPIOA_ODR_R ^=PA5;
			for(int i=0;i<1000000;i++);
		}

	}
