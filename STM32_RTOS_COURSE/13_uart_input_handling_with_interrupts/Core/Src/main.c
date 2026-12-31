
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "uart.h"
#include "systick.h"

#include <stdio.h>

void SenderTask(void *pvParameters);
void RecieverTask(void *pvParameters);
void USART2_IRQHandler(void);

TaskHandle_t reciever_handle;
QueueHandle_t yearQueue;
uint32_t value_recieved;
uint32_t value_to_send;

uint32_t recieve_data_profiler;

int main(void)
{
	uart_rx_tx_init();
	USART2->CR1|=(1U<<5);//Enable RX interrupt

	NVIC->ISER[1] |= (1U<<6); //Enable USART2 interrupt 38 in NVIC ISER

	NVIC->IP[38] = (5U << 4);

	yearQueue = xQueueCreate(5, sizeof(uint32_t));

	xTaskCreate(RecieverTask,
				"Reciever Task",
				100,
				NULL,
				1,
				&reciever_handle);

	vTaskStartScheduler();

}

void USART2_IRQHandler(void)
{
	BaseType_t send_status, higher_priority_task_woken=pdFALSE;


	value_to_send = USART2->DR;

	send_status = xQueueSendFromISR(yearQueue,
							 &value_to_send,
							 &higher_priority_task_woken);

	if(send_status != pdPASS)
	{
		printf("Error: Data couldn't send \r\n");
	}
	else
	{
		printf("Data sent successfully \r\n");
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
