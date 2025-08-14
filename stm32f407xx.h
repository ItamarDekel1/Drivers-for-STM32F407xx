/**
 * @file    stm32f407xx.h
 * @brief   STM32F407xx microcontroller register definitions and peripheral mappings.
 *
 * @author  Itamar Dekel
 * @date    last updated 8/14/25
 *
 * @details
 * This header file provides a comprehensive definition of the STM32F407xx MCU, including:
 *   - Memory map: Flash, SRAM, ROM, etc.
 *   - Bus domains: APB1, APB2, AHB1, AHB2, etc.
 *   - Clock control and management macros
 *   - IRQ (Interrupt Request) number definitions
 *   - Peripheral register definition structures
 *   - Peripheral bit-level macros
 *
 * @note
 * All definitions and information are based on the STM32F407 reference manual
 * and datasheet. This file is designed for use with the STM32F407 Discovery board
 * for testing purposes.
 *
 * @remark
 * Specific register and peripheral information can be located in the
 * STM32F4xx Reference Manual under the "Register Description" sections.
 */



#ifndef INC_STM32F407XX_H_
#define INC_STM32F407XX_H_


//specific libraries
#include <stdint.h>
#include <stddef.h>


//--------------------------------------------processor specific details---------------------------------------

//ARM CORTEX M4 processor NVIC ISERx register address

#define NVIC_ISER0 		 ((volatile uint32_t*) 0xE000E100)
#define NVIC_ISER1 		 ((volatile uint32_t*) 0xE000E104)
#define NVIC_ISER2		 ((volatile uint32_t*) 0xE000E108)
#define NVIC_ISER3 		 ((volatile uint32_t*) 0xE000E10c)
#define NVIC_ISER4 		 ((volatile uint32_t*) 0xE000E110)
#define NVIC_ISER5 		 ((volatile uint32_t*) 0xE000E114)
#define NVIC_ISER6 		 ((volatile uint32_t*) 0xE000E118)

//ARM CORTEX M4 processor NVIC ICERx register address


#define NVIC_ICER0 		 ((volatile uint32_t*) 0xE000E180)
#define NVIC_ICER1 		 ((volatile uint32_t*) 0xE000E184)
#define NVIC_ICER2 		 ((volatile uint32_t*) 0xE000E188)
#define NVIC_ICER3 		 ((volatile uint32_t*) 0xE000E18c)

//priority reg base add

#define NVIC_PR_BASE_ADD ((volatile uint32_t*)0xE000E400)

/*Check the STM32F407 reference manual, section "Interrupts and events" or NVIC chapter.
 * It will confirm how many bits are actually implemented (usually 4 bits, meaning 16 priority levels).*/
#define NUM_PRTY_BITS_IMPL 4

//generic macros
#define ENABLE 			1
#define DISABLE 		0
#define SET				ENABLE
#define RESET			DISABLE
#define PIN_SET			SET
#define PIN_RESET 		RESET
#define FLAG_RESET		RESET
#define FLAG_SET		SET



//base address of flash and SRAM1 and 2,ROM, OTP, and main SRAM,

#define FLASH_BASEADD 		0x08000000U     // Base address of Flash memory (program storage)
#define SRAM1_BASEADD 		0x20000000U     // Base address of SRAM1 (main system RAM block)
#define SRAM2_BASEADD 		0x20001C00U     // Base address of SRAM2 (secondary RAM block)
#define ROM_ADD 			0x1FFF0000U     // Base address of system memory (contains bootloader, etc.)
#define OTP_ADD				0x1FFF7800U     // Base address of One-Time Programmable memory region
#define MSRAM_ADD 			SRAM1_BASEADD   // Main SRAM alias, mapped to SRAM1 base address

//base address for APBx and AHBx busses

#define PERIPH_BASE 		0x40000000U
#define APB1PERIPH_BASE		PERIPH_BASE
#define APB2PERIPH_BASE		0x40010000U
#define AHB1PERIPH_BASE		0x40020000U
#define AHB2PERIPH_BASE		0x50000000U

//base address for peripherals hanging on the AHB1 bus

#define GPIOA_BASEADD 		(AHB1PERIPH_BASE+0x0000)
#define GPIOB_BASEADD 		(AHB1PERIPH_BASE+0x0400)
#define GPIOC_BASEADD 		(AHB1PERIPH_BASE+0x0800)
#define GPIOD_BASEADD 		(AHB1PERIPH_BASE+0x0C00)
#define GPIOE_BASEADD 		(AHB1PERIPH_BASE+0x1000)
#define GPIOF_BASEADD 		(AHB1PERIPH_BASE+0x1400)
#define GPIOG_BASEADD 		(AHB1PERIPH_BASE+0x1800)
#define GPIOH_BASEADD		(AHB1PERIPH_BASE+0x1C00)
#define GPIOI_BASEADD 		(AHB1PERIPH_BASE+0x2000)
#define RCC_BASEADD         (AHB1PERIPH_BASE+0x3800)

//base address for peripherals hanging on the APB1 bus matrix

