#ifndef ADC_H_
#define ADC_H_

#include <stdint.h>

#define EOCIE (1U<<5)

void pa_1_adc_init(void);
void pa_1_adc_interruptinit(void);
void start_conversion(void);
uint32_t adc_read(void);

#endif
