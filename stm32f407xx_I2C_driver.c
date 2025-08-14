/*
 * stm32f407xx_I2C_driver.c
 *
 *  Created on: Jul 31, 2025
 *      Author: itamar dekel
 */

#include "stm32f407xx_I2C_driver.h"

//add documentation

//helper function to turn on the start condition
	static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx,uint8_t slaveAdd);
	static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t slaveAdd);
	static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx);
	static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle);
	static void I2C_MasterHandleTxeInterrupt(I2C_Handle_t *pI2CHandle);
	static void I2C_MasterHandleRxneInterrupt(I2C_Handle_t *pI2CHandle);

/*
 * bit number 8 in CR1
 * */
	/*
	 * Document each function and parameters:
	 */
	/*********************************************************************
	 * @fn              - I2C_GenerateStartCondition
	 *
	 * @brief           - Generates a START condition on the I2C bus.
	 *
	 * @param[in]       - pI2Cx: Base address of the I2C peripheral.
	 *
	 * @return          - None
	 *
	 * @Note            - Used in master mode to initiate communication with a slave.
	 *
	 * @logic           - Sets the START bit in CR1 to request a START condition on the bus.
	 *********************************************************************/

	static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx) {
	    pI2Cx->CR1 |= (1 << I2C_CR1_START);
	}
	/*
	 * Document each function and parameters:
	 */
	/*********************************************************************
	 * @fn              - I2C_ExecuteAddressPhaseWrite
	 *
	 * @brief           - Sends the 7-bit slave address with the write bit.
	 *
	 * @param[in]       - pI2Cx: Base address of the I2C peripheral.
	 * @param[in]       - slaveAdd: 7-bit slave address.
	 *
	 * @return          - None
	 *
	 * @logic           - Left shifts address, clears LSB to indicate write, writes to DR register.
	 *********************************************************************/

	//send seven bit address and 1 for read and write
	static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t slaveAdd){

		slaveAdd=slaveAdd<<1;
		slaveAdd &= ~(1);//slave add + read and write bit
		//also sets rw bit to 0

		pI2Cx->DR=slaveAdd;
	}
	/*
	 * Document each function and parameters:
	 */
	/*********************************************************************
	 * @fn              - I2C_ExecuteAddressPhaseRead
	 *
	 * @brief           - Sends the 7-bit slave address with the read bit.
	 *
	 * @param[in]       - pI2Cx: Base address of the I2C peripheral.
	 * @param[in]       - slaveAdd: 7-bit slave address.
	 *
	 * @return          - None
	 *
	 * @logic           - Left shifts address, sets LSB to indicate read, writes to DR register.
	 *********************************************************************/

	static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t slaveAdd){

		slaveAdd=slaveAdd<<1;
		slaveAdd |=1;//sets the last bit to 1
		//also sets rw bit to 1

		pI2Cx->DR=slaveAdd;
	}


	/*
	 * Document each function and parameters:
	 */
	/*********************************************************************
	 * @fn              - I2C_ClearADDRFlag
	 *
	 * @brief           - Clears the ADDR flag in SR1 by reading SR1 then SR2.
	 *
	 * @param[in]       - pI2CHandle: Pointer to I2C handle structure.
	 *
	 * @return          - None
	 *
	 * @Note            - Handles single-byte receive case by disabling ACK before clearing.
	 *********************************************************************/

	static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle){

		uint32_t dummyRead;

		if(pI2CHandle->pI2Cx->SR2 &(1<<I2C_SR2_MSL)){
			//master mode
			if(pI2CHandle->TxRxState==I2C_BUSY_IN_RX){

				if(pI2CHandle->RxSize==1){
					//disable ack
					I2C_ACKControl(pI2CHandle->pI2Cx,I2C_ACK_DIS);

					//clear addr flag
					dummyRead=pI2CHandle->pI2Cx->SR1;
					dummyRead=pI2CHandle->pI2Cx->SR2;
					(void)dummyRead;

				}
			}
			else{
				//clear addr flag
				dummyRead=pI2CHandle->pI2Cx->SR1;
				dummyRead=pI2CHandle->pI2Cx->SR2;
				(void)dummyRead;
			}
		  }
		else{
				//device is in slave mode
				//clear addr flag
				dummyRead=pI2CHandle->pI2Cx->SR1;
				dummyRead=pI2CHandle->pI2Cx->SR2;
				(void)dummyRead;
		}
	}
	/*
	 * Document each function and parameters:
	 */
	/*********************************************************************
	 * @fn              - I2C_GenerateStopCondition
	 *
	 * @brief           - Generates a STOP condition on the I2C bus.
	 *
	 * @param[in]       - pI2Cx: Base address of the I2C peripheral.
	 *
	 * @return          - None
	 *
	 * @Note            - Used by the master to release the I2C bus after completing a transfer.
	 *
	 * @logic           - Sets the STOP bit in CR1, instructing the hardware to generate a STOP
	 *                    condition on the SDA line after the current byte transfer is finished.
	 *********************************************************************/

	void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx){
	    pI2Cx->CR1 |= (1 << I2C_CR1_STOP);

	}
	/*
	 * Document each function and parameters:
	 */
	/*********************************************************************
	 * @fn              - I2C_SlaveEnableOrDisableCallBackEvents
	 *
	 * @brief           - Enables or disables I2C event/error interrupts for slave mode callbacks.
	 *
	 * @param[in]       - pI2Cx: Base address of the I2C peripheral.
	 * @param[in]       - En_or_Di: ENABLE or DISABLE macro.
	 *
	 * @return          - None
	 *
	 * @Note            - Affects event (ITEVTEN), buffer (ITBUFEN), and error (ITERREN) interrupt enable bits.
	 *
	 * @logic           - If ENABLE: Sets ITEVTEN, ITBUFEN, and ITERREN bits in CR2 so the slave
	 *                    can respond to address match, data request, receive, and error events via IRQ.
	 *                    If DISABLE: Clears these bits to stop event/error interrupts for the slave.
	 *********************************************************************/
	void I2C_SlaveEnableOrDisableCallBackEvents(I2C_RegDef_t *pI2Cx,uint8_t En_or_Di){
		if(En_or_Di==ENABLE){
			pI2Cx->CR2 |=(1<<I2C_CR2_ITEVTEN);
			pI2Cx->CR2 |=(1<<I2C_CR2_ITBUFEN);
			pI2Cx->CR2 |=(1<<I2C_CR2_ITERREN);
		}
		else{
			pI2Cx->CR2 &= ~(1<<I2C_CR2_ITEVTEN);
			pI2Cx->CR2 &= ~(1<<I2C_CR2_ITBUFEN);
			pI2Cx->CR2 &= ~(1<<I2C_CR2_ITERREN);
		}
	}

	/*
	 * Document each function and parameters:
	 */
	/*********************************************************************
	 * @fn              - I2C_CloseSendData
	 *
	 * @brief           - Closes I2C transmission in interrupt mode and resets Tx parameters.
	 *
	 * @param[in]       - pI2CHandle: Pointer to I2C handle structure.
	 *
	 * @return          - None
	 *
	 * @Note            - Should be called internally after TXE/BTF handling when TxLen reaches 0.
	 *
	 * @logic           - Disables ITBUFEN and ITEVTEN bits in CR2 to stop TX interrupts,
	 *                    sets TxRxState to READY, clears pTxBuffer pointer and resets TxLen to 0.
	 *********************************************************************/

	void I2C_CloseSendData(I2C_Handle_t *pI2CHandle){//from the fastBIT gitHub
		//disable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITBUFEN);

		// disable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITEVTEN);


		pI2CHandle->TxRxState = I2C_READY;
		pI2CHandle->pTxBuffer = NULL;
		pI2CHandle->TxLen = 0;


	}
	/*
	 * Document each function and parameters:
	 */
	/*********************************************************************
	 * @fn              - I2C_CloseReceiveData
	 *
	 * @brief           - Closes I2C reception in interrupt mode and resets Rx parameters.
	 *
	 * @param[in]       - pI2CHandle: Pointer to I2C handle structure.
	 *
	 * @return          - None
	 *
	 * @Note            - Should be called internally after RXNE handling when RxLen reaches 0.
	 *
	 * @logic           - Disables ITBUFEN and ITEVTEN in CR2 to stop RX interrupts,
	 *                    sets TxRxState to READY, clears pRxBuffer pointer and resets RxLen and RxSize to 0,
	 *                    re-enables ACK if configured in I2C_Config.I2C_AckControl.
	 *********************************************************************/

	void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle){//from the fastBIT gitHub
		//Implement the code to disable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to disable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITEVTEN);

		pI2CHandle->TxRxState = I2C_READY;
		pI2CHandle->pRxBuffer = NULL;
		pI2CHandle->RxLen = 0;
		pI2CHandle->RxSize = 0;

		if(pI2CHandle->I2C_Config.I2C_AckControl == I2C_ACK_EN)
		{
			I2C_ACKControl(pI2CHandle->pI2Cx,ENABLE);
		}

	}



	/*
	 * Document each function and parameters:
	 */
	/*********************************************************************
	 * @fn              - I2C_PeriClockControl
	 *
	 * @brief           - Enables or disables the peripheral clock for the specified I2C port.
	 *
	 * @param[in]       - pI2Cx: Base address of the I2C peripheral (I2C1, I2C2, or I2C3).
	 * @param[in]       - En_or_Di: ENABLE or DISABLE macro.
	 *
	 * @return          - None
	 *
	 * @Note            - Must be called before any I2C register access.
	 *
	 * @logic           - Compares pI2Cx to I2C1, I2C2, or I2C3, then calls the matching RCC macro
	 *                    to set or clear the corresponding bit in RCC APB1ENR.
	 *********************************************************************/

