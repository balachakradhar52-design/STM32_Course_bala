#include <stdint.h>
#include <stm32f446xx.h>

#define UART_CLK_EN				(1U<<17)
#define GPIO_A_CLOCK_ENABLE 	(1U<<0)

#define SYS_FREQ				16000000
#define APB1_CLK				SYS_FREQ
#define SR_TX					(1U<<7)

void uart_tx_init(void);
uint16_t compute_uart_div(uint32_t Periphclk, uint32_t BaudRate);
void uart_set_baudrate(USART_TypeDef *USARTx,
					   uint32_t Periphclk,
					   uint32_t BaudRate);
void uart2_write(int ch);
void write_sentence(char sentence[30]);

int main(void)
{
	uart_tx_init();
	while(1)
	{
		write_sentence("Hii im Bala\r\n");
	}

    return 0;
}

void write_sentence(char sentence[30])
{
	unsigned int i=0;
	while(sentence[i] != '\0')
	{
		uart2_write(sentence[i]);
		i++;
	}

}

void uart_tx_init(void)
{
	/*************Configuring uart gpio pin ***************/

	//Enable clock to GPIOA
	RCC->AHB1ENR |= GPIO_A_CLOCK_ENABLE;

	//Set PA2 mode to Alternate function mode
	GPIOA->MODER |= (1U<<5);
	GPIOA->MODER &= ~(1U<<4);

	//Set PA2 Alternate function type
	GPIOA->AFR[0] &= ~(1U<<11);
	GPIOA->AFR[0] |=  (7U<<8);

	/***************** Configure UART module ************/
	//Enable clock access
	RCC->APB1ENR |= UART_CLK_EN;

	//set uart baudrate
	uart_set_baudrate(USART2, APB1_CLK, 115200U);

	//set transfer direction
	USART2->CR1|=(1U<<3); //Setting TE bit to 1

	//enable uart
	USART2->CR1|=(1U<<13);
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



