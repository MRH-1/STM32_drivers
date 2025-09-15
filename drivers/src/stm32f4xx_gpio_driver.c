/*
 * stm32f4xx_gpio_driver.c
 *
 *  Created on: Sep 21, 2024
 *      Author: Owner
 */

#include "stm32f4xx_gpio_driver.h"

// peripheral clock set up

void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi){

	if(EnorDi == ENABLE)
	{
			if(pGPIOx == GPIOA)
			{
				GPIOA_PCLK_EN();
			}else if (pGPIOx == GPIOB)
			{
				GPIOB_PCLK_EN();
			}

		  }
	else
		{
			  if(pGPIOx == GPIOA)
			  		{
			  			GPIOA_PCLK_DI();
	   		}else if (pGPIOx == GPIOB)
			  		{
			  			GPIOB_PCLK_DI();
			  		}
		}
}

// Init and De_init


void GPIO_init (GPIO_handle_t *pGPIOHandle){
	uint8_t temp=0;

	// gpio enable clock

	GPIO_PeriClockControl(pGPIOHandle->pGPIOx, ENABLE);

	//1.configure the mode of gpio pin
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode < GPIO_MODE_ANALOG  )
	{
		temp=( (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode) <<  (2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER &= ~(0x3<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber); //clearing
		pGPIOHandle->pGPIOx->MODER |= temp; //settings

	}


	else {
		if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FT)
		{
			//config the FTSR
			EXTI->FTSR |= ( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber );

			// CLEAR RTSR
			EXTI->RTSR &= ~( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber );


		}else if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RT)
		{
			//conf the RTSR
			EXTI->RTSR |= ( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber );

			// CLEAR FTSR
			EXTI->FTSR &= ~( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber );


		}else if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RFT)
		{
			// conf both FTSR AND RTSR
			EXTI->FTSR |= ( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber );
			EXTI->RTSR |= ( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber );

		}
//2.Config the gpio port selection in SYSCFG_EXTICR

		uint8_t temp1= pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 4 ;
		uint8_t temp2= pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 4 ;
		uint8_t portcode = GPIO_BASEADDR_TO_CODE (pGPIOHandle->pGPIOx);
		SYSCFG_PCLK_EN();
		SYSCFG->EXTICR[temp1] = portcode << (temp2 * 4);

//3.enable the exti interrupt delivery using IMR

		EXTI->IMR |= ( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber );
	}
	temp=0;

	//2.configure the speed
	temp=((pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed) <<  (2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR |= temp;

    temp=0;



//3.configure the pupd settings
	temp=((pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl) <<  (2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR |= temp;

    temp=0;



 //4.configure the optype
    	temp=((pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType) <<  (pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
    	pGPIOHandle->pGPIOx->OTYPER |= temp;

        temp=0;



  //5.configure the alt function
           	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN)
           	{
               uint8_t temp1, temp2;
               temp1= pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 8;
               temp2= pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 8;

               pGPIOHandle->pGPIOx->AFR[temp1] |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode <<(4*temp2));
           	}

}





void GPIO_DeInit (GPIO_RegDef_t *pGPIOx)
{
	if(pGPIOx == GPIOA)
				{
		            GPIOA_REG_RESET();
				}else if (pGPIOx == GPIOB)
				{
					GPIOA_REG_RESET();
				}


		else
			{
                }

}



//Data read and write

uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx , uint8_t PinNumber)
{
	uint8_t value;
	value =(uint8_t)((pGPIOx->IDR >> PinNumber) & 0x00000001);
	return (value);

}


uint16_t  GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{
	uint16_t value;
	value =(uint16_t)(pGPIOx->IDR);
	return (value);

}


void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx ,uint8_t PinNumber, uint8_t Value)
{
if (Value == GPIO_PIN_SET)
   {
	pGPIOx->ODR |= (1 << PinNumber);
   }
else
{
	pGPIOx->ODR &= ~(1 << PinNumber);
   }

}



void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx ,uint16_t Value)
{
	pGPIOx-> ODR =Value;
}


void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber )
{
	pGPIOx->ODR ^= ( 1 << PinNumber );
}




//IRQ configuration and ISR handling
void GPIO_IRQConfig (uint8_t IRQNumber , uint8_t EnorDi)
{
  if ( EnorDi == ENABLE )
  {
	  if ( IRQNumber <= 31)
	  {
		  *NVIC_ISER0 |= ( 1<< IRQNumber );

	  }else if (IRQNumber > 31 && IRQNumber < 64 )
	  {
		  *NVIC_ISER1 |= ( 1 << (IRQNumber % 32 ) );
	  }

  }
  else

  {

	  if ( IRQNumber <= 31)
	 	  {
	 		  *NVIC_ICER0 |= ( 1<< IRQNumber );

	 	  }else if (IRQNumber > 31 && IRQNumber < 64 )
	 	  {
	 		  *NVIC_ICER1 |= ( 1 << (IRQNumber % 32 ) );
	 	  }
  }

}
void GPIO_IRQHandling(uint8_t PinNumber);