void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t En_or_Di){

	if (En_or_Di == ENABLE) {
	    if (pI2Cx == I2C1) {
	        I2C1_PCLK_EN();
	    }
	    else if (pI2Cx == I2C2) {
	        I2C2_PCLK_EN();
	    }
	    else if (pI2Cx == I2C3) {
	        I2C3_PCLK_EN();
	    }
	}
	else {
	    if (pI2Cx == I2C1) {
	        I2C1_PCLK_DIS();
	    }
	    else if (pI2Cx == I2C2) {
	        I2C2_PCLK_DIS();
	    }
	    else if (pI2Cx == I2C3) {
	        I2C3_PCLK_DIS();
	    }
	}


}
/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_Init
 *
 * @brief           - Initializes the I2C peripheral with configuration from handle.
 *
 * @param[in]       - pI2CHandle: Pointer to I2C handle structure containing config parameters.
 *
 * @return          - None
 *
 * @Note            - Configures CR1, CR2, OAR1, CCR, and TRISE registers based on desired speed and mode.
 *
 * @logic           - Enables I2C peripheral clock via I2C_PeriClockControl().
 *                    Sets ACK control in CR1 based on I2C_AckControl.
 *                    Calculates PCLK1 frequency and writes it to CR2.FREQ.
 *                    Sets OAR1 with device own address (left-shifted) and bit 14 set.
 *                    Computes CCR value depending on standard/fast mode and duty cycle.
 *                    Programs CCR register for speed configuration.
 *                    Calculates TRISE for maximum allowed SCL rise time per mode and writes to TRISE register.
 *********************************************************************/


