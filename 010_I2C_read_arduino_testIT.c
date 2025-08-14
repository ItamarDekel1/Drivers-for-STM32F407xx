/*
 * 009_I2C_read_arduino_test.c
 *
 *  Created on: Aug 5, 2025
 *      Author: itama
 */

#include <stdint.h>
#include <string.h>
#include "stm32f407xx.h"

extern void initialise_monitor_handles();

uint8_t rxComplt=RESET;


#define MY_ADD 0x61

#define SLAVE_ADD 0x68

//random data
uint8_t receive_buff[32];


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
	GPIOBtn.GPIO_Pin_Config.GPIO_PinUpPullDOWN= GPIO_NO_PUPD;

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

	//using
	initialise_monitor_handles();
	printf("Application is running\n");

	uint8_t commmandCode,len;


	GPIO_ButtonInit();


	//I2C pin inits
	I2C_GPIOInits();

	//I2C peripheral config
	I2C1_Init();

	//I2C IRQ config
	I2C_IRQInterruptConfig(IRQ_NO_I2C1_EV,ENABLE);
	I2C_IRQInterruptConfig(IRQ_NO_I2C1_ER,ENABLE);




	//enable I2C peripheral
	I2C_PeriClockControl(I2C1,ENABLE);//pe is 1

	I2C_ACKControl(I2C1,I2C_ACK_EN);//ack bit is 1 after pe is 1
	//wait for button press

	while(1)
		{
			//wait till button is pressed
			while( ! GPIO_Read_InPin(GPIOA,GPIO_PIN_NUM_0) );

			//to avoid button de-bouncing related issues 200ms of delay
			mdelay(400);

			commmandCode = 0x51;

			while(I2C_MasterSendDataIT(&I2C1Handle,&commmandCode,1,SLAVE_ADD,I2C_SR)!=I2C_READY);
			//wait becuse IT returns a state

			while(I2C_MasterReceiveDataIT(&I2C1Handle,&len,1,SLAVE_ADD,I2C_SR)!=I2C_READY);

			commmandCode = 0x52;
			while(I2C_MasterSendDataIT(&I2C1Handle,&commmandCode,1,SLAVE_ADD,I2C_SR)!=I2C_READY);

			while(I2C_MasterReceiveDataIT(&I2C1Handle,receive_buff,len,SLAVE_ADD,I2C_NO_SR)!= I2C_READY);

			rxComplt=RESET;

	        while(rxComplt != SET){//wait till rx is complete


	        }
			receive_buff[len+1] = '\0';

			printf("Data : %s",receive_buff);

			rxComplt=RESET;

		}
 }

void I2C1_EV_IRQHandler (void){
	I2C_EV_IRQHandling(&I2C1Handle);

}
void I2C1_ER_IRQHandler(void){
	I2C_ER_IRQHandling(&I2C1Handle);

}

void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEvent){

	   if(AppEvent == I2C_EV_TX_COMPLT)
	     {
	    	 printf("Tx is completed\n");
	     }else if (AppEvent == I2C_EV_RX_COMPLT)
	     {
	    	 printf("Rx is completed\n");
	    	 rxComplt = SET;

	     }else if (AppEvent == I2C_ERROR_AF)
	     {
	    	 printf("Error : Ack failure\n");
	    	 //in master ack failure happens when slave fails to send ack for the byte
	    	 //sent from the master.

	    	 //generate the stop condition to release the bus
	    	 I2C_CloseSendData(pI2CHandle);
	    	 I2C_GenerateStopCondition(I2C1);
	    	 while(1);
	     }
}
