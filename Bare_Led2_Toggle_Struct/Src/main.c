#include <stdint.h>

// where is the LED connected
// Port: GPIOA
// Pin : PA5

#define PERIPH_BASE  (0x40000000UL)
#define AHB1OFFSET   (0x00020000UL)
#define AHB1BASE     (PERIPH_BASE + AHB1OFFSET)

#define GPIOAOFFSET  (0x0000UL)
#define GPIOBASE     (AHB1BASE + GPIOAOFFSET)

#define RCCOFFSET    (0x3800UL)
#define RCCBASE      (AHB1BASE + RCCOFFSET)

#define GPIOAEN_R    (1U<<0)   // enable GPIOA clock
#define PIN5         (1U<<5)
#define LED_PIN      PIN5

typedef struct
{
    volatile uint32_t DUMMY[12];
    volatile uint32_t AHB1ENR;

} RCC_TypeDef;

typedef struct
{
    volatile uint32_t MODER;
    volatile uint32_t DUMMY[4];
    volatile uint32_t ODR;

} GPIO_TypeDef;

#define RCC   ((RCC_TypeDef*) RCCBASE)
#define GPIOA ((GPIO_TypeDef*) GPIOBASE)

int main(void)
{
    // enable clock access to GPIOA
    RCC->AHB1ENR |= GPIOAEN_R;

    // set PA5 as output pin (MODER bits 11:10 = 01)
    GPIOA->MODER |= (1U<<10);
    GPIOA->MODER &= ~(1U<<11);

    while(1)
    {
        // toggle PA5 LED pin
        GPIOA->ODR ^= LED_PIN;

        // software delay
        for(int i = 0; i < 100000; i++);
    }
}
