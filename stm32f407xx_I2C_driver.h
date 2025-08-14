/**
 * @file    stm32f407xx_I2C_driver.h
 * @brief   I2C peripheral driver for STM32F407xx microcontrollers.
 *
 * @author  Itamar Dekel
 * @date    Jul 31, 2025
 *
 * @details
 * This header file provides:
 *   - Data structures for I2C configuration and handle management
 *   - Macros for I2C speeds, ACK control, duty cycle, and repeated start configuration
 *   - Macros for I2C flag status and application events
 *   - Function prototypes for:
 *       * Peripheral clock control
 *       * I2C initialization and de-initialization
 *       * Master transmit/receive (blocking and interrupt mode)
 *       * Slave transmit/receive
 *       * Interrupt configuration and handling
 *       * Stop condition generation
 *       * ACK configuration and peripheral control
 *       * Application callback events
 *
 * @note
 * All definitions and register mappings are based on the STM32F407 reference manual.
 * This driver is designed for use with STM32F407xx devices and provides a low-level
 * interface to the I2C peripheral.
 */


#ifndef INC_STM32F407XX_I2C_DRIVER_H_
#define INC_STM32F407XX_I2C_DRIVER_H_

#include "stm32f407xx.h"

/*
 * Configuration structure for I2Cx peripheral
 */
typedef struct
{
	uint32_t I2C_SCLSpeed;
	uint8_t  I2C_DeviceAddress;
	uint8_t  I2C_AckControl;
	uint8_t  I2C_FMDutyCycle;

}I2C_Config_t;
/*
 *Handle structure for I2Cx peripheral
 */
typedef struct
{
	I2C_RegDef_t *pI2Cx;
	I2C_Config_t I2C_Config;
	uint8_t *pTxBuffer; 		/* !< To store the app. Tx buffer address > */
	uint8_t *pRxBuffer;			/* !< To store the app. Rx buffer address > */
	uint32_t TxLen;				/* !< To store Tx len > */
	uint32_t RxLen;				/* !< To store Tx len > */
	uint8_t TxRxState;			/* !< To store Communication state, you can only do one at once in I2C> */
	uint8_t DevAddr;			/* !< To store slave/device address > */
    uint32_t RxSize;			/* !< To store Rx size  > */
    uint8_t  Sr;				/* !< To store repeated start value  > */

}I2C_Handle_t;
/*
 * I2C application and event macros
 */
#define I2C_EV_TX_COMPLT	0
#define I2C_EV_STOP			1
#define I2C_EV_RX_COMPLT	2

#define I2C_ERROR_BERR		3
#define I2C_ERROR_ARLO 		4
#define I2C_ERROR_AF  		5
#define I2C_ERROR_OVR 		6
#define I2C_ERROR_TIMEOUT	7

#define I2C_EV_DATA_REQ		8
#define I2C_EV_DATA_RCV		9
/*
 * I2C application states
 */
#define I2C_READY 					0
#define I2C_BUSY_IN_RX 				1
#define I2C_BUSY_IN_TX 				2

/*
 * @ I2C_SCLSpeed
 *
*/

#define I2C_SCL_SPEED_SM 		100000
#define I2C_SCL_SPEED_FM4K		400000
#define I2C_SCL_SPEED_FM2K 		200000

#define I2C_NO_SR 0
#define I2C_SR	  1


/*
 * @ I2C_AckControl
 * CR1 reg in 10th bit
*/

#define I2C_ACK_EN		1
#define I2C_ACK_DIS		0

/*
 * @ I2C_FMDutyCycle
 * found in the CCR register
*/

#define I2C_FM_DUTY_2	 0
#define I2C_FM_DUTY_16_9 1

/*
 * @ I2C related flag status definitions
 * Flags are found in the I2C_SR1 peripheral register (offset 0x14)
 * Uses bit position macros from the I2C_SR1 register
 */

#define I2C_SB_FLAG          (1 << I2C_SR1_SB)         // Start bit
#define I2C_ADDR_FLAG        (1 << I2C_SR1_ADDR)       // Address sent/matched
#define I2C_BTF_FLAG         (1 << I2C_SR1_BTF)        // Byte transfer finished
#define I2C_ADD10_FLAG       (1 << I2C_SR1_ADD10)      // 10-bit header sent
#define I2C_STOPF_FLAG       (1 << I2C_SR1_STOPF)      // Stop detection
#define I2C_RXNE_FLAG        (1 << I2C_SR1_RXNE)       // Receive buffer not empty
#define I2C_TXE_FLAG         (1 << I2C_SR1_TXE)        // Transmit buffer empty
#define I2C_BERR_FLAG        (1 << I2C_SR1_BERR)       // Bus error
#define I2C_ARLO_FLAG        (1 << I2C_SR1_ARLO)       // Arbitration lost
#define I2C_AF_FLAG          (1 << I2C_SR1_AF)         // Acknowledge failure
#define I2C_OVR_FLAG         (1 << I2C_SR1_OVR)        // Overrun/Underrun
#define I2C_PECERR_FLAG      (1 << I2C_SR1_PECERR)     // PEC error
#define I2C_TIMEOUT_FLAG     (1 << I2C_SR1_TIMEOUT)    // Timeout/Tlow error
#define I2C_SMBALERT_FLAG    (1 << I2C_SR1_SMBALERT)   // SMBus alert

/*-------------------------------- I2C Driver APIs --------------------------------*/

/* Peripheral Clock Control */
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t En_or_Di);

/* I2C Initialization & Deinitialization */
void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_DeInit(I2C_RegDef_t *pI2Cx);  // Reset GPIO port (see RCC AHB1 peripheral reset register)

/* Interrupt Configuration & Handling */
void I2C_IRQInterruptConfig(uint8_t IRQNum, uint8_t En_or_Di);
void I2C_IRQPriorityConfig(uint8_t IRQNum, uint32_t IRQPriority);

void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle);
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle);

void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx);//check the CR1 reg


//master send data and recieve
void I2C_MasterSendData(I2C_Handle_t *pI2CHandle,uint8_t *pTxBuffer, uint32_t Len, uint8_t slaveAdd,uint8_t Sr);
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle,uint8_t *pRxBuffer, uint32_t Len, uint8_t slaveAdd,uint8_t Sr);
//master send data and receive in interrupt (return states)
uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pTxBuffer, uint32_t Len, uint8_t slaveAdd,uint8_t Sr);
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pRxBuffer, uint32_t Len, uint8_t slaveAdd,uint8_t Sr);
void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle);
void I2C_CloseSendData(I2C_Handle_t *pI2CHandle);

//when stm32f407 is in slave mode
void I2C_SlaveSendData(I2C_RegDef_t *pI2Cx,uint8_t data);
uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2Cx);
void I2C_SlaveEnableOrDisableCallBackEvents(I2C_RegDef_t *pI2Cx,uint8_t En_or_Di);

// ACK CONFIG
void I2C_ACKControl(I2C_RegDef_t *pI2Cx, uint8_t En_or_Di);

// General Call / Clock Stretching CONFIG — depending on your use case, you may want this renamed or extended

uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName);

void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEvent);

// I2C peripheral control
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t En_or_Di);

//

#endif /* INC_STM32F407XX_I2C_DRIVER_H_ */

