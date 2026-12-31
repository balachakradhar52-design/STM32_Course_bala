#include <stm32f446xx.h>

#define GPIOEN_RCC_CLOCK				(1U<<0)
#define USER_LED_ODR					(1U<<5)

int main()
{
	//Enable clock access to GPIOA
	RCC->AHB1ENR |= GPIOEN_RCC_CLOCK;

	//Set PA5 as output pin
	GPIOA->MODER |= (1U<<10); //Enable bit 10
	GPIOA->MODER &=~ (1U<<11); //Enable bit 11


	while(1)
	{
		//Set PA5 high
		//GPIOA_OD_R |= USER_LED_ODR;
		//Above line is for Setting the LED

		GPIOA->ODR ^= USER_LED_ODR;
		for(int i=0; i<1000000; i++)
		{}

	}

	return 0;
}
