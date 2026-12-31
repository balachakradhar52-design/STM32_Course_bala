#include <stm32f446xx.h>

void tim2_1hz_init(void)
{
    // Enable TIM2 peripheral clock
    RCC->APB1ENR |= (1U << 0);

    // Stop timer
    TIM2->CR1 &= ~(1U << 0);

    // Configure prescaler
    TIM2->PSC = 1600 - 1;

    // Configure auto-reload
    TIM2->ARR = 10000 - 1;

    // Generate update event
    TIM2->EGR = (1U << 0);


    // Enable timer
    TIM2->CR1 |= (1U << 0);
}

void tim2_1sec_delay(void)
{
	while(!(TIM2->SR & (1U<<0))){}//Wait for UIF value to set

	TIM2->SR &= ~(1U<<0);
}
