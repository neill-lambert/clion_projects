/****************************************************************************
 * File Name: 		PWM.c													*
 * Overview:		pulse width modulation									*
 * Authors:			Neill Lambert											*
 ****************************************************************************
 * Further notes go here.													*
 * 																			*
 * 																			*
 ***************************************************************************/





/*Required header files*/

#include "stm32f429xx.h"

#include "GlobalDefs.h"

/***********************/
/*Local only definitions*/


/*Enumerations*/

/***********************/
/*Structure types*/

/***********************/
/*Global variable references*/

/**********************
 * Local only variable declarations*/

uint32_t ull_Configured_PWM_Frequency;

/***********************/
/*Local only function prototypes*/

/****************************
 * @brief PWM_Init
 * initialise PWM frequency
 * @param Frequency
 * @retval none
 */

void PWM_Init(uint32_t ull_PWM_Frequency){

	ull_Configured_PWM_Frequency = ull_PWM_Frequency;

	//////////////////////
	//timer configuration
	//tim2_ch1
	//enable timer clock
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

	//note: use prescalar for slower freqs, eg: 72mhz clock, presc 72-1,  = 1mhz clock
	//we are not using prescalar here.

	//set auto reload, where count resets. 72mhz/100,000 = 100khz pwm.
	TIM2->ARR = (SYS_CLOCK_FREQ/ ull_Configured_PWM_Frequency)-1; // -1 zero indexed

	//set pwm mode
	TIM2->CCMR1 = TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_2;

	//init counter to zero
	TIM2->CNT = 0;

	//enable pwm ch1
	TIM2->CCER = TIM_CCER_CC1E;

	//set duty cycle to zero, for now.
	TIM2->CCR1 = 0;

	//start timer w auto preload reg enabled.
	TIM2->CR1 = TIM_CR1_CEN;


};

/****************************
 * @brief PWM_Set_Duty_x10
 * set new PWM frequency (x10 gives us .1 resolution in an int format. eg 123 = 12.3%)
 * @param Frequency x 10
 * @retval none
 */


void PWM_Set_Duty_x10(uint16_t ull_New_Demand_x10){
	//calc num clock cycles per pwm cycle
	uint32_t ull_Cycle_Clocks = (SYS_CLOCK_FREQ / ull_Configured_PWM_Frequency) -1;

	//set duty cycle in clock cycles
	TIM2->CCR1 = (ull_Cycle_Clocks * ull_New_Demand_x10)/ 1000;

}

/****************************
 * @brief PWMGetBaseFrequency
 * returns currently configured PWM base frequency
 * @param
 * @retval uint32_t BaseFrequency
 */

uint32_t PWMGetBaseFrequency()
{
	return  ull_Configured_PWM_Frequency;
}

/****************************/


/*End of file*/



