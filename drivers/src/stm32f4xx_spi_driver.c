/*
 * stm32f4xx_spi_driver.c
 *
 *  Created on: Oct 1, 2024
 *      Author: Owner
 */


#include  "stm324xx_spi_driver.h"
#include"stm32f4xx.h"


static void  spi_txe_interrupt_handle(SPI_handle_t *pSPIHandle);
static void  spi_rxne_interrupt_handle(SPI_handle_t *pSPIHandle);
static void  spi_ovr_err_interrupt_handle(SPI_handle_t *pSPIHandle);

void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)

{

	if(EnorDi == ENABLE)
	{
			if(pSPIx == SPI1)
			{
				SPI1_PCLK_EN();

			}else if (pSPIx == SPI2)
			{
				SPI2_PCLK_EN();
			}

			else if (pSPIx == SPI3)
						{
							SPI3_PCLK_EN();
						}



		  }
	else
		{
			  if(pSPIx == SPI1)
			  		{
			  			SPI1_PCLK_DI();

	   		}else if (pSPIx == SPI2)
			  		{
	   			       SPI2_PCLK_DI();
			  		}
		}
}


void SPI_init (SPI_handle_t  *pSPIHandle)
{
   // lets config 	SPI_CR1  register

	uint32_t tempreg = 0 ;

	// ENABLE CLOCK
	SPI_PeriClockControl(pSPIHandle->pSPIx, ENABLE);

	//1.conf the device mode
	tempreg |=  ((pSPIHandle->SPI_Config.SPI_DeviceMode) << 2) ;

	//2.CONFIG THE BUS CONFIG
	if ((pSPIHandle->SPI_Config.SPI_BusConfig) == SPI_BUS_CONFIG_FD)
	{
		tempreg &=  ~(1 << 15);
	}
	else if ((pSPIHandle->SPI_Config.SPI_BusConfig) == SPI_BUS_CONFIG_HD)
	{
		tempreg |= (1 << 15);
	}
	else if ( (pSPIHandle->SPI_Config.SPI_BusConfig) == SPI_BUS_CONFIG_SIMPLEX_RXONLY)
	{
		tempreg &=  ~(1 << 15);
		tempreg |= (1 << 10);

	}
	else
	{

	}

	pSPIHandle->pSPIx->CR1 = tempreg ;
}



uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx , uint32_t FlagName)
{

	if ( pSPIx->SR & FlagName )
	{
		return FLAG_SET ;
	}

return FLAG_RESET;
}


void  SPI_SendData (SPI_RegDef_t *pSPIx , uint8_t *pTxBuffer , uint32_t len )
{

 while ( len > 0)
 {
	 // wait until TXE is set

	while ( SPI_GetFlagStatus( pSPIx , SPI_TXE_FLAG) == FLAG_RESET  );

	// check the DFF bit
	if ( pSPIx->CR1 & (1 << 11 ))
	{
		// 16 bits data
		pSPIx->DR = *(uint16_t*)pTxBuffer ;
		len --;
		len --;
		(uint16_t*)pTxBuffer ++ ;
	}

	else
	{
		// 8 bits data
		pSPIx->DR = *(pTxBuffer);
		len --;
		pTxBuffer ++ ;
	}
 }

}

// receive data

void  SPI_Receive_Data (SPI_RegDef_t *pSPIx , uint8_t *pRxBuffer , uint32_t len )
{

 while ( len > 0)
 {
	 // wait until TXE is set

	while ( SPI_GetFlagStatus( pSPIx , SPI_RXNE_FLAG) == FLAG_RESET  );

	// check the DFF bit
	if ( pSPIx->CR1 & (1 << SPI_CR1_DFF))
	{
		// Load data from dr to rxbuffer
	    *(uint16_t*)pRxBuffer = pSPIx->DR;
		len --;
		len --;
		(uint16_t*)pRxBuffer ++ ;
	}

	else
	{
		// 8 bits data
		 *(pRxBuffer) = pSPIx->DR ;
		len --;
		pRxBuffer ++ ;
	}
 }

}



void SPI_PeripheralControl (SPI_RegDef_t *pSPIx , uint8_t EnOrDi )
{
 if (EnOrDi == ENABLE )
 {
	 pSPIx->CR1 |= (1 << SPI_CR1_SPE );
 }
 else
 {
	 pSPIx->CR1 &= ~(1 << SPI_CR1_SPE );
 }


}


void SPI_SSIConfig ( SPI_RegDef_t *pSPIx , uint8_t EnOrDi )
{

	if (EnOrDi == ENABLE )
	 {
		 pSPIx->CR1 |= (1 << SPI_CR1_SSI);         //SSI
	 }
	 else
	 {
		 pSPIx->CR1 &= ~(1 << SPI_CR1_SSI);         //SSI
	 }

}


void SPI_SSOEConfig ( SPI_RegDef_t *pSPIx , uint8_t EnOrDi )
{

	if (EnOrDi == ENABLE )
	 {
		 pSPIx->CR2 |= (1 << SPI_CR2_SSOE);         //SSOE
	 }
	 else
	 {
		 pSPIx->CR2 &= ~(1 << SPI_CR2_SSOE);         //SSOE
	 }

}


// send data with interrupt

