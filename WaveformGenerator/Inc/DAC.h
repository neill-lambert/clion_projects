/****************************************************************************
 * File Name: 		DAC.h													*
 * Overview:		DAC functionality										*
 * Authors:			Neill Lambert											*
 ****************************************************************************
 * Further notes go here.													*
 * 																			*
 * 																			*
 ***************************************************************************/

#ifndef DAC_H_
#define DAC_H_

/**************************************/
/* definitions required by this module*/

/**************************************/
/* types used by this module */

/**************************************/
/* externally available variables*/

/**************************************/
/* externally available functions*/
void DAC_Init(void);
void DAC_Set_Output_x100(uint32_t us_New_Demand_x100);
uint16_t DAC_Get_Output_For_Demand(uint16_t us_Required_Demand);

uint8_t inside_Timer_Boundaries (uint16_t NumPoints, uint64_t ull_Period_uS);
uint8_t DAC_Init_DMA_Transfer(uint16_t * pDataPoints, uint16_t ul_Num_Points, uint64_t ull_Period_uS);

float DMA_DAC_Update_Rate_Hz (uint16_t NumPoints);

#endif /* DAC_H_ */
