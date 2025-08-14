/*
 * 003externalBtnLED.c
 *
 *  Created on: Jul 22, 2025
 *      Author: itama
 */

#include "stm32f407xx.h" // Your MCU-specific header

#define HIGH 1
#define BUTTON_PRESSED HIGH

void delay(void) {
    for (uint32_t i = 0; i <= 500000 / 2; i++);
}

int main(void) {
    GPIO_Handle_t exGpioLED1, exGpioBtn1;

    // Enable peripheral clocks
    GPIO_PeriphClkCon(GPIOA, ENABLE); // LED on PA8
    GPIO_PeriphClkCon(GPIOB, ENABLE); // Button on PB12

    // Configure LED pin (PA8)
    exGpioLED1.pGPIOx = GPIOA;
    exGpioLED1.GPIO_Pin_Config.GPIO_PinNum = GPIO_PIN_NUM_8;
    exGpioLED1.GPIO_Pin_Config.GPIO_PinMode = GPIO_MODE_OUT;
    exGpioLED1.GPIO_Pin_Config.GPIO_PinSpeed = GPIO_SPEED_FAST;
    exGpioLED1.GPIO_Pin_Config.GPIO_PinOutPType = GPIO_OP_TYPE_PP;
    exGpioLED1.GPIO_Pin_Config.GPIO_PinUpPullDOWN = GPIO_NO_PUPD;

    // Configure Button pin (PB12)
    exGpioBtn1.pGPIOx = GPIOB;
    exGpioBtn1.GPIO_Pin_Config.GPIO_PinNum = GPIO_PIN_NUM_12;
    exGpioBtn1.GPIO_Pin_Config.GPIO_PinMode = GPIO_MODE_IN;
    exGpioBtn1.GPIO_Pin_Config.GPIO_PinSpeed = GPIO_SPEED_FAST;
    exGpioBtn1.GPIO_Pin_Config.GPIO_PinUpPullDOWN = GPIO_NO_PUPD;

    // Initialize GPIOs
    GPIO_Init(&exGpioLED1);
    GPIO_Init(&exGpioBtn1);

    while (1) {
        // Read from correct port and pin
        if (GPIO_Read_InPin(GPIOB, GPIO_PIN_NUM_12) == BUTTON_PRESSED) {
            delay(); // debounce
            GPIO_Toggle_Pin(GPIOA, GPIO_PIN_NUM_8); // Toggle correct LED pin
        }
    }

    return 0;
}
