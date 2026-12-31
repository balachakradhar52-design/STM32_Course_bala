//where is the led connected on board

//Port:  ? ans-A

//Pin ? ans-5 Got both infos from User LD2

#define PERIPH_BASE 		0x40000000UL
#define AHB1PERIPH_BASE		0x40020000UL
#define AHB1_RCC_BASE 		0x40023800UL
#define GPIOA_BASE			AHB1PERIPH_BASE

#define RCC_AHBEN_R_OFFSET	0x30UL
#define RCC_AHBEN_R 		(*(volatile unsigned int*)(AHB1_RCC_BASE + RCC_AHBEN_R_OFFSET))

#define GPIOA_MODE_R_OFFSET	0x0UL
#define GPIOA_MODE_R		(*(volatile unsigned int*)(GPIOA_BASE + GPIOA_MODE_R_OFFSET))

#define GPIOA_OD_R_OFFSET	0x14UL
#define GPIOA_OD_R			(*(volatile unsigned int*)(GPIOA_BASE + GPIOA_OD_R_OFFSET))

#define GPIOEN_RCC_CLOCK				(1U<<0)
#define USER_LED_ODR					(1U<<5)


int main()
{
	//Enable clock access to GPIOA
	RCC_AHBEN_R |= GPIOEN_RCC_CLOCK;

	//Set PA5 as output pin
	GPIOA_MODE_R |= (1U<<10); //Enable bit 10
	GPIOA_MODE_R &=~ (1U<<11); //Enable bit 11


	while(1)
	{
		//Set PA5 high
		//GPIOA_OD_R |= USER_LED_ODR;
		//Above line is for Setting the LED

		GPIOA_OD_R ^= USER_LED_ODR;
		for(int i=0; i<1000000; i++)
		{}



	}

	return 0;
}





