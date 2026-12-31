
#include "main.h"
#include "FreeRTOS.h"
#include "semphr.h"

#include "uart.h"
#include "systick.h"

void vBlueLedControllerTask(void *pvParameters);
void vRedLedControllerTask(void *pvParameters);
void vGreenLedControllerTask(void *pvParameters);

uint32_t BLUE_PROFILER, RED_PROFILER, GREEN_PROFILER;

SemaphoreHandle_t semaphore_binary_1;

TickType_t delay_ticks=0;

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

	semaphore_binary_1 = xSemaphoreCreateBinary();

	vTaskStartScheduler();

}


void vBlueLedControllerTask(void *pvParameters)
{
	xSemaphoreGive(semaphore_binary_1);
	//comment this if u want to see the difference between 0 ticks and pdMAXDELAY.

	while(1)
	{
		xSemaphoreTake(semaphore_binary_1, delay_ticks);

		BLUE_PROFILER++;

		xSemaphoreGive(semaphore_binary_1);
	}

}

void vRedLedControllerTask(void *pvParameters)
{
	while(1)
	{
		xSemaphoreTake(semaphore_binary_1, delay_ticks);

		RED_PROFILER++;

		xSemaphoreGive(semaphore_binary_1);
	}

}

void vGreenLedControllerTask(void *pvParameters)
{
	while(1)
	{
		xSemaphoreTake(semaphore_binary_1, delay_ticks);

		GREEN_PROFILER++;

		xSemaphoreGive(semaphore_binary_1);
	}

}
