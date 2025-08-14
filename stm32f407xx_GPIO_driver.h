/**
 * @file    stm32f407xx_GPIO_driver.h
 * @brief   GPIO peripheral driver for STM32F407xx microcontrollers.
 *
 * @author  Itamar Dekel
 * @date    Jul 19, 2025
 *
 * @details
 * This header file provides:
 *   - Data structures for GPIO pin configuration and handles
 *   - Macros for GPIO pin numbers, modes, output types, speeds, and pull-up/pull-down configurations
 *   - Function prototypes for:
 *       * GPIO peripheral clock control
 *       * GPIO initialization and de-initialization
 *       * Input/output pin and port read/write operations
 *       * Pin toggling
 *       * Interrupt configuration, priority, and handling
 *       * Basic delay function
 *
 * @note
 * All information and register definitions are based on the STM32F407 reference manual.
 * This driver is designed to work with the STM32F407 Discovery board but is applicable
 * to other STM32F407xx devices with the same GPIO peripheral layout.
 */


#ifndef INC_STM32F407XX_GPIO_DRIVER_H_
#define INC_STM32F407XX_GPIO_DRIVER_H_

#include "stm32f407xx.h"


typedef struct {
    uint8_t GPIO_PinNum;         /**< GPIO pin number, use values from @GPIO_PIN_NUM_x macros */
    uint8_t GPIO_PinMode;        /**< GPIO pin mode, use values from @GPIO_MODE_x macros */
    uint8_t GPIO_PinSpeed;       /**< GPIO output speed, use values from @GPIO_SPEED_x macros */
    uint8_t GPIO_PinOutPType;    /**< GPIO output type, use values from @GPIO_OP_TYPE_x macros */
    uint8_t GPIO_PinUpPullDOWN;  /**< GPIO pull-up/pull-down configuration, use values from @GPIO_NO_PUPD, @GPIO_PIN_PU, @GPIO_PIN_PD */
    uint8_t GPIO_PinAltFuncMode; /**< GPIO alternate function mode (if GPIO_MODE_ALTFN is selected), value 0–15 */
} GPIO_Pin_Config_t;


typedef struct{

	GPIO_RegDef_t *pGPIOx;//hold base address to which the GPIO port belongs
	GPIO_Pin_Config_t GPIO_Pin_Config;//holds GPIO pin Configuration


}GPIO_Handle_t;

/*
 * @GPIO pin numbers
 */

#define GPIO_PIN_NUM_0           0
#define GPIO_PIN_NUM_1           1
#define GPIO_PIN_NUM_2           2
#define GPIO_PIN_NUM_3           3
#define GPIO_PIN_NUM_4           4
#define GPIO_PIN_NUM_5           5
#define GPIO_PIN_NUM_6           6
#define GPIO_PIN_NUM_7           7
#define GPIO_PIN_NUM_8           8
#define GPIO_PIN_NUM_9           9
#define GPIO_PIN_NUM_10         10
#define GPIO_PIN_NUM_11         11
#define GPIO_PIN_NUM_12         12
#define GPIO_PIN_NUM_13         13
#define GPIO_PIN_NUM_14         14
#define GPIO_PIN_NUM_15         15


/*
 * @GPIO pin modes
 */

#define GPIO_MODE_IN		    0
#define GPIO_MODE_OUT 			1
#define GPIO_MODE_ALTFN		    2
#define GPIO_MODE_ANALOG 		3
#define GPIO_MODE_IT_FALL 		4
#define GPIO_MODE_IT_RISE 		5
#define GPIO_MODE_IT_TRIG		6


/*
 *  @GPIO pin Output types
 */

#define GPIO_OP_TYPE_PP			0//push pull
#define GPIO_OP_TYPE_OD 		1//open drain

/*
 *  @GPIO pin Output speeds
 */

#define GPIO_SPEED_LOW 			0
#define GPIO_SPEED_MID			1
#define GPIO_SPEED_FAST			2
#define GPIO_SPEED_HIGH			3

/*
 *  @GPIO Pull up or Pull Down configuration
 */
#define GPIO_NO_PUPD			0
#define GPIO_PIN_PU				1
#define GPIO_PIn_PD 			2
					/*-------------------------------- GPIO Driver APIs --------------------------------*/

/* Peripheral Clock Control */
void GPIO_PeriphClkCon(GPIO_RegDef_t *pGPIOx, uint8_t En_or_Di);

/* GPIO Initialization & Deinitialization */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);             					// Initialize GPIO port/pin
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);                				 	// Reset GPIO port (see RCC AHB1 peripheral reset register)

/* Data Read */
_Bool GPIO_Read_InPin(GPIO_RegDef_t *pGPIOx, uint8_t pinNum);   			// Read input pin value
uint16_t GPIO_Read_InPort(GPIO_RegDef_t *pGPIOx);                  			// Read entire input port

/* Data Write */
void GPIO_Write_OtpPin(GPIO_RegDef_t *pGPIOx, uint8_t pinNum, uint8_t val);  // Write to output pin
void GPIO_Write_OtpPort(GPIO_RegDef_t *pGPIOx, uint16_t Val);                // Write to entire output port
void GPIO_Toggle_Pin(GPIO_RegDef_t *pGPIOx, uint8_t pinNum);                 // Toggle output pin

/* Interrupt Configuration & Handling */
void GPIO_IRQInterruptConfig(uint8_t IRQNum, uint8_t En_or_Di);
void GPIO_IRQPriorityConfig(uint8_t IRQNum,uint32_t IRQPriority);
// Configure IRQ
void GPIO_IRQ_Handling(uint8_t pinNum);                                      // Handle IRQ

void mdelay(uint32_t amount);												 //delay function


#endif /* INC_STM32F407XX_GPIO_DRIVER_H_ */
