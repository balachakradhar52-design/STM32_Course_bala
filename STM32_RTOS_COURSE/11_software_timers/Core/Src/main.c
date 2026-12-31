#include "stdio.h"

#include "main.h"
#include "FreeRTOS.h"
#include "timers.h"

#include "uart.h"

TimerHandle_t auto_reload_handle, one_shot_timer_handle;
TickType_t auto_reload_period = pdMS_TO_TICKS(5000);
TickType_t one_shot_period = pdMS_TO_TICKS(1000);

void one_shot_timer_callback(TimerHandle_t xTimer);
void auto_reload_timer_callback(TimerHandle_t xTimer);

TickType_t current_tick_one_shot, current_tick_reload;

int main(void)
{
	uart_rx_tx_init();

	auto_reload_handle = xTimerCreate("Auto reload timer",
									  auto_reload_period,
									  pdTRUE,
									  0,
									  auto_reload_timer_callback);


	one_shot_timer_handle = xTimerCreate("one shot timer",
										  one_shot_period,
										  pdFALSE,
										  0,
										  one_shot_timer_callback);

	xTimerStart(auto_reload_handle, 0);
	xTimerStart(one_shot_timer_handle, 0);

	vTaskStartScheduler();


}

void one_shot_timer_callback(TimerHandle_t xTimer)
{

	current_tick_one_shot = xTaskGetTickCount();
	printf("One-shot timer tick count - %d \n\r", current_tick_one_shot);
}

void auto_reload_timer_callback(TimerHandle_t xTimer)
{
	current_tick_reload = xTaskGetTickCount();
	printf("Auto Reload timer tick count - %d \n\r", current_tick_reload);

	if(current_tick_reload > 30000)
	{
		xTimerStop(auto_reload_handle, 0);//stops the timer after 30sec
	}
}

