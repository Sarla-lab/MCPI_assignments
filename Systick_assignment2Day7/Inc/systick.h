/*
 * systick.h
 *
 *  Created on: Oct 1, 2025
 *      Author: sunbeam
 */

#ifndef SYSTICK_H_
#define SYSTICK_H_

#include"stm32f4xx.h"

//#define  volatile uint32_t xTicks  0;
#define relod SystemCoreClock / 1000;


void SysTick_Handler(void);
void SysTick_DelayMs(uint32_t ms);

#endif /* SYSTICK_H_ */