#define I2C1_BASEADD 		(APB1PERIPH_BASE+0x5400)
#define I2C2_BASEADD 		(APB1PERIPH_BASE+0x5800)
#define I2C3_BASEADD 		(APB1PERIPH_BASE+0x5C00)

#define SPI2_BASEADD 		(APB1PERIPH_BASE+0x3800)
#define SPI3_BASEADD 		(APB1PERIPH_BASE+0x3C00)

#define USART2_BASEADD 		(APB1PERIPH_BASE+0x4400)
#define USART3_BASEADD 		(APB1PERIPH_BASE+0x4800)

#define UART4_BASEADD 		(APB1PERIPH_BASE+0x4C00)
#define UART5_BASEADD 		(APB1PERIPH_BASE+0x5000)




//base address for peripherals hanging on the APB2 bus

#define EXTI_BASEADD		(APB2PERIPH_BASE+0x3C00)
#define SPI1_BASEADD		(APB2PERIPH_BASE+0x3000)
#define USART1_BASEADD		(APB2PERIPH_BASE+0x1000)
#define USART6_BASEADD		(APB2PERIPH_BASE+0x1400)
#define SYSCFG_BASEADD		(APB2PERIPH_BASE+0x3800)


         /*-----------------------------peripheral register structures-------------------------------------------*/

/*These are specifically used for stm32f407 so it may vary for different MCUs.
 *
 * information is referenced from the GPIO register map
 *
 * volatile is used for member elements */

//information is referenced from the GPIO register map
typedef struct{

	volatile uint32_t MODER;      // GPIO port mode register                          Offset: 0x00
	volatile uint32_t OTYPER;     // GPIO port output type register                   Offset: 0x04
	volatile uint32_t OSPEEDER;   // GPIO port output speed register                  Offset: 0x08
	volatile uint32_t PUPDR;      // GPIO port pull-up/pull-down register             Offset: 0x0C
	volatile uint32_t IDR;        // GPIO port input data register                    Offset: 0x10
	volatile uint32_t ODR;        // GPIO port output data register                   Offset: 0x14
	volatile uint32_t BSRR;       // GPIO port bit set/reset register                 Offset: 0x18
	volatile uint32_t LCKR;       // GPIO port configuration lock register            Offset: 0x1C
	volatile uint32_t AFR[2];     // GPIO alternate function registers                Offset: 0x20 (AFR[0] = AFRL), 0x24 (AFR[1] = AFRH)


}GPIO_RegDef_t;

// Peripheral register definition structure for SPI
typedef struct{

	volatile uint32_t CR1;       // Control register 1 (SPI configuration)
	volatile uint32_t CR2;       // Control register 2 (SPI configuration)
	volatile uint32_t SR;        // Status register
	volatile uint32_t DR;        // Data register (read/write data buffer)
	volatile uint32_t CRCPR;     // CRC polynomial register
	volatile uint32_t RXCRCR;    // RX CRC register (calculated CRC value for received data)
	volatile uint32_t TXCRCR;    // TX CRC register (calculated CRC value for transmitted data)
	volatile uint32_t I2SCFGR;   // I2S configuration register (if SPI is used in I2S mode)
	volatile uint32_t I2SPR;     // I2S prescaler register

} SPI_RegDef_t;


// Peripheral register definition structure for I2C
typedef struct{

	volatile uint32_t CR1;       // Control register 1 (I2C enable, ACK control, etc.)
	volatile uint32_t CR2;       // Control register 2 (peripheral clock frequency, interrupts)
	volatile uint32_t OAR1;      // Own address register 1
	volatile uint32_t OAR2;      // Own address register 2
	volatile uint32_t DR;        // Data register (read/write data buffer)
	volatile uint32_t SR1;       // Status register 1 (event & error flags)
	volatile uint32_t SR2;       // Status register 2 (bus state, address match, etc.)
	volatile uint32_t CCR;       // Clock control register (SCL speed configuration)
	volatile uint32_t TRISE;     // TRISE register (maximum rise time)
	volatile uint32_t FLTR;      // Filter register (digital/analog noise filter settings)

} I2C_RegDef_t;


// Peripheral register definition structure for USART
typedef struct{

	volatile uint32_t SR;         // Status register                                 Offset: 0x00
	volatile uint32_t DR;         // Data register (read/write data buffer)          Offset: 0x04
	volatile uint32_t BRR;        // Baud rate register                              Offset: 0x08
	volatile uint32_t CR1;        // Control register 1                              Offset: 0x0C
	volatile uint32_t CR2;        // Control register 2                              Offset: 0x10
	volatile uint32_t CR3;        // Control register 3                              Offset: 0x14
	volatile uint32_t GTPR;       // Guard time and prescaler register               Offset: 0x18

} USART_RegDef_t;
// Peripheral register definition structure for SYSCFG
typedef struct {

	volatile uint32_t MEMRMP;        // SYSCFG memory remap register                   Offset: 0x00
	volatile uint32_t PMC;           // SYSCFG peripheral mode configuration register  Offset: 0x04
	volatile uint32_t EXTICR[4];     // SYSCFG external interrupt configuration regs   Offset: 0x08–0x14 (EXTICR1–4)
	         uint32_t RESERVED1[2];  // Reserved                                       Offset: 0x18–0x1C
	volatile uint32_t CMPCR;         // Compensation cell control register             Offset: 0x20
	         uint32_t RESERVED2[2];  // Reserved                                       Offset: 0x24–0x28
	volatile uint32_t CFGR;          // SYSCFG configuration register                  Offset: 0x2C

} SYSCFG_RegDef_t;

