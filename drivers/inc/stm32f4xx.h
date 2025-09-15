/*
 * stm32f4xx.h
 *
 *  Created on: Sep 18, 2024
 *      Author: Owner
 */



#ifndef INC_STM32F4XX_H_
#define INC_STM32F4XX_H_

#include <stdint.h>
#include<stddef.h>

#define __vo volatile

/**********processor specific details **********/

#define  NVIC_ISER0        ((volatile uint32_t *) 0xE000E100)
#define  NVIC_ISER1        ((volatile uint32_t *) 0xE000E104)
#define  NVIC_ISER2        ((volatile uint32_t *) 0xE000E108)
#define  NVIC_ISER3        ((volatile uint32_t *) 0xE000E10C)



#define  NVIC_ICER0        ((volatile uint32_t *) 0xE000E180)
#define  NVIC_ICER1        ((volatile uint32_t *) 0xE000E184)
#define  NVIC_ICER2        ((volatile uint32_t *) 0xE000E188)
#define  NVIC_ICER3        ((volatile uint32_t *) 0xE000E18C)


// base addresses of flash and SRAM memories

#define FLASH_BASEADDR             0x08000000U
#define SRAM1_BASEADDR             0x20000000U
#define SRAM2_BASEADDR             0x20001C00U //SRAM1_BASEADDR+112kb
#define ROM_BASEADDR               0x1FFF0000U
#define SRAM                       SRAM1_BASEADDR


// AHBx and APBx bus peripheral base addresses

#define PERIPH_BASEADDR             0x40000000U
#define APB1PERIPH_BASEADDR         PERIPH_BASEADDR
#define APB2PERIPH_BASEADDR         0x40010000U
#define AHB1PERIPH_BASEADDR         0x40020000U
#define AHB2PERIPH_BASEADDR         0x50000000U


//base addresses of peripherals which are hanging on AHB1 bus

#define GPIOA_BASEADDR              0x40020000U
#define GPIOB_BASEADDR              0x40020400U
#define GPIOC_BASEADDR              0x40020800U
#define GPIOD_BASEADDR              0x40020C00U
#define GPIOE_BASEADDR              0x40021000U
#define GPIOF_BASEADDR              0x40021400U
#define GPIOG_BASEADDR              0x40021800U
#define GPIOH_BASEADDR              0x40021C00U
#define GPIOI_BASEADDR              0x40022000U
#define RCC_BASEADDR                0x40023800U


//base addresses of peripherals which are hanging on APB1 bus

#define I2C1_BASEADDR               0x40005800U
#define I2C2_BASEADDR               0x40005800U
#define I2C3_BASEADDR               0x40005C00U
#define SPI2_BASEADDR               0x40003800U
#define SPI3_BASEADDR               0x40003C00U
#define USART2_BASEADDR             0x40004400U
#define USART3_BASEADDR             0x40004800U
#define UART4_BASEADDR              0x40004C00U
#define UART5_BASEADDR              0x40005000U


//base addresses of peripherals which are hanging on APB2 bus

#define EXTI_BASEADDR              0x40013C00U
#define SPI1_BASEADDR              0x40013000U
#define USART1_BASEADDR            0x40011000U
#define USART6_BASEADDR            0x40011400U
#define SYSCFG_BASEADDR            0x40013800U


          /***************structuring peripheral registers ******************/

typedef struct {

	volatile uint32_t MODER;              // @ offset: 0x00
	volatile uint32_t OTYPER;
	volatile uint32_t OSPEEDR;
	volatile uint32_t PUPDR;
	volatile uint32_t IDR;
	volatile uint32_t ODR;
	volatile uint32_t BSRR;
	volatile uint32_t LCKR;
	volatile uint32_t AFR[2];

}GPIO_RegDef_t;





