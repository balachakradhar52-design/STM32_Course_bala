
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "uart.h"
#include "systick.h"

#include <stdio.h>

void SenderTask_1(void *pvParameters);
void SenderTask_2(void *pvParameters);
void RecieverTask(void *pvParameters);

TaskHandle_t sender_handle_1, sender_handle_2, reciever_handle;
QueueHandle_t yearQueue;
uint32_t value_recieved;

uint32_t send_data_profiler_1, send_data_profiler_2, recieve_data_profiler;

int main(void)
{
	uart_rx_tx_init();
	yearQueue = xQueueCreate(5, sizeof(uint32_t));
	xTaskCreate(SenderTask_1,
				"Sender Task 1",
				100,
				NULL,
				1,
				&sender_handle_1);

	xTaskCreate(SenderTask_2,
					"Sender Task 2",
					100,
					NULL,
					1,
					&sender_handle_2);

	xTaskCreate(RecieverTask,
				"Reciever Task",
				100,
				NULL,
				2,
				&reciever_handle);

	vTaskStartScheduler();

}

void SenderTask_1(void *pvParameters)
{
	uint32_t value_to_send= 65;
	BaseType_t send_status;

	while(1)
	{
		send_data_profiler_1++;
		send_status = xQueueSend(yearQueue,
									&value_to_send,
									0);
		if(send_status != pdPASS)
		{
			printf("Error: Data couldn't send \n\r");
		}

		vTaskDelay(pdMS_TO_TICKS(1000));
	}
}

void SenderTask_2(void *pvParameters)
{
	uint32_t value_to_send= 55;
	BaseType_t send_status;

	while(1)
	{
		send_data_profiler_2++;
		send_status = xQueueSend(yearQueue,
									&value_to_send,
									0);
		if(send_status != pdPASS)
		{
			printf("Error: Data couldn't send \n\r");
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
			printf("Value recieved is %d \n\r", value_recieved);
		}

		else
		{
			printf("Error!!, couldn't recieve \n\r");
		}
	}
}
