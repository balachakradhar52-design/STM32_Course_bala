
#include "main.h"
#include "FreeRTOS.h"

#include "uart.h"
#include "systick.h"

void vBlueLedControllerTask(void *pvParameters);
void vRedLedControllerTask(void *pvParameters);
void vGreenLedControllerTask(void *pvParameters);

uint32_t BLUE_PROFILER, RED_PROFILER, GREEN_PROFILER;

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
					  NULL);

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
