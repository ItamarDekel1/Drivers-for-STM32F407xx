/**
 * @file    stm32f407xx_USART_driver.h
 * @brief   USART peripheral driver for STM32F407xx microcontrollers.
 *
 * @author  Itamar Dekel
 * @date    Aug 9, 2025
 *
 * @details
 * This header file provides:
 *   - Data structures for USART configuration and handle management
 *   - Macros for USART mode, baud rate, word length, stop bits, parity, and hardware flow control
 *   - Macros for USART flags, application states, and events
 *   - Function prototypes for:
 *       * Peripheral clock control
 *       * USART initialization and de-initialization
 *       * Data send/receive in blocking and interrupt modes
 *       * Interrupt configuration, priority, and handling
 *       * Peripheral control, baud rate setup, and flag management
 *       * Application callback events
 *
 * @note
 * All definitions and register mappings are based on the STM32F407 reference manual.
 * This driver provides a low-level interface to the USART peripheral, supporting
 * both blocking and interrupt-driven communication.
 */

#ifndef INC_STM32F407XX_USART_DRIVER_H_
#define INC_STM32F407XX_USART_DRIVER_H_

#include "stm32f407xx.h"

/*
 * Configuration structure for USARTx peripheral
 */
typedef struct
{
    uint8_t USART_Mode;          /**< USART mode: TX, RX, or TX/RX, use @USART_MODE_x macros */
    uint32_t USART_Baud;         /**< USART communication baud rate, use @USART_STD_BAUD_x macros */
    uint8_t USART_NoOfStopBits;  /**< Number of stop bits, use @USART_STOPBITS_x macros */
    uint8_t USART_WordLength;    /**< Word length: 8 or 9 bits, use @USART_WORDLEN_x macros */
    uint8_t USART_ParityControl; /**< Parity control: even, odd, or disabled, use @USART_PARITY_x macros */
    uint8_t USART_HWFlowControl; /**< Hardware flow control: CTS, RTS, CTS+RTS, or none, use @USART_HW_FLOW_CTRL_x macros */
} USART_Config_t;

/**
 * @brief Handle structure for USART peripheral
 */
typedef struct
{
    USART_RegDef_t *pUSARTx;      /**< Base address of the USART peripheral */
    USART_Config_t USART_Config;   /**< USART configuration settings */
    uint8_t *pTxBuffer;            /**< Pointer to transmission buffer */
    uint8_t *pRxBuffer;            /**< Pointer to reception buffer */
    uint32_t TxLen;                /**< Length of data to transmit */
    uint32_t RxLen;                /**< Length of data to receive */
    uint8_t TxBusyState;           /**< Transmission state: ready or busy */
    uint8_t RxBusyState;           /**< Reception state: ready or busy */
}USART_Handle_t;
//macros from fastbit github
/*
 *@USART_Mode
 *Possible options for USART_Mode
 */
#define USART_MODE_ONLY_TX 	0
#define USART_MODE_ONLY_RX 	1
#define USART_MODE_TXRX  	2

/*
 *@USART_Baud
 *Possible options for USART_Baud
 *information from the functional description to fractional baud rate generator
 */
#define USART_STD_BAUD_1200					1200
#define USART_STD_BAUD_2400					400
#define USART_STD_BAUD_9600					9600
#define USART_STD_BAUD_19200 				19200
#define USART_STD_BAUD_38400 				38400
#define USART_STD_BAUD_57600 				57600
#define USART_STD_BAUD_115200 				115200
#define USART_STD_BAUD_230400 				230400
#define USART_STD_BAUD_460800 				460800
#define USART_STD_BAUD_921600 				921600
#define USART_STD_BAUD_2M 					2000000
#define SUART_STD_BAUD_3M 					3000000


/*
 *@USART_ParityControl
 *Possible options for USART_ParityControl
 * found in CR1
 */
#define USART_PARITY_EN_ODD   2
#define USART_PARITY_EN_EVEN  1
#define USART_PARITY_DISABLE   0

/*
 *@USART_WordLength
 *Possible options for USART_WordLength
 */
#define USART_WORDLEN_8BITS  0
#define USART_WORDLEN_9BITS  1

/*
 *@USART_NoOfStopBits
 *Possible options for USART_NoOfStopBits
 */
#define USART_STOPBITS_1     0
#define USART_STOPBITS_0_5   1
#define USART_STOPBITS_2     2
#define USART_STOPBITS_1_5   3


/*
 *@USART_HWFlowControl
 *Possible options for USART_HWFlowControl
 */
#define USART_HW_FLOW_CTRL_NONE    	0
#define USART_HW_FLOW_CTRL_CTS    	1
#define USART_HW_FLOW_CTRL_RTS    	2
#define USART_HW_FLOW_CTRL_CTS_RTS	3


/*
 * USART flags
 */

#define USART_FLAG_TXE 			( 1 << USART_SR_TXE)
#define USART_FLAG_RXNE 		( 1 << USART_SR_RXNE)
#define USART_FLAG_TC 			( 1 << USART_SR_TC)

/*
 * Application states
 * found in CR1
 */
#define USART_BUSY_IN_RX 1
#define USART_BUSY_IN_TX 2
#define USART_READY 0


#define 	USART_EVENT_TX_CMPLT   0
#define		USART_EVENT_RX_CMPLT   1
#define		USART_EVENT_IDLE      2
#define		USART_EVENT_CTS       3
#define		USART_EVENT_PE        4
#define		USART_ERR_FE     	5
#define		USART_ERR_NE    	 6
#define		USART_ERR_ORE    	7
/*-------------------------------- I2C Driver APIs --------------------------------*/
/*
 * Peripheral Clock setup
 */
void USART_PeriClockControl(USART_RegDef_t *pUSARTx, uint8_t En_or_Di);

/*
 * Init and De-init
 */
void USART_Init(USART_Handle_t *pUSARTHandle);
void USART_DeInit(USART_RegDef_t *pUSARTx);

/*
 * Data Send and Receive
 */
void USART_SendData(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len);
void  USART_ReceiveData(USART_Handle_t *pUSARTHandle,uint8_t *pRxBuffer, uint32_t Len);
uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pTxBuffer, uint32_t Len);
uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pRxBuffer, uint32_t Len);

/*
 * IRQ Configuration and ISR handling
 */
void USART_IRQInterruptConfig(uint8_t IRQNum, uint8_t En_or_Di);
void USART_IRQPriorityConfig(uint8_t IRQNum, uint32_t IRQPriority);
void USART_IRQHandling(USART_Handle_t *pUSARTHandle);

/*
 * Other Peripheral Control APIs
 */

uint8_t USART_GetFlagStatus(USART_RegDef_t *pUSARTx, uint8_t StatusFlagName);
void USART_ClearFlag(USART_RegDef_t *pUSARTx, uint16_t StatusFlagName);
void USART_PeripheralControl(USART_RegDef_t *pUSARTx, uint8_t Cmd);
void USART_SetBaudRate(USART_RegDef_t *pUSARTx, uint32_t BaudRate);


/*
 * Application Callbacks
 */
void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle,uint8_t AppEvent);
#endif /* INC_STM32F407XX_USART_DRIVER_H_ */
