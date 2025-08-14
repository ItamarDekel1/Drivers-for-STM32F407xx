/*
 * stm32f407xx_SPI_driver.c
 *
 *  Created on: Jul 24, 2025
 *      Author: itama
 */



#include "stm32f407xx_SPI_driver.h"

/*
 * Document each function and parameters:
 * */

/*********************************************************************
 * @fn      		  - SPI_PeriClockControl
 *
 * @brief             - Enables or disables the peripheral clock for the specified SPI port.
 *
 * @param[in]         - pSPIx: Base address of the SPI peripheral (SPI1, SPI2, or SPI3)
 * @param[in]         - En_or_Di: ENABLE or DISABLE macro
 *
 * @return            - None
 *
 * @Note              - SPI peripheral clock must be enabled via RCC APB2ENR/APB1ENR before using the SPI peripheral.
 *                      Clock enable macros (SPIx_PCLK_EN) are defined in the MCU's RCC register section.
 *
 * @logic             - Checks which SPI instance is passed (SPI1, 2, or 3), then calls the corresponding
 *                      clock enable or disable macro. These macros set/clear bits in the RCC APBxENR registers.
 */

void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t En_or_Di){

    if (En_or_Di == ENABLE) {
        if (pSPIx == SPI1) {
            SPI1_PCLK_EN();
        } else if (pSPIx == SPI2) {
            SPI2_PCLK_EN();
        } else if (pSPIx == SPI3) {
            SPI3_PCLK_EN();
        }
    }
    else {
        if (pSPIx == SPI1) {
            SPI1_PCLK_DIS();
        } else if (pSPIx == SPI2) {
            SPI2_PCLK_DIS();
        } else if (pSPIx == SPI3) {
            SPI3_PCLK_DIS();
        }
    }

}
/*
 * Document each function and parameters:
 * */

/*********************************************************************
 * @fn      		  - SPI_Init
 *
 * @brief             - Initializes the SPI peripheral according to user configurations.
 *
 * @param[in]         - pSPIHandle: Pointer to SPI_Handle_t struct that contains SPI configuration info
 *
 * @return            - None
 *
 * @Note              - This sets CR1 register of the SPI peripheral. Bit positions are from the reference manual.
 *
 * @logic             - 1. Enables SPI clock
 *                      2. Sets device mode (master/slave)
 *                      3. Configures bus type (full/half/simplex)
 *                      4. Configures baud rate, data frame format (8/16 bit), CPOL/CPHA
 *                      5. Writes all settings into SPIx->CR1 register
 */

/* SPI Initialization & Deinitialization */
void SPI_Init(SPI_Handle_t *pSPIHandle){

	//config SPI CR1 reg

	uint32_t tempReg=0;

	SPI_PeriClockControl(pSPIHandle->pSPIx,ENABLE);

	//enable clock


	//config device mode

	tempReg |= pSPIHandle->SPIConfig.SPI_DeviceMode<<SPI_CR1_MSTR;

	if(pSPIHandle->SPIConfig.SPI_BusConfig==SPI_BUS_CONFIG_FD){
		//BIDI mode clear
		tempReg &= ~(1<<SPI_CR1_BIDIMODE);
	}
	else if (pSPIHandle->SPIConfig.SPI_BusConfig==SPI_BUS_CONFIG_HD){
		//BIDI mode set
		tempReg |= (1<<SPI_CR1_BIDIMODE);

	}
	else if(pSPIHandle->SPIConfig.SPI_BusConfig==SPI_BUS_CONFIG_SIMPLX_RXONLY){
		//BIDI mode clear and RX only bit is set
		tempReg &= ~(1<<SPI_CR1_BIDIMODE);
		tempReg |= (1<<SPI_CR1_RXONLY);//RX only

	}

	//config CLK SPEED
	tempReg |= pSPIHandle->SPIConfig.SPI_SclkSpeed<<SPI_CR1_BR;

	//config DFF
	tempReg |= pSPIHandle->SPIConfig.SPI_DFF<<SPI_CR1_DFF;

	//config CPOL
	tempReg |= pSPIHandle->SPIConfig.SPI_CPOL<<SPI_CR1_CPOL;

	//config CPHA
	tempReg |= pSPIHandle->SPIConfig.SPI_CPHA<<SPI_CR1_CPHA;

	pSPIHandle->pSPIx->CR1=tempReg;

}
/*
 * Document each function and parameters:
 * */
