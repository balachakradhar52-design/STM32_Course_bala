#include "stdio.h"

#include "main.h"
#include "FreeRTOS.h"
#include "semphr.h"

#include "uart.h"
#include "adc.h"
#include "gpio_input.h"

void vAnalogInputTask(void *pvParameters);
void vDigitalInputTask(void *pvParameters);

uint32_t Analog_PROFILER, Digital_PROFILER;
uint32_t analog_input, btn_state;

SemaphoreHandle_t semaphore_binary;

TickType_t delay_ticks=5;

int main(void)
{
	uart_rx_tx_init();
	xTaskCreate(vAnalogInputTask,
				  "Analog Input Task",
				  100,
				  NULL,
				  1,
				  NULL);

	xTaskCreate(vDigitalInputTask,
					  "Digital Input Task",
					  100,
					  NULL,
					  1,
					  NULL);

	semaphore_binary = xSemaphoreCreateBinary();

	vTaskStartScheduler();

}


void vAnalogInputTask(void *pvParameters)
{
	xSemaphoreGive(semaphore_binary);

	adc_init();
	start_conversion();

	while(1)
	{
		if(xSemaphoreTake(semaphore_binary, delay_ticks) == pdTRUE)
		{
			Analog_PROFILER++;
			analog_input = adc_get_data();

			printf("Analog Input is - %lu\n\r", analog_input);
			xSemaphoreGive(semaphore_binary);
		}

		vTaskDelay(pdMS_TO_TICKS(100));

	}

}

void vDigitalInputTask(void *pvParameters)
{
	gpio_input_button_init();
	while(1)
	{
		if(xSemaphoreTake(semaphore_binary, delay_ticks) == pdTRUE)
		{
			Digital_PROFILER++;
			btn_state = check_button_pressed_and_control_led();

			printf("Digital Input is - %lu\n\r", btn_state);
			xSemaphoreGive(semaphore_binary);
		}

		vTaskDelay(pdMS_TO_TICKS(100));

	}

}

