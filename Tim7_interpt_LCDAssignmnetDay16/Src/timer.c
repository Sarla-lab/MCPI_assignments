/*
 * timer.c
 *
 *  Created on: Oct 2, 2025
 *      Author: sunbeam
 */


//#include "timer.h"
////#include"led.h"
//#include"lcd.h"
//#include"i2c.h"
#include"timer.h"
#include"stm32f407xx.h"

volatile uint8_t count=0;
void TimerInit(uint32_t ms){
	RCC->APB1ENR |= RCC_APB1ENR_TIM7EN;
	TIM7->PSC=PR-1;
	uint32_t cnt=(FPCLK/1000)*ms/PR;
	TIM7->ARR=cnt-1;
	TIM7->CNT=0;
	TIM7->DIER |=TIM_DIER_UIE;
	NVIC_EnableIRQ(TIM7_IRQn);
	TIM7->CR1 |= TIM_CR1_CEN;
	 //NVIC_EnableIRQ(TIM7_IRQn);
}

void TIM7_IRQHandler (void){
	if(TIM7->SR  & TIM_SR_UIF){
		//led_toggle(LED_RED);
//		count=count+1;
		TIM7->SR &= ~TIM_SR_UIF;
		count=count+1;
	}
}