/*
 *
 * this function is used to calculate the vale of the clock for the I2C init
 * logic is gathered from the clock tree
 *
 * using the rcc regs
 * and SWS we can
 *
 * abp preScalar are found in rcc clock cofig reg
 * like prescalar one is PPRE1*/


void I2C_Init(I2C_Handle_t *pI2CHandle){

	uint32_t tempReg=0;

	//enable clock
	I2C_PeriClockControl(pI2CHandle->pI2Cx,ENABLE);

	tempReg|=pI2CHandle->I2C_Config.I2C_AckControl<<10;//move to 10 position
	//emable or disable acking

	pI2CHandle->pI2Cx->CR1=tempReg;

	//config FREQ field of CR2
	//used to decide the frequency of the abp1

	tempReg=0;
	tempReg=RCC_GetPCLK1Value()/1000000U;

	pI2CHandle->pI2Cx->CR2=(tempReg &0x3F);//mass eveythiny except first five because FREQ takes up 5 bits

	//program ODR which is used to store the slave address(devide own address)

	//if device acts as slave
	tempReg=0;
	tempReg=pI2CHandle->I2C_Config.I2C_DeviceAddress<<1;
	tempReg|=(1<<14);//the reference manual says should be kept at 1
	pI2CHandle->pI2Cx->OAR1=tempReg;

	//calcualting the CCR reg
	uint16_t ccr_val=0;
	tempReg=0;

	if(pI2CHandle->I2C_Config.I2C_SCLSpeed<=I2C_SCL_SPEED_SM){
		//mode is in standard mode
		ccr_val=(RCC_GetPCLK1Value()/(2*pI2CHandle->I2C_Config.I2C_SCLSpeed));
		tempReg|=(ccr_val &0xFFF);
	}
	else{

		tempReg|=(1<<15);
		tempReg|=(pI2CHandle->I2C_Config.I2C_FMDutyCycle<<14);
		if(pI2CHandle->I2C_Config.I2C_FMDutyCycle==I2C_FM_DUTY_2){
			ccr_val=(RCC_GetPCLK1Value()/(3*pI2CHandle->I2C_Config.I2C_SCLSpeed));
		}
		else{
			ccr_val=(RCC_GetPCLK1Value()/(25*pI2CHandle->I2C_Config.I2C_SCLSpeed));
		}
		tempReg|=(ccr_val &0xFFF);
	}
	pI2CHandle->pI2Cx->CCR=tempReg;

	//TRISE config
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed<=I2C_SCL_SPEED_SM){
		//mode is standard mode
		tempReg =(RCC_GetPCLK1Value()/1000000U)+1;
	}

	else{
			//mode is fast mode
		tempReg =(RCC_GetPCLK1Value()*300/ 1000000000U)+1;
	}
	pI2CHandle->pI2Cx->TRISE=tempReg & 0x3F;
}
/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_MasterSendData
 *
 * @brief           - Sends data as an I2C master in blocking mode.
 *
 * @param[in]       - pI2CHandle: Pointer to I2C handle structure.
 * @param[in]       - pTxBuffer: Pointer to transmit data buffer.
 * @param[in]       - Len: Number of bytes to send.
 * @param[in]       - slaveAdd: 7-bit slave address.
 * @param[in]       - Sr: Repeated start control (I2C_NO_SR or I2C_REPEATED_START).
 *
 * @return          - None
 *
 * @logic           - Generates START condition and waits for SB flag.
 *                    Sends slave address with write bit, waits for ADDR flag, then clears it.
 *                    Loops while Len > 0: waits for TXE flag, writes next byte from buffer to DR.
 *                    After all data sent, waits for TXE and BTF flags.
 *                    Generates STOP condition if Sr == I2C_NO_SR.
 *********************************************************************/

