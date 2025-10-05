/*
 * adc.h
 *
 *  Created on: Oct 2, 2025
 *      Author: sunbeam
 */

#ifndef ADC_H_
#define ADC_H_

#include "stm32f4xx.h"
void ADC_Init(void);
uint16_t ADC_Read(void);

#endif /* ADC_H_ */
