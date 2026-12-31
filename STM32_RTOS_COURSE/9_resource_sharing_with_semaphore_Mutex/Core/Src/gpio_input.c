#include "gpio_input.h"

#define GPIOEN_RCC_CLOCK_GPIOA  (1U << 0)
#define GPIOEN_RCC_CLOCK_GPIOC  (1U << 2)

#define USER_LED_ODR            (1U << 5)
#define USER_BUTTON             (1U << 13)

void gpio_input_button_init(void)
{
	// Enable clock access to GPIOA and GPIOC
	RCC->AHB1ENR |= GPIOEN_RCC_CLOCK_GPIOA;
	RCC->AHB1ENR |= GPIOEN_RCC_CLOCK_GPIOC;

	// Configure PC13 as input
	GPIOC->MODER &= ~(3U << 26);

	// Configure PA5 as output
	GPIOA->MODER &= ~(3U << 10);
	GPIOA->MODER |=  (1U << 10);

}

uint32_t check_button_pressed_and_control_led(void)
{
	// Check whether button is pressed
	if (GPIOC->IDR & USER_BUTTON)
	{
		// LED ON
		GPIOA->ODR |= USER_LED_ODR;
		return 1;
	}
	else
	{
		// LED OFF
		GPIOA->ODR &= ~USER_LED_ODR;
		return 0;
	}
}
