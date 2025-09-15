/*
 * 006spitx.c
 *
 *  Created on: Oct 3, 2024
 *      Author: Owner
 */
// pb15 as mosi
// pb14 as miso
// pb13 as sclk
// pb12 as nss
// alt function mode = 5

#include "stm32f4xx.h"
#include "stm324xx_spi_driver.h"

#include <string.h>

void delay (void)
{
	uint32_t i;
	for ( i=0 ; i<500000 ; i++);

}


void SPI2_GPIOInits (void)
{
	GPIO_handle_t SPIPins;
	SPIPins.pGPIOx = GPIOB;

	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode =5;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

//SCLK
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_init(&SPIPins);

//MOSI
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
    GPIO_init(&SPIPins);

//MISO
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
    GPIO_init(&SPIPins);

//NSS
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
    GPIO_init(&SPIPins);

}



void SPI2_Inits (void)
{
	SPI_handle_t SPI2handle ;
	SPI2handle.pSPIx = SPI2 ;
	SPI2handle.SPI_Config.SPI_BusConfig = SPI_BUS_CONFIG_FD ;
	SPI2handle.SPI_Config.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER ;
	SPI2handle.SPI_Config.SPI_DFF = SPI_DFF_8BITS;
	SPI2handle.SPI_Config.SPI_Speed = SPI_SCLK_SPEED_DIV8 ;
	SPI2handle.SPI_Config.SPI_SSM = SPI_SSM_DI ;
	SPI2handle.SPI_Config.SPI_CPHA = SPI_CPHA_LOW ;
	SPI2handle.SPI_Config.SPI_CPOL = SPI_CPOL_LOW ;


	SPI_init(&SPI2handle);
}



 void GPIO_ButtonInit (void )
 {

GPIO_handle_t gpioBtn;
		gpioLed.pGPIOx = GPIOB;
		gpioBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_1;
		gpioBtn.GPIO_PinConfig.GPIO_PinMode  = GPIO_MODE_IN;
		gpioBtn.GPIO_PinConfig.GPIO_PinSpeed= GPIO_SPEED_FAST;
		gpioBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;

	    GPIO_init (&gpioBtn);

 }



int  main (void )
{
	 char user_data [] = "hello world ";

	 GPIO_ButtonInit ();


// initialize the gpio pins the behave as spi2 pins
	SPI2_GPIOInits ();

// initialize the spi2 perepheral parameteres
	SPI2_Inits ();

	SPI_SSOEConfig ( SPI2 , ENABLE);

	while (1)
	{

        while ( ! GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0)) ;
        delay ();

        // enable the spi2 peripheral
	    SPI_PeripheralControl ( SPI2 , ENABLE);

        // to send data
        SPI_SendData(SPI2, (uint8_t*)user_data, strlen(user_data));

        SPI_PeripheralControl(SPI2, DISABLE);

	}

 return 0 ;
}
