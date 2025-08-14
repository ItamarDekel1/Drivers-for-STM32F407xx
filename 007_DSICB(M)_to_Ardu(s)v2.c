/*
 * 006_DISC(M)_to_Ardu(S)v2.c
 *
 *  Created on: Jul 27, 2025
 *      Author: itamar
 */



#include "stm32f407xx.h"//header file developed by ITAMAR DEKEL
#include <string.h>
#include <stdio.h>

//button macros
#define HIGH 1
#define BUTTON_PRESSED HIGH

//command codes
#define COMMAND_LED_CTRL      		0x50
#define COMMAND_SENSOR_READ      	0x51
#define COMMAND_LED_READ      		0x52
#define COMMAND_PRINT      			0x53
#define COMMAND_ID_READ      		0x54

#define LED_ON     1
#define LED_OFF    0

//arduino analog pins
#define ANALOG_PIN0 	0
#define ANALOG_PIN1 	1
#define ANALOG_PIN2 	2
#define ANALOG_PIN3 	3
#define ANALOG_PIN4 	4

//arduino led

#define LED_PIN  9

/*
 * PB15-MOSI
 * PB14-MISO
 * PB13-SCLK
 * PB12-SPI2_NSS
 *
 * ALT func mode : 5
 */
//configuration to GPIO pins
void SPI_GPIOInit(void){
	GPIO_Handle_t SPIPins;

	SPIPins.pGPIOx=GPIOB;
	SPIPins.GPIO_Pin_Config.GPIO_PinMode=GPIO_MODE_ALTFN;
	SPIPins.GPIO_Pin_Config.GPIO_PinAltFuncMode=5;
	SPIPins.GPIO_Pin_Config.GPIO_PinOutPType=GPIO_OP_TYPE_PP;
	SPIPins.GPIO_Pin_Config.GPIO_PinUpPullDOWN=GPIO_NO_PUPD;
	SPIPins.GPIO_Pin_Config.GPIO_PinSpeed=GPIO_SPEED_FAST;

	//CLK
	SPIPins.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_13;
	GPIO_Init(&SPIPins);

	//MOSI
	SPIPins.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_15;
	GPIO_Init(&SPIPins);

	//MISO
	SPIPins.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_14;
	GPIO_Init(&SPIPins);

	//SPI2_NSS
	SPIPins.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_12;
	GPIO_Init(&SPIPins);

}

void SPI2_Init(void){

	SPI_Handle_t SPI2handle;

	SPI2handle.pSPIx=SPI2;
	SPI2handle.SPIConfig.SPI_BusConfig=SPI_BUS_CONFIG_FD;
	SPI2handle.SPIConfig.SPI_DeviceMode=SPI_DVC_MD_MASTER;
	SPI2handle.SPIConfig.SPI_SclkSpeed=SPI_SCLK_SPEED_DIV8;//Generate SCLK of 8MHz
	SPI2handle.SPIConfig.SPI_DFF=SPI_DFF_8BITS;
	SPI2handle.SPIConfig.SPI_CPOL=SPI_CPOL_LOW;
	SPI2handle.SPIConfig.SPI_CPHA=SPI_CPHA_LOW;
	SPI2handle.SPIConfig.SPI_SSM=SPI_SSM_SW_DIS;//software slave management is disabled=hardware slave managment

	SPI_Init(&SPI2handle);
}

void Button_and_LED_Init(void){
	GPIO_Handle_t gpioBtn1;
	GPIO_Handle_t gpioLED1;


	gpioLED1.pGPIOx=GPIOD;
	gpioLED1.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_12 ;
	gpioLED1.GPIO_Pin_Config.GPIO_PinMode=GPIO_MODE_OUT;
	gpioLED1.GPIO_Pin_Config.GPIO_PinSpeed=GPIO_SPEED_FAST;
	gpioLED1.GPIO_Pin_Config.GPIO_PinOutPType=GPIO_OP_TYPE_PP ;
	gpioLED1.GPIO_Pin_Config.GPIO_PinUpPullDOWN=GPIO_NO_PUPD;

	gpioBtn1.pGPIOx=GPIOA;
	gpioBtn1.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_0;
	gpioBtn1.GPIO_Pin_Config.GPIO_PinMode=GPIO_MODE_IN;
	gpioBtn1.GPIO_Pin_Config.GPIO_PinSpeed=GPIO_SPEED_FAST;
	gpioBtn1.GPIO_Pin_Config.GPIO_PinUpPullDOWN=GPIO_NO_PUPD;


	GPIO_Init(&gpioLED1);
	GPIO_Init(&gpioBtn1);
}

uint8_t SPI_VerifyResponse(uint8_t ackbyte){
	if(ackbyte==0xF5){
		return 1;
	}
	else {
		return 0;
	}
}
uint8_t dummy_write = 0xff;
uint8_t dummy_read;

uint8_t commandCode =COMMAND_LED_CTRL;
uint8_t ackbyte;
uint8_t args[2];


void Send_Dummy(void){
	//dummy read because before we send a byte we need to clear RXNE
	SPI_receive_data(SPI2,&dummy_read,1);

	SPI_send_data(SPI2,&dummy_write,1);
	SPI_receive_data(SPI2,&ackbyte,1);
}
int main(void){




		//initialise_monitor_handles();

	printf("Application is running\n");


	Button_and_LED_Init();

	SPI_GPIOInit();

	SPI2_Init();

	printf("SPI Init. done\n");

	/*
	 * Making SSOE 1 enables the NSS Pin
	 */
	SPI_SSOE_CONFIG(SPI2,ENABLE);
	while(1){

		while (!(GPIO_Read_InPin(GPIOA,GPIO_PIN_NUM_0)));
		mdelay(500);

		//enable SPI2 peripheral
		SPI_PERIPH_CONRL(SPI2,ENABLE);

		//comand 1 is led cntrl send led number and value
		SPI_send_data(SPI2,&commandCode,1);
		//send some dummy 1 byte to fetch the response from slave

		Send_Dummy();

		if(SPI_VerifyResponse(ackbyte)){
			//send arguments
			args[0]=LED_PIN;
			args[1]=LED_ON;

			SPI_send_data(SPI2,args,2);//sends 2 bytes


		}
		//read analog pins from arduino
		while (!(GPIO_Read_InPin(GPIOA,GPIO_PIN_NUM_0)));
		mdelay(250);

		commandCode = COMMAND_SENSOR_READ;
		SPI_send_data(SPI2,&commandCode,1);

		Send_Dummy();

		if(SPI_VerifyResponse(ackbyte)){
			//send arguments
			args[0]=ANALOG_PIN0;
			SPI_send_data(SPI2,args,1);//sends 2 bytes

			//dummy read because before we send a byte we need to clear RXNE
			SPI_receive_data(SPI2,&dummy_read,1);

			mdelay(100);

			SPI_send_data(SPI2,&dummy_write,1);

			uint8_t analog_read;
			SPI_receive_data(SPI2,&analog_read,1);
		}

		while(SPI_GetFlagStaus(SPI2,SPI_BUSY_FLAG));
		//disable SPI2
		SPI_PERIPH_CONRL(SPI2,DISABLE);



	}

return 0;

}

