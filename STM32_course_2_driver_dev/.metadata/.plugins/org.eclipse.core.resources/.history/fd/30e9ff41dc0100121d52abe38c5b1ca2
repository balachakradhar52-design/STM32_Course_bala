
#include <tim.h>

#define GPIOEN_RCC_CLOCK				(1U<<0)
#define USER_LED_ODR					(1U<<5)

int main(void)
{
	//Enable clock access to GPIOA
	RCC->AHB1ENR |= GPIOEN_RCC_CLOCK;

	//Set PA5 as output pin
	GPIOA->MODER |= (1U<<10); //Enable bit 10
	GPIOA->MODER &=~ (1U<<11); //Enable bit 11

	tim2_1hz_init();

	while(1)
	{
		tim2_1sec_delay();
		GPIOA->ODR ^= USER_LED_ODR; //This will blink the led with 1sec on and 1sec off

	}
    return 0;
}