typedef struct {
	volatile uint32_t CR;
	volatile uint32_t PLLCFGR;
	volatile uint32_t CFGR;
	volatile uint32_t CIR;
	volatile uint32_t AHB1RSTR;
	volatile uint32_t  AHB2RSTR;
	volatile uint32_t  AHB3RSTR;
	 uint32_t  Reserved0;
	volatile uint32_t APB1RSTR;
	volatile uint32_t APB2RSTR;
	 uint32_t Reserved1[2];
	volatile uint32_t AHB1ENR;
	volatile uint32_t AHB2ENR;
	volatile uint32_t AHB3ENR;
	volatile uint32_t Reserved2;
	volatile uint32_t APB1ENR;
	volatile uint32_t APB2ENR;
	volatile uint32_t Reserved3[2];
	volatile uint32_t AHB1LPENR;
	volatile uint32_t AHB2LPENR;
	volatile uint32_t AHB3LPENR;
	volatile uint32_t Reserved4;
	volatile uint32_t APB1LPENR;
	volatile uint32_t APB2LPENR;
	volatile uint32_t Reserved5[2];
	volatile uint32_t BDCR;
	volatile uint32_t CSR;
	volatile uint32_t Reserved6[2];
	volatile uint32_t SSCGR;
	volatile uint32_t PLLI2SCFGR;
	volatile uint32_t PLLSAICFGR;
	volatile uint32_t DCKCFGR;
}RCC_RegDef_t;




typedef struct {

	volatile uint32_t IMR;
	volatile uint32_t EMR;
	volatile uint32_t RTSR;
	volatile uint32_t FTSR;
	volatile uint32_t SWIER;
	volatile uint32_t PR;


}EXTI_RegDef_t;



typedef struct {

	volatile uint32_t MEMRMP;
	volatile uint32_t PMC;
	volatile uint32_t EXTICR[4];
	volatile uint32_t CMPCR;
	volatile uint32_t RESERVED[2];
	volatile uint32_t CFGR;


}SYSCFG_RegDef_t;



typedef struct {

	volatile uint32_t CR1;              // @ offset: 0x00
	volatile uint32_t CR2;
	volatile uint32_t SR;
	volatile uint32_t DR;
	volatile uint32_t CRCPR;
	volatile uint32_t RXCRCR;
	volatile uint32_t TXCRCR;
	volatile uint32_t I2SCFGR;
	volatile uint32_t I2SPR;

}SPI_RegDef_t;



typedef struct
{
  __vo uint32_t CR1;        /*!< TODO,     										Address offset: 0x00 */
  __vo uint32_t CR2;        /*!< TODO,     										Address offset: 0x04 */
  __vo uint32_t OAR1;       /*!< TODO,     										Address offset: 0x08 */
  __vo uint32_t OAR2;       /*!< TODO,     										Address offset: 0x0C */
  __vo uint32_t DR;         /*!< TODO,     										Address offset: 0x10 */
  __vo uint32_t SR1;        /*!< TODO,     										Address offset: 0x14 */
  __vo uint32_t SR2;        /*!< TODO,     										Address offset: 0x18 */
  __vo uint32_t CCR;        /*!< TODO,     										Address offset: 0x1C */
  __vo uint32_t TRISE;      /*!< TODO,     										Address offset: 0x20 */
  __vo uint32_t FLTR;       /*!< TODO,     										Address offset: 0x24 */

}I2C_RegDef_t;



/****peripheral definitions (peripheral base addresses typecasted to xxx_RegDef_t)***/

#define GPIOA  ((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB  ((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC  ((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD  ((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE  ((GPIO_RegDef_t*)GPIOE_BASEADDR)
#define GPIOF  ((GPIO_RegDef_t*)GPIOF_BASEADDR)
#define GPIOG  ((GPIO_RegDef_t*)GPIOG_BASEADDR)
#define GPIOH  ((GPIO_RegDef_t*)GPIOH_BASEADDR)
#define GPIOI  ((GPIO_RegDef_t*)GPIOI_BASEADDR)

#define RCC       ((RCC_RegDef_t*)RCC_BASEADDR)

#define EXTI      ((EXTI_RegDef_t*)EXTI_BASEADDR)

