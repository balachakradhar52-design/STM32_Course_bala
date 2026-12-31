/*
 * adc.c
 *
 *  Created on: Dec 23, 2026
 *      Author: balac
 */

#include "adc.h"

#define ADC1_RCC_EN				(1U<<8)
#define GPIOA_RCC_EN			(1U<<0)


void adc_init(void)
{
	/******** Configure ADC GPIO pin **********/
	/*Enable clock access to GPIOA*/
	RCC->AHB1ENR |= GPIOA_RCC_EN;
	//Set GPIOA pin 4 as analog mode
	GPIOA->MODER |= (3U<<8);

	/********** Configure the ADC Module ********/
	//Enable clock for ADC3
	RCC->APB2ENR |= ADC1_RCC_EN;

	//Set ADC commom parameters - clk, src and prescalar
	ADC123_COMMON->CCR  &= ~(3U<<16);

	//Set ADC External Trigger Enable ENE, which means the ADC trigger is done by software here
	ADC1->CR2 &= ~(3U<<28); //This is the default option and should work even if it is commented

	//Set conversion to continous or single
	ADC1->CR2 |= (1U<<1); //continous conversion

	//set sequence length
	ADC1->SQR1 &= ~(15U<<20);

	//set the sequence order
	ADC1->SQR3 &= ~(3U<<0);
	ADC1->SQR3 |= (1U<<2);
	ADC1->SQR3 &= ~(3U<<3);

	//Enable ADC Module
	ADC1->CR2 |= (1U<<0);

}

uint32_t adc_get_data(void)
{
	//Read converted data
	return (ADC1->DR);
}


void start_conversion(void)
{
	ADC1->CR2 |= (1U<<30);
}
