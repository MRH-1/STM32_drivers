/*
 * 005buttunInterrupt.c
 *
 *  Created on: Sep 27, 2024
 *      Author: Owner
 */


#include "stm32f4xx.h"

#include <string.h>


void delay (void)
{
	uint32_t i;
	for ( i=0 ; i<200 ; i++);

}

int main(void)
{


	GPIO_handle_t gpioLed , gpioBtn ;

	memset (&gpioLed , 0 , sizeof(gpioLed));
	memset (&gpioBtn , 0 , sizeof(gpioBtn));


	//LED

		gpioLed.pGPIOx = GPIOD;
		gpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_10;
		gpioLed.GPIO_PinConfig.GPIO_PinMode  = GPIO_MODE_OUT;
		gpioLed.GPIO_PinConfig.GPIO_PinSpeed= GPIO_SPEED_FAST;
		gpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
		gpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

		GPIO_PeriClockControl(GPIOD, ENABLE);
		GPIO_init (&gpioLed);

	//BUTTUN

		gpioLed.pGPIOx = GPIOD ;
		gpioBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_5;
		gpioBtn.GPIO_PinConfig.GPIO_PinMode  = GPIO_MODE_IT_FT;
		gpioBtn.GPIO_PinConfig.GPIO_PinSpeed= GPIO_SPEED_FAST;
		gpioBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;

		GPIO_PeriClockControl(GPIOD, ENABLE);
	    GPIO_init (&gpioBtn);

	    // IRQ configuration
	    GPIO_IRQConfig(IRQ_NO_EXTI5_9, ENABLE);


	    void EXTI9_5_IRQHandler (void)
	    {
	    	delay (); //200ms
	    	GPIO_IRQHandling( GPIO_PIN_NO_5 );                 //clear the pending event from exti line
	    	GPIO_ToggleOutputPin(GPIOD,GPIO_PIN_NO_10 );
	    }




return 0;
}
