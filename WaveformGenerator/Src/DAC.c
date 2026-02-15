/****************************************************************************
 * File Name: 		DAC.c													*
 * Overview:		DAC functionality									*
 * Authors:			Neill Lambert											*
 ****************************************************************************
 * Further notes go here.													*
 * 																			*
 * 																			*
 ***************************************************************************/





/*Required header files*/

#include "stm32f429xx.h"
#include "GlobalDefs.h"
#include "DAC.h"


/***********************/
/*Local only definitions*/

#define END_BAND_SIZE	100

#define	TIMER_MIN		0x0080
#define TIMER_MAX		0xFFFF

/*Enumerations*/

/***********************/
/*Structure types*/

/***********************/
/*Global variable references*/


/**********************
 * Local only variable declarations*/

static uint32_t ul_Set_Output_Scalar;
static uint8_t	uc_DAC_Under_DMA_Control = TRUE; //true for init state so initialised on first call

/***********************/
/*Local only function prototypes*/

/****************************
 * @brief DAC_Init
 * initialise DAC1 output on GPIOA pin4 (PA4)
 * @param none
 * @retval none
 */
void DAC_Init(){
	//enable DAC clock, bit 29 on APB1ENR
	RCC->APB1ENR |= RCC_APB1ENR_DACEN;


// this code was commented now we need sw AND dma control ie to switch.
//	//enable dac channel 1
//	DAC->CR |= DAC_CR_EN1;
//
//	//enable trigger
//	DAC->CR |= DAC_CR_TEN1;
//
//	//select software trigger as source
//	DAC->CR |= DAC_CR_TSEL1;
//
//	//set output value to zero 'off'
//	DAC->DHR12R1 |= 0;
//
//	//trigger sw update of output
//	DAC->SWTRIGR |= DAC_SWTRIGR_SWTRIG1;

	//scale the output value for 12bit.
	ul_Set_Output_Scalar = 0xFFF - (END_BAND_SIZE *2);
}


/****************************
 * @brief DAC_Set_Output_x100
 * set new 12bit DAC value according to new demand x100. this accommodates the edge band.
 * @param us_New_Demand_x100
 * @retval none
 */

void DAC_Set_Output_x100(uint32_t us_New_Demand_x100)
{
	if (uc_DAC_Under_DMA_Control == TRUE)
	{
		// as op was being ctrld by dma , disable dma xfers
		DAC1->CR &= ~DAC_CR_DMAEN1;	//dac disable dma
		TIM4->CR1 &= ~TIM_CR1_CEN;	//timer disable
		DMA1_Stream5->CR &= ~DMA_SxCR_EN;	//dma disabled

		//configure for sw control
		//enable trigger
		DAC->CR |= DAC_CR_TEN1;
		//enable sw trigger as src
		DAC->CR	|= DAC_CR_TSEL1;
		//eanble dac ch 1
		DAC->CR	|= DAC_CR_EN1;

		//only do it once
		uc_DAC_Under_DMA_Control = FALSE;
	}
	//set new op demand.
	//uint32_t op = END_BAND_SIZE +((ul_set_Output_Scalar * us_New_Demand_x100)/10000);

	DAC->DHR12R1 = (END_BAND_SIZE +((ul_Set_Output_Scalar * us_New_Demand_x100)/10000) < ul_Set_Output_Scalar ? END_BAND_SIZE +
			((ul_Set_Output_Scalar * us_New_Demand_x100)/10000) : ul_Set_Output_Scalar); // op limited to bit value 12bit = 4096
	//trigger update of output.
	DAC->SWTRIGR |= DAC_SWTRIGR_SWTRIG1;

}


/****************************/

/****************************
 * @brief DAC_Get_Output_For_Demand
 * returns required DAC ll val for given demand (scales 10000 to 100 (% val))
 * @param us_Required_Demand
 * @retval DAC reg value
 */
uint16_t DAC_Get_Output_For_Demand(uint16_t us_Required_Demand)
{
		return (uint16_t)(END_BAND_SIZE + ((ul_Set_Output_Scalar * us_Required_Demand)/ 10000));
}
/****************************/

/****************************
 * @brief DAC_Init_DMA_Transfer
 * init DMA xfer in circ, of data to the DAC at required freq.
 * nb. the DAC triggers the Dma when timer expires
 *
 * @param uint16_t pointer to 16bit datapoints
 * @param uint16_t num of datapoints
 * @param uint64_t total period of waveform (all data points)
 * @retval uint8_t ok/notok
 */
