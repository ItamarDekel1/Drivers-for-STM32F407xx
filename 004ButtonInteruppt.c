/*
 * 004ButtonInteruppt.c
 *
 *  Created on: Jul 23, 2025
 *      Author: itama
 */


#include "stm32f407xx.h" // Your MCU-specific header
#include <string.h>
extern void EXTI9_5_IRQHandler(void);

#define HIGH 1
#define BUTTON_PRESSED HIGH

void delay(void) {
    for (uint32_t i = 0; i <= 500000 / 2; i++);
}

int main(void) {
    GPIO_Handle_t exGpioLED1, exGpioBtn1;
    memset(&exGpioLED1,0,sizeof(exGpioLED1));//set each member element of the structure to 0
    memset(&exGpioBtn1,0,sizeof(exGpioBtn1));//set each member element of the structure to 0

    // Enable peripheral clocks
    GPIO_PeriphClkCon(GPIOD, ENABLE); // LED on PA8

    // Configure LED pin (PA8)
    exGpioLED1.pGPIOx = GPIOD;
    exGpioLED1.GPIO_Pin_Config.GPIO_PinNum = GPIO_PIN_NUM_12;
    exGpioLED1.GPIO_Pin_Config.GPIO_PinMode = GPIO_MODE_OUT;
    exGpioLED1.GPIO_Pin_Config.GPIO_PinSpeed = GPIO_SPEED_FAST;
    exGpioLED1.GPIO_Pin_Config.GPIO_PinOutPType = GPIO_OP_TYPE_PP;
    exGpioLED1.GPIO_Pin_Config.GPIO_PinUpPullDOWN = GPIO_NO_PUPD;

    // Configure Button pin (PB12)
    exGpioBtn1.pGPIOx = GPIOD;
    exGpioBtn1.GPIO_Pin_Config.GPIO_PinNum = GPIO_PIN_NUM_5;
    exGpioBtn1.GPIO_Pin_Config.GPIO_PinMode = GPIO_MODE_IT_FALL	;
    exGpioBtn1.GPIO_Pin_Config.GPIO_PinSpeed = GPIO_SPEED_FAST;
    exGpioBtn1.GPIO_Pin_Config.GPIO_PinUpPullDOWN = GPIO_PIN_PU;

    // Initialize GPIOs
    GPIO_Init(&exGpioLED1);
    GPIO_Init(&exGpioBtn1);

    GPIO_Write_OtpPin(GPIOD,GPIO_PIN_NUM_12,RESET);
	//IRQ configuration
    GPIO_IRQPriorityConfig(IRQ_NO_EXTI9_5,NVIC_IRQ_PRTY15);
    GPIO_IRQInterruptConfig(IRQ_NO_EXTI9_5,ENABLE);


    while(1);



}

//ISR retrived from the startup code
void EXTI9_5_IRQHandler(void){

	delay();
	GPIO_IRQ_Handling(GPIO_PIN_NUM_5);
	GPIO_Toggle_Pin(GPIOD,GPIO_PIN_NUM_12);

}