/*********************************************************************
 * @fn      		  - SPI_DeInit
 *
 * @brief             - Resets the SPI peripheral to its default state.
 *
 * @param[in]         - pSPIx: Base address of the SPI peripheral
 *
 * @return            - None
 *
 * @Note              - Uses RCC reset macros to reset SPI peripheral registers.
 *
 * @logic             - Checks which SPI instance is passed and invokes the matching reset macro,
 *                      which sets and clears bits in the RCC APB reset registers.
 */
void SPI_DeInit(SPI_RegDef_t *pSPIx){

	 if(pSPIx ==SPI1 ){
		    SPI1_REG_RESET();
	    }
	    else if(pSPIx == SPI2){
	    	SPI2_REG_RESET();
	    }
	    else if(pSPIx == SPI3){
	    	SPI3_REG_RESET();
	    }
}
/*********************************************************************
 * @fn      		  - SPI_GetFlagStatus
 *
 * @brief             - Checks whether a specific SPI flag is set in the Status Register (SR).
 *
 * @param[in]         - pSPIx: Base address of the SPI peripheral
 * @param[in]         - FlagName: SPI flag macro (TXE, RXNE, BSY, etc.)
 *
 * @return            - FLAG_SET or FLAG_RESET
 *
 * @Note              - Flag positions are from the SPI_SR register in the reference manual.
 *
 * @logic             - Performs bitwise AND between SR register and desired flag.
 *                      If result is non-zero, the flag is considered set.
 */
uint8_t SPI_GetFlagStaus(SPI_RegDef_t *pSPIx, uint32_t FlagName){

	if(pSPIx->SR &FlagName){
		return FLAG_SET;
	}
	return FLAG_RESET;
}

/*********************************************************************
 * @fn      		  - SPI_send_data
 *
 * @brief             - Sends data over SPI in blocking mode (polling TXE flag).
 *
 * @param[in]         - pSPIx: Pointer to SPI peripheral
 * @param[in]         - pTxBuffer: Data buffer to transmit
 * @param[in]         - Len: Number of bytes to transmit
 *
 * @return            - None
 *
 * @Note              - Handles both 8-bit and 16-bit data based on DFF bit in CR1.
 *
 * @logic             - 1. Wait for TXE flag (TX buffer empty)
 *                      2. If 16-bit mode, cast buffer and send two bytes
 *                      3. Else, send one byte
 *                      4. Decrement Len appropriately
 *                      5. Repeat until all data is sent
 */


//data send and receive

//this is a blocking call because of the while loops
void SPI_send_data(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer , uint32_t Len){

	while (Len>0){
		//wait till  TX is set
		while(SPI_GetFlagStaus(pSPIx,SPI_TXE_FLAG)==FLAG_RESET);

		//check for DFF in CR1
		if(pSPIx->CR1 &(1<<SPI_CR1_DFF)){
			//16 bit DFF
			//load data in DR reg
			pSPIx->DR= *((uint16_t*)pTxBuffer);
			Len--;
			Len--;
			//decrease twice because we sent 2 byte of data
			(uint16_t*)pTxBuffer++;
		}
		else{
			//16 bit DFF
			pSPIx->DR= *pTxBuffer;
			Len--;
			//decrease 1 because 1 byte of data is sent
			pTxBuffer++;
		}
	}
}
/*
 * Document each function and parameters:
 * */

/*********************************************************************
 * @fn      		  - SPI_receive_data
 *
 * @brief             - Receives data over SPI in blocking mode (polling RXNE flag).
 *
 * @param[in]         - pSPIx: Pointer to SPI peripheral
 * @param[in]         - pRxBuffer: Buffer to store received data
 * @param[in]         - Len: Number of bytes to receive
 *
 * @return            - None
 *
 * @Note              - Handles both 8-bit and 16-bit data based on DFF bit in CR1.
 *
 * @logic             - 1. Wait for RXNE flag (data ready)
 *                      2. If 16-bit mode, read two bytes into buffer
 *                      3. Else, read one byte
 *                      4. Decrement Len appropriately
 *                      5. Repeat until all data is received
 */

void SPI_receive_data(SPI_RegDef_t *pSPIx,uint8_t *pRxBuffer , uint32_t Len){
	while (Len>0){
		//wait till  RXE  is set
		while(SPI_GetFlagStaus(pSPIx,SPI_RXE_FLAG)==FLAG_RESET);

		//check for DFF in CR1
		if(pSPIx->CR1 &(1<<SPI_CR1_DFF)){
			//16 bit DFF
			//read data from DR to RX buffer address given by user
			 *((uint16_t*)pRxBuffer)=pSPIx->DR;
			Len--;
			Len--;
			//decrease twice because we sent 2 byte of data
			(uint16_t*)pRxBuffer++;
		}
		else{
			//8 bit DFF
			pSPIx->DR= *pRxBuffer;
			Len--;
			//decrease 1 because 1 byte of data is sent
			pRxBuffer++;
		}
	}
}
/*
 * Document each function and parameters:
 * */
