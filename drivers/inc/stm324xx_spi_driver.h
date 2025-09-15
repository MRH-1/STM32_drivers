/*
 * stm324xx_spi_driver.h
 *
 *  Created on: Oct 1, 2024
 *      Author: Owner
 */

#ifndef INC_STM324XX_SPI_DRIVER_H_
#define INC_STM324XX_SPI_DRIVER_H_

#include"stm32f4xx.h"

/**configuration structure for a SPI   **/

typedef struct {
	uint8_t SPI_DeviceMode;
	uint8_t SPI_BusConfig;
	uint8_t SPI_DFF;
	uint8_t SPI_CPHA;
	uint8_t SPI_CPOL;
	uint8_t SPI_SSM;
	uint8_t SPI_Speed;
}SPI_Config_t;


/** this is a handle structure for a SPI **/

typedef struct {

	SPI_RegDef_t *pSPIx ;          //base addresse of the SPI
	SPI_Config_t  SPI_Config;  //this holds the SPI configuration settings

	uint8_t 		*pTxBuffer; /* !< To store the app. Tx buffer address > */
    uint8_t 		*pRxBuffer;	/* !< To store the app. Rx buffer address > */
	uint32_t 		TxLen;		/* !< To store Tx len > */
	uint32_t 		RxLen;		/* !< To store Tx len > */
	uint8_t 		TxState;	/* !< To store Tx state > */
	uint8_t 		RxState;	/* !< To store Rx state > */

}SPI_handle_t;


/*
 * SPI application states
 */
#define SPI_READY 					0
#define SPI_BUSY_IN_RX 				1
#define SPI_BUSY_IN_TX 				2


/*
 * Possible SPI Application events
 */
#define SPI_EVENT_TX_CMPLT   1
#define SPI_EVENT_RX_CMPLT   2
#define SPI_EVENT_OVR_ERR    3
#define SPI_EVENT_CRC_ERR    4




// spi device mode
#define SPI_DEVICE_MODE_MASTER            1
#define SPI_DEVICE_MODE_SLAVE             0


// BUS CONFIG
#define SPI_BUS_CONFIG_FD                  1
#define SPI_BUS_CONFIG_HD                  2
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY      3


//spi sclk speed
#define SPI_SCLK_SPEED_DIV2         0
#define SPI_SCLK_SPEED_DIV4         1
#define SPI_SCLK_SPEED_DIV8         2
#define SPI_SCLK_SPEED_DIV16        3
#define SPI_SCLK_SPEED_DIV32        4
#define SPI_SCLK_SPEED_DIV64        5
#define SPI_SCLK_SPEED_DIV128       6
#define SPI_SCLK_SPEED_DIV256       7


// spi dff
#define SPI_DFF_8BITS               0
#define SPI_DFF_16BITS              1

// CPOL
#define SPI_CPOL_HIGH               1
#define SPI_CPOL_LOW                0


// CPHA
#define SPI_CPHA_HIGH               1
#define SPI_CPHA_LOW                0


// SSM
#define SPI_SSM_EN                  1
#define SPI_SSM_DI                  0


#define SPI_TXE_FLAG                   (1 << 1)
#define SPI_RXNE_FLAG                  (1 << 0)
#define SPI_CHSIDE_FLAG                (1 << 2)
#define SPI_BSY_FLAG                   (1 << 7)

/*************APIs supported by this driver ************/

// peripheral clock set up

void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi);


// Init and De_init

void SPI_init (SPI_handle_t  *pSPIHandle);
void SPI_DeInit (SPI_RegDef_t *pSPIx);


// data send and receive

void SPI_SendData (SPI_RegDef_t *pSPIx , uint8_t *pTxBuffer , uint32_t len );

void SPI_ReceiveData ( SPI_RegDef_t *pSPIx , uint8_t *pRxBuffer , uint32_t len );

uint8_t SPI_SendDataIT(SPI_handle_t *pSPIHandle,uint8_t *pTxBuffer, uint32_t Len);
uint8_t SPI_ReceiveDataIT(SPI_handle_t *pSPIHandle, uint8_t *pRxBuffer, uint32_t Len);


//IRQ configuration and ISR handling
void SPI_IRQConfig (uint8_t IRQNumber , uint8_t EnorDi);
void SPI_IRQHandling(SPI_handle_t  *pHandle);


// other periph control APIs

void SPI_PeripheralControl (SPI_RegDef_t *pSPIx , uint8_t EnOrDi );
void SPI_SSIConfig ( SPI_RegDef_t *pSPIx , uint8_t EnOrDi );
void SPI_SSOEConfig ( SPI_RegDef_t *pSPIx , uint8_t EnOrDi );




#endif /* INC_STM324XX_SPI_DRIVER_H_ */
