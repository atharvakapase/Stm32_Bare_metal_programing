/*
 * ADC.h
 *
 *  Created on: Jan 7, 2026
 *      Author: user
 */
#include <stdint.h>
#ifndef ADC_H_
#define ADC_H_
void pa_1_adc_init (void);
uint32_t adc_read(void);
void start_conversion (void);



#endif /* ADC_H_ */