/*********************************************************************
 * @fn      		  - SPI_PERIPH_CONRL
 *
 * @brief             - Enables or disables the SPI peripheral via CR1.SPE.
 *
 * @param[in]         - pSPIx: Base address of SPI peripheral
 * @param[in]         - En_or_Di: ENABLE or DISABLE
 *
 * @return            - None
 *
 * @Note              - CR1.SPE must be set before communication can begin.
 *
 * @logic             - Sets or clears bit 6 (SPE) in CR1 to turn the SPI peripheral on or off.
 */

void SPI_PERIPH_CONRL(SPI_RegDef_t *pSPIx, uint8_t En_or_Di){

	if(En_or_Di==ENABLE){
		pSPIx->CR1 |=(1<<SPI_CR1_SPE);
	}
	else{
		pSPIx->CR1 &=~(1<<SPI_CR1_SPE);


	}
}
/*
 * Document each function and parameters:
 * */
/*********************************************************************
 * @fn      		  - SPI_SSI_CONFIG
 *
 * @brief             - Sets or clears the SSI bit (Software Slave Management).
 *
 * @param[in]         - pSPIx: Base address of SPI peripheral
 * @param[in]         - En_or_Di: ENABLE or DISABLE
 *
 * @return            - None
 *
 * @Note              - Use this only when SSM is enabled in CR1.
 *
 * @logic             - Sets/clears bit 8 (SSI) of CR1 to simulate external NSS pin high.
 */

void SPI_SSI_CONFIG(SPI_RegDef_t *pSPIx, uint8_t En_or_Di){
	if(En_or_Di==ENABLE){
		pSPIx->CR1 |=(1<<SPI_CR1_SSI);
	}
	else{
		pSPIx->CR1 &=~(1<<SPI_CR1_SSI);


	}
}

/*
 * Document each function and parameters:
 * */

/*********************************************************************
 * @fn      		  - SPI_SSOE_CONFIG
 *
 * @brief             - Sets or clears the SSOE bit to control NSS output pin in master mode.
 *
 * @param[in]         - pSPIx: Base address of SPI peripheral
 * @param[in]         - En_or_Di: ENABLE or DISABLE
 *
 * @return            - None
 *
 * @Note              - SSOE affects hardware NSS output only when the device is master and SSM=0.
 *
 * @logic             - Sets or clears bit 2 in CR2 to enable NSS output as needed.
 */

void SPI_SSOE_CONFIG(SPI_RegDef_t *pSPIx, uint8_t En_or_Di){
	if(En_or_Di==ENABLE){
		pSPIx->CR2 |=(1<<SPI_CR2_SSOE);
	}
	else{
		pSPIx->CR2 &=~(1<<SPI_CR2_SSOE);


	}
}



/*
 * Document each function and parameters:
 * */

/*********************************************************************
 * @fn      		  - SPI_IRQInterruptConfig
 *
 * @brief             - Enables or disables NVIC interrupt for given IRQ number.
 *
 * @param[in]         - IRQNum: IRQ number from the STM32 vector table
 * @param[in]         - En_or_Di: ENABLE or DISABLE
 *
 * @return            - None
 *
 * @Note              - ISERx and ICERx registers in NVIC are used to enable/disable interrupts.
 *
 * @logic             - Determines which ISER/ICER register to use (based on IRQNum range),
 *                      then sets or clears the corresponding bit.
 */

/* Interrupt Configuration & Handling */
void SPI_IRQInterruptConfig(uint8_t IRQNum, uint8_t En_or_Di){
	if(En_or_Di == ENABLE)
		{
			if(IRQNum <= 31)
			{
				//program ISER0 register
				*NVIC_ISER0 |= ( 1 << IRQNum );

			}else if(IRQNum > 31 && IRQNum < 64 ) //32 to 63
			{
				//program ISER1 register
				*NVIC_ISER1 |= ( 1 << (IRQNum % 32) );
			}
			else if(IRQNum >= 64 && IRQNum < 96 )
			{
				//program ISER2 register //64 to 95
				*NVIC_ISER2 |= ( 1 << (IRQNum % 64) );
			}
		}else
		{
			if(IRQNum <= 31)
			{
				//program ICER0 register
				*NVIC_ICER0 |= ( 1 << IRQNum );
			}else if(IRQNum > 31 && IRQNum < 64 )
			{
				//program ICER1 register
				*NVIC_ICER1 |= ( 1 << (IRQNum % 32) );
			}
			else if(IRQNum >= 64 && IRQNum < 96 )
			{
				//program ICER2 register
				*NVIC_ICER2 |= ( 1 << (IRQNum % 64) );
			}
		}
}
/*
	 * Document each function and parameters:
	 * */

