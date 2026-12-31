
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "uart.h"
#include "systick.h"

#include <stdio.h>

void SenderTask(void *pvParameters);
void RecieverTask(void *pvParameters);

TaskHandle_t sender_handle, reciever_handle;
QueueHandle_t yearQueue;
uint32_t value_recieved;
uint32_t value_to_send;

uint32_t send_data_profiler, recieve_data_profiler;

int main(void)
{
	uart_rx_tx_init();
	yearQueue = xQueueCreate(5, sizeof(uint32_t));
	xTaskCreate(SenderTask,
				"Sender Task",
				100,
				NULL,
				1,
				&sender_handle);

	xTaskCreate(RecieverTask,
				"Reciever Task",
				100,
				NULL,
				1,
				&reciever_handle);

	vTaskStartScheduler();

}

void SenderTask(void *pvParameters)
{
	BaseType_t send_status;

	while(1)
	{
		printf("Enter an integer in UART \r\n");
		value_to_send = uart2_read_integer();
		//value_to_send=65;
		send_data_profiler++;
		send_status = xQueueSend(yearQueue,
									&value_to_send,
									0);
		if(send_status != pdPASS)
		{
			printf("Error: Data couldn't send \r\n");
		}

		vTaskDelay(pdMS_TO_TICKS(1000));
	}
}

void RecieverTask(void *pvParameters)
{
	BaseType_t recieve_status;
	while(1)
	{
		recieve_data_profiler++;
		recieve_status = xQueueReceive(yearQueue, &value_recieved, portMAX_DELAY);

		if(recieve_status == pdPASS)
		{
			printf("Value recieved is %d \r\n", value_recieved);
		}

		else
		{
			printf("Error!!, couldn't recieve \r\n");
		}
	}
}
