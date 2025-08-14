/*
 * 005SPItest.c
 *
 *  Created on: Jul 25, 2025
 *      Author: itama
 */
#include "stm32f407xx.h"//header file
#include <string.h>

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
//	SPIPins.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_12;
//	GPIO_Init(&SPIPins);

}

void SPI2_Init(void){

	SPI_Handle_t SPI2handle;

	SPI2handle.pSPIx=SPI2;
	SPI2handle.SPIConfig.SPI_BusConfig=SPI_BUS_CONFIG_FD;
	SPI2handle.SPIConfig.SPI_DeviceMode=SPI_DVC_MD_MASTER;
	SPI2handle.SPIConfig.SPI_SclkSpeed=SPI_SCLK_SPEED_DIV2;//Generate SCLK of 8MHz
	SPI2handle.SPIConfig.SPI_DFF=SPI_DFF_8BITS;
	SPI2handle.SPIConfig.SPI_CPOL=SPI_CPOL_LOW;
	SPI2handle.SPIConfig.SPI_CPHA=SPI_CPHA_LOW;
	SPI2handle.SPIConfig.SPI_SSM=SPI_SSM_SW_EN;//software slave management is enabled

	SPI_Init(&SPI2handle);
}


int main(void){

	char userData[]="HI ITAMAR";
	SPI_GPIOInit();

	SPI2_Init();

	SPI_SSI_CONFIG(SPI2,ENABLE);

	//enable SPI2 peripheral
	SPI_PERIPH_CONRL(SPI2,ENABLE);

	SPI_send_data(SPI2,(uint8_t*)userData,strlen(userData));

	SPI_PERIPH_CONRL(SPI2,DISABLE);

	while(1);


}
