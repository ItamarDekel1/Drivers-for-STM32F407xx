/*
 * 002LedButton.c
 *
 *  Created on: Jul 22, 2025
 *      Author: itama
 */

#include "stm32f407xx.h"//header file

#define HIGH 1
#define BUTTON_PRESSED HIGH

void delay (void){

	for (uint32_t i=0; i<=500000/2;i++);
}
int main(void){



	GPIO_Handle_t gpioLED1,gpioBtn1;

	GPIO_PeriphClkCon(GPIOD,ENABLE);
	GPIO_PeriphClkCon(GPIOA,ENABLE);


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



	while(1){

		if(GPIO_Read_InPin(GPIOA,GPIO_PIN_NUM_0)==BUTTON_PRESSED){

		delay();
		GPIO_Toggle_Pin(GPIOD,12);

		}
	}
	return 0;
}
