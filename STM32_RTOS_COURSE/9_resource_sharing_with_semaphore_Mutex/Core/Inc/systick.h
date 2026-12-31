/*
 * systick.h
 *
 *  Created on: Dec 24, 2026
 *      Author: balac
 */

#ifndef SYSTICK_H_
#define SYSTICK_H_

#include <stm32f446xx.h>
void systick_delay_ms(int delay);
void systick_interrupt_1hz_init(void);

#endif /* SYSTICK_H_ */