// Peripheral register definition structure for EXTI
typedef struct {

	volatile uint32_t IMR;           // Interrupt mask register                        Offset: 0x00
	volatile uint32_t EMR;           // Event mask register                            Offset: 0x04
	volatile uint32_t RTSR;          // Rising trigger selection register              Offset: 0x08
	volatile uint32_t FTSR;          // Falling trigger selection register             Offset: 0x0C
	volatile uint32_t SWIER;         // Software interrupt event register              Offset: 0x10
	volatile uint32_t PR;            // Pending register                               Offset: 0x14

} EXTI_RegDef_t;

//information is referenced from the RCC register map
typedef struct {
    volatile uint32_t CR;             // Clock control register                           Offset: 0x00
    volatile uint32_t PLLCFGR;        // PLL configuration register                       Offset: 0x04
    volatile uint32_t CFGR;           // Clock configuration register                     Offset: 0x08
    volatile uint32_t CIR;            // Clock interrupt register                         Offset: 0x0C
    volatile uint32_t AHB1RSTR;       // AHB1 peripheral reset register                   Offset: 0x10
    volatile uint32_t AHB2RSTR;       // AHB2 peripheral reset register                   Offset: 0x14
    volatile uint32_t AHB3RSTR;       // AHB3 peripheral reset register                   Offset: 0x18
             uint32_t RESERVED1;      // Reserved                                          Offset: 0x1C
    volatile uint32_t APB1RSTR;       // APB1 peripheral reset register                   Offset: 0x20
    volatile uint32_t APB2RSTR;       // APB2 peripheral reset register                   Offset: 0x24
             uint32_t RESERVED2;      // Reserved                                          Offset: 0x28
             uint32_t RESERVED3;      // Reserved                                          Offset: 0x2C
    volatile uint32_t AHB1ENR;        // AHB1 peripheral clock enable register            Offset: 0x30
    volatile uint32_t AHB2ENR;        // AHB2 peripheral clock enable register            Offset: 0x34
    volatile uint32_t AHB3ENR;        // AHB3 peripheral clock enable register            Offset: 0x38
             uint32_t RESERVED4;      // Reserved                                          Offset: 0x3C
    volatile uint32_t APB1ENR;        // APB1 peripheral clock enable register            Offset: 0x40
    volatile uint32_t APB2ENR;        // APB2 peripheral clock enable register            Offset: 0x44
             uint32_t RESERVED5;      // Reserved                                          Offset: 0x48
             uint32_t RESERVED6;      // Reserved                                          Offset: 0x4C
    volatile uint32_t AHB1LPENR;      // AHB1 peripheral clock enable in low power mode   Offset: 0x50
    volatile uint32_t AHB2LPENR;      // AHB2 peripheral clock enable in low power mode   Offset: 0x54
    volatile uint32_t AHB3LPENR;      // AHB3 peripheral clock enable in low power mode   Offset: 0x58
             uint32_t RESERVED7;      // Reserved                                          Offset: 0x5C
    volatile uint32_t APB1LPENR;      // APB1 peripheral clock enable in low power mode   Offset: 0x60
    volatile uint32_t APB2LPENR;      // APB2 peripheral clock enable in low power mode   Offset: 0x64
             uint32_t RESERVED8;      // Reserved                                          Offset: 0x68
             uint32_t RESERVED9;      // Reserved                                          Offset: 0x6C
    volatile uint32_t BDCR;           // Backup domain control register                   Offset: 0x70
    volatile uint32_t CSR;            // Clock control & status register                  Offset: 0x74
             uint32_t RESERVED10;     // Reserved                                          Offset: 0x78
             uint32_t RESERVED11;     // Reserved                                          Offset: 0x7C
    volatile uint32_t SSCGR;          // Spread spectrum clock generation register        Offset: 0x80
    volatile uint32_t PLLI2SCFGR;     // PLLI2S configuration register                    Offset: 0x84
    volatile uint32_t PLLSAICFGR; 	  // PLLSAI configuration register                  Offset: 0x88
    volatile uint32_t DCKCFGR;        // Dedicated clocks configuration register        Offset: 0x8C
    volatile uint32_t CKGATENR;       // Clocks gated enable register                   Offset: 0x90
    volatile uint32_t DCKCFGR2;       // Dedicated clocks configuration register 2      Offset: 0x94

} RCC_RegDef_t;



//Peripheral definitions (base address typecasted to xxx RegDEF_t

