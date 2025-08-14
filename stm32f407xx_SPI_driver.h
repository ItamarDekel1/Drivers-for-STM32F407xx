/**
 * @file    stm32f407xx_SPI_driver.h
 * @brief   SPI peripheral driver for STM32F407xx microcontrollers.
 *
 * @author  Itamar Dekel
 * @date    Jul 24, 2025
 *
 * @details
 * This header file provides:
 *   - Data structures for SPI configuration and handle management
 *   - Macros for device mode, bus configuration, clock speed, data frame format (DFF),
 *     clock polarity (CPOL), clock phase (CPHA), and software slave management (SSM)
 *   - Macros for SPI application states, events, and status flags
 *   - Function prototypes for:
 *       * Peripheral clock control
 *       * SPI initialization and de-initialization
 *       * Data send/receive in blocking and interrupt modes
 *       * Interrupt configuration, priority, and handling
 *       * SSI and SSOE configuration
 *       * Flag status checking and flag clearing
 *       * Peripheral control and application callback events
 *
 * @note
 * All definitions and register mappings are based on the STM32F407 reference manual.
 * This driver provides a low-level interface to the SPI peripheral, supporting both
 * master and slave modes, interrupt-driven communication, and basic peripheral control.
 */


#ifndef INC_STM32F407XX_SPI_DRIVER_H_
#define INC_STM32F407XX_SPI_DRIVER_H_

#include "stm32f407xx.h"

typedef struct {

	uint8_t SPI_DeviceMode;
	uint8_t SPI_BusConfig;
	uint8_t SPI_SclkSpeed;
	uint8_t SPI_DFF;
	uint8_t SPI_CPOL;
	uint8_t SPI_CPHA;
	uint8_t SPI_SSM;

}SPI_Config_t;

typedef struct{

	SPI_RegDef_t *pSPIx;//hold base address to which the GPIO port belongs
	SPI_Config_t SPIConfig;//holds GPIO pin Configuration

	uint8_t 		*pTxBuffer; /* !< To store the app. Tx buffer address > */
	uint8_t 		*pRxBuffer;	/* !< To store the app. Rx buffer address > */
	uint32_t 		TxLen;		/* !< To store Tx len > */
	uint32_t 		RxLen;		/* !< To store Tx len > */
	uint8_t 		TxState;	/* !< To store Tx state > */
	uint8_t 		RxState;	/* !< To store Rx state > */

}SPI_Handle_t;
/*
 * SPI interupt mode application states
 * */
#define SPI_READY 					0
#define SPI_BUSY_IN_RX 				1
#define SPI_BUSY_IN_TX 				2

/*
 * SPI application events
 * */
#define SPI_EVENT_TX_CMPLT 			1
#define SPI_EVENT_RX_CMPLT 			2
#define SPI_EVENT_OVR_ERR			3
#define SPI_EVENT_CRC_ERR			4
/*
 * @device mode macros
*/

#define SPI_DVC_MD_MASTER 1
#define SPI_DVC_MD_SLAVE  0

/*
 * @ Bus configs
*/

#define SPI_BUS_CONFIG_FD				1
#define SPI_BUS_CONFIG_HD				2
#define SPI_BUS_CONFIG_SIMPLX_RXONLY	3

/*
 * @ CLK Speed
 *
 *reference manual CTR reg 1
 *devide the peripheral CLK by 2
 */
#define SPI_SCLK_SPEED_DIV2 	0
#define SPI_SCLK_SPEED_DIV4 	1
#define SPI_SCLK_SPEED_DIV8 	2
#define SPI_SCLK_SPEED_DIV16 	3
#define SPI_SCLK_SPEED_DIV32 	4
#define SPI_SCLK_SPEED_DIV64 	5
#define SPI_SCLK_SPEED_DIV128 	6
#define SPI_SCLK_SPEED_DIV256 	7

/*
 * @ DFF
*/

#define SPI_DFF_8BITS	0
#define SPI_DFF16BITS	1

/*
 * @ CPOL
*/

#define SPI_CPOL_HIGH	1
#define SPI_CPOL_LOW	0

/*
 * @ CPHA
*/
#define SPI_CPHA_HIGH	1
#define SPI_CPHA_LOW	0


/*
 * @ SSM
*/

#define SPI_SSM_SW_EN	1
#define SPI_SSM_SW_DIS	0

/*
 * @ SPI related flag status def
 * found in the SPI_SR peripherals
*/

#define SPI_TXE_FLAG	 	(1<< SPI_SR_TXE)
#define SPI_RXE_FLAG 	 	(1<< SPI_SR_RXNE)
#define SPI_BUSY_FLAG	 (	1<< SPI_SR_BSY)

#define SPI_CHSIDE_FLAG		(1<< SPI_SR_CHSIDE)
#define SPI_UDR_FLAG		(1<< SPISPI_SR_UDR)
#define SPI_CRCERR_FLAG		(1<< SPI_SR_CRCERR)
#define SPI_MODF_FLAG		(1<< SPI_SR_MODF)
#define SPI_FRE_FLAG		(1<< SPI_SR_FRE)

 	 	 	 	 /*-------------------------------- SPI Driver APIs --------------------------------*/

/* Peripheral Clock Control */
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t En_or_Di);

/* SPI Initialization & Deinitialization */
void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);          // Reset GPIO port (see RCC AHB1 peripheral reset register)

//data send and receive
void SPI_send_data(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer , uint32_t Len);
void SPI_receive_data(SPI_RegDef_t *pSPIx,uint8_t *pRxBuffer , uint32_t Len);

uint8_t SPI_send_dataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer , uint32_t Len);
uint8_t SPI_receive_dataIT(SPI_Handle_t *pSPIHandle,uint8_t *pRxBuffer , uint32_t Len);


/* Interrupt Configuration & Handling */
void SPI_IRQInterruptConfig(uint8_t IRQNum, uint8_t En_or_Di);
void SPI_IRQPriorityConfig(uint8_t IRQNum,uint32_t IRQPriority);
// Configure IRQ
void SPI_IRQ_Handling(SPI_Handle_t *pHandle);                                      // Handle IRQ

//SSI CONIFG
void SPI_SSI_CONFIG(SPI_RegDef_t *pSPIx, uint8_t En_or_Di);

//SSOE CONFIG
void SPI_SSOE_CONFIG(SPI_RegDef_t *pSPIx, uint8_t En_or_Di);

uint8_t SPI_GetFlagStaus(SPI_RegDef_t *pSPIx, uint32_t FlagName);

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx);
void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle);
void SPI_CloseReception(SPI_Handle_t *pSPIHandle);

void Spi_ApplicationEventCallBack(SPI_Handle_t *pSPIHandle,uint8_t AppEvent);


//SPI peripheral control
void SPI_PERIPH_CONRL(SPI_RegDef_t *pSPIx, uint8_t En_or_Di);
#endif /* INC_STM32F407XX_SPI_DRIVER_H_ */
