/*
 * 001LEDToggle.c
 *
 *  Created on: Jul 22, 2025
 *      Author: itamar
 */

#include "stm32f407xx.h"//header file


int main(void){

	GPIO_Handle_t gpioLED1;
	GPIO_Handle_t gpioLED2;
	GPIO_Handle_t gpioLED3;
	GPIO_Handle_t gpioLED4;

	GPIO_PeriphClkCon(GPIOD,ENABLE);

	gpioLED1.pGPIOx=GPIOD;
	gpioLED1.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_12 ;
	gpioLED1.GPIO_Pin_Config.GPIO_PinMode=GPIO_MODE_OUT;
	gpioLED1.GPIO_Pin_Config.GPIO_PinSpeed=GPIO_SPEED_FAST;
	gpioLED1.GPIO_Pin_Config.GPIO_PinOutPType=GPIO_OP_TYPE_PP ;
	gpioLED1.GPIO_Pin_Config.GPIO_PinUpPullDOWN=GPIO_NO_PUPD;

	gpioLED2.pGPIOx=GPIOD;
	gpioLED2.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_13 ;
	gpioLED2.GPIO_Pin_Config.GPIO_PinMode=GPIO_MODE_OUT;
	gpioLED2.GPIO_Pin_Config.GPIO_PinSpeed=GPIO_SPEED_FAST;
	gpioLED2.GPIO_Pin_Config.GPIO_PinOutPType=GPIO_OP_TYPE_PP ;
	gpioLED2.GPIO_Pin_Config.GPIO_PinUpPullDOWN=GPIO_NO_PUPD;

	gpioLED3.pGPIOx=GPIOD;
	gpioLED3.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_14 ;
	gpioLED3.GPIO_Pin_Config.GPIO_PinMode=GPIO_MODE_OUT;
	gpioLED3.GPIO_Pin_Config.GPIO_PinSpeed=GPIO_SPEED_FAST;
	gpioLED3.GPIO_Pin_Config.GPIO_PinOutPType=GPIO_OP_TYPE_PP ;
	gpioLED3.GPIO_Pin_Config.GPIO_PinUpPullDOWN=GPIO_NO_PUPD;

//LED 15 is configured in open drain configuration so a pull up resister is enabled
//intensity will be very small since the resistor is 40k o
	gpioLED4.pGPIOx=GPIOD;
	gpioLED4.GPIO_Pin_Config.GPIO_PinNum=GPIO_PIN_NUM_15 ;
	gpioLED4.GPIO_Pin_Config.GPIO_PinMode=GPIO_MODE_OUT;
	gpioLED4.GPIO_Pin_Config.GPIO_PinSpeed=GPIO_SPEED_FAST;
	gpioLED4.GPIO_Pin_Config.GPIO_PinOutPType=GPIO_OP_TYPE_OD ;
	gpioLED4.GPIO_Pin_Config.GPIO_PinUpPullDOWN=GPIO_PIN_PU;

	GPIO_Init(&gpioLED1);
	GPIO_Init(&gpioLED2);
	GPIO_Init(&gpioLED3);
	GPIO_Init(&gpioLED4);


	while(1){

		GPIO_Toggle_Pin(GPIOD,12);
		GPIO_Toggle_Pin(GPIOD,13);
		GPIO_Toggle_Pin(GPIOD,14);
		GPIO_Toggle_Pin(GPIOD,15);

		mdelay(500);
	}
}
