/**
 * @file    stm32f407xx_RCC_driver.h
 * @brief   Reset and Clock Control (RCC) driver for STM32F407xx microcontrollers.
 *
 * @author  Itamar Dekel
 * @date    Aug 11, 2025
 *
 * @details
 * This header file provides:
 *   - Function prototypes for retrieving clock frequencies:
 *       * APB1 peripheral clock (PCLK1)
 *       * APB2 peripheral clock (PCLK2)
 *       * PLL output clock
 *
 * @note
 * All definitions and calculations are based on the STM32F407 reference manual.
 * This driver provides a low-level interface to the RCC peripheral, enabling
 * clock configuration and retrieval for the STM32F407xx series.
 */


#ifndef INC_STM32F407XX_RCC_DRIVER_H_
#define INC_STM32F407XX_RCC_DRIVER_H_

#include "stm32f407xx.h"

/*-------------------------------- RCC Driver APIs --------------------------------*/
//returns APB1 clk value
uint32_t RCC_GetPCLK1Value(void);
//returns APB2 clk value
uint32_t RCC_GetPCLK2Value(void);

uint32_t  RCC_GetPLLOutputClock(void);

#endif /* INC_STM32F407XX_RCC_DRIVER_H_ */
