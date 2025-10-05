/*
 * systick.h
 *
 *  Created on: Oct 1, 2025
 *      Author: sunbeam
 */

#ifndef SYSTICK_H_
#define SYSTICK_H_

#include"stm32f4xx.h"

//#define   uint32_t xTicks  ;
//#define relod SystemCoreClock / 1000;


void SysTick_Handler(void);
void SysTick_DelayMs(uint32_t ms);
//void SysTick_Config(SystemCoreClock / 1000);



#endif /* SYSTICK_H_ */
