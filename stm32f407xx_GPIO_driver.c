/*
 * stm32f407xx_GPIO_driver.c
 *
 *  Created on: Jul 19, 2025
 *      Author: itama
 */

#include "stm32f407xx_GPIO_driver.h"

/*
 * Document each function and parameters:
 * */

/*********************************************************************
 * @fn      		  - GPIO_PeriphClkCon
 *
 * @brief             - Enables or disables the peripheral clock for the specified GPIO port
 *
 * @param[in]         - pGPIOx: Base address of the GPIO peripheral
 * @param[in]         - En_or_Di: ENABLE or DISABLE macro
 *
 * @return            - None
 *
 * @Note              - Must be called before using any GPIO functions
 */

void GPIO_PeriphClkCon(GPIO_RegDef_t *pGPIOx, uint8_t En_or_Di){

    if(En_or_Di == ENABLE){

        if(pGPIOx == GPIOA){
            GPIOA_PCLK_EN();
        }
        else if(pGPIOx == GPIOB){
            GPIOB_PCLK_EN();
        }
        else if(pGPIOx == GPIOC){
            GPIOC_PCLK_EN();
        }
        else if(pGPIOx == GPIOD){
            GPIOD_PCLK_EN();
        }
        else if(pGPIOx == GPIOE){
            GPIOE_PCLK_EN();
        }
        else if(pGPIOx == GPIOF){
            GPIOF_PCLK_EN();
        }
        else if(pGPIOx == GPIOG){
            GPIOG_PCLK_EN();
        }
        else if(pGPIOx == GPIOH){
            GPIOH_PCLK_EN();
        }
        else if(pGPIOx == GPIOI){
            GPIOI_PCLK_EN();
        }

    } else {  // Disable

        if(pGPIOx == GPIOA){
            GPIOA_PCLK_DIS();
        }
        else if(pGPIOx == GPIOB){
            GPIOB_PCLK_DIS();
        }
        else if(pGPIOx == GPIOC){
            GPIOC_PCLK_DIS();
        }
        else if(pGPIOx == GPIOD){
            GPIOD_PCLK_DIS();
        }
        else if(pGPIOx == GPIOE){
            GPIOE_PCLK_DIS();
        }
        else if(pGPIOx == GPIOF){
            GPIOF_PCLK_DIS();
        }
        else if(pGPIOx == GPIOG){
            GPIOG_PCLK_DIS();
        }
        else if(pGPIOx == GPIOH){
            GPIOH_PCLK_DIS();
        }
        else if(pGPIOx == GPIOI){
            GPIOI_PCLK_DIS();
        }
    }

}