/*********************************************************************
 * @fn      		  - SPI_IRQPriorityConfig
 *
 * @brief             - Configures priority for the given IRQ number.
 *
 * @param[in]         - IRQNum: IRQ number from vector table
 * @param[in]         - IRQPriority: Priority level (0-15 depending on implementation)
 *
 * @return            - None
 *
 * @Note              - Priority bits are part of NVIC IPRx registers.
 *
 * @logic             - Calculates the correct IPR register and section (0-3)
 *                      Then shifts priority value into correct position (based on # bits implemented)
 */

// Configure IRQ
void SPI_IRQPriorityConfig(uint8_t IRQNum,uint32_t IRQPriority){
	//1. first lets find out the ipr register
	uint8_t iprx = IRQNum / 4;
	uint8_t iprx_section  = IRQNum %4 ;

	uint8_t shift_amount = ( 8 * iprx_section) + ( 8 - NUM_PRTY_BITS_IMPL) ;

	*(  NVIC_PR_BASE_ADD + iprx ) |=  ( IRQPriority << shift_amount );
}


//send and recieve data with interupt mode
uint8_t SPI_send_dataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer , uint32_t Len){

	uint8_t state=pSPIHandle->TxState;

	if(state!=SPI_BUSY_IN_TX){
		//gloabl vars to save Tx buffer and len addresses
		pSPIHandle->pTxBuffer=pTxBuffer;
		pSPIHandle->TxLen=Len;

		//mark Tx as busy
		pSPIHandle->TxState=SPI_BUSY_IN_TX;

		//Enable bit whenever Tx is flagged
		//found in CR2 reg 7th position
		pSPIHandle->pSPIx->CR2 |=(1<<SPI_CR2_TXEIE);

		//data transmiton is handled using the ISR code
	}

	return state;

}
uint8_t SPI_receive_dataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer , uint32_t Len){

	uint8_t state=pSPIHandle->RxState;

	if(state!=SPI_BUSY_IN_RX){
		//gloabl vars to save Rx buffer and len addresses
		pSPIHandle->pRxBuffer=pRxBuffer;
		pSPIHandle->RxLen=Len;

		//mark Rx as busy
		pSPIHandle->RxState=SPI_BUSY_IN_RX;

		//Enable bit whenever Rx is flagged
		//found in CR2 reg 6th position
		pSPIHandle->pSPIx->CR2 |=(1<<SPI_CR2_RXNEIE);

	}

	return state;

}


/*
	 * Document each function and parameters:
	 * */

/*********************************************************************
 * @fn      		  - SPI_IRQ_Handling
 *
 * @brief             - Placeholder for handling SPI-related interrupt events.
 *
 * @param[in]         - pHandle: Pointer to SPI handle with base address and config
 *
 * @return            - None
 *
 * @Note              - Should handle TXE, RXNE, and OVR flags inside ISR.
 *
 * @logic             - Currently empty. To be implemented later based on enabled interrupt sources.
 *                      Will involve checking status flags, clearing them, and possibly calling callbacks.
 */
// Handle IRQ


//helper functions
static void spi_txe_interupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_rxne_interupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_ovr_interupt_handle(SPI_Handle_t *pSPIHandle);


//helper functions implementation

