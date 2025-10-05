/*
 * timer.h
 *
 *  Created on: Oct 1, 2025
 *      Author: sunbeam
 */

#ifndef TIMER_H_
#define TIMER_H_

#define FPCLK 16000000UL
#define PR   16000

void TimerInit(void);
void TimerDelayMs(uint32_t ms);

#endif /* TIMER_H_ */
