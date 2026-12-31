#include "uart.h"


#define UART_CLK_EN				(1U<<17)
#define GPIO_A_CLOCK_ENABLE 	(1U<<0)

#define SYS_FREQ				16000000
#define APB1_CLK				SYS_FREQ
#define SR_TX					(1U<<7)

uint16_t compute_uart_div(uint32_t Periphclk, uint32_t BaudRate);
void uart_set_baudrate(USART_TypeDef *USARTx,
					   uint32_t Periphclk,
					   uint32_t BaudRate);
void uart2_write(int ch);
void write_sentence(char sentence[30]);

void write_sentence(char sentence[30])
{
	unsigned int i=0;
	while(sentence[i] != '\0')
	{
		uart2_write(sentence[i]);
		i++;
	}

}

void uart_rx_tx_init(void)
{
	/*************Configuring uart gpio pin ***************/

	//Enable clock to GPIOA
	RCC->AHB1ENR |= GPIO_A_CLOCK_ENABLE;

	//Set PA2 mode to Alternate function mode
	GPIOA->MODER |= (1U<<5);
	GPIOA->MODER &= ~(1U<<4);

	//Set PA3 mode to Alternate function mode
	GPIOA->MODER |= (1U<<7);
	GPIOA->MODER &= ~(1U<<6);

	//Set PA2 Alternate function type
	GPIOA->AFR[0] &= ~(1U<<11);
	GPIOA->AFR[0] |=  (7U<<8);

	//Set PA3 Alternate function type
	GPIOA->AFR[0] &= ~(1U<<15);
	GPIOA->AFR[0] |=  (7U<<12);

	/***************** Configure UART module ************/
	//Enable clock access
	RCC->APB1ENR |= UART_CLK_EN;

	//set uart baudrate of TX
	uart_set_baudrate(USART2, APB1_CLK, 115200U);

	//set transfer direction as TX
	USART2->CR1|=(1U<<3); //Setting TE bit to 1
	//set transfer direction as RX
	USART2->CR1|=(1U<<2); //Setting TE bit to 1

	//enable uart
	USART2->CR1|=(1U<<13);
}

char uart2_read(void)
{
	while(!(USART2->SR & (1U<<5)))
	{
		//wait for rx data register to be non empty
	}

	return USART2->DR;
}


void uart2_write(int ch)
{
	//Wait for transmit data register to be empty
	while (!(USART2->SR & SR_TX))
	{
		//wait
	}

	//Transmit the data
	USART2->DR = (ch & 0xFF); //Transmit only 8bits
}


void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t Periphclk, uint32_t BaudRate)
{
	USARTx->BRR= compute_uart_div(Periphclk, BaudRate);
}

uint16_t compute_uart_div(uint32_t Periphclk, uint32_t BaudRate)
{
	return (uint16_t)((Periphclk + (BaudRate / 2U)) / BaudRate);
}

int __io_putchar(int ch)
{
    uart2_write(ch);
    return ch;
}

uint32_t uart2_read_integer(void)
{
    char ch;
    uint32_t number = 0;

    ch = uart2_read();

    // Read digits until Enter is pressed
    while(ch != '\r' && ch != '\n')
    {
        if(ch >= '0' && ch <= '9')
        {
            number = (number * 10) + (ch - '0');
        }

        ch = uart2_read();
    }

    return number;
}


