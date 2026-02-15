/****************************************************************************
 * File Name: 		USART.c													*
 * Overview:		USART functionality									*
 * Authors:			Neill Lambert											*
 ****************************************************************************
 * Further notes go here.													*
 * 																			*
 * 																			*
 ***************************************************************************/





/*Required header files*/

#include "stm32f429xx.h"
#include "math.h"
#include "USART.h"
#include "GlobalDefs.h"
#include "SysTick.h"
#include "string.h"

/***********************/
/*Local only definitions*/

#define RX_BUFF_SIZE		(MAX_CUSTOM_DATA_LENGTH * 6) + 13 //up to 5 chars per number plus comma plus length of command

/*Enumerations*/
typedef enum{

	RxIdle = 0,
	Receiving,
	RxOverflow,
	RxMsgCompleted,
	TransmissionStart,
	WaitingTransmissionEnd,

}eUSART_STATE;


/***********************/
/*Structure types*/

/***********************/
/*Global variable references*/


/**********************
 * Local only variable declarations*/

eUSART_STATE USART_State = RxIdle;
char RxData[RX_BUFF_SIZE];
uint32_t RxDataCount = 0;
char *p_TxData;
uint32_t TxDataCount;

uint64_t ull_ElapsedMicroseconds = 0; 	// sb doesnt have this. at least not at file scope
uint32_t ul_NumDataRec;			// this could exist at func scope (USART_Process)

uint8_t uc_RxProcessingCompleted = FALSE;
uint8_t TransmissionRequired = FALSE;
_RX_DATA Received_Data;

/***********************/
/*Local only function prototypes*/
/****************************
 * @brief USARTInit
 * initialises usart1 at given baudrate, enables tx and rx
 * @param ul_BaudRate
 * @retval none
 */

void USART_Init(uint32_t ul_BaudRate){

	//enable clock USART1.
	RCC->APB2ENR |= RCC_APB2ENR_USART1EN; //clock is at 72mhz.

	// baud rate calc.
	// USARTDivider = fclk/(8 x (2-over8) x baudrate
	// USARTDivider = 72000000/(8 x 2 x baudrate)
	// then take fractional part * 16, and whole part as mantissa.
	// uint32_t Mantissa = floor(USARTDivider)
	// uint8_t uc_Fract = (uint8_t) ((USARTDivider - Mantissa) *16)

	// USART1->BRR = (mantissa << 4) | uc_Fract
	float USARTDivider = (float)SYS_CLOCK_FREQ/(8*2*ul_BaudRate);
	uint32_t Mantissa = floor(USARTDivider);
	uint8_t uc_Fract = (uint8_t)((USARTDivider - Mantissa)*16);
	USART1->BRR = (Mantissa << 4) | uc_Fract;

	//hardware flow control disabled by default
	//8bit, 1 startbit, 1 stopbit, no parity are also defaults

	//USART1 enable
	USART1->CR1 |= USART_CR1_UE;

	//USART1 enable tx and rx.
	USART1->CR1 |= USART_CR1_TE | USART_CR1_RE;

	//set flag to indicate any previous rx processing has completed.
	//this prompts resetting to rx mode.
	uc_RxProcessingCompleted = TRUE;


	// enable interrupts for usart1
	NVIC_EnableIRQ(USART1_IRQn);

};


/****************************
 * @brief DMA2_Stream7_IRQHandler
 * handles all dma2 stream7 interrupts.
 * currently dma transfer of last byte to USART_Tx
 * @param none
 * @retval none
 */

void DMA2_Stream7_IRQHandler(void) {
	// dma tx complete on usart 1?
	if (DMA2->HISR & DMA_HISR_TCIF7){
		//clear dma interrupt
		DMA2->HIFCR |= DMA_HIFCR_CTCIF7;
		//enable usart tx tc interrupt to capture end of final byte tx.
		USART1->CR1 |= USART_CR1_TCIE;
	}
}


/****************************
 * @brief DMA2_Stream2_IRQHandler
 * handles all dma2 stream2 interrupts.
 * currently dma into buffer from usart1_rx
 * @param none
 * @retval none
 */

void DMA2_Stream2_IRQHandler(void) {

		//dma rx filled rx buffer?
		if (DMA2->LISR & DMA_LISR_TCIF2)
		{
		//ack interrupt, state machine will handle the rest.
		DMA2->LIFCR |= DMA_LIFCR_CTCIF2;
		}


}

/****************************
 * @brief USART1_IRQHandler
 * handles all usart1 interrupts
 * @param none
 * @retval none
 */

void USART1_IRQHandler(void){

	//is last byte sent after dma transfer completed?
	if (USART1->SR & USART_SR_TC)
	{
		//clear interrupt
		USART1->SR &= ~USART_SR_TC;

		//disable interrupt until need again
		USART1->CR1 &= ~USART_CR1_TCIE;

		//declare tx complete by zeroing txdatacount
		TxDataCount = 0;
	}

}

