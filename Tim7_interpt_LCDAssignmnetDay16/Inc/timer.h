/*
 * timer.h
 *
 *  Created on: Oct 2, 2025
 *      Author: sunbeam
 */

#ifndef TIMER_H_
#define TIMER_H_

#include "stm32f4xx.h"
extern volatile uint8_t count;

#define FPCLK 16000000UL
#define PR 16000

void TimerInit(uint32_t ms);



#endif /* TIMER_H_ */