#define GPIOA ((GPIO_RegDef_t*)GPIOA_BASEADD)
#define GPIOB ((GPIO_RegDef_t*)GPIOB_BASEADD)
#define GPIOC ((GPIO_RegDef_t*)GPIOC_BASEADD)
#define GPIOD ((GPIO_RegDef_t*)GPIOD_BASEADD)
#define GPIOE ((GPIO_RegDef_t*)GPIOE_BASEADD)
#define GPIOF ((GPIO_RegDef_t*)GPIOF_BASEADD)
#define GPIOG ((GPIO_RegDef_t*)GPIOG_BASEADD)
#define GPIOH ((GPIO_RegDef_t*)GPIOH_BASEADD)
#define GPIOI ((GPIO_RegDef_t*)GPIOI_BASEADD)

#define SPI1  				((SPI_RegDef_t*)SPI1_BASEADD)
#define SPI2  				((SPI_RegDef_t*)SPI2_BASEADD)
#define SPI3  				((SPI_RegDef_t*)SPI3_BASEADD)

#define I2C1  				((I2C_RegDef_t*)I2C1_BASEADD)
#define I2C2  				((I2C_RegDef_t*)I2C2_BASEADD)
#define I2C3  				((I2C_RegDef_t*)I2C3_BASEADD)

#define USART1  			((USART_RegDef_t*)USART1_BASEADD)
#define USART2  			((USART_RegDef_t*)USART2_BASEADD)
#define USART3  			((USART_RegDef_t*)USART3_BASEADD)
#define UART4  				((USART_RegDef_t*)UART4_BASEADD)
#define UART5  				((USART_RegDef_t*)UART5_BASEADD)
#define USART6  			((USART_RegDef_t*)USART6_BASEADD)



//Peripheral definitions (base address typecasted to RCC RegDEF_t

#define RCC 					((RCC_RegDef_t*)RCC_BASEADD)

#define EXTI					((EXTI_RegDef_t*)EXTI_BASEADD)

#define SYSCFG 					((SYSCFG_RegDef_t*)SYSCFG_BASEADD)



/*-----------------------------------------------------clock enabling macros-----------------------------------------*/

//GPIOx

#define GPIOA_PCLK_EN() (RCC->AHB1ENR |= (1<<0))
#define GPIOB_PCLK_EN() (RCC->AHB1ENR |= (1<<1))
#define GPIOC_PCLK_EN() (RCC->AHB1ENR |= (1<<2))
#define GPIOD_PCLK_EN() (RCC->AHB1ENR |= (1<<3))
#define GPIOE_PCLK_EN() (RCC->AHB1ENR |= (1<<4))
#define GPIOF_PCLK_EN() (RCC->AHB1ENR |= (1<<5))
#define GPIOG_PCLK_EN() (RCC->AHB1ENR |= (1<<6))
#define GPIOH_PCLK_EN() (RCC->AHB1ENR |= (1<<7))
#define GPIOI_PCLK_EN() (RCC->AHB1ENR |= (1<<8))

//clock for SYSCFG
#define SYSCFG_PCLK_EN()(RCC->APB2ENR |=(1<<14))

//I2Cx

#define I2C1_PCLK_EN() (RCC->APB1ENR |= (1<<21))
#define I2C2_PCLK_EN() (RCC->APB1ENR |= (1<<22))
#define I2C3_PCLK_EN() (RCC->APB1ENR |= (1<<23))



//SPIx

#define SPI1_PCLK_EN() (RCC->APB2ENR |= (1 << 12))
#define SPI2_PCLK_EN() (RCC->APB1ENR |= (1 << 14))
#define SPI3_PCLK_EN() (RCC->APB1ENR |= (1 << 15))
#define SPI4_PCLK_EN() (RCC->APB2ENR |= (1 << 13))

//clock enabling macros for USARTx

#define USART1_PCCK_EN() (RCC->APB2ENR |= (1 << 4))
#define USART2_PCCK_EN() (RCC->APB1ENR |= (1 << 17))
#define USART3_PCCK_EN() (RCC->APB1ENR |= (1 << 18))
#define UART4_PCCK_EN()  (RCC->APB1ENR |= (1 << 19))
#define UART5_PCCK_EN()  (RCC->APB1ENR |= (1 << 20))
#define USART6_PCCK_EN() (RCC->APB1ENR |= (1 << 5))

/*-----------------------------------------------------clock disabling macros-----------------------------------------*/
//GPIOx
#define GPIOA_PCLK_DIS() (RCC->AHB1ENR &= ~(1<<0))
#define GPIOB_PCLK_DIS() (RCC->AHB1ENR &= ~(1<<1))
#define GPIOC_PCLK_DIS() (RCC->AHB1ENR &= ~(1<<2))
#define GPIOD_PCLK_DIS() (RCC->AHB1ENR &= ~(1<<3))
#define GPIOE_PCLK_DIS() (RCC->AHB1ENR &= ~(1<<4))
#define GPIOF_PCLK_DIS() (RCC->AHB1ENR &= ~(1<<5))
#define GPIOG_PCLK_DIS() (RCC->AHB1ENR &= ~(1<<6))
#define GPIOH_PCLK_DIS() (RCC->AHB1ENR &= ~(1<<7))
#define GPIOI_PCLK_DIS() (RCC->AHB1ENR &= ~(1<<8))

//I2Cx
#define I2C1_PCLK_DIS() (RCC->APB1ENR &= ~(1<<21))
#define I2C2_PCLK_DIS() (RCC->APB1ENR &= ~(1<<22))
#define I2C3_PCLK_DIS() (RCC->APB1ENR &= ~(1<<23))