#define SYSCFG      ((SYSCFG_RegDef_t*)SYSCFG_BASEADDR)

#define SPI1     ((SPI_RegDef_t*)SPI1_BASEADDR)
#define SPI2     ((SPI_RegDef_t*)SPI2_BASEADDR)
#define SPI3     ((SPI_RegDef_t*)SPI3_BASEADDR)


#define I2C1      ((I2C_RegDef_t*)I2C1_BASEADDR)
#define I2C2      ((I2C_RegDef_t*)I2C2_BASEADDR)
#define I2C3	  ((I2C_RegDef_t*)I2C3_BASEADDR)


//#define SPI4     ((SPI_RegDef_t*)SPI4_BASEADDR)


/******* clock enable macros for GPIOx peripherals ******/

#define GPIOA_PCLK_EN()     (RCC->AHB1ENR |= (1<<0))
#define GPIOB_PCLK_EN()     (RCC->AHB1ENR |= (1<<1))

/******* clock enable macros for I2Cx peripherals ******/
#define I2C1_PCLK_EN()     (RCC->APB1ENR |= (1 << 21))
#define I2C2_PCLK_EN()     (RCC->APB1ENR |= (1 << 22))
#define I2C3_PCLK_EN()     (RCC->APB1ENR |= (1 << 23))

/******* clock enable macros for SPIX peripherals ******/
#define SPI1_PCLK_EN()     (RCC->APB2ENR |= (1<<12))
#define SPI2_PCLK_EN()     (RCC->APB1ENR |= (1<<14))
#define SPI3_PCLK_EN()     (RCC->APB1ENR |= (1<<15))
#define SPI4_PCLK_EN()     (RCC->APB2ENR |= (1<<13))

/******* clock enable macros for USARTX peripherals ******/

/******* clock enable macros for SYSCFG peripherals ******/
#define SYSCFG_PCLK_EN()     (RCC->APB2ENR |= (1<<14))



/******* clock disable macros for GPIOx peripherals ******/

#define GPIOA_PCLK_DI()     (RCC->AHB1ENR &= ~(1<<0))
#define GPIOB_PCLK_DI()     (RCC->AHB1ENR &= ~(1<<1))


/******* clock disable macros for I2Cx peripherals ******/
#define I2C1_PCLK_DI()      (RCC->APB1ENR &= ~ (1<<21))

/******* clock disable macros for SPIX peripherals ******/
#define SPI1_PCLK_DI()      (RCC->APB2ENR &= ~ (1<<12))
#define SPI2_PCLK_DI()      (RCC->APB2ENR &= ~ (1<<14))

/******* clock disable macros for USARTX peripherals ******/


/******* clock disable macros for SYSCFG peripherals ******/

//macros to reset gpiox peripheral
#define GPIOA_REG_RESET()    do{ (RCC->AHB1RSTR |= (1<<0)) ; (RCC->AHB1RSTR &= ~(1<<0)); } while(0)
#define GPIOB_REG_RESET()    do{ (RCC->AHB1RSTR |= (1<<1)) ; (RCC->AHB1RSTR &= ~(1<<1)); } while(0)



#define GPIO_BASEADDR_TO_CODE(x)        (( x == GPIOA) ?0 :\
                                         (x == GPIOB ) ?1 :\
                                         (x == GPIOH) ?7 :0)




#define   IRQ_NO_EXTI0       6
#define   IRQ_NO_EXTI1       7
#define   IRQ_NO_EXTI2       8
#define   IRQ_NO_EXTI3       9
#define   IRQ_NO_EXTI4       10
#define   IRQ_NO_EXTI5_9     23
#define   IRQ_NO_EXTI10_15   40



#define IRQ_NO_SPI1			35
#define IRQ_NO_SPI2         36
#define IRQ_NO_SPI3         51
#define IRQ_NO_SPI4




//SOME GENERIC MACROS
#define ENABLE           1
#define DISABLE          0
#define SET              ENABLE
#define RESET            DISABLE
#define GPIO_PIN_SET     SET
#define GPIO_PIN_RESET   RESET


