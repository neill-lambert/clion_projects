/****************************************************************************
 * File Name: 		SysTick.c													*
 * Overview:		micro and system initialisation, main external loop		*
 * Authors:			Neill Lambert											*
 ****************************************************************************
 * Further notes go here.													*
 * 																			*
 * 																			*
 ***************************************************************************/

/*Required header files*/

#include "stm32f429xx.h"
#include "core_cm4.h"
#include "GlobalDefs.h"

/***********************/
/*Local only definitions*/

/************void SysTick_Handler (void ){***********/
/*Enumerations*/

/***********************/
/*Structure types*/

/***********************/
/*Global variable references*/

/**********************
 * Local only variable declarations*/

uint64_t ull_SysTick_IRQ_Count = 0;

/***********************/
/*Local only function prototypes*/

/****************************
 * @brief SysTick_Handler
 * interrupt handler routine for systick
 * @param none
 * @retval none
 */

void SysTick_Handler (void ){
	ull_SysTick_IRQ_Count++;
}
/****************************
 * @brief SysTick_Init
 * init routine for systick
 * @param none
 * @retval none
 */
void SysTick_Init (void ){
	SysTick_Config(SYS_CLOCK_FREQ/1000); // (72million/sec)/1000 (1/1000 of a second. 1millis)

}

/****************************
 * @brief SysTick_Get_Timestamp
 * get hr timestamp from systick. nl
 * @param none
 * @retval uint64_t
 */
uint64_t SysTick_Get_Timestamp ( void ){
	//sys_gt = 1;
	uint64_t ull_New_Count;
	uint32_t ull_Interrupt_Flag = 0xFFFFFFFF;
	//calc number of counts from interrupts already.
	ull_Interrupt_Flag = (SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk);

	//monitor calculation, go again if systick interrupt fires
	do{
	ull_New_Count = (uint64_t)(ull_SysTick_IRQ_Count * SysTick->LOAD);

	//add in CURRENT count-down register timer value.
	ull_New_Count = (uint64_t)(ull_New_Count + SysTick->LOAD - SysTick->VAL);

	ull_Interrupt_Flag = (SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk);
	} while (ull_Interrupt_Flag != 0);

	//sys_gt -=1;
	return ull_New_Count;

};


/****************************
 * @brief SysTick_Elapsed_MicroSeconds
 * elapsed time us since start timestamp
 * @param uint64_t
 * @retval uint64_t
 */
uint64_t SysTick_Elapsed_MicroSeconds ( uint64_t ull_Start_Timesstamp){

	//get latest count
	uint64_t ull_Elapsed_Count = SysTick_Get_Timestamp();

	//subtract start timestamp
	ull_Elapsed_Count -= ull_Start_Timesstamp;

	//convert count to us
	ull_Elapsed_Count = (uint64_t)(ull_Elapsed_Count/(SYS_CLOCK_FREQ/1000000)); //???what is this figure? 72?

	return ull_Elapsed_Count;

};


/****************************
 * @brief SysTick_MicroSeconds_to_Counts
 * return count equivalent of us supplied
 * @param uint64_t
 * @retval uint64_t
 */
uint64_t SysTick_MicroSeconds_to_Counts( uint64_t ull_MicroSeconds){
	//convert us to counts
	return (uint64_t)(ull_MicroSeconds*(SYS_CLOCK_FREQ/1000000));
};

/****************************
 * @brief SysTick_Period_MicroSeconds
 * return uS between start and finish. nl
 * @param uint64_t, uint64_t
 * @retval uint64_t
 */
uint64_t SysTick_Period_MicroSeconds(uint64_t ull_Start_Count, uint64_t ull_Finish_Count){
	// (fin-start) convert to us
	uint64_t period_Us;
	period_Us = (ull_Finish_Count - ull_Start_Count);
	period_Us = (uint64_t) (period_Us/ (SYS_CLOCK_FREQ/1000000));
	return period_Us;

};



/*End of file*/