void I2C_MasterSendData(I2C_Handle_t *pI2CHandle,uint8_t *pTxBuffer, uint32_t Len, uint8_t slaveAdd,uint8_t Sr){

	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	//check SB flag in CR1
	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_SB_FLAG));

	//send the address of the slave RW bet set to 0
	I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx,slaveAdd);

	//confirm the address phase is complete by checking the ADDR flag in SR1
	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_ADDR_FLAG));

	//clear the ADDR flag
	I2C_ClearADDRFlag(pI2CHandle);

	//send the data until len is 0

	while(Len>0){

		while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_TXE_FLAG));//wait till TXE is set

		pI2CHandle->pI2Cx->DR= *pTxBuffer;//send data
		pTxBuffer++;
		Len--;
		//keep sending until len is 0
	}
	//when Len is 0 chekc if TXE is 1 and also BTF then generate the stop condition
	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_TXE_FLAG));//wait till TXE is set
	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_BTF_FLAG));//wait till BTF is set

	//stop condition
	if (Sr==I2C_NO_SR){
	I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
	}
}
/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_MasterReceiveData
 *
 * @brief           - Receives data as an I2C master in blocking mode.
 *
 * @param[in]       - pI2CHandle: Pointer to I2C handle structure.
 * @param[out]      - pRxBuffer: Pointer to receive buffer.
 * @param[in]       - Len: Number of bytes to receive.
 * @param[in]       - slaveAdd: 7-bit slave address.
 * @param[in]       - Sr: Repeated start control (I2C_NO_SR or I2C_REPEATED_START).
 *
 * @return          - None
 *
 * @logic           - Generates START condition and waits for SB flag.
 *                    Sends slave address with read bit, waits for ADDR flag.
 *                    If Len == 1: disables ACK, clears ADDR, waits for RXNE, generates STOP if required, reads DR into buffer.
 *                    If Len > 1: clears ADDR, loops until all bytes are read.
 *                    Before last 2 bytes: disables ACK and generates STOP if Sr == I2C_NO_SR.
 *                    Reads each received byte from DR into buffer until Len reaches 0.
 *                    Re-enables ACK if originally enabled in config.
 *********************************************************************/

void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle,uint8_t *pRxBuffer, uint32_t Len, uint8_t slaveAdd,uint8_t Sr){

	//generate the start condition
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);


	//confirm that the start condition is met by checking the SB flag in SR1
	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_SB_FLAG));


	//3. Send the address of the slave with r/wt bit set to R(1) (total 8 bits )
	I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx,slaveAdd);


	//4. wait until address phase is completed by checking the ADDR flag in teh SR1
	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_ADDR_FLAG));


	if (Len==1){
		//Disable ack
		I2C_ACKControl(pI2CHandle->pI2Cx,I2C_ACK_DIS);
		//clear the flag
		I2C_ClearADDRFlag(pI2CHandle);
		//wait until RXNE becomes 1
		while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_RXNE_FLAG));//wait till RXE is set

		if (Sr==I2C_NO_SR){
			I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
			}
		//read data in to buffer
		*pRxBuffer=pI2CHandle->pI2Cx->DR;

	}

	if (Len>1){
		//clear ADDR
		I2C_ClearADDRFlag(pI2CHandle);
		//read the data until Len becomes zero
		for (uint32_t i =Len ; i > 0 ; i--){

		while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_RXNE_FLAG));//wait till TXE is set

		if(i == 2){ //if last 2 bytes are remaining

		I2C_ACKControl(pI2CHandle->pI2Cx,I2C_ACK_DIS);

		//generate STOP condition I
		if (Sr==I2C_NO_SR){
			I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
			}
		}
		//read the data from data register in to buffer
		*pRxBuffer=pI2CHandle->pI2Cx->DR;

		//increment the buffer address
		pRxBuffer++;
		}
	}
	if(pI2CHandle->I2C_Config.I2C_AckControl==I2C_ACK_EN){
	//re-enable ack
	I2C_ACKControl(pI2CHandle->pI2Cx,I2C_ACK_EN);
	}

}