//SPIx

#define SPI1_PCLK_DIS() (RCC->APB2ENR &= ~(1 << 12))
#define SPI2_PCLK_DIS() (RCC->APB1ENR &= ~(1 << 14))
#define SPI3_PCLK_DIS() (RCC->APB1ENR &= ~(1 << 15))
#define SPI4_PCLK_DIS() (RCC->APB2ENR &= ~(1 << 13))

//USARTx / UARTx

#define USART1_PCCK_DIS() (RCC->APB2ENR &= ~(1 << 4))
#define USART2_PCCK_DIS() (RCC->APB1ENR &= ~(1 << 17))
#define USART3_PCCK_DIS() (RCC->APB1ENR &= ~(1 << 18))
#define UART4_PCCK_DIS()  (RCC->APB1ENR &= ~(1 << 19))
#define UART5_PCCK_DIS()  (RCC->APB1ENR &= ~(1 << 20))
#define USART6_PCCK_DIS() (RCC->APB1ENR &= ~(1 << 5))

/*
 *
 * macros to reset GPIOx peripherals
 *
 * */
//using the do while condition 0 loop
#define GPIOA_REG_RESET()				do{(RCC->AHB1RSTR |=(1<<0)); (RCC->AHB1RSTR &=~(1<<0)); } while(0)
#define GPIOB_REG_RESET()				do{(RCC->AHB1RSTR |=(1<<1)); (RCC->AHB1RSTR &=~(1<<1)); } while(0)
#define GPIOC_REG_RESET()				do{(RCC->AHB1RSTR |=(1<<2)); (RCC->AHB1RSTR &=~(1<<2)); } while(0)
#define GPIOD_REG_RESET()				do{(RCC->AHB1RSTR |=(1<<3)); (RCC->AHB1RSTR &=~(1<<3)); } while(0)
#define GPIOE_REG_RESET()				do{(RCC->AHB1RSTR |=(1<<4)); (RCC->AHB1RSTR &=~(1<<4)); } while(0)
#define GPIOF_REG_RESET()				do{(RCC->AHB1RSTR |=(1<<5)); (RCC->AHB1RSTR &=~(1<<5)); } while(0)
#define GPIOG_REG_RESET()				do{(RCC->AHB1RSTR |=(1<<6)); (RCC->AHB1RSTR &=~(1<<6)); } while(0)
#define GPIOH_REG_RESET()				do{(RCC->AHB1RSTR |=(1<<7)); (RCC->AHB1RSTR &=~(1<<7)); } while(0)
#define GPIOI_REG_RESET()				do{(RCC->AHB1RSTR |=(1<<8)); (RCC->AHB1RSTR &=~(1<<8)); } while(0)


#define SPI1_REG_RESET()   				do{(RCC->APB2ENR |=(1<<12)); (RCC->APB2ENR &=~(1<<12)); } while(0)
#define SPI2_REG_RESET()				do{(RCC->APB1ENR |=(1<<14)); (RCC->APB1ENR &=~(1<<14)); } while(0)
#define SPI3_REG_RESET()				do{(RCC->APB1ENR |=(1<<15)); (RCC->APB1ENR &=~(1<<15)); } while(0)

#define I2C1_REG_RESET()   				do{(RCC->APB1ENR |=(1<<21)); (RCC->APB1ENR &=~(1<<21)); } while(0)
#define I2C2_REG_RESET()				do{(RCC->APB1ENR |=(1<<22)); (RCC->APB1ENR &=~(1<<22)); } while(0)
#define I2C3_REG_RESET()				do{(RCC->APB1ENR |=(1<<23)); (RCC->APB1ENR &=~(1<<23)); } while(0)

#define USART1_REG_RESET()				do{(RCC->APB2ENR |=(1<<4)); (RCC->APB2ENR &=~(1<<4)); } while(0)
#define USART2_REG_RESET()				do{(RCC->APB1ENR |=(1<<17)); (RCC->APB1ENR &=~(1<<17)); } while(0)
#define USART3_REG_RESET()				do{(RCC->APB1ENR |=(1<<18)); (RCC->APB1ENR &=~(1<<18)); } while(0)
#define UART4_REG_RESET()				do{(RCC->APB1ENR |=(1<<19)); (RCC->APB1ENR &=~(1<<19)); } while(0)
#define UART5_REG_RESET()				do{(RCC->APB1ENR |=(1<<20)); (RCC->APB1ENR &=~(1<<20)); } while(0)
#define USART6_REG_RESET()				do{(RCC->APB1ENR |=(1<<5)); (RCC->APB1ENR &=~(1<<5)); } while(0)

//conditional or terinary operators in C
#define GPIO_BASE_ADD_TO_CODE(x) ( \
    (x) == GPIOA ? 0 : \
    (x) == GPIOB ? 1 : \
    (x) == GPIOC ? 2 : \
    (x) == GPIOD ? 3 : \
    (x) == GPIOE ? 4 : \
    (x) == GPIOF ? 5 : \
    (x) == GPIOG ? 6 : \
    (x) == GPIOH ? 7 : \
    (x) == GPIOI ? 8 : 0 )

