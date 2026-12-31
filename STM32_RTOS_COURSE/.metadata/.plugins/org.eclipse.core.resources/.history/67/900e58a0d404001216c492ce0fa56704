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

SemaphoreHandle_t semaphore_mutex;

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

	semaphore_mutex = xSemaphoreCreateMutex();

	vTaskStartScheduler();

}


void vAnalogInputTask(void *pvParameters)
{
	adc_init();
	start_conversion();

	while(1)
	{
		Analog_PROFILER++;
		analog_input = adc_get_data();

		if(xSemaphoreTake(semaphore_mutex, delay_ticks) == pdTRUE)
		{
			printf("Analog Input is - %lu\n\r", analog_input);
			xSemaphoreGive(semaphore_mutex);
		}
		vTaskDelay(pdMS_TO_TICKS(100));

	}

}

void vDigitalInputTask(void *pvParameters)
{
	gpio_input_button_init();
	while(1)
	{
		Digital_PROFILER++;
		btn_state = check_button_pressed_and_control_led();

		if(xSemaphoreTake(semaphore_mutex, delay_ticks) == pdTRUE)
		{
			printf("Digital Input is - %lu\n\r", btn_state);
			xSemaphoreGive(semaphore_mutex);
		}
		vTaskDelay(pdMS_TO_TICKS(100));

	}

}