/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_MasterSendDataIT
 *
 * @brief           - Begins I2C master transmission in interrupt mode.
 *
 * @param[in]       - pI2CHandle: Pointer to I2C handle structure.
 * @param[in]       - pTxBuffer: Pointer to transmit buffer.
 * @param[in]       - Len: Number of bytes to send.
 * @param[in]       - slaveAdd: 7-bit slave address.
 * @param[in]       - Sr: Repeated start control.
 *
 * @return          - Previous bus state (I2C_READY, I2C_BUSY_IN_TX, I2C_BUSY_IN_RX).
 *
 * @logic           - Checks if bus is free (not busy in TX or RX).
 *                    Stores buffer pointer, length, and transfer details in handle.
 *                    Sets TxRxState to I2C_BUSY_IN_TX.
 *                    Generates START condition to trigger SB interrupt.
 *                    Enables ITBUFEN, ITEVTEN, and ITERREN bits in CR2 for interrupt-driven transfer.
 *********************************************************************/

uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pTxBuffer, uint32_t Len, uint8_t slaveAdd,uint8_t Sr){

	uint8_t busystate = pI2CHandle->TxRxState;

		if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
		{
			pI2CHandle->pTxBuffer = pTxBuffer;
			pI2CHandle->TxLen = Len;
			pI2CHandle->TxRxState = I2C_BUSY_IN_TX;
			pI2CHandle->DevAddr =slaveAdd ;
			pI2CHandle->Sr = Sr;

			//Implement code to Generate START Condition
			I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

			//Implement the code to enable ITBUFEN Control Bit
			pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);

			//Implement the code to enable ITEVFEN Control Bit
			pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITEVTEN);

			//Implement the code to enable ITERREN Control Bit
			pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITERREN);
		}
		return busystate;
}
/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_MasterReceiveDataIT
 *
 * @brief           - Begins I2C master reception in interrupt mode.
 *
 * @param[in]       - pI2CHandle: Pointer to I2C handle structure.
 * @param[out]      - pRxBuffer: Pointer to receive buffer.
 * @param[in]       - Len: Number of bytes to receive.
 * @param[in]       - slaveAdd: 7-bit slave address.
 * @param[in]       - Sr: Repeated start control.
 *
 * @return          - Previous bus state (I2C_READY, I2C_BUSY_IN_TX, I2C_BUSY_IN_RX).
 *
 * @logic           - Checks if bus is free.
 *                    Stores buffer pointer, length, Rx size, and transfer details in handle.
 *                    Sets TxRxState to I2C_BUSY_IN_RX.
 *                    Generates START condition to trigger SB interrupt.
 *                    Enables ITBUFEN, ITEVTEN, and ITERREN bits in CR2 for interrupt-driven reception.
 *********************************************************************/

uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pRxBuffer, uint32_t Len, uint8_t slaveAdd,uint8_t Sr){

	uint8_t busystate = pI2CHandle->TxRxState;

		if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX)){

			pI2CHandle->pRxBuffer = pRxBuffer;
			pI2CHandle->RxLen = Len;
			pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
			pI2CHandle->RxSize = Len; //Rxsize is used in the ISR code to manage the data reception
			pI2CHandle->DevAddr = slaveAdd;
			pI2CHandle->Sr = Sr;

			//Implement code to Generate START Condition
			I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

			//Implement the code to enable ITBUFEN Control Bit
			pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);


			//Implement the code to enable ITEVFEN Control Bit
			pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITEVTEN);


			//Implement the code to enable ITERREN Control Bit
			pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITERREN);
		}
		return busystate;
}


/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_DeInit
 *
 * @brief           - Resets the specified I2C peripheral to its default register state.
 *
 * @param[in]       - pI2Cx: Base address of I2C peripheral (I2C1, I2C2, I2C3).
 *
 * @return          - None
 *
 * @logic           - Matches pI2Cx to I2C1, I2C2, or I2C3 and calls the corresponding
 *                    reset macro (I2Cx_REG_RESET) to reset its registers via RCC.
 *********************************************************************/

void I2C_DeInit(I2C_RegDef_t *pI2Cx){

	if(pI2Cx == I2C1) {
	    I2C1_REG_RESET();
	}
	else if(pI2Cx == I2C2) {
	    I2C2_REG_RESET();
	}
	else if(pI2Cx == I2C3) {
	    I2C3_REG_RESET();
	}

}
/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_IRQInterruptConfig
 *
 * @brief           - Enables or disables a given I2C interrupt in the NVIC.
 *
 * @param[in]       - IRQNum: Interrupt number (from vector table).
 * @param[in]       - En_or_Di: ENABLE or DISABLE macro.
 *
 * @return          - None
 *
 * @logic           - If ENABLE: sets bit in NVIC ISERx register based on IRQ number range.
 *                    If DISABLE: sets bit in NVIC ICERx register to mask the interrupt.
 *********************************************************************/

