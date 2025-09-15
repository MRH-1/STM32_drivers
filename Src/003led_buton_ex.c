/*
 * 003led_buton_ex.c
 *
 *  Created on: Sep 25, 2024
 *      Author: Owner
 */


#include "stm32f4xx.h"


void delay (void)
{
	uint32_t i;
	for ( i=0 ; i<500000 ; i++);

}

int main(void)
{



	//LED
	GPIO_handle_t gpioLed ;
		gpioLed.pGPIOx = GPIOA;
		gpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_10;
		gpioLed.GPIO_PinConfig.GPIO_PinMode  = GPIO_MODE_OUT;
		gpioLed.GPIO_PinConfig.GPIO_PinSpeed= GPIO_SPEED_FAST;
		gpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
		gpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

		GPIO_PeriClockControl(GPIOA, ENABLE);
		GPIO_init (&gpioLed);

	//BUTTUN
		GPIO_handle_t gpioBtn;
		gpioLed.pGPIOx = GPIOB;
		gpioBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_1;
		gpioBtn.GPIO_PinConfig.GPIO_PinMode  = GPIO_MODE_IN;
		gpioBtn.GPIO_PinConfig.GPIO_PinSpeed= GPIO_SPEED_FAST;
		gpioBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;

		GPIO_PeriClockControl(GPIOB, ENABLE);
	    GPIO_init (&gpioBtn);


while (1)
{
	if ( !(GPIO_ReadFromInputPin(GPIOB, GPIO_PIN_NO_1)))
	{
	GPIO_ToggleOutputPin(GPIOD,GPIO_PIN_NO_10 );
    delay();
	}

}

return 0;
}
