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
void usart_tx_dma_str6_channel4 (uint32_t scr ,uint32_t des ,uint32_t len);
#define HISR_TCIF6  (1U<<21)
#define HIFRC_CTCIF6  (1U<<21)
void usart2_rxtx_init_funct(void);


#endif /* USART_H_ */
