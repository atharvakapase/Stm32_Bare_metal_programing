#include "stm32f10x.h"

volatile uint8_t step = 0;

void delay(uint32_t d){
    for(uint32_t i=0;i<d;i++);
}

void gpio_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN;

    // Phase outputs
    GPIOA->CRH = 0x33333333;   // PA8-PA15 outputs

    // Comparator inputs
    GPIOB->CRL &= ~(0xFF << 0);  // PB0, PB1 input
    GPIOB->CRH &= ~(0xF << 8);   // PB10 input
}

void pwm_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;

    TIM1->PSC = 0;
    TIM1->ARR = 720;      // PWM frequency ~20kHz
    TIM1->CCR1 = 360;     // 50% duty

    TIM1->CCMR1 |= (6 << 4);   // PWM mode
    TIM1->CCER |= TIM_CCER_CC1E;

    TIM1->BDTR |= TIM_BDTR_MOE;   // enable outputs
    TIM1->CR1 |= TIM_CR1_CEN;
}

void all_off()
{
    GPIOA->BSRR = (1<<9)|(1<<11)|(1<<15); // lows off
    GPIOA->BSRR = (1<<(8+16))|(1<<(10+16))|(1<<(12+16)); // highs off
}

void commutate(uint8_t s)
{
    all_off();

    switch(s)
    {
        case 0: // A+ B-
            GPIOA->BSRR = (1<<8);
            GPIOA->BSRR = (1<<(9+16));
            break;

        case 1: // A+ C-
            GPIOA->BSRR = (1<<8);
            GPIOA->BSRR = (1<<(15+16));
            break;

        case 2: // B+ C-
            GPIOA->BSRR = (1<<10);
            GPIOA->BSRR = (1<<(15+16));
            break;

        case 3: // B+ A-
            GPIOA->BSRR = (1<<10);
            GPIOA->BSRR = (1<<(9+16));
            break;

        case 4: // C+ A-
            GPIOA->BSRR = (1<<12);
            GPIOA->BSRR = (1<<(9+16));
            break;

        case 5: // C+ B-
            GPIOA->BSRR = (1<<12);
            GPIOA->BSRR = (1<<(11+16));
            break;
    }
}

uint8_t read_zero_cross()
{
    if(GPIOB->IDR & (1<<0)) return 1;
    if(GPIOB->IDR & (1<<1)) return 1;
    if(GPIOB->IDR & (1<<10)) return 1;
    return 0;
}

void startup_sequence()
{
    for(int i=0;i<50;i++)
    {
        commutate(step);
        delay(30000);
        step++;
        if(step>5) step=0;
    }
}

int main(void)
{
    gpio_init();
    pwm_init();

    startup_sequence();   // start motor open-loop

    while(1)
    {
        if(read_zero_cross())
        {
            step++;
            if(step>5) step=0;
            commutate(step);
        }
    }
}