void I2C_IRQInterruptConfig(uint8_t IRQNum, uint8_t En_or_Di){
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
 */
/*********************************************************************
 * @fn              - I2C_IRQPriorityConfig
 *
 * @brief           - Configures the priority of a given I2C interrupt in the NVIC.
 *
 * @param[in]       - IRQNum: Interrupt number.
 * @param[in]       - IRQPriority: Priority value (0 = highest).
 *
 * @return          - None
 *
 * @logic           - Calculates which IPR register index corresponds to the IRQ number.
 *                    Determines section within the IPR register (0-3) for the IRQ.
 *                    Shifts the priority value into the correct position based on
 *                    implemented priority bits and writes it into NVIC priority register.
 *********************************************************************/


// Configure IRQ
void I2C_IRQPriorityConfig(uint8_t IRQNum,uint32_t IRQPriority){
	//1. first lets find out the ipr register
	uint8_t iprx = IRQNum / 4;
	uint8_t iprx_section  = IRQNum %4 ;

	uint8_t shift_amount = ( 8 * iprx_section) + ( 8 - NUM_PRTY_BITS_IMPL) ;

	*(  NVIC_PR_BASE_ADD + iprx ) |=  ( IRQPriority << shift_amount );
}

/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_ACKControl
 *
 * @brief           - Enables or disables I2C acknowledge feature.
 *
 * @param[in]       - pI2Cx: Base address of the I2C peripheral.
 * @param[in]       - En_or_Di: I2C_ACK_EN or I2C_ACK_DIS.
 *
 * @return          - None
 *
 * @logic           - If I2C_ACK_EN: sets ACK bit in CR1 to send ACK after each received byte.
 *                    If I2C_ACK_DIS: clears ACK bit to send NACK after the current received byte.
 *********************************************************************/

void I2C_ACKControl(I2C_RegDef_t *pI2Cx, uint8_t En_or_Di){
	if(En_or_Di==I2C_ACK_EN){
		//enable
		pI2Cx->CR1|=(1<<I2C_CR1_ACK);
	}
	else{
		//Disable
		pI2Cx->CR1&=~(1<<I2C_CR1_ACK);

	}
}
/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_GetFlagStatus
 *
 * @brief           - Checks the status of a specific I2C status flag.
 *
 * @param[in]       - pI2Cx: Base address of the I2C peripheral.
 * @param[in]       - FlagName: Bit mask of the flag to check (from SR1).
 *
 * @return          - FLAG_SET or FLAG_RESET.
 *
 * @logic           - Reads SR1 register and performs bitwise AND with FlagName.
 *                    If non-zero, returns FLAG_SET; otherwise returns FLAG_RESET.
 *********************************************************************/

uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx , uint32_t FlagName)
{
	if(pI2Cx->SR1 & FlagName)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_ApplicationEventCallback
 *
 * @brief           - Weak function to handle application-specific I2C events.
 *
 * @param[in]       - pI2CHandle: Pointer to I2C handle structure.
 * @param[in]       - AppEvent: Event code (e.g., TX complete, RX complete, errors).
 *
 * @return          - None
 *
 * @Note            - User can override this function to implement custom event handling.
 *
 * @logic           - Default implementation is empty; called by driver during events and errors.
 *********************************************************************/

__attribute__((weak)) void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEvent){

}
/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_PeripheralControl
 *
 * @brief           - Enables or disables the I2C peripheral.
 *
 * @param[in]       - pI2Cx: Base address of the I2C peripheral.
 * @param[in]       - En_or_Di: ENABLE or DISABLE macro.
 *
 * @return          - None
 *
 * @logic           - If ENABLE: sets PE bit in CR1 to power up the peripheral.
 *                    If DISABLE: clears PE bit in CR1 to power down the peripheral.
 *********************************************************************/

void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t En_or_Di){

	if(En_or_Di == ENABLE)
	{
		pI2Cx->CR1 |= (1 << I2C_CR1_PE);
		//pI2cBaseAddress->CR1 |= I2C_CR1_PE_Bit_Mask;
	}else
	{
		pI2Cx->CR1 &= ~(1 << 0);
	}

}
/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_SlaveSendData
 *
 * @brief           - Sends a byte of data from an I2C slave.
 *
 * @param[in]       - pI2Cx: Base address of the I2C peripheral.
 * @param[in]       - data: Byte value to send.
 *
 * @return          - None
 *
 * @logic           - Writes the byte to the DR register, which is transmitted
 *                    to the master when the clock is generated.
 *********************************************************************/

