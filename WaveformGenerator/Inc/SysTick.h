/****************************************************************************
 * File Name: 		SysTick.h												*
 * Overview:		micro and system initialisation, main external loop		*
 * Authors:			Neill Lambert											*
 ****************************************************************************
 * Further notes go here.													*
 * 																			*
 * 																			*
 ***************************************************************************/
#ifndef SYSTICK_H
#define SYSTICK_H

/**************************************/
/* definitions required by this module*/

/**************************************/
/* types used by this module*/

/**************************************/
/* externally available variables*/

/**************************************/
/* externally available functions*/

void SysTick_Init( void );
void SysTick_Handler ( void );
uint64_t SysTick_Get_Timestamp ( void );
uint64_t SysTick_Elapsed_MicroSeconds ( uint64_t ull_Start_Timesstamp);
uint64_t SysTick_MicroSeconds_to_Counts( uint64_t ull_MicroSeconds);
uint64_t SysTick_Period_MicroSeconds(uint64_t ull_Start_Count, uint64_t ull_Finish_Count);


#endif
