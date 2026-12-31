/*
 * exti.c
 *
 *  Created on: Dec 24, 2026
 *      Author: balac
 */


#include <exti.h>

void pc13_exti_init(void)
{
	//Enable clock access to PORTC
	RCC->AHB1ENR |= (1U<<3);

	//Enable clock access to SYSCFG
	RCC->APB2ENR |= (1U<<14);

	//Set PC13 as input pin
	GPIOC->MODER &= ~(3U<<26);

	//Clear port selection for EXTI13
	SYSCFG->EXTICR[3] &= ~(15U<<4);

	//set PortC for EXTI13
	SYSCFG->EXTICR[3] |= (1U<<5);

	//unmask EXTI13
	EXTI->IMR |= (1U<<13);

	//Select falling edge trigger
	EXTI->FTSR |= (1U<<13);

	//Enable EXTI13 in NVIC
	NVIC->ISER[1] |= (1U<<8);//Enable interrupt IRQ40
}
