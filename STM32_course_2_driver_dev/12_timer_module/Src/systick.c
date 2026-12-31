#include <systick.h>

#define SYSTICK_LOAD_VAL			16000 //with this we achieve 1ms of delay
#define CNTR_ENABLE					(1U<<0)
#define CNTR_CLK_SOURCE				(1U<<2)
#define CNTR_COUNT_FLAG				(1U<<16)

void systick_delay_ms(int delay)
{
	//Reload with number of cycles in a milli sec
	SysTick->LOAD = SYSTICK_LOAD_VAL;

	//clear the current value register
	SysTick->VAL = 0;

	//select the internal clock source and enable timer
	SysTick->CTRL |= (CNTR_ENABLE);
	SysTick->CTRL |= (CNTR_CLK_SOURCE);
	SysTick->CTRL |= (CNTR_COUNT_FLAG);


	for(int i=0; i<delay; i++)
	{
		while(!(SysTick->CTRL & CNTR_COUNT_FLAG)) {}
	}

	SysTick->CTRL = 0;

}