/****************************
 * @brief Rx_Via_DMA
 * configures all dma rx. data received by dma from usart1 rx (dma2stream2ch4). periph to mem
 * @param pDest, len  // pointer to destination address for data, data length
 * @retval none
 */

void Rx_Via_DMA(uint32_t pDest, uint32_t len){

	//disable dma2stream2 to configure
	DMA2_Stream2->CR  &= ~DMA_SxCR_EN;

	//wait for it to happen. (disabling).
	while (DMA2_Stream2->CR &= DMA_SxCR_EN);

	//clear all interrupts
	//stream tcif
	DMA2->LIFCR |= DMA_LIFCR_CTCIF2;
	//stream half tcif
	DMA2->LIFCR |= DMA_LIFCR_CHTIF2;
	//stream transfer error if
	DMA2->LIFCR |= DMA_LIFCR_CTEIF2;
	//stream direct mode if
	DMA2->LIFCR |= DMA_LIFCR_CDMEIF2;
	//stream fifo error if
	DMA2->LIFCR |= DMA_LIFCR_CFEIF2;

	//set peripheral address USART Rx reg
	DMA2_Stream2->PAR = (uint32_t)&USART1->DR;

	//set destination address
	DMA2_Stream2->M0AR = pDest;

	//set length of transfer
	DMA2_Stream2->NDTR = len;

	//set stream/channel.  dma2,stream2,channel4 = usart1rx
	DMA2_Stream2->CR  =  DMA_SxCR_CHSEL_2;

	//configure for mem increment
	DMA2_Stream2->CR |= DMA_SxCR_MINC;

	//configure transfer dir. clear bits 0 and 1. peripheral to mem. (usartrx to dma)
	DMA2_Stream2->CR &= ~(DMA_SxCR_DIR_0 | DMA_SxCR_DIR_1);

	//read usart sr to clear any sr error flags
	USART1->SR;

	//enable tci
	DMA2_Stream2->CR |= DMA_SxCR_TCIE;

	//enable direct mode disable fifo
	DMA2_Stream2->FCR = 0;

	//enable dma2 stream
	DMA2_Stream2->CR |= DMA_SxCR_EN;

	//configure usart to use dma for rx.
	USART1->CR3 |= USART_CR3_DMAR;

	//enable DMA interrupt in NVIC
	NVIC_EnableIRQ(DMA2_Stream2_IRQn);

}


/****************************
 * @brief Tx_Via_DMA
 * configures all dma tx. data transmitted from dma to usart1 tx (dma2stream7ch4). mem to periph
 * @param pSource, len  // pointer to source address for data, data length
 * @retval none
 */

void Tx_Via_DMA(uint32_t pSrc, uint32_t len){
	//disable dma2stream7 to configure
	DMA2_Stream7->CR  &= ~DMA_SxCR_EN;

	//wait for it to happen. (disabling).
	while (DMA2_Stream7->CR &= DMA_SxCR_EN);

	//clear all interrupts
	//stream tcif
	DMA2->HIFCR |= DMA_HIFCR_CTCIF7;
	//stream half tcif
	DMA2->HIFCR |= DMA_HIFCR_CHTIF7;
	//stream transfer error if
	DMA2->HIFCR |= DMA_HIFCR_CTEIF7;
	//stream direct mode if
	DMA2->HIFCR |= DMA_HIFCR_CDMEIF7;
	//stream fifo error if
	DMA2->HIFCR |= DMA_HIFCR_CFEIF7;

	//set peripheral address
	DMA2_Stream7->PAR = (uint32_t)&USART1->DR;

	//set destination address
	DMA2_Stream7->M0AR = pSrc;

	//set length of transfer
	DMA2_Stream7->NDTR = len;

	//set stream/channel.  dma2,stream7,channel4 = usart1tx
	DMA2_Stream7->CR  = DMA_SxCR_CHSEL_2;

	//configure for mem increment
	DMA2_Stream7->CR |= DMA_SxCR_MINC;

	//configure transfer dir. set bit 0. mem to periph. (dma to usart1)
	DMA2_Stream7->CR |= DMA_SxCR_DIR_0;

	//enable tci
	DMA2_Stream7->CR |= DMA_SxCR_TCIE;

	//enable direct mode disable fifo
	DMA2_Stream7->FCR = 0;

	//enable dma2 stream
	DMA2_Stream7->CR |= DMA_SxCR_EN;

	//configure usart to use dma for tx.
	USART1->CR3 |= USART_CR3_DMAT;

	//enable DMA interrupt in NVIC
	NVIC_EnableIRQ(DMA2_Stream7_IRQn);
}

/****************************
 * @brief USARTFetchRx
 * returns RX_DATA if any
 * @param none
 * @retval _RX_DATA - structure contains rx details and data
 */
