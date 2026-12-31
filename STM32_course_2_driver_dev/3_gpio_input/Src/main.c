
#include <stm32f446xx.h>

#define GPIOEN_RCC_CLOCK_GPIOA  (1U << 0)
#define GPIOEN_RCC_CLOCK_GPIOC  (1U << 2)

#define USER_LED_ODR            (1U << 5)
#define USER_BUTTON             (1U << 13)

int main(void)
{
    // Enable clock access to GPIOA and GPIOC
    RCC->AHB1ENR |= GPIOEN_RCC_CLOCK_GPIOA;
    RCC->AHB1ENR |= GPIOEN_RCC_CLOCK_GPIOC;

    // Configure PC13 as input
    GPIOC->MODER &= ~(3U << 26);

    // Configure PA5 as output
    GPIOA->MODER &= ~(3U << 10);
    GPIOA->MODER |=  (1U << 10);

    while (1)
    {
        // Check whether button is pressed
        if (GPIOC->IDR & USER_BUTTON)
        {
            // LED ON
            GPIOA->ODR |= USER_LED_ODR;
        }
        else
        {
            // LED OFF
            GPIOA->ODR &= ~USER_LED_ODR;
        }
    }

    return 0;
}