/*********************************************************************
 * @fn      		  - GPIO_Init
 *
 * @brief             - Initializes the given GPIO pin with specified settings
 *
 * @param[in]         - pGPIOHandle: Pointer to GPIO handle structure that contains the configuration info
 *
 * @return            - None
 *
 * @Note              - Must enable the peripheral clock before calling this
 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle){//Initialize the GPIO port/pin
	//configure the mode
	uint32_t temp =0;

	//enable clock
	GPIO_PeriphClkCon(pGPIOHandle->pGPIOx,ENABLE);

	if(pGPIOHandle->GPIO_Pin_Config.GPIO_PinMode<=GPIO_MODE_ANALOG){
		temp =(pGPIOHandle->GPIO_Pin_Config.GPIO_PinMode<<(2*pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum));
		/*each pin takes up 2 bits so if the number is 0 it
		 * would be at pin 0 if 1 it would be left shifted and be at pin 0
		 *
		 * this info comes from the GPIO output mode register
		 *  */
		pGPIOHandle->pGPIOx->MODER &= ~(0x3<<pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum);//clearing
		pGPIOHandle->pGPIOx->MODER|=temp;//setting
		//configures the mode of the GPIO Pin
	}

	//Interrupt modes
	else{

		if(pGPIOHandle->GPIO_Pin_Config.GPIO_PinMode==GPIO_MODE_IT_FALL){


			EXTI->FTSR |= (1<<pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum);
			EXTI->RTSR &= ~(1<<pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum);

		}
		else if(pGPIOHandle->GPIO_Pin_Config.GPIO_PinMode==GPIO_MODE_IT_RISE){

			EXTI->RTSR |= (1<<pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum);
			EXTI->FTSR &= ~(1<<pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum);
		}
		else if(pGPIOHandle->GPIO_Pin_Config.GPIO_PinMode==GPIO_MODE_IT_TRIG){
			EXTI->RTSR |= (1<<pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum);
			EXTI->FTSR |= (1<<pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum);
		}


		//configure the GPIO port slection SYSCFG_EXTICR
		/*
		 * the way this works is by referring to the SYSCFG internal register config
		 *
		 * each EXTI has a bit length of 4 so and they are separated in different EXTICR[number]
		 * each number has 4 EXTI ports
		 * we take a bin like PA14
		 * set it to temp 1 divide by 4 and get 3
		 * then do temp 2 14%4 and get 2
		 * the 3 means EXTICR3 and the 2 we multiply by 4 and get bit field 8 combine these to and we'll get
		 * the EXTI[number] we want
		 *  */

		uint32_t temp1 =pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum/4;
		uint32_t temp2 =pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum%4;

		uint8_t portcode =GPIO_BASE_ADD_TO_CODE(pGPIOHandle->pGPIOx);

		SYSCFG_PCLK_EN();
		SYSCFG->EXTICR[temp1]=portcode<<temp2*4;

		//Configure EXTI intrust using IMR
		EXTI->IMR |= (1<<pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum);


	}

	//configure the speed
	temp=0;
	temp = (pGPIOHandle->GPIO_Pin_Config.GPIO_PinSpeed<<(2*pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum));//each pin takes 2 bits
	pGPIOHandle->pGPIOx->OSPEEDER &= ~(0x3<<pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum);//clearing setting
	pGPIOHandle->pGPIOx->OSPEEDER|=temp;


	//configure the pull up and pull down
	temp=0;
	temp = (pGPIOHandle->GPIO_Pin_Config.GPIO_PinUpPullDOWN<<(2*pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum));//each pin takes 2 bits
	pGPIOHandle->pGPIOx->PUPDR &= ~(0x3<<pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum);//clearing
	pGPIOHandle->pGPIOx->PUPDR|=temp;//setting


	//configure the output type
	temp=0;
	temp = (pGPIOHandle->GPIO_Pin_Config.GPIO_PinOutPType<<(pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum));//each pin takes 2 bits
	pGPIOHandle->pGPIOx->OTYPER &= ~(0x1<<pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum);//clearing
	pGPIOHandle->pGPIOx->OTYPER|=temp;//setting

	/*configure the alt function
	 *
	 * alt function low register pins 0-7, afr[0]
	 * alt function high register pins 8-15, afr [1]
	 *
	 *
	 * */

	temp=0;
	if(pGPIOHandle->GPIO_Pin_Config.GPIO_PinMode == GPIO_MODE_ALTFN)
		{
			//configure the alt function registers.
			uint8_t temp1, temp2;

			temp1 = pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum / 8;
			temp2 = pGPIOHandle->GPIO_Pin_Config.GPIO_PinNum  % 8;
			pGPIOHandle->pGPIOx->AFR[temp1] &= ~(0xF << ( 4 * temp2 ) ); //clearing
			pGPIOHandle->pGPIOx->AFR[temp1] |= (pGPIOHandle->GPIO_Pin_Config.GPIO_PinAltFuncMode << ( 4 * temp2 ) );
		}


}

/*********************************************************************
 * @fn      		  - GPIO_DeInit
 *
 * @brief             - Resets all the GPIO registers for the specified port
 *
 * @param[in]         - pGPIOx: Base address of the GPIO peripheral
 *
 * @return            - None
 *
 * @Note              - Uses RCC AHB1 peripheral reset register
 */
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx){//deinitializing the GPIO port/pin

    if(pGPIOx == GPIOA){
        GPIOA_REG_RESET();
    }
    else if(pGPIOx == GPIOB){
    	GPIOB_REG_RESET();
    }
    else if(pGPIOx == GPIOC){
    	GPIOC_REG_RESET();
    }
    else if(pGPIOx == GPIOD){
    	GPIOD_REG_RESET();
    }
    else if(pGPIOx == GPIOE){
    	GPIOE_REG_RESET();
    }
    else if(pGPIOx == GPIOF){
    	GPIOF_REG_RESET();
    }
    else if(pGPIOx == GPIOG){
    	GPIOG_REG_RESET();
    }
    else if(pGPIOx == GPIOH){
    	GPIOH_REG_RESET();
    }
    else if(pGPIOx == GPIOI){
    	GPIOI_REG_RESET();
    }

}

/*********************************************************************
 * @fn      		  - GPIO_Read_InPin
 *
 * @brief             - Reads the value from a specific input pin
 *
 * @param[in]         - pGPIOx: Base address of the GPIO peripheral
 * @param[in]         - pinNum: GPIO pin number to read
 *
 * @return            - Boolean value: 0 (Low) or 1 (High)
 *
 * @Note              - None
 */
_Bool GPIO_Read_InPin(GPIO_RegDef_t *pGPIOx, uint8_t pinNum){
	uint8_t value;

	value =(uint8_t)(( pGPIOx->IDR>>pinNum) &0x00000001);

	return value;
}
/*********************************************************************
 * @fn      		  - GPIO_Read_InPort
 *
 * @brief             - Reads the entire 16-bit input port value
 *
 * @param[in]         - pGPIOx: Base address of the GPIO peripheral
 *
 * @return            - 16-bit value representing the entire input port
 *
 * @Note              - None
 */
