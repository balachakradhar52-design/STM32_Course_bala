
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"

#include "uart.h"
#include "systick.h"

void vBlueLedControllerTask(void *pvParameters);
void vRedLedControllerTask(void *pvParameters);
void vGreenLedControllerTask(void *pvParameters);

uint32_t BLUE_PROFILER, RED_PROFILER, GREEN_PROFILER;

TaskHandle_t green_led_task_handle, blue_led_task_handle;
BaseType_t green_priority;

int main(void)
{
	uart_rx_tx_init();
	xTaskCreate(vBlueLedControllerTask,
				  "Blue Led Controller",
				  100,
				  NULL,
				  1,
				  &blue_led_task_handle);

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
						  &green_led_task_handle);

	vTaskStartScheduler();

}


void vBlueLedControllerTask(void *pvParameters)
{
	while(1)
	{
		green_priority = uxTaskPriorityGet(green_led_task_handle);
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
	int i=0;
	for(i=0; i<7000000; i++){}
	while(1)
	{
		GREEN_PROFILER++;

		vTaskPrioritySet(green_led_task_handle, 3);
		vTaskPrioritySet(blue_led_task_handle, 3);
	}

}
