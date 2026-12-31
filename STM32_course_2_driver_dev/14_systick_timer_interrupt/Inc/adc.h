/*
 * adc.h
 *
 *  Created on: Dec 23, 2026
 *      Author: balac
 */

#ifndef ADC_H_
#define ADC_H_

#include <stm32f446xx.h>
#include <stdint.h>

void adc_init(void);
uint32_t adc_get_data(void);
void start_conversion(void);


#endif /* ADC_H_ */