uint8_t DAC_Init_DMA_Transfer(uint16_t * pDataPoints, uint16_t ul_Num_Points, uint64_t ull_Period_uS)
{
	uint8_t Success = FALSE;
	// work out freq for timer (time per individual sample update)
	float f_Timer_Freq = 1.0/(((float)ull_Period_uS / 1000000.0) / ul_Num_Points);

	//divide sysclk by this update rate, load into timer counter
	int32_t sl_Clock_Count = SYS_CLOCK_FREQ / f_Timer_Freq;

	//check within bounds of 16bit timer counter
	if((sl_Clock_Count > TIMER_MIN) && (sl_Clock_Count < TIMER_MAX))
	{
		//ok to continue
		uc_DAC_Under_DMA_Control = TRUE;

		//configure dma channel
		//enable clk dma 1
		RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN;

		//disable dma1stream5  whilst configuring
		DMA1_Stream5->CR &= ~DMA_SxCR_EN;
		//wait til disabled
		while(DMA1_Stream5->CR & DMA_SxCR_EN);

		//clear all interrupts to ensure no misfiring when enabling
		DMA1->HIFCR |= DMA_HIFCR_CTCIF5;

		DMA1->HIFCR |= DMA_HIFCR_CHTIF5;

		DMA1->HIFCR |= DMA_HIFCR_CTEIF5;

		DMA1->HIFCR |= DMA_HIFCR_CDMEIF5;

		DMA1->HIFCR |= DMA_HIFCR_CFEIF5;

		//set data width half word (16bit as 12bit will be used)

		DMA1_Stream5->CR |= DMA_SxCR_MSIZE_0 | DMA_SxCR_PSIZE_0;

		//clear out other psize and msize bits
		DMA1_Stream5->CR &= ~(DMA_SxCR_MSIZE_1 | DMA_SxCR_PSIZE_1);

		//config mem incre
		DMA1_Stream5->CR |= DMA_SxCR_MINC;
		// and circ buffer
		DMA1_Stream5->CR |= DMA_SxCR_CIRC;
		//sel channel 7
		DMA1_Stream5->CR |= DMA_SxCR_CHSEL_0 | DMA_SxCR_CHSEL_1 | DMA_SxCR_CHSEL_2;

		//set source
		DMA1_Stream5->M0AR = (uint32_t)pDataPoints;
		//set dest
		DMA1_Stream5->PAR = (uint32_t)&DAC->DHR12R1; //dac holding reg
		//set xfer direction
		DMA1_Stream5->CR |= DMA_SxCR_DIR_0;
		DMA1_Stream5->CR &= ~DMA_SxCR_DIR_1;

		//set # data xfers per cycle (circular xfers)
		DMA1_Stream5->NDTR = ul_Num_Points;
		//enable channel
		DMA1_Stream5->CR |= DMA_SxCR_EN;

		//tim4 config

		//also will set update rate
		//this will prompt dac transfer from holding reg to op reg,
		//and will initiate another dma xfer into holding reg.

		//enable timer clk
		RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;

		//set auto reload as calc above
		TIM4->ARR = (uint16_t)sl_Clock_Count;

		//enable trgo via master mode selection
		TIM4->CR2 |= TIM_CR2_MMS_1;

		//enable timer
		TIM4->CR1 |= TIM_CR1_CEN;

		///dav config for timer/dma usage
		//enable clk
		RCC->APB1ENR |= RCC_APB1ENR_DACEN;

		//set dma enable
		DAC1->CR |= DAC_CR_DMAEN1;

		//set dac ch 1 trigger selection (timer 4 trgo)
		DAC1->CR |= DAC_CR_TSEL1_0 | DAC_CR_TSEL1_2;
		DAC1->CR &= ~DAC_CR_TSEL1_1;

		//enable dac
		DAC1->CR |= DAC_CR_EN1;

		//enable channel trigger (starts it)
		DAC1->CR |= DAC_CR_TEN1;

		Success = TRUE;

	}

	return Success;
}

/****************************
 * @brief inside_Timer_Upper_Boundary
 * returns uint8_t flag 1 = success, 0 = fail
 * @param uint16_t ul_Num_Points num dma points to produce,
 * uint64_t ull_Period_us,
 * @retval uint8_T
 */

uint8_t inside_Timer_Boundaries (uint16_t  ul_Num_Points, uint64_t ull_Period_uS)
{
		uint8_t Success = FALSE;
		// work out freq for timer (time per individual sample update)
		float f_Timer_Freq = 1.0/(((float)ull_Period_uS / 1000000.0) / ul_Num_Points);

		//divide sysclk by this update rate, load into timer counter
		int32_t sl_Clock_Count = SYS_CLOCK_FREQ / f_Timer_Freq;

		//check within bounds of 16bit timer counter
		if((sl_Clock_Count > TIMER_MIN) && (sl_Clock_Count < TIMER_MAX))
		{
			Success = TRUE;
		}
		return Success;
}



/****************************
 * @brief DMA_DAC_Update_Rate
 * returns DAC DMA Update Rate (Hz)
 * @param Num Data Points in waveform (NUM_DMA_DATA_POINTS)
 * @retval float Update Rate Hz
 */
float DMA_DAC_Update_Rate_Hz (uint16_t NumPoints)
{
	return (1.0/ (NumPoints / (SYS_CLOCK_FREQ / TIMER_MAX)));
}

/* DMA DAC Speed
 * 72000000 clock/ 128 (minimun # of cycles for dma transfer) = 562,500 Hz (562.5 kHz).
 * NUM DMA DATA POINTS = 300.
 * freq (Hz) = (1.0/(Num points * Speed DMA Cycles per uS)*1000000) = 1875 Hz (with 300 dma points)
 */

/****************************/

/*End of file*/