#define FLAG_RESET       RESET
#define FLAG_SET         SET


/*
 * Bit position definitions SPI_CR1
 */

#define SPI_CR1_CPHA     				 0
#define SPI_CR1_CPOL      				 1
#define SPI_CR1_MSTR     				 2
#define SPI_CR1_BR   					 3
#define SPI_CR1_SPE     				 6
#define SPI_CR1_LSBFIRST   			 	 7
#define SPI_CR1_SSI     				 8
#define SPI_CR1_SSM      				 9
#define SPI_CR1_RXONLY      		 	10
#define SPI_CR1_DFF     			 	11
#define SPI_CR1_CRCNEXT   			 	12
#define SPI_CR1_CRCEN   			 	13
#define SPI_CR1_BIDIOE     			 	14
#define SPI_CR1_BIDIMODE      			15

/*
 * Bit position definitions SPI_CR2
 */
#define SPI_CR2_RXDMAEN		 			0
#define SPI_CR2_TXDMAEN				 	1
#define SPI_CR2_SSOE				 	2
#define SPI_CR2_FRF						4
#define SPI_CR2_ERRIE					5
#define SPI_CR2_RXNEIE				 	6
#define SPI_CR2_TXEIE					7


/*
 * Bit position definitions SPI_SR
 */
#define SPI_SR_RXNE						0
#define SPI_SR_TXE				 		1
#define SPI_SR_CHSIDE				 	2
#define SPI_SR_UDR					 	3
#define SPI_SR_CRCERR				 	4
#define SPI_SR_MODF					 	5
#define SPI_SR_OVR					 	6
#define SPI_SR_BSY					 	7
#define SPI_SR_FRE					 	8




/******************************************************************************************
 *Bit position definitions of I2C peripheral
 ******************************************************************************************/
/*
 * Bit position definitions I2C_CR1
 */
#define I2C_CR1_PE						0
#define I2C_CR1_NOSTRETCH  				7
#define I2C_CR1_START 					8
#define I2C_CR1_STOP  				 	9
#define I2C_CR1_ACK 				 	10
#define I2C_CR1_SWRST  				 	15

/*
 * Bit position definitions I2C_CR2
 */
#define I2C_CR2_FREQ				 	0
#define I2C_CR2_ITERREN				 	8
#define I2C_CR2_ITEVTEN				 	9
#define I2C_CR2_ITBUFEN 			    10

/*
 * Bit position definitions I2C_OAR1
 */
#define I2C_OAR1_ADD0    				 0
#define I2C_OAR1_ADD71 				 	 1
#define I2C_OAR1_ADD98  			 	 8
#define I2C_OAR1_ADDMODE   			 	15

/*
 * Bit position definitions I2C_SR1
 */

#define I2C_SR1_SB 					 	0
#define I2C_SR1_ADDR 				 	1
#define I2C_SR1_BTF 					2
#define I2C_SR1_ADD10 					3
#define I2C_SR1_STOPF 					4
#define I2C_SR1_RXNE 					6
#define I2C_SR1_TXE 					7
#define I2C_SR1_BERR 					8
#define I2C_SR1_ARLO 					9
#define I2C_SR1_AF 					 	10
#define I2C_SR1_OVR 					11
#define I2C_SR1_TIMEOUT 				14

/*
 * Bit position definitions I2C_SR2
 */
#define I2C_SR2_MSL						0
#define I2C_SR2_BUSY 					1
#define I2C_SR2_TRA 					2
#define I2C_SR2_GENCALL 				4
#define I2C_SR2_DUALF 					7

/*
 * Bit position definitions I2C_CCR
 */
#define I2C_CCR_CCR 					 0
#define I2C_CCR_DUTY 					14
#define I2C_CCR_FS  				 	15



#include "stm32f4xx_gpio_driver.h"
#include "stm324xx_spi_driver.h"
#include "stm324xx_i2c_driver.h"

#endif /* INC_STM32F4XX_H_ */
