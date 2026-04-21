#include "stm32f4xx.h"



#define ENCLOCKFORI2C  (1U<<21)
#define ENABLECLOCKGPIOB (1U<<1)


#define I2C_100KHZ              80
#define SD_MODE_MAX_RISE_TIME   17
#define I2C_CR1_PE  (1U<<0)

#define SR2_BUSY   (1U<<1)
#define   SR_REG (1U<<1)
#define  I2C_START (1U<<8)
#define   SR1_SB    (1U<<0)
#define SR1_ADD    (1U<<1)
#define SR1_TXE  (1U<<7)
#define CR1_ACK  (1U<<10)
#define CR1_STOP   (1U<<9)
#define RX_EN    (1U<<6)
#define SR1_BTF   (1U<<2)
//PB8 SCL
//PB9 SDA
volatile int tmp;

void i2c_init(void )
{
	//ENABLE CLOCK ACCESS FOR GPIOB
RCC->AHB1ENR|=ENABLECLOCKGPIOB;
	//SET PB8 AND PB9 AS AALTEERENATE FUNCTION MODE
    GPIOB->MODER &=~(1U<<16);
    GPIOB->MODER |=(1U<<17);

    GPIOB->MODER &=~(1U<<18);
       GPIOB->MODER |=(1U<<19);
	//STE PB8 AND PB9 AS OUTPUT TYPE TO OPEN DEAIN
       GPIOB->OTYPER |=(1U<<8);
       GPIOB->OTYPER |=(1U<<9);
    		   	//ENABLE PULLES FO PB8 OR PB9
       GPIOB->PUPDR |=(1U<<16);
       GPIOB->PUPDR &=~(1U<<17);

       GPIOB->PUPDR |=(1U<<18);
       GPIOB->PUPDR &=~(1U<<19);
    		   	//enable clock access of i2c lines
       RCC->APB1ENR |=ENCLOCKFORI2C ;
       //ENAATR RESET MODE
       I2C1->CR1|=(1U<<15);
       //COMMOM OUT OF REAET MODE
       I2C1->CR1 &=~(1U<<15);

       //PERIPERAHAL CLOCK FREQUENCY 16
       I2C1->CR2 =(1U<<4);
       //SET I2C STARTER MODE CLOCK 100 MHZ
       I2C1->CCR =I2C_100KHZ   ;
       //SET RISE TIME
       I2C1->TRISE =SD_MODE_MAX_RISE_TIME;
       //ENABLE I2C MODUE
       I2C1->CR1 |=I2C_CR1_PE;
       }

void I2C1_byteRead(char saddr, char maddr, char* data) {

    volatile int tmp;

    /* wait until bus not busy */
    while (I2C1->SR2 & (SR_REG)){}

    /* generate start */
    I2C1->CR1 |= I2C_START;

    /* wait until start flag is set */
    while (!(I2C1->SR1 & (SR1_SB))){}

    /* Transmit slave address + write */
    I2C1->DR = saddr << 1;

    /* wait until addr flag is set */
    while (!(I2C1->SR1 & (SR1_ADD ))){}

    /* clear addr flag */
    tmp = I2C1->SR2;

    /* send memory address */
    I2C1->DR = maddr;

    /* wait until transmitter empty */
    while (!(I2C1->SR1 & SR1_TXE)){}

    /* generate start */
        I2C1->CR1 |= I2C_START;

        /* wait until start flag is set */
        while (!(I2C1->SR1 & (SR1_SB))){}



        /* Transmit slave address + write */
        I2C1->DR = saddr << 1 | 1;
        /* wait until addr flag is set */
         while (!(I2C1->SR1 & (SR1_ADD ))){}

         I2C1->CR1 &=~ CR1_ACK;

         /* clear addr flag */
         tmp = I2C1->SR2;
// stop the i2c
         I2C1->CR1|=CR1_STOP ;

         /* wait until start flag is set */
              while (!(I2C1->SR1 & (RX_EN))){}
             //READ THE DATA FROM DATA REGISTER
              *data++ =I2C1->DR;

}



void I2C1_burstRead(char saddr, char maddr, int n, char* data) {

    volatile int tmp;

    /* Wait until bus not busy */
    while (I2C1->SR2 & (SR_REG)){}

    /* Generate start */
    I2C1->CR1 |= I2C_START;

    /* Wait until start flag is set */
    while (!(I2C1->SR1 & SR1_SB)){}

    /* Transmit slave address + write */
    I2C1->DR = saddr << 1;

    /* Wait until addr flag is set */
    while (!(I2C1->SR1 & SR1_ADD)){}

    /* Clear addr flag */
    tmp = I2C1->SR2;

    /* Wait until transmitter empty */
    while (!(I2C1->SR1 & SR1_TXE )){}

    /* Send memory address */
    I2C1->DR = maddr;

    /* Wait until transmitter empty */
    while (!(I2C1->SR1 & SR1_TXE)){}

    /* Generate restart */
    I2C1->CR1 |= I2C_START;
    /* Wait until start flag is set */
    while (!(I2C1->SR1 & SR1_SB)){}

    /* Transmit slave address + Read */
    I2C1->DR = saddr << 1 | 1;

    /* Wait until addr flag is set */
    while (!(I2C1->SR1 & (SR1_ADD))){}

    /* Clear addr flag */
    tmp = I2C1->SR2;

    /* Enable Acknowledge */
    I2C1->CR1 |= CR1_ACK;

    while(n > 0U)
    {
        /* if one byte */
        if(n == 1U)
        {
            /* Disable Acknowledge */
            I2C1->CR1 &= ~CR1_ACK;

            /* Generate Stop */
            I2C1->CR1 |= CR1_STOP;

            /* Wait for RXNE flag set */
            while (!(I2C1->SR1 & RX_EN)){}

            /* Read data from DR */
            *data++ = I2C1->DR;
            break;
        }
        else
        {
        	/* Wait for RXNE flag set */
        	            while (!(I2C1->SR1 & RX_EN)){}

        	            /* Read data from DR */
        	            (*data++) = I2C1->DR;
        	            n--;
        }
    }
}



void I2C1_burstWrite(char saddr, char maddr, int n, char* data) {

    volatile int tmp;

    /* Wait until bus not busy */
    while (I2C1->SR2 & (SR2_BUSY)){}

    /* Generate start */
    I2C1->CR1 |= I2C_START;

    /* Wait until start flag is set */
    while (!(I2C1->SR1 & (SR1_SB))){}

    /* Transmit slave address */
    I2C1->DR = saddr << 1;

    /* Wait until addr flag is set */
    while (!(I2C1->SR1 & (SR1_ADD))){}

    /* Clear addr flag */
    tmp = I2C1->SR2;

    /* Wait until data register empty */
    while (!(I2C1->SR1 & (SR1_TXE))){}

    /* Send memory address */
    I2C1->DR = maddr;
    for (int i = 0; i < n; i++) {

        /* Wait until data register empty */
        while (!(I2C1->SR1 & (SR1_TXE))){}

        /* Transmait memory address */
        I2C1->DR = *data++;
    }

    /* Wait until transfer finished */
    while (!(I2C1->SR1 & (SR1_BTF))){}

    /* Generate stop */
    I2C1->CR1 |= CR1_STOP;
    }