void I2C_SlaveSendData(I2C_RegDef_t *pI2Cx,uint8_t data){
	pI2Cx->DR=data;//send data
}
/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_SlaveReceiveData
 *
 * @brief           - Reads a byte of data received by an I2C slave.
 *
 * @param[in]       - pI2Cx: Base address of the I2C peripheral.
 *
 * @return          - Received byte (uint8_t).
 *
 * @logic           - Reads DR register and returns its value to the caller.
 *********************************************************************/

uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2Cx){
	return (uint8_t)pI2Cx->DR;//return data
}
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
//helper function

static void I2C_MasterHandleTxeInterrupt(I2C_Handle_t *pI2CHandle){
	if(pI2CHandle->TxLen > 0){
		//load the data into DR
		pI2CHandle->pI2Cx->DR=*(pI2CHandle->pTxBuffer);
		//decrement the TxLen
		pI2CHandle->TxLen--;
		//increment the buffer
		pI2CHandle->pTxBuffer++;
	}
}
static void I2C_MasterHandleRxneInterrupt(I2C_Handle_t *pI2CHandle){
// check for Len = 1
       if (pI2CHandle->RxSize == 1) {
           *pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->DR;
           pI2CHandle->RxLen--;
       }

       if (pI2CHandle->RxSize > 1) {
           if (pI2CHandle->RxLen == 2) { // if last 2 bytes are remaining
               I2C_ACKControl(pI2CHandle->pI2Cx, I2C_ACK_DIS);
           }

           // read the data from data register into buffer
           *pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->DR;

           // increment the buffer address
           pI2CHandle->pRxBuffer++;

           pI2CHandle->RxLen--;
       }

       if (pI2CHandle->RxLen == 0) {
           // close data reception
           // generate stop condition
           if (pI2CHandle->Sr == I2C_NO_SR) {
               I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
           }

           I2C_CloseReceiveData(pI2CHandle);

           // notify the application
           I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_RX_COMPLT);
       }
}
/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_EV_IRQHandling
 *
 * @brief           - Handles all I2C event interrupts (master and slave modes).
 *
 * @param[in]       - pI2CHandle: Pointer to I2C handle structure.
 *
 * @return          - None
 *
 * @logic           - Checks event interrupt enable bits in CR2.
 *                    Handles SB flag (start condition sent) by executing address phase.
 *                    Handles ADDR flag by clearing it via SR1/SR2 read.
 *                    Handles BTF flag for TX complete: generates STOP if no repeated start, calls I2C_CloseSendData(), triggers TX complete callback.
 *                    Handles STOPF flag in slave mode: clears it and triggers stop callback.
 *                    Handles TXE flag: in master mode calls I2C_MasterHandleTxeInterrupt(), in slave mode triggers data request callback.
 *                    Handles RXNE flag: in master mode calls I2C_MasterHandleRxneInterrupt(), in slave mode triggers data receive callback.
 *********************************************************************/

