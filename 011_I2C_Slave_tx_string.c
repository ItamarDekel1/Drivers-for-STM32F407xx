/*
 * 011_I2C_read_arduino_test.c
 *
 *  Created on: Aug 8, 2025
 *      Author: itamar Dekel
 */

#include <stdint.h>
#include <string.h>
#include "stm32f407xx.h"

#define SLAVE_ADD 0x68
#define MY_ADD SLAVE_ADD


//random data
uint8_t Tx_buff[32]="STM32 slave mode test";


I2C_Handle_t I2C1Handle;
/*
 *
 * PB6 - SCL
 * PB9 - SDA
 * */
void GPIO_ButtonInit(void)
{
	GPIO_Handle_t GPIOBtn;

	GPIOBtn.pGPIOx = GPIOA;
	GPIOBtn.GPIO_Pin_Config.GPIO_PinNum = GPIO_PIN_NUM_0;
	GPIOBtn.GPIO_Pin_Config.GPIO_PinMode = GPIO_MODE_IN;
	GPIOBtn.GPIO_Pin_Config.GPIO_PinSpeed= GPIO_SPEED_FAST;
	GPIOBtn.GPIO_Pin_Config.GPIO_PinUpPullDOWN= GPIO_PIN_PU;

	GPIO_Init(&GPIOBtn);
}


void I2C_GPIOInits(void){
	GPIO_Handle_t I2CPins;

	I2CPins.pGPIOx=GPIOB;
	I2CPins.GPIO_Pin_Config.GPIO_PinMode=GPIO_MODE_ALTFN;
	I2CPins.GPIO_Pin_Config.GPIO_PinOutPType=GPIO_OP_TYPE_OD;
	I2CPins.GPIO_Pin_Config.GPIO_PinUpPullDOWN=GPIO_PIN_PU;
	I2CPins.GPIO_Pin_Config.GPIO_PinAltFuncMode=4;
	I2CPins.GPIO_Pin_Config.GPIO_PinSpeed=GPIO_SPEED_FAST;

	//scl
	I2CPins.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_6;
	GPIO_Init(&I2CPins);

	//sda
	I2CPins.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_9;
	GPIO_Init(&I2CPins);
}

void I2C1_Init(void){
	I2C1Handle.pI2Cx=I2C1;
	I2C1Handle.I2C_Config.I2C_AckControl=I2C_ACK_EN;
	I2C1Handle.I2C_Config.I2C_DeviceAddress=MY_ADD;//refer to table in the devide datasheet to see if address is allowed
	I2C1Handle.I2C_Config.I2C_FMDutyCycle=I2C_FM_DUTY_2;
	I2C1Handle.I2C_Config.I2C_SCLSpeed=	I2C_SCL_SPEED_SM;


	I2C_Init(&I2C1Handle);


}

int main (void){



	GPIO_ButtonInit();


	//I2C pin inits
	I2C_GPIOInits();

	//I2C peripheral config
	I2C1_Init();

	//I2C IRQ config
	I2C_IRQInterruptConfig(IRQ_NO_I2C1_EV,ENABLE);
	I2C_IRQInterruptConfig(IRQ_NO_I2C1_ER,ENABLE);

	I2C_SlaveEnableOrDisableCallBackEvents(I2C1,ENABLE);

	//enable I2C peripheral
	I2C_PeriClockControl(I2C1,ENABLE);//pe is 1

	I2C_ACKControl(I2C1,I2C_ACK_EN);//ack bit is 1 after pe is 1
	//wait for button press
	while(1);

 }

void I2C1_EV_IRQHandler (void){
	I2C_EV_IRQHandling(&I2C1Handle);

}
void I2C1_ER_IRQHandler(void){
	I2C_ER_IRQHandling(&I2C1Handle);

}

void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle,uint8_t AppEv)
{

	static uint8_t commandCode = 0;
	static  uint8_t Cnt = 0;

	if(AppEv == I2C_EV_DATA_REQ)
	{
		//Master wants some data. slave has to send it
		if(commandCode == 0x51)
		{
			//send the length information to the master
			I2C_SlaveSendData(pI2CHandle->pI2Cx,strlen((char*)Tx_buff));
		}else if (commandCode == 0x52)
		{
			//Send the contents of Tx_buf
			I2C_SlaveSendData(pI2CHandle->pI2Cx,Tx_buff[Cnt++]);

		}
	}else if (AppEv == I2C_EV_DATA_RCV)
	{
		//Data is waiting for the slave to read . slave has to read it
		commandCode = I2C_SlaveReceiveData(pI2CHandle->pI2Cx);

	}else if (AppEv == I2C_ERROR_AF)
	{
		//This happens only during slave txing .
		//Master has sent the NACK. so slave should understand that master doesnt need
		//more data.
		commandCode = 0xff;
		Cnt = 0;
	}
	else if (AppEv == I2C_EV_STOP)
	{
		//This happens only during slave reception .
		//Master has ended the I2C communication with the slave.
	}

}
