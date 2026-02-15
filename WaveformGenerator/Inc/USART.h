/****************************************************************************
 * File Name: 		USART.h													*
 * Overview:		USART functionality										*
 * Authors:			Neill Lambert											*
 ****************************************************************************
 * Further notes go here.													*
 * 																			*
 * 																			*
 ***************************************************************************/

#ifndef USART_H_
#define USART_H_

/**************************************/
/* definitions required by this module*/

/**************************************/
/* types used by this module */
typedef struct
{
	uint16_t s_Datalen;
	char *pData;
}_RX_DATA;


/**************************************/
/* externally available variables*/

/**************************************/
/* externally available functions*/
void USART_Init(uint32_t ul_BaudRate);
void USART_Process(void);

_RX_DATA USART_Fetch_Rx();
void USART1_Clear_Rx(void);
uint8_t USART_Request_Tx(char *p_TxDataRequested, uint32_t TxDataCountRequested);

void USART1_IRQHandler(void);


#endif /* USART_H_ */

