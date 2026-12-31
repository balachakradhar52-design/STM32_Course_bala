#include "uart.h"

#define GPIOEN_RCC_CLOCK				(1U<<0)
#define USER_LED_ODR					(1U<<5)

int main(void)
{
	//Enable clock access to GPIOA
	RCC->AHB1ENR |= GPIOEN_RCC_CLOCK;

	//Set PA5 as output pin
	GPIOA->MODER |= (1U<<10); //Enable bit 10
	GPIOA->MODER &=~ (1U<<11); //Enable bit 11

	char key;
	uart_rx_tx_init();
	while(1)
	{
		key = uart2_read();
		if(key=='1')
		{
			GPIOA->ODR |= USER_LED_ODR;
		}
		else
		{
			GPIOA->ODR &= ~USER_LED_ODR;
		}
	}

    return 0;
}
