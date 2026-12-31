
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
			vTaskSuspend(red_led_handle);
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
