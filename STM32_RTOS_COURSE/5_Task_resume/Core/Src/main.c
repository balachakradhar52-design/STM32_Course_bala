#include <stdbool.h>

#include "main.h"
#include "FreeRTOS.h"
#include "task.h"

#include "uart.h"
#include "systick.h"

void vBlueLedControllerTask(void *pvParameters);
void vRedLedControllerTask(void *pvParameters);
void vGreenLedControllerTask(void *pvParameters);

uint32_t BLUE_PROFILER, RED_PROFILER, GREEN_PROFILER;
uint32_t suspend_counter;
TaskHandle_t red_led_handle;

bool suspend=false;
int main(void)
{
	uart_rx_tx_init();
	xTaskCreate(vBlueLedControllerTask,
				  "Blue Led Controller",
				  100,
				  NULL,
				  1,
				  NULL);

	xTaskCreate(vRedLedControllerTask,
					  "Red Led Controller",
					  100,
					  NULL,
					  1,
					  &red_led_handle);

	xTaskCreate(vGreenLedControllerTask,
						  "Green Led Controller",
						  100,
						  NULL,
						  1,
						  NULL);

	vTaskStartScheduler();

	  while (1)
	  {
		  write_sentence("Main \n\r");
	  }
}


void vBlueLedControllerTask(void *pvParameters)
{
	while(1)
	{
		BLUE_PROFILER++;
		if(suspend)
		{
			for(int i=0; i<7000000; i++){}
			suspend=false;
			vTaskResume(red_led_handle);
		}
	}

}

void vRedLedControllerTask(void *pvParameters)
{

	while(1)
	{
		for(int i=0; i<700000; i++){}
		suspend_counter++;
		if (suspend_counter>10)
		{
			suspend = true;
			suspend_counter=0;
			vTaskSuspend(NULL);
		}
		RED_PROFILER++;
	}

}

void vGreenLedControllerTask(void *pvParameters)
{
	while(1)
	{
		GREEN_PROFILER++;
	}

}
