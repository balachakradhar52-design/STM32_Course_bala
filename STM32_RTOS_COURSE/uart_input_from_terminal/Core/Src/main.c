
#include "main.h"
#include "FreeRTOS.h"

#include "uart.h"

#include <stdio.h>

int recieved_ip;

void main(void)
{
	uart_rx_tx_init();

	while(1)
	{
	recieved_ip = uart2_read_integer();
	printf("You Entered %d \r\n", recieved_ip);
	}

}

