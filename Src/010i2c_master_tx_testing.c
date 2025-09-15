
#include "stm32f4xx.h"
#include "stm324xx_i2c_driver.h"

#include <string.h>
#include<stdio.h>

#define MY_ADDR 0x61;

#define SLAVE_ADDR  0x68

void delay (void)
{
	uint32_t i;
	for ( i=0 ; i<500000 ; i++);

}

I2C_Handle_t I2C1Handle;

// PB6 --> SCL
// PB9 --> SDA


// some data

uint8_t some_data[] = " we are testing I2C master " ;


void I2C1_GPIOInits (void)
{
	GPIO_handle_t I2CPins;

	I2CPins.pGPIOx = GPIOB;

	I2CPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	I2CPins.GPIO_PinConfig.GPIO_PinAltFunMode =4;
	I2CPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD;
	I2CPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
	I2CPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

//SCL
	I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_6;
	GPIO_init(&I2CPins);

//SDA
	I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_9;
    GPIO_init(&I2CPins);


}



void I2C1_Inits (void)
{


	I2C1Handle.pI2Cx = I2C1 ;
	I2C1Handle.I2C_Config.I2C_SCLSpeed = I2C_SCL_SPEED_SM ;
	I2C1Handle.I2C_Config.I2C_AckControl = I2C_ACK_ENABLE ;
	I2C1Handle.I2C_Config.I2C_DeviceAddress = MY_ADDR;
	I2C1Handle.I2C_Config.I2C_FMDutyCycle = I2C_CCR_DUTY ;



	I2C_Init (&I2C1Handle);

}



void GPIO_ButtonInit(void)
{
	GPIO_Handle_t GPIOBtn;

	//this is btn gpio configuration
	GPIOBtn.pGPIOx = GPIOA;
	GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
	GPIOBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&GPIOBtn);

}


 int main (void)

 {

	 GPIO_ButtonInit();

	 I2C1_GPIOInits ();

	 I2C1_Inits ();

	 I2C_PeriClockControl (I2C1 , ENABLE);

	 while(1)
	 	{
	 		//wait till button is pressed
	 		while( ! GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0) );

	 		//to avoid button de-bouncing related issues 200ms of delay
	 		delay();


	        // send some data to the slave
	         I2C_MasterSendData(&I2C1Handle,some_data,strlen((char*)some_data),SLAVE_ADDR,0);

	 	}



 }