//IRQ numbers for stm32f407 MCU found in vector table
// External interrupt IRQ numbers
#define IRQ_NO_EXTI0        6   // EXTI Line0 Interrupt
#define IRQ_NO_EXTI1        7   // EXTI Line1 Interrupt
#define IRQ_NO_EXTI2        8   // EXTI Line2 Interrupt
#define IRQ_NO_EXTI3        9   // EXTI Line3 Interrupt
#define IRQ_NO_EXTI4        10  // EXTI Line4 Interrupt
#define IRQ_NO_EXTI9_5      23  // EXTI Line[9:5] Interrupts
#define IRQ_NO_EXTI15_10    40  // EXTI Line[15:10] Interrupts

// SPI peripheral IRQ numbers
#define IRQ_NO_SPI1         35  // SPI1 global interrupt
#define IRQ_NO_SPI2         36  // SPI2 global interrupt
#define IRQ_NO_SPI3         51  // SPI3 global interrupt

// I2C peripheral IRQ numbers
#define IRQ_NO_I2C1_EV      31  // I2C1 event interrupt (transfer events)
#define IRQ_NO_I2C1_ER      32  // I2C1 error interrupt (bus errors)
#define IRQ_NO_I2C2_EV      33  // I2C2 event interrupt
#define IRQ_NO_I2C2_ER      34  // I2C2 error interrupt
#define IRQ_NO_I2C3_EV      72  // I2C3 event interrupt
#define IRQ_NO_I2C3_ER      73  // I2C3 error interrupt

// USART/UART peripheral IRQ numbers
#define IRQ_NO_USART1       37  // USART1 global interrupt
#define IRQ_NO_USART2       38  // USART2 global interrupt
#define IRQ_NO_USART3       39  // USART3 global interrupt
#define IRQ_NO_UART4        52  // UART4 global interrupt
#define IRQ_NO_UART5        53  // UART5 global interrupt
#define IRQ_NO_USART6       71  // USART6 global interrupt


// IRQ priority levels for NVIC configuration
// 0 = Highest priority, 15 = Lowest priority (in STM32F4, 4 bits are implemented by default)

#define NVIC_IRQ_PRTY0    0   // Highest priority
#define NVIC_IRQ_PRTY1    1   // IRQ priority level 1
#define NVIC_IRQ_PRTY2    2   // IRQ priority level 2
#define NVIC_IRQ_PRTY3    3   // IRQ priority level 3
#define NVIC_IRQ_PRTY4    4   // IRQ priority level 4
#define NVIC_IRQ_PRTY5    5   // IRQ priority level 5
#define NVIC_IRQ_PRTY6    6   // IRQ priority level 6
#define NVIC_IRQ_PRTY7    7   // IRQ priority level 7
#define NVIC_IRQ_PRTY8    8   // IRQ priority level 8
#define NVIC_IRQ_PRTY9    9   // IRQ priority level 9
#define NVIC_IRQ_PRTY10   10  // IRQ priority level 10
#define NVIC_IRQ_PRTY11   11  // IRQ priority level 11
#define NVIC_IRQ_PRTY12   12  // IRQ priority level 12
#define NVIC_IRQ_PRTY13   13  // IRQ priority level 13
#define NVIC_IRQ_PRTY14   14  // IRQ priority level 14
#define NVIC_IRQ_PRTY15   15  // Lowest priority


// Bit position definitions for SPI_CR1
#define SPI_CR1_CPHA        0  // Clock Phase
#define SPI_CR1_CPOL        1  // Clock Polarity
#define SPI_CR1_MSTR        2  // Master Selection
#define SPI_CR1_BR          3  // Baud Rate Control (bits 5:3)
#define SPI_CR1_SPE         6  // SPI Enable
#define SPI_CR1_LSBFIRST    7  // Frame format: LSB First
#define SPI_CR1_SSI         8  // Internal slave select
#define SPI_CR1_SSM         9  // Software slave management
#define SPI_CR1_RXONLY      10 // Receive Only mode
#define SPI_CR1_DFF         11 // Data Frame Format (8-bit/16-bit)
#define SPI_CR1_CRCNEXT     12 // CRC transfer next
#define SPI_CR1_CRCEN       13 // CRC enable
#define SPI_CR1_BIDIOE      14 // Output enable in bidirectional mode
#define SPI_CR1_BIDIMODE    15 // Bidirectional data mode enable


// Bit position definitions for SPI_CR2
#define SPI_CR2_RXDMAEN     0  // RX buffer DMA enable
#define SPI_CR2_TXDMAEN     1  // TX buffer DMA enable
#define SPI_CR2_SSOE        2  // SS output enable (master mode)
#define SPI_CR2_FRF         4  // Frame format (SPI/I2S mode)
#define SPI_CR2_ERRIE       5  // Error interrupt enable
#define SPI_CR2_RXNEIE      6  // RX buffer not empty interrupt enable
#define SPI_CR2_TXEIE       7  // TX buffer empty interrupt enable


