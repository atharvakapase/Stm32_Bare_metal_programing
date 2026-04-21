/*
 * usart.h
 *
 *  Created on: Jan 1, 2026
 *      Author: user
 */

#ifndef USART_H_
#define USART_H_
#include "stm32f4xx.h"
#include <stdint.h>

void Usart2_Init_Funct(void);
char usart_read(void);
void usart2_rx_initinterrupt_funct(void);
#define SR_rXNE  (1U<<5)

void usart2_rxtx_init_funct(void);


#endif /* USART_H_ */
