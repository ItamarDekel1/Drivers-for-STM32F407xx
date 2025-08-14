/*
 * stm32f407xx_RCC_driver.c
 *
 *  Created on: Aug 11, 2025
 *      Author: itamar dekel
 */

#include <stm32f407xx_RCC_driver.h>

uint16_t AHB_Pre_Scalar[8]={2,4,8,16,64,128,256,512};
uint16_t APB1_Pre_Scalar[8]={2,4,8,16,64,128,256,512};

/*********************************************************************
 * @fn      		  - RCC_GetPCLK1Value
 *
 * @brief             - Returns the current value of the APB1 peripheral clock (PCLK1)
 *
 * @param[in]         - None
 *
 * @return            - PCLK1 clock value in Hz
 *
 * @Note              - Reads the RCC_CFGR register to determine system clock source
 *                      and prescalers for AHB and APB1.
 *
 * @logic             - Determines the system clock source, calculates AHB and APB1 prescalers,
 *                      divides system clock by these prescalers to get PCLK1.
 */
uint32_t RCC_GetPCLK1Value(void){
    uint32_t pckl1,SysClk;
    uint8_t clkSource,temp,ahbp,apbp1;

    // Extract system clock source from RCC_CFGR bits 2 and 3
    clkSource =(RCC->CFGR>>2) &0x3; // shift second and third bit position to 0 and 1

    if(clkSource ==0){
        SysClk=16000000; // HSI selected (16 MHz)
    }
    else if(clkSource==1){
        SysClk=8000000;  // HSE selected (8 MHz)
    }
    else if(clkSource==2){
        SysClk=RCC_GetPLLOutputClock(); // PLL selected
    }

    // Extract AHB prescaler from RCC_CFGR bits 4-7
    temp =((RCC->CFGR>>4) &0xF); // mask only 4 bits
    if(temp<8){
        ahbp=1; // no division
    }
    else {
        temp =AHB_Pre_Scalar[temp-8]; // select proper AHB prescaler from table
    }

    // Extract APB1 prescaler from RCC_CFGR bits 10-12
    temp =(RCC->CFGR>>10) &0x7; // mask only 3 bits
    if(temp<4){
        apbp1=1; // no division
    }
    else {
        temp =APB1_Pre_Scalar[temp-4]; // select proper APB1 prescaler from table
    }

    // Calculate PCLK1 by dividing system clock by AHB and APB1 prescalers
    pckl1=(SysClk/ahbp)/apbp1;

    return pckl1;
}

/*********************************************************************
 * @fn      		  - RCC_GetPCLK2Value
 *
 * @brief             - Returns the current value of the APB2 peripheral clock (PCLK2)
 *
 * @param[in]         - None
 *
 * @return            - PCLK2 clock value in Hz
 *
 * @Note              - Reads RCC_CFGR to determine system clock and prescalers for AHB and APB2.
 *
 * @logic             - Determines system clock source, calculates AHB and APB2 prescalers,
 *                      divides system clock by these prescalers to get PCLK2.
 */
uint32_t RCC_GetPCLK2Value(void){
    uint32_t SystemClock=0,tmp,pclk2;
    uint8_t clk_src = ( RCC->CFGR >> 2) & 0X3; // extract system clock source bits
    uint8_t ahbp,apb2p;

    if(clk_src == 0)
    {
        SystemClock = 16000000; // HSI selected
    }else
    {
        SystemClock = 8000000;  // HSE selected
    }

    // Extract AHB prescaler from RCC_CFGR bits 4-7
    tmp = (RCC->CFGR >> 4 ) & 0xF; // mask 4 bits
    if(tmp < 0x08)
    {
        ahbp = 1; // no division
    }else
    {
        ahbp = AHB_Pre_Scalar[tmp-8]; // select AHB prescaler from table
    }

    // Extract APB2 prescaler from RCC_CFGR bits 13-15
    tmp = (RCC->CFGR >> 13 ) & 0x7; // mask 3 bits
    if(tmp < 0x04)
    {
        apb2p = 1; // no division
    }else
    {
        apb2p = APB1_Pre_Scalar[tmp-4]; // select APB2 prescaler from table
    }

    // Calculate PCLK2 by dividing system clock by AHB and APB2 prescalers
    pclk2 = (SystemClock / ahbp )/ apb2p;

    return pclk2;
}

/*********************************************************************
 * @fn      		  - RCC_GetPLLOutputClock
 *
 * @brief             - Returns the PLL output clock
 *
 * @param[in]         - None
 *
 * @return            - PLL clock value in Hz (currently returns 0)
 *
 * @Note              - PLL configuration not implemented yet.
 *
 * @logic             - Placeholder function; in a full implementation,
 *                      would calculate PLL output based on multipliers/dividers.
 */
uint32_t  RCC_GetPLLOutputClock()
{
    return 0;
}