// Bit position definitions for SPI_SR
#define SPI_SR_RXNE         0  // Receive buffer not empty
#define SPI_SR_TXE          1  // Transmit buffer empty
#define SPI_SR_CHSIDE       2  // Channel side (I2S mode)
#define SPI_SR_UDR          3  // Underrun flag (I2S mode)
#define SPI_SR_CRCERR       4  // CRC error flag
#define SPI_SR_MODF         5  // Mode fault
#define SPI_SR_OVR          6  // Overrun flag
#define SPI_SR_BSY          7  // Busy flag
#define SPI_SR_FRE          8  // Frame format error

/*
 * Bit position definitions I2C_CR1
 */
#define I2C_CR1_PE           0  // Peripheral Enable
#define I2C_CR1_SMBUS        1  // SMBus mode
// Bit 2 Reserved
#define I2C_CR1_SMBTYPE      3  // SMBus type
#define I2C_CR1_ENARP        4  // ARP enable
#define I2C_CR1_ENPEC        5  // PEC enable
#define I2C_CR1_ENGC         6  // General call enable
#define I2C_CR1_NOSTRETCH    7  // Clock stretching disable (Slave mode)
#define I2C_CR1_START        8  // Start generation
#define I2C_CR1_STOP         9  // Stop generation
#define I2C_CR1_ACK          10 // Acknowledge enable
#define I2C_CR1_POS          11 // Acknowledge/PEC Position (for data reception)
#define I2C_CR1_PEC          12 // Packet error checking
#define I2C_CR1_ALERT        13 // SMBus alert
// Bit 14 Reserved
#define I2C_CR1_SWRST        15 // Software reset



/*
 * Bit position definitions I2C_CR2
 */
#define I2C_CR2_FREQ0        0   // FREQ[0] - Peripheral clock frequency
#define I2C_CR2_FREQ1        1   // FREQ[1]
#define I2C_CR2_FREQ2        2   // FREQ[2]
#define I2C_CR2_FREQ3        3   // FREQ[3]
#define I2C_CR2_FREQ4        4   // FREQ[4]
#define I2C_CR2_FREQ5        5   // FREQ[5]
// Bit 6 reserved
#define I2C_CR2_ITERREN      8   // Error interrupt enable
#define I2C_CR2_ITEVTEN      9   // Event interrupt enable
#define I2C_CR2_ITBUFEN      10  // Buffer interrupt enable
#define I2C_CR2_DMAEN        11  // DMA requests enable
#define I2C_CR2_LAST         12  // DMA last transfer
// Bits 13–15 reserved


/*
 * Bit position definitions I2C_SR1
 */
// Bit position macros for I2C_SR1 register
#define I2C_SR1_SB           0   // Start bit (Master mode)
#define I2C_SR1_ADDR         1   // Address sent (master mode)/matched (slave mode)
#define I2C_SR1_BTF          2   // Byte transfer finished
#define I2C_SR1_ADD10        3   // 10-bit header sent (Master mode)
#define I2C_SR1_STOPF        4   // Stop detection (Slave mode)
// Bit 5 reserved
#define I2C_SR1_RXNE         6   // Data register not empty (receivers)
#define I2C_SR1_TXE          7   // Data register empty (transmitters)
#define I2C_SR1_BERR         8   // Bus error
#define I2C_SR1_ARLO         9   // Arbitration lost (master mode)
#define I2C_SR1_AF           10  // Acknowledge failure
#define I2C_SR1_OVR          11  // Overrun/Underrun
#define I2C_SR1_PECERR       12  // PEC error in reception
// Bit 13 reserved
#define I2C_SR1_TIMEOUT      14  // Timeout or Tlow error
#define I2C_SR1_SMBALERT     15  // SMBus alert


/*
 * Bit position definitions I2C_SR2
 */
#define I2C_SR2_MSL          0   // Master/slave
#define I2C_SR2_BUSY         1   // Bus busy
#define I2C_SR2_TRA          2   // Transmitter/receiver
// Bit 3 reserved
#define I2C_SR2_GENCALL      4   // General call address received
#define I2C_SR2_SMBDEFAULT   5   // SMBus device default address
#define I2C_SR2_SMBHOST      6   // SMBus host header
#define I2C_SR2_DUALF        7   // Dual address flag
#define I2C_SR2_PEC0         8   // PEC bit 0
#define I2C_SR2_PEC1         9   // PEC bit 1
#define I2C_SR2_PEC2         10  // PEC bit 2
#define I2C_SR2_PEC3         11  // PEC bit 3
#define I2C_SR2_PEC4         12  // PEC bit 4
#define I2C_SR2_PEC5         13  // PEC bit 5
#define I2C_SR2_PEC6         14  // PEC bit 6
#define I2C_SR2_PEC7         15  // PEC bit 7


/*
 * Bit position definitions I2C_CCR
 */
#define I2C_CCR_CCR 					 0
#define I2C_CCR_DUTY 					14
#define I2C_CCR_FS  				 	15

/*
 * Bit position definitions USART_SR
 */
