/*
 * 001ledtoggle.c
 *
 *  Created on: Sep 25, 2024
 *      Author: Owner
 */



#include "stm32f4xx.h"


void delay (void)
{
	for (uint8_ i ; i<500000 ; i++)
	{


	}
}

int main(void)
{
	GPIO_handle_t gpioLed ;
	gpioLed.pGPIOx = GPIOD;
	gpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_10;
	gpioLed.GPIO_PinConfig.GPIO_PinMode  = GPIO_MODE_OUT;
	gpioLed.GPIO_PinConfig.GPIO_PinSpeed= GPIO_SPEED_FAST;
	gpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	gpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_PeriClockControl(GPIOD, ENABLE);
	GPIO_init (&gpioLed);

while (1)
{
	GPIO_ToggleOutputPin(GPIOD,GPIO_PIN_NO_10 );
    delay();
}

return 0;
}
