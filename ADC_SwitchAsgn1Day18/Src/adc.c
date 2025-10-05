/*
 * adc.c
 *
 *  Created on: Oct 2, 2025
 *      Author: sunbeam
 */


#include "adc.h"
#include "stm32f407xx.h"

void ADC_Init(void)
{
    // Enable clock for GPIOA and ADC1
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

    // PA1 -> Analog mode
    GPIOA->MODER |= (3 << (1 * 2));

    // ADC1 configuration
    ADC1->CR2 = 0;                  // Reset CR2
    ADC1->SQR3 = 1;                 // Channel 1 first conversion
    ADC1->SMPR2 |= (7 << (3*1));    // Sample time for channel 1 (max)

    ADC1->CR2 |= ADC_CR2_ADON;      // Enable ADC
}

uint16_t ADC_Read(void)
{
    ADC1->CR2 |= ADC_CR2_SWSTART;              // Start conversion
    while(!(ADC1->SR & ADC_SR_EOC));           // Wait end of conversion
    return (uint16_t)ADC1->DR;                 // Return result
}
