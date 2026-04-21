/*
 * systick.h
 *
 *  Created on: Jan 12, 2026
 *      Author: user
 */

#ifndef SYSTICK_H_
#define SYSTICK_H_
void systickDelayMs(int n);
#define    CTRL_TICKINT   (1U<<1)
void systick_1hz_inteerupt(void);
#endif /* SYSTICK_H_ */