#define USART_SR_PE        0   // Parity Error
#define USART_SR_FE        1   // Framing Error
#define USART_SR_NF        2   // Noise Flag
#define USART_SR_ORE       3   // Overrun Error
#define USART_SR_IDLE      4   // IDLE line detected
#define USART_SR_RXNE      5   // Read Data Register Not Empty
#define USART_SR_TC        6   // Transmission Complete
#define USART_SR_TXE       7   // Transmit Data Register Empty
#define USART_SR_LBD       8   // LIN Break Detection Flag
#define USART_SR_CTS       9   // CTS flag
// Bits 31:10 and 15:10 are reserved, must be kept at reset value

/*
 * Bit position definitions USART_BRR
 */
#define USART_BRR_DIV_Fraction_0    0   // DIV_Fraction bit 0
#define USART_BRR_DIV_Fraction_1    1   // DIV_Fraction bit 1
#define USART_BRR_DIV_Fraction_2    2   // DIV_Fraction bit 2
#define USART_BRR_DIV_Fraction_3    3   // DIV_Fraction bit 3

#define USART_BRR_DIV_Mantissa_0    4   // DIV_Mantissa bit 0
#define USART_BRR_DIV_Mantissa_1    5   // DIV_Mantissa bit 1
#define USART_BRR_DIV_Mantissa_2    6   // DIV_Mantissa bit 2
#define USART_BRR_DIV_Mantissa_3    7   // DIV_Mantissa bit 3
#define USART_BRR_DIV_Mantissa_4    8   // DIV_Mantissa bit 4
#define USART_BRR_DIV_Mantissa_5    9   // DIV_Mantissa bit 5
#define USART_BRR_DIV_Mantissa_6    10  // DIV_Mantissa bit 6
#define USART_BRR_DIV_Mantissa_7    11  // DIV_Mantissa bit 7
#define USART_BRR_DIV_Mantissa_8    12  // DIV_Mantissa bit 8
#define USART_BRR_DIV_Mantissa_9    13  // DIV_Mantissa bit 9
#define USART_BRR_DIV_Mantissa_10   14  // DIV_Mantissa bit 10
#define USART_BRR_DIV_Mantissa_11   15  // DIV_Mantissa bit 11
// Bits 31:16 reserved, must be kept at reset value

/*
 * Bit position definitions USART_CR1
 */
#define USART_CR1_SBK       0   // Send Break
#define USART_CR1_RWU       1   // Receiver Wakeup
#define USART_CR1_RE        2   // Receiver Enable
#define USART_CR1_TE        3   // Transmitter Enable
#define USART_CR1_IDLEIE    4   // IDLE Interrupt Enable
#define USART_CR1_RXNEIE    5   // RXNE Interrupt Enable
#define USART_CR1_TCIE      6   // Transmission Complete Interrupt Enable
#define USART_CR1_TXEIE     7   // TXE Interrupt Enable
#define USART_CR1_PEIE      8   // PE Interrupt Enable
#define USART_CR1_PS        9   // Parity Selection
#define USART_CR1_PCE       10  // Parity Control Enable
#define USART_CR1_WAKE      11  // Wakeup Method
#define USART_CR1_M         12  // Word Length
#define USART_CR1_UE        13  // USART Enable
// Bit 14 reserved
#define USART_CR1_OVER8     15  // Oversampling Mode
// Bits 31:16 reserved, must be kept at reset value

/*
 * Bit position definitions USART_CR2
 */
#define USART_CR2_ADD       0   // Address of the USART node
#define USART_CR2_LBDL      5   // LIN Break Detection Length
#define USART_CR2_LBDIE     6   // LIN Break Detection Interrupt Enable
#define USART_CR2_LBCL      8   // Last Bit Clock Pulse
#define USART_CR2_CPHA      9   // Clock Phase
#define USART_CR2_CPOL      10  // Clock Polarity
#define USART_CR2_STOP      12  // STOP Bits
#define USART_CR2_LINEN     14  // LIN Mode Enable
// Bits 31:15 reserved

/*
 * Bit position definitions USART_CR3
 */
#define USART_CR3_EIE       0   // Error Interrupt Enable
#define USART_CR3_IREN      1   // IrDA Mode Enable
#define USART_CR3_IRLP      2   // IrDA Low-Power
#define USART_CR3_HDSEL     3   // Half-Duplex Selection
#define USART_CR3_NACK      4   // Smartcard NACK Enable
#define USART_CR3_SCEN      5   // Smartcard Mode Enable
#define USART_CR3_DMAR      6   // DMA Enable Receiver
#define USART_CR3_DMAT      7   // DMA Enable Transmitter
#define USART_CR3_RTSE      8   // RTS Enable
#define USART_CR3_CTSE      9   // CTS Enable
#define USART_CR3_CTSIE     10  // CTS Interrupt Enable
#define USART_CR3_ONEBIT    11  // One Sample Bit Method Enable
// Bits 31:12 reserved

//drivers that utilize this header file
#include "stm32f407xx_GPIO_driver.h"
#include "stm32f407xx_SPI_driver.h"
#include "stm32f407xx_I2C_driver.h"
#include "stm32f407xx_USART_driver.h"
#include <stm32f407xx_RCC_driver.h>




#endif /* INC_STM32F407XX_H_ */
