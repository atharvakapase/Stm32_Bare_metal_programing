/*
 * interrupt.h
 *
 *  Created on: Feb 9, 2026
 *      Author: user
 */

#ifndef INTERRUPT_H_
#define INTERRUPT_H_

#include "stm32f4xx.h"
#define LINE13 (1U<<13)
void pc13_exti_init(void);
#endif /* INTERRUPT_H_ */