static void spi_txe_interupt_handle(SPI_Handle_t *pSPIHandle){
	//check for DFF in CR1
	if(pSPIHandle->pSPIx->CR1 &(1<<SPI_CR1_DFF)){
		//16 bit DFF
		//load data in DR reg
		pSPIHandle->pSPIx->DR= *((uint16_t*)pSPIHandle->pTxBuffer);
		pSPIHandle->TxLen--;
		pSPIHandle->TxLen--;
		//decrease twice because we sent 2 byte of data
		(uint16_t*)pSPIHandle->pTxBuffer++;
	}
	else{
		//16 bit DFF
		pSPIHandle->pSPIx->DR= *pSPIHandle->pTxBuffer;
		pSPIHandle->TxLen--;
		//decrease 1 because 1 byte of data is sent
		pSPIHandle->pTxBuffer++;
	}
	if(pSPIHandle->TxLen==0){
		//TxLen is 0 so close SPI
		//infrom that Tx is over
		SPI_CloseTransmission(pSPIHandle);

		Spi_ApplicationEventCallBack(pSPIHandle,SPI_EVENT_TX_CMPLT);
	}
}
static void spi_rxne_interupt_handle(SPI_Handle_t *pSPIHandle){

	if(pSPIHandle->pSPIx->CR1 &(1<<SPI_CR1_DFF)){
		//16 bit DFF
		//read data from DR to RX buffer address given by user
		 *((uint16_t*)pSPIHandle->pRxBuffer)=(uint16_t)pSPIHandle->pSPIx->DR;


		 pSPIHandle->RxLen--;
		 pSPIHandle->RxLen--;
		//decrease twice because we sent 2 byte of data
		 pSPIHandle->pRxBuffer--;
		 pSPIHandle->pRxBuffer--;

	}
	else{
		//8 bit DFF
		*(pSPIHandle-> pRxBuffer)= (uint8_t)pSPIHandle->pSPIx->DR;
		pSPIHandle->RxLen--;
		//decrease 1 because 1 byte of data is sent
		pSPIHandle->pRxBuffer--;
	}
	if(pSPIHandle->RxLen==0){
		//TxLen is 0 so close SPI
		//infrom that Tx is over
		SPI_CloseReception(pSPIHandle);
		Spi_ApplicationEventCallBack(pSPIHandle,SPI_EVENT_RX_CMPLT);

	}
}
static void spi_ovr_interupt_handle(SPI_Handle_t *pSPIHandle){
	//clear the ovr flag
	uint8_t temp;

	if(pSPIHandle->TxState !=SPI_BUSY_IN_TX){
		temp =pSPIHandle->pSPIx->DR;
		temp =pSPIHandle->pSPIx->SR;

	}
	(void) temp;
	//explanation
	/*
	 * code above doesn't work when the OVR error occurs instead call back is called and then
	 * the OVR error flag clearing function is called to fix it
	 *
	 * if there is no error the code above is executed
	 * */
	Spi_ApplicationEventCallBack(pSPIHandle,SPI_EVENT_OVR_ERR);

}



void SPI_IRQ_Handling(SPI_Handle_t *pHandle){
	//check for TXe flag
	uint8_t temp1, temp2;


	temp1=pHandle->pSPIx->SR &(1<<SPI_SR_TXE);//if TXE is reset temp 1=0, if set temp1=1 same for temp 2
	temp2=pHandle->pSPIx->CR2 &(1<<SPI_CR2_TXEIE);

	if (temp1 && temp2){

		spi_txe_interupt_handle(pHandle);
	}

	//check for RXNE flag
	temp1=pHandle->pSPIx->SR &(1<<SPI_SR_RXNE);//if RXNE is reset temp 1=0, if set temp1=1 same for temp 2
	temp1=pHandle->pSPIx->CR2 &(1<<SPI_CR2_RXNEIE);

	if (temp1 && temp2){

		spi_rxne_interupt_handle(pHandle);
	}

	//check for OVer Run flag
	temp1=pHandle->pSPIx->SR &(1<<SPI_SR_OVR);//if RXNE is reset temp 1=0, if set temp1=1 same for temp 2
	temp1=pHandle->pSPIx->CR2 &(1<<SPI_CR2_ERRIE);

	if (temp1 && temp2){

		spi_ovr_interupt_handle(pHandle);
	}
}

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx){

	uint8_t temp;

	temp =pSPIx->DR;
	temp =pSPIx->SR;

	(void) temp;

}

void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle){
	pSPIHandle->pSPIx->CR2 &=~(1<<SPI_CR2_TXEIE);//prevents interrupts from TXE flag
	pSPIHandle->pTxBuffer=NULL;
	pSPIHandle->TxLen=0;
	pSPIHandle->TxState=SPI_READY;
}

void SPI_CloseReception(SPI_Handle_t *pSPIHandle){
	pSPIHandle->pSPIx->CR2 &=~(1<<SPI_SR_RXNE);//prevents interrupts from TXE flag
	pSPIHandle->pRxBuffer=NULL;
	pSPIHandle->RxLen=0;
	pSPIHandle->RxState=SPI_READY;
}

__attribute__((weak)) void Spi_ApplicationEventCallBack(SPI_Handle_t *pSPIHandle,uint8_t AppEvent){

	//weak implementation and the application may override this
}

