/****************************************************************************
 * File Name: 		PWM.h													*
 * Overview:		pulse width modulation functions						*
 * Authors:			Neill Lambert											*
 ****************************************************************************
 * Further notes go here.													*
 * 																			*
 * 																			*
 ***************************************************************************/
#ifndef PWM_H
#define PWM_H

/**************************************/
/* definitions required by this module*/

/**************************************/
/* types used by this module */

/**************************************/
/* externally available variables*/

/**************************************/
/* externally available functions*/
void PWM_Init(uint32_t ull_PWM_Frequency);
void PWM_Set_Duty_x10(uint16_t ull_New_Demand_x10);
uint32_t PWMGetBaseFrequency();


#endif
