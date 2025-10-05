/*
 * uart.c
 *
 *  Created on: Oct 1, 2025
 *      Author: sunbeam
 */




#include "uart.h"

void UartInit(uint32_t baud) {


	//RX=PC10
	//TX=PA2
	/* GPIO config */
	// enable gpio clock
	//RCC->AHB1ENR |= BV(RCC_AHB1ENR_GPIOAEN_Pos);
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	// set gpio - no pull up & no pull down
	GPIOA->PUPDR &= ~(BV(2*2+1) | BV(2*2) | BV(2*3+1) | BV(2*3)|BV(1*0)|BV(1)|BV(1*2)|BV(1*2+1));
	// set gpio (PA2, PA3) mode as alt fn = 10
	GPIOA->MODER |= BV(2*2+1) | BV(2*3+1)|BV(1);
	GPIOA->MODER &= ~(BV(2*2) | BV(2*3)|BV(0));
	// set gpio (PA2, PA3) pin alt fn as uart (AF7) -- AFRL = AFR0[0], AFRH = AFR[1]
	//GPIOC->AFR[1] |= BV(11);
	GPIOA->AFR[0] =((7<<(2*4)) | (7<<(3*4)));
	GPIOA->AFR[0] =((8<<(0*4)) | (8<<(1*4)));
	GPIOA->PUPDR &= ~(BV(2*10+1) | BV(2*10) | BV(2*11+1) | BV(2*11));
		// set gpio (PA2, PA3) mode as alt fn = 10
//		GPIOA->MODER |= BV(2*10+1) | BV(2*11+1);
//		GPIOA->MODER &= ~(BV(2*10) | BV(2*11));

	/* UART config */
	// enable UART2 clock
	RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
	// UART2 config (8N1) = 8-bit data transfer=0, disable parity=0, tx en=1, rx en=1
	USART2->CR1 |= USART_CR1_TE ;
	// baud rate setting
	if(baud == 9600)
		USART2->BRR = 0x0683;
	else if(baud == 38400)
		USART2->BRR = 0x01A1;
	else if(baud == 115200)
		USART2->BRR = 0x008B;
	// enable uart=1
	USART2->CR1 |= USART_CR1_UE;

	RCC->APB1ENR |= RCC_APB1ENR_UART4EN;
		// UART2 config (8N1) = 8-bit data transfer=0, disable parity=0, tx en=1, rx en=1
		UART4->CR1 |= USART_CR1_RE;
		// baud rate setting
		if(baud == 9600)
			UART4->BRR = 0x0683;
		else if(baud == 38400)
			UART4->BRR = 0x01A1;
		else if(baud==2400)
			UART4->BRR=0x1A0B;
		else if(baud == 115200)
			UART4->BRR = 0x008B;
		// enable uart=1
		UART4->CR1 |= USART_CR1_UE;
}

void UartPutch(int ch) {
	// write char in TDR
	USART2->DR = ch;
	// wait until Tx is done (until Tx regr is not empty)
	while((USART2->SR & USART_SR_TXE) == 0)
		;
}

int UartGetch(void) {
	// wait until data is Rx is done (until Rx regr is empty)
	while((UART4->SR & USART_SR_RXNE) == 0)
		;
	// read char from RDR
	return UART4->DR;
}

void UartPuts(char *str) {
	for(int i=0; str[i] != '\0'; i++)
		UartPutch(str[i]);
}

void UartGets(char *str) {
	int i=0;
	char ch;
	do {
		ch = UartGetch();
		str[i] = ch;
		i++;
	} while(ch != '\r');
	str[i] = '\n';
	i++;
	str[i] = '\0';
}


