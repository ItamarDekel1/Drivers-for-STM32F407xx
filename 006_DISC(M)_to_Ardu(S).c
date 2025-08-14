/*
 * 006_DISC(M)_to_Ardu(S).c
 *
 *  Created on: Jul 27, 2025
 *      Author: itamar
 */



#include "stm32f407xx.h"//header file developed by ITAMAR DEKEL
#include <string.h>

//button macros
#define HIGH 1
#define BUTTON_PRESSED HIGH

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
//	SPIPins.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_14;
//	GPIO_Init(&SPIPins);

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
	//GPIO_Handle_t gpioLED1;

/*
	gpioLED1.pGPIOx=GPIOD;
	gpioLED1.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_12 ;
	gpioLED1.GPIO_Pin_Config.GPIO_PinMode=GPIO_MODE_OUT;
	gpioLED1.GPIO_Pin_Config.GPIO_PinSpeed=GPIO_SPEED_FAST;
	gpioLED1.GPIO_Pin_Config.GPIO_PinOutPType=GPIO_OP_TYPE_PP ;
	gpioLED1.GPIO_Pin_Config.GPIO_PinUpPullDOWN=GPIO_NO_PUPD;
*/
	gpioBtn1.pGPIOx=GPIOA;
	gpioBtn1.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_0;
	gpioBtn1.GPIO_Pin_Config.GPIO_PinMode=GPIO_MODE_IN;
	gpioBtn1.GPIO_Pin_Config.GPIO_PinSpeed=GPIO_SPEED_FAST;
	gpioBtn1.GPIO_Pin_Config.GPIO_PinUpPullDOWN=GPIO_NO_PUPD;


//	GPIO_Init(&gpioLED1);
	GPIO_Init(&gpioBtn1);
}


int main(void){


	char userData[]="HI ITAMAR";
	uint8_t dataLen=strlen(userData);

	Button_and_LED_Init();

	SPI_GPIOInit();

	SPI2_Init();
	/*
	 * Making SSOE 1 enables the NSS Pin
	 */
	SPI_SSOE_CONFIG(SPI2,ENABLE);
	while(1){

		while (!(GPIO_Read_InPin(GPIOA,GPIO_PIN_NUM_0)));
		mdelay(200);

		//SPI_SSI_CONFIG(SPI2,ENABLE);


		//enable SPI2 peripheral
		SPI_PERIPH_CONRL(SPI2,ENABLE);

		//information length
		SPI_send_data(SPI2,&dataLen,1);

		SPI_send_data(SPI2,(uint8_t*)userData,strlen(userData));

		while(SPI_GetFlagStaus(SPI2,SPI_BUSY_FLAG));
		//disable SPI2
		SPI_PERIPH_CONRL(SPI2,DISABLE);

	}

return 0;

}