uint8_t SPI_SendDataIT(SPI_handle_t *pSPIHandle,uint8_t *pTxBuffer, uint32_t Len)
{
	uint8_t state = pSPIHandle->TxState;

	if(state != SPI_BUSY_IN_TX)
	{
		//1 . Save the Tx buffer address and Len information in some global variables
		pSPIHandle->pTxBuffer = pTxBuffer;
		pSPIHandle->TxLen = Len;
		//2.  Mark the SPI state as busy in transmission so that
		//    no other code can take over same SPI peripheral until transmission is over
		pSPIHandle->TxState = SPI_BUSY_IN_TX;

		//3. Enable the TXEIE control bit to get interrupt whenever TXE flag is set in SR
		pSPIHandle->pSPIx->CR2 |= ( 1 << SPI_CR2_TXEIE );

	}


	return state;
}




uint8_t SPI_ReceiveDataIT(SPI_handle_t *pSPIHandle, uint8_t *pRxBuffer, uint32_t Len)
{
	uint8_t state = pSPIHandle->RxState;

	if(state != SPI_BUSY_IN_RX)
	{
		//1 . Save the Rx buffer address and Len information in some global variables
		pSPIHandle->pRxBuffer = pRxBuffer;
		pSPIHandle->RxLen = Len;
		//2.  Mark the SPI state as busy in reception so that
		//    no other code can take over same SPI peripheral until reception is over
		pSPIHandle->RxState = SPI_BUSY_IN_RX;

		//3. Enable the RXNEIE control bit to get interrupt whenever RXNEIE flag is set in SR
		pSPIHandle->pSPIx->CR2 |= ( 1 << SPI_CR2_RXNEIE );

	}


	return state;

}


void SPI_IRQHandling(SPI_handle_t *pHandle)
{

	uint8_t temp1 , temp2;
	//first lets check for TXE
	temp1 = pHandle->pSPIx->SR & ( 1 << SPI_SR_TXE);
	temp2 = pHandle->pSPIx->CR2 & ( 1 << SPI_CR2_TXEIE);

	if( temp1 && temp2)
	{
		//handle TXE
		spi_txe_interrupt_handle(pHandle);
	}

	// check for RXNE
	temp1 = pHandle->pSPIx->SR & ( 1 << SPI_SR_RXNE);
	temp2 = pHandle->pSPIx->CR2 & ( 1 << SPI_CR2_RXNEIE);

	if( temp1 && temp2)
	{
		//handle RXNE
		spi_rxne_interrupt_handle(pHandle);
	}

	// check for ovr flag
	temp1 = pHandle->pSPIx->SR & ( 1 << SPI_SR_OVR);
	temp2 = pHandle->pSPIx->CR2 & ( 1 << SPI_CR2_ERRIE);

	if( temp1 && temp2)
	{
		//handle ovr error
		spi_ovr_err_interrupt_handle(pHandle);
	}


}


//some helper function implementations

static void  spi_txe_interrupt_handle(SPI_handle_t *pSPIHandle)
{
	// check the DFF bit in CR1
	if( (pSPIHandle->pSPIx->CR1 & ( 1 << SPI_CR1_DFF) ) )
	{
		//16 bit DFF
		//1. load the data in to the DR
		pSPIHandle->pSPIx->DR =   *((uint16_t*)pSPIHandle->pTxBuffer);
		pSPIHandle->TxLen--;
		pSPIHandle->TxLen--;
		(uint16_t*)pSPIHandle->pTxBuffer++;
	}else
	{
		//8 bit DFF
		pSPIHandle->pSPIx->DR =   *pSPIHandle->pTxBuffer;
		pSPIHandle->TxLen--;
		pSPIHandle->pTxBuffer++;
	}

	if(! pSPIHandle->TxLen)
	{
		//TxLen is zero , so close the spi transmission and inform the application that
		//TX is over.

		//this prevents interrupts from setting up of TXE flag
		SPI_CloseTransmisson(pSPIHandle);
		SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_TX_CMPLT);
	}

}


static void  spi_rxne_interrupt_handle(SPI_handle_t *pSPIHandle)
{
	//do rxing as per the dff
	if(pSPIHandle->pSPIx->CR1 & ( 1 << 11))
	{
		//16 bit
		*((uint16_t*)pSPIHandle->pRxBuffer) = (uint16_t) pSPIHandle->pSPIx->DR;
		pSPIHandle->RxLen -= 2;
		pSPIHandle->pRxBuffer++;
		pSPIHandle->pRxBuffer++;

	}else
	{
		//8 bit
		*(pSPIHandle->pRxBuffer) = (uint8_t) pSPIHandle->pSPIx->DR;
		pSPIHandle->RxLen--;
		pSPIHandle->pRxBuffer++;
	}

	if(! pSPIHandle->RxLen)
	{
		//reception is complete
		SPI_CloseReception(pSPIHandle);
		SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_RX_CMPLT);
	}

}



static void  spi_ovr_err_interrupt_handle(SPI_handle_t *pSPIHandle)
{

	uint8_t temp;
	//1. clear the ovr flag
	if(pSPIHandle->TxState != SPI_BUSY_IN_TX)
	{
		temp = pSPIHandle->pSPIx->DR;
		temp = pSPIHandle->pSPIx->SR;
	}
	(void)temp;
	//2. inform the application
	SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_OVR_ERR);

}