_RX_DATA USART_Fetch_Rx(){
	if (USART_State == RxMsgCompleted)
	{
		Received_Data.s_Datalen = (RX_BUFF_SIZE - DMA2_Stream2->NDTR);
		Received_Data.pData = RxData;
	}
	else
	{
		Received_Data.s_Datalen = 0;
	}
	return Received_Data;
}

/****************************
 * @brief USARTRequestTx
 * handles usart comms data (Rx/Tx)
 * @param uint8_t * pointer to data
 * 		  uint32_t num of bytes to transmit
 *
 * @retval _uint8_t TRUE (transmitting), FALSE (already transmitting)
 */

uint8_t USART_Request_Tx(char * p_TxDataRequested, uint32_t TxDataCountRequested){

	uint8_t TransmissionAccepted = FALSE;
	switch (USART_State)
	{
	case RxIdle:
	case Receiving:
	case RxMsgCompleted:
		//store tx details
		p_TxData = p_TxDataRequested;
		TxDataCount = TxDataCountRequested;

		//indicate to state machine that tx is needed
		TransmissionRequired = TRUE;
		TransmissionAccepted = TRUE;
		break;
	default:
		//nothing to do, no data, cant tx
		break;
	}
	return TransmissionAccepted;

}

/****************************
 * @brief USART1_Clear_Rx
 * indicates to module that any rx data received can be discarded.
 * @param none
 * @retval none
 */
void USART1_Clear_Rx(void)
{
	//set flag to be read by state machine
	uc_RxProcessingCompleted = TRUE;

	//memset(RxData, 0, sizeof(RxData));
}

/**************************
 * @brief USARTProcess
 * copies any bit received in dr back to dr, thus resetting rxne
 * @param none
 * @retval none
 */
void USART_Process(void){
	//receive whole messages by dma then repeat them back as whole messages.

	static uint64_t ull_Timestamp; //used to detect end of message, ie after a period of inactivity
	static uint32_t ul_RxCountLT; // track how many bytes received LAST TIME by interrupt,

	if (TransmissionRequired)
	{
		USART_State = TransmissionStart;
	}

	switch (USART_State)
	{
	case RxIdle:
		// has any previously rec msg been dealt with?
		// ie can we clear buffer and begin again?
		if (uc_RxProcessingCompleted == TRUE){
			// clear flag
			uc_RxProcessingCompleted = FALSE;
			// clear rx data counter, ready for new msg
			RxDataCount = 0;
			ul_RxCountLT = RX_BUFF_SIZE;
		}

		//configure for rx by dma
		Rx_Via_DMA((uint32_t)RxData, RX_BUFF_SIZE);
		USART_State = Receiving;

		break;

	case Receiving:

		ul_NumDataRec = DMA2_Stream2->NDTR;

		// have we received any more bytes via dma??
		if(ul_NumDataRec < ul_RxCountLT)
		{

			// update local copy of count
			ul_RxCountLT = ul_NumDataRec;
			//take time again (to measure when bytes stop)
			ull_Timestamp = SysTick_Get_Timestamp();

		}
		else if (ul_NumDataRec == 0)
		{
				USART_State = RxOverflow;
		}

		//include check for some bytes
		else if (ul_NumDataRec < RX_BUFF_SIZE)
		{
 		//	if (RxData[RX_BUFF_SIZE - DMA2_Stream2->NDTR -1] == '\r')

			if ((ull_ElapsedMicroseconds = SysTick_Elapsed_MicroSeconds(ull_Timestamp)) > 1000)
			{
				//null terminate message
				USART_State = RxMsgCompleted;
				RxData[RX_BUFF_SIZE - ul_NumDataRec] = 0;

			}


		}
		else
		{
			//just get a fresh timestamp. this avoids the error occurring when NDTR decrements mid switch/case receiving
			ull_Timestamp = SysTick_Get_Timestamp();
		}


		break;

	case RxOverflow:
		/*
		 * if the dma usart rx receives enough bytes to overflow the buffer
		 * it becomes an overflow condition, so just reset usart state, to continue.
		 */
		USART_State = RxIdle;

		break;

	case RxMsgCompleted:
		// this is now a wait state
		//hold onto data til another module has processed it
		//then THAT module calls USART_Clear_Rx().
		break;

	case TransmissionStart:
		// trigger usart tx via dma
		Tx_Via_DMA((uint32_t)p_TxData, TxDataCount);
		USART_State = WaitingTransmissionEnd;
		TransmissionRequired = FALSE;
		break;


	case WaitingTransmissionEnd:
		//has tx completed via interrupts?
		if(TxDataCount == 0){
			// processing finished when echo back transmission is finished.
			//USART1_Clear_Rx();
			// and also set state to idle
			USART_State = RxIdle;
		}
		break;
	}


};




/****************************/


/*End of file*/