uint16_t GPIO_Read_InPort(GPIO_RegDef_t *pGPIOx){
	uint16_t value;

	value =(uint16_t)( pGPIOx->IDR);

	return value;

}
/*********************************************************************
 * @fn      		  - GPIO_Write_OtpPin
 *
 * @brief             - Sets or clears a specific output pin
 *
 * @param[in]         - pGPIOx: Base address of the GPIO peripheral
 * @param[in]         - pinNum: GPIO pin number to write to
 * @param[in]         - val: Value to write (0 or 1)
 *
 * @return            - None
 *
 * @Note              - Only applicable for output mode pins
 */
void GPIO_Write_OtpPin(GPIO_RegDef_t *pGPIOx, uint8_t pinNum, uint8_t Val){
	if(Val ==PIN_SET){
		//write 1 to the chosen pin
		pGPIOx->ODR|=(1<<pinNum);

	}
	else {

		pGPIOx->ODR&=~(1<<pinNum);

	}
}
/*********************************************************************
 * @fn      		  - GPIO_Write_OtpPort
 *
 * @brief             - Writes a 16-bit value to the entire GPIO output port
 *
 * @param[in]         - pGPIOx: Base address of the GPIO peripheral
 * @param[in]         - Val: 16-bit value to write to the port
 *
 * @return            - None
 *
 * @Note              - All pins configured as output will be affected
 */
void GPIO_Write_OtpPort(GPIO_RegDef_t *pGPIOx, uint16_t Val){

	pGPIOx->ODR=Val;

}
/*********************************************************************
 * @fn      		  - GPIO_Toggle_Pin
 *
 * @brief             - Toggles the current state of the specified output pin
 *
 * @param[in]         - pGPIOx: Base address of the GPIO peripheral
 * @param[in]         - pinNum: GPIO pin number to toggle
 *
 * @return            - None
 *
 * @Note              - Useful for blinking LEDs or toggling control lines
 */
void GPIO_Toggle_Pin(GPIO_RegDef_t *pGPIOx, uint8_t pinNum){

	pGPIOx->ODR ^= (1<<pinNum);


}

/*********************************************************************
 * @fn      		  - GPIO_IRQ_Config
 *
 * @brief             - Configures the interrupt for a given IRQ number
 *
 * @param[in]         - IRQNum: IRQ number (from IRQ table in STM32 docs)
 * @param[in]         - IRQPriority: Priority of the IRQ (lower value = higher priority)
 * @param[in]         - En_or_Di: ENABLE or DISABLE macro
 *
 * @return            - None
 *
 * @Note              - Also configures NVIC settings for external interrupts
 *
 *
 *
 * for the following refer to the ARM CORTEX M4 guide
 *
 * refer to the nested vector interrupt controller
 */
void GPIO_IRQInterruptConfig(uint8_t IRQNum, uint8_t En_or_Di)
{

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

/*********************************************************************
 * @fn      		  - GPIO_IRQPriorityConfig
 *
 * @brief             - Configures the priority of a given IRQ number
 *                      in the NVIC interrupt priority register (IPRx).
 *
 * @param[in]         - IRQNum: IRQ number (position in vector table)
 * @param[in]         - IRQPriority: Priority level (0 = highest priority)
 *
 * @return            - None
 *
 * @Note              - The number of implemented priority bits is MCU-specific
 *                      and defined by NUM_PRTY_BITS_IMPL (e.g., 4 for STM32F4).
 *                      Only the upper bits of each 8-bit IPR field are used.
 *
 *********************************************************************/
void GPIO_IRQPriorityConfig(uint8_t IRQNum,uint32_t IRQPriority)
{
	//1. first lets find out the ipr register
	uint8_t iprx = IRQNum / 4;
	uint8_t iprx_section  = IRQNum %4 ;

	uint8_t shift_amount = ( 8 * iprx_section) + ( 8 - NUM_PRTY_BITS_IMPL) ;

	*(  NVIC_PR_BASE_ADD + iprx ) |=  ( IRQPriority << shift_amount );

}


/*********************************************************************
 * @fn      		  - GPIO_IRQ_Handling
 *
 * @brief             - Clears the interrupt pending bit for the given pin
 *
 * @param[in]         - pinNum: GPIO pin number whose interrupt occurred
 *
 * @return            - None
 *
 * @Note              - Should be called inside the ISR of the corresponding EXTI line
 *
 *
 */

//startup code provide weak ISRs but if we want the real ones we have to do it alone
void GPIO_IRQ_Handling(uint8_t pinNum){

		//clear the  exti pr register corresponidng to the pin number
		if(EXTI->PR & (1<<pinNum)){
			//clear
			EXTI->PR |=(1<<pinNum);
		}

}


void mdelay(uint32_t amount){

	for(uint32_t i =0; i<(amount *1000);i++);
}





