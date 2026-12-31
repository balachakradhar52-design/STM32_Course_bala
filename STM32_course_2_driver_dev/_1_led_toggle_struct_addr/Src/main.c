//where is the led connected on board

//Port:  ? ans-A

//Pin ? ans-5 Got both infos from User LD2


#include <stdint.h>

#define PERIPH_BASE 		0x40000000UL
#define AHB1PERIPH_BASE		0x40020000UL
#define AHB1_RCC_BASE 		0x40023800UL
#define GPIOA_BASE			AHB1PERIPH_BASE

#define GPIOEN_RCC_CLOCK				(1U<<0)
#define USER_LED_ODR					(1U<<5)

//Below is the original structure, but here just to toggle led we require only mode and odr register.
//Hence we can delete others, but to maintain the offsets of the elements in the structure to the original offsets
//we will add dummy data so that the offsets are matching
/*
typedef struct
{
    volatile uint32_t MODER;      // 0x00 - GPIO port mode register (Input, Output, Alternate Function, Analog)
    volatile uint32_t OTYPER;     // 0x04 - GPIO output type register (Push-Pull or Open-Drain)
    volatile uint32_t OSPEEDR;    // 0x08 - GPIO output speed register (Low, Medium, High, Very High)
    volatile uint32_t PUPDR;      // 0x0C - GPIO pull-up/pull-down register
    volatile uint32_t IDR;        // 0x10 - GPIO input data register (Reads pin logic levels)
    volatile uint32_t ODR;        // 0x14 - GPIO output data register (Reads/Writes output pin states)
    volatile uint32_t BSRR;       // 0x18 - GPIO bit set/reset register (Atomic set/reset of output pins)
    volatile uint32_t LCKR;       // 0x1C - GPIO configuration lock register (Locks pin configurations)
    volatile uint32_t AFR[2];     // 0x20, 0x24 - Alternate function registers (Selects peripheral functions for pins)

} GPIO_TypeDef;
*/

typedef struct
{
    volatile uint32_t MODER;      // 0x00 - GPIO port mode register (Input, Output, Alternate Function, Analog)
    volatile uint32_t dummy[4];     // dummy data
    volatile uint32_t ODR;        // 0x14 - GPIO output data register (Reads/Writes output pin states)
} GPIO_TypeDef;



//similarily for RCC also

/*
typedef struct
{
    volatile uint32_t CR;            // 0x00 - Clock control register (HSI, HSE, PLL enable/status)
    volatile uint32_t PLLCFGR;       // 0x04 - PLL configuration register (PLL clock source and dividers)
    volatile uint32_t CFGR;          // 0x08 - Clock configuration register (System clock source and prescalers)
    volatile uint32_t CIR;           // 0x0C - Clock interrupt register (Clock ready interrupt flags)
    volatile uint32_t AHB1RSTR;      // 0x10 - AHB1 peripheral reset register
    volatile uint32_t AHB2RSTR;      // 0x14 - AHB2 peripheral reset register
    volatile uint32_t AHB3RSTR;      // 0x18 - AHB3 peripheral reset register
    uint32_t RESERVED0;              // 0x1C - Reserved
    volatile uint32_t APB1RSTR;      // 0x20 - APB1 peripheral reset register
    volatile uint32_t APB2RSTR;      // 0x24 - APB2 peripheral reset register
    uint32_t RESERVED1[2];           // 0x28 - 0x2C - Reserved
    volatile uint32_t AHB1ENR;       // 0x30 - AHB1 peripheral clock enable register
    volatile uint32_t AHB2ENR;       // 0x34 - AHB2 peripheral clock enable register
    volatile uint32_t AHB3ENR;       // 0x38 - AHB3 peripheral clock enable register
    uint32_t RESERVED2;              // 0x3C - Reserved
    volatile uint32_t APB1ENR;       // 0x40 - APB1 peripheral clock enable register
    volatile uint32_t APB2ENR;       // 0x44 - APB2 peripheral clock enable register
    uint32_t RESERVED3[2];           // 0x48 - 0x4C - Reserved
    volatile uint32_t AHB1LPENR;     // 0x50 - AHB1 low-power mode clock enable register
    volatile uint32_t AHB2LPENR;     // 0x54 - AHB2 low-power mode clock enable register
    volatile uint32_t AHB3LPENR;     // 0x58 - AHB3 low-power mode clock enable register
    uint32_t RESERVED4;              // 0x5C - Reserved
    volatile uint32_t APB1LPENR;     // 0x60 - APB1 low-power mode clock enable register
    volatile uint32_t APB2LPENR;     // 0x64 - APB2 low-power mode clock enable register
    uint32_t RESERVED5[2];           // 0x68 - 0x6C - Reserved
    volatile uint32_t BDCR;          // 0x70 - Backup domain control register
    volatile uint32_t CSR;           // 0x74 - Clock control and status register
    uint32_t RESERVED6[2];           // 0x78 - 0x7C - Reserved
    volatile uint32_t SSCGR;         // 0x80 - Spread spectrum clock generation register
    volatile uint32_t PLLI2SCFGR;    // 0x84 - PLLI2S configuration register
    volatile uint32_t PLLSAICFGR;    // 0x88 - PLLSAI configuration register
    volatile uint32_t DCKCFGR;       // 0x8C - Dedicated clocks configuration register
    volatile uint32_t CKGATENR;      // 0x90 - Clocks gated enable register
    volatile uint32_t DCKCFGR2;      // 0x94 - Dedicated clocks configuration register 2

} RCC_TypeDef;
*/

typedef struct
{
    volatile uint32_t dummy_data[12]; //dummy data
    volatile uint32_t AHB1ENR;       // 0x30 - AHB1 peripheral clock enable register

} RCC_TypeDef;

#define GPIOA 		((GPIO_TypeDef *)GPIOA_BASE)
#define RCC			((RCC_TypeDef *)AHB1_RCC_BASE)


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