void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle)//event can happen in all the events in the SR1 REGISTER
{

	uint32_t temp1,temp2,temp3;


	//Interrupt handling for both master and slave mode of a device
	temp1 = pI2CHandle->pI2Cx->CR2 &(1<<I2C_CR2_ITEVTEN);
	temp2 = pI2CHandle->pI2Cx->CR2 &(1<<I2C_CR2_ITBUFEN);

	temp3 = pI2CHandle->pI2Cx->SR1 &(1<<I2C_SR1_SB);


	//1. Handle For interrupt generated by SB event
	//	Note : SB flag is only applicable in Master mode

	if (temp1&&temp3){
		//SB flag is set
		//interrupt is generated because of SB event
		//execute address phase read and write
		if(pI2CHandle->TxRxState==I2C_BUSY_IN_TX){

			I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx,pI2CHandle->DevAddr);

		}
		else if(pI2CHandle->TxRxState==I2C_BUSY_IN_RX){

			I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx,pI2CHandle->DevAddr);

		}
	}

	//2. Handle For interrupt generated by ADDR event
	//Note : When master mode : Address is sent
	//		 When Slave mode   : Address matched with own address
	temp3 = pI2CHandle->pI2Cx->SR1 &(1<<I2C_SR1_ADDR );

	if (temp1&&temp3){
		//ADDR flag is set
		I2C_ClearADDRFlag(pI2CHandle);
	}

	//3. Handle For interrupt generated by BTF(Byte Transfer Finished) event

	temp3 = pI2CHandle->pI2Cx->SR1 &(1<<I2C_SR1_BTF);

	if (temp1&&temp3){//BTF is used to end the I2C transmittion
		//BTF flag is set
		if(pI2CHandle->TxRxState==I2C_BUSY_IN_TX){

			//make sure TXE is also set
			if(pI2CHandle->pI2Cx->SR1 &(1<<I2C_SR1_TXE )){
				//BTF and TXE are set
				//close the transmition by:
				//Generate stop condition
				if(pI2CHandle->TxLen==0){
					if(pI2CHandle->Sr==I2C_NO_SR){
						I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
					}
					//reset all member elements of the handle struct
					I2C_CloseSendData(pI2CHandle);//found at the top

					//Notify that all tranmistion is complete
					I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_TX_COMPLT);
					}
				}

			}
			else if(pI2CHandle->TxRxState==I2C_BUSY_IN_RX){
				;
			}
	}
	//4. Handle For interrupt generated by STOPF event
	// Note : Stop detection flag is applicable only slave mode . For master this flag will never be set
	temp3 = pI2CHandle->pI2Cx->SR1 &(1<<I2C_SR1_STOPF);
	//found in the STOPF section of the reference manual
	if (temp1&&temp3){
		//STOPF flag is set
		//clear the stop flag(read SR1 then write to CR1)
		//read is already made
		pI2CHandle->pI2Cx->CR1 |=0x0000;//clear the flag

		//notify that stop is generated by the master
		I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_STOP);


	}
	//5. Handle For interrupt generated by TXE event
	temp3 = pI2CHandle->pI2Cx->SR1 &(1<<I2C_SR1_TXE);

	if (temp1&& temp2&& temp3){
		//TXE flag is set
		if(pI2CHandle->pI2Cx->SR2 &(1<<I2C_SR2_MSL)){//check if device mode is in master

			if(pI2CHandle->TxRxState==I2C_BUSY_IN_TX){
				I2C_MasterHandleTxeInterrupt(pI2CHandle);
			}
		}
		else{			//for slave
			//check if the slave is in transmitter mode
			if(pI2CHandle->pI2Cx->SR2 &(1<<I2C_SR2_TRA )){
				I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_DATA_REQ);
			}
		}
	}
	// 6. Handle For interrupt generated by RXNE event
	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_RXNE);

	if (temp1 && temp2 && temp3) {
	    // RXNE flag is set
	    if (pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL)) { // check if device mode is in master
	        if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX) {

	        	I2C_MasterHandleRxneInterrupt(pI2CHandle);
	        }
	    }
	    else{//for slave
			//check if the slave is in receiver mode
	    	if(!(pI2CHandle->pI2Cx->SR2 &(1<<I2C_SR2_TRA))){
	    		I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_DATA_RCV);
	    	}
	    }
	}
}



/*
 * Document each function and parameters:
 */
/*********************************************************************
 * @fn              - I2C_ER_IRQHandling
 *
 * @brief           - Handles all I2C error interrupts.
 *
 * @param[in]       - pI2CHandle: Pointer to I2C handle structure.
 *
 * @return          - None
 *
 * @logic           - Checks ITERREN bit in CR2 to confirm error interrupts are enabled.
 *                    Checks and clears BERR (bus error) flag, triggers bus error callback.
 *                    Checks and clears ARLO (arbitration lost) flag, triggers arbitration lost callback.
 *                    Checks and clears AF (acknowledge failure) flag, triggers ACK failure callback.
 *                    Checks and clears OVR (overrun/underrun) flag, triggers overrun/underrun callback.
 *                    Checks and clears TIMEOUT flag, triggers timeout error callback.
 *********************************************************************/

void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle){//templet from the fastBit github

	uint32_t temp1,temp2;

    //Know the status of  ITERREN control bit in the CR2
	temp2 = (pI2CHandle->pI2Cx->CR2) & ( 1 << I2C_CR2_ITERREN);


/***********************Check for Bus error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1<< I2C_SR1_BERR);
	if(temp1  && temp2 )
	{
		//This is Bus error

		//Implement the code to clear the buss error flag
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_BERR);

		//Implement the code to notify the application about the error
	   I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_BERR);
	}

/***********************Check for arbitration lost error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_ARLO );
	if(temp1  && temp2)
	{
		//This is arbitration lost error

		//Implement the code to clear the arbitration lost error flag
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_ARLO);

		//Implement the code to notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_ARLO);
	}

/***********************Check for ACK failure  error************************************/

	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_AF);
	if(temp1  && temp2)
	{
		//This is ACK failure error

	    //clear the ACK failure error flag
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_AF);

		//notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_AF);

	}

/***********************Check for Overrun/underrun error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_OVR);
	if(temp1  && temp2)
	{
		//This is Overrun/underrun

	    //clear the Overrun/underrun error flag
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_OVR);

		//notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_OVR);

	}

/***********************Check for Time out error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_TIMEOUT);
	if(temp1  && temp2)
	{
		//This is Time out error

	    //clear the Time out error flag
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_TIMEOUT);

		//notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_TIMEOUT);

	}

}
