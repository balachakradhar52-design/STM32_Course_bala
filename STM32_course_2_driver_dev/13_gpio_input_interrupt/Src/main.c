
#include <exti.h>

#define GPIOEN_RCC_CLOCK				(1U<<0)
#define USER_LED_ODR					(1U<<5)

int main(void)
{
	//Enable clock access to GPIOA
	RCC->AHB1ENR |= GPIOEN_RCC_CLOCK;

	//Set PA5 as output pin
	GPIOA->MODER |= (1U<<10); //Enable bit 10
	GPIOA->MODER &=~ (1U<<11); //Enable bit 11

	pc13_exti_init();

	while(1)
	{


	}
    return 0;
}

void EXTI15_10_IRQHandler(void)
{
	if(((EXTI->PR) & (1U<<13)) != 0)
	{
		//Clear PR flag
		EXTI->PR |= (1U<<13);
		GPIOA->ODR ^= USER_LED_ODR;
	}

}
