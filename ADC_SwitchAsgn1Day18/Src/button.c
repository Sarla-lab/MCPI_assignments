/*
 * button.c
 *
 *  Created on: Oct 2, 2025
 *      Author: sunbeam
 */


#include "button.h"
#include "stm32f407xx.h"

void Button_Init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;   // Enable clock for GPIOA

    // PA0 as input with pull-up
    GPIOA->MODER &= ~(3 << (0 * 2));
    GPIOA->PUPDR |= (1 << (0 * 2));        // Pull-up
}

uint8_t Button_Read(void)
{
    return (GPIOA->IDR & 1) ? 1 : 0;   // 1=not pressed, 0=pressed
}
