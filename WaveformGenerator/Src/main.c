/****************************************************************************
 * File Name: 		main.c													*
 * Overview:		micro and system initialisation, main external loop		*
 * Authors:			Neill Lambert											*
 ****************************************************************************
 * Further notes go here.													*
 * 																			*
 * 																			*
 ***************************************************************************/

/*Required header files*/

#include "stm32f429xx.h"
#include "SysTick.h"

#include "PWM.h"
#include "DAC.h"

#include "WaveformGenerator.h"
#include "USART.h"
#include "CommandHandler.h"

#include <math.h>
#include "GlobalDefs.h"

//#include <stdlib.h>

/***********************/
/*Local only definitions*/


//Pin definitions
#define PIN13			(1<<13)
#define PIN14			(1<<14)

//PLL config definitions
#define PLL_M 			4		//bits 0-5
#define PLL_N			72		//bits 6-14
#define PLL_P			0		//bits 16-17
#define PLL_Q			3		//bits 24-27

#define PLL_SRC			1		//bit 22

//GPIO pins in use
#define LED_PIN 		PIN13
#define RED_LED			PIN14

//constant defines
//#define PI 3.14159
/***********************/
/*Enumerations*/

/***********************/
/*Structure types*/

/***********************/
/*Global variable references*/


/***********************/
/*Local function prototypes*/
void Micro_Initialisation(void);
void Initialise_GPIO(void);
void Initialise_External_Clock(void);
void enableFPU ( void );
/***************************/
/* local variables */
//uint32_t WaveDelayEnd = 500;
static _WAVEFORM_DESCRIPTOR Waveform;


/****************************
 * @brief main
 * Main entry point, carries out initialisation and calling all sub-systems within external loop.
 * @param none
 * @retval none
 */
int main(void)
{


	//Initialise to use external clock, enable relevant gpio and peripherals etc.
	Micro_Initialisation();


	Waveform.eWavetype = 0;
	Waveform.f_Amplitude = 100.0; // so we get a % result
	Waveform.f_Offset = 0.0;
	Waveform.ull_Period_uS = 100000; // 10000 uS equals 10 mSec / 100 hZ. 1hZ = 1000000uS.

	WaveformGenerator_Set_Waveform(Waveform);


    /* Loop forever */
	while(1){


		//update wg outputs. in case manual outputs needed.
		WaveformGenerator_UpdateOutputs ();



		//process usart comms.
		USART_Process();
		//run the command handler
		CommandHandler_Run();
	} // end while

}

/***************************
 * brief Micro_Initialisation ull_New_Demand_x10
 * configures micro clocks, gpio and peripherals
 * @param none
 * @retval none
 */
void Micro_Initialisation(void)
{
	//scb->cpacr cp10 and 11
	enableFPU();

	//configure chip to use external clock
	Initialise_External_Clock();

	//init systick interrupt
	SysTick_Init();

	//initialise any GPIO required
	Initialise_GPIO();

	//initialise PWM freq to 10kHz
	PWM_Init(10000);

	//initialise DAC
	DAC_Init();

	//initialise USART
	USART_Init(115200);
	}

/***************************
 * brief Initialise_GPIO
 * initialises any GPIO used by system
 *
 * pins:
 * PG13		green led
 * PA4		DAC output
 * PA5		PWM output
 * PA9		USART1 Tx
 * PA10		USART1 Rx
 *
 * @param none
 * @retval none
 *  * includes PG13 green led
 */
void Initialise_GPIO(void)
{
	//enable clock access to GPIOG
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN | RCC_AHB1ENR_GPIOAEN;

	//enable clock access dma2
	RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN;

	//set PG13 as output - set mode register bits for PG13.
	GPIOG->MODER |= (1<<26); // set bit 26 to 1. see ref doc for why. RM0090 8.4.1 p 281
	GPIOG->MODER &= ~(1<<27); // set bit 27 to 0.

	// set PG14 as output.
	GPIOG->MODER |= (1<<28); // set bit 28 to 1. see ref doc for why. RM0090 8.4.1 p 281
	GPIOG->MODER &= ~(1<<29); // set bit 29 to 0.

	////////////////////////
	//PWM Output - PA5
	//GPIOA5 TO AF
	GPIOA->MODER |= GPIO_MODER_MODE5_1;
	//AF INDEX FOR A5 TO TIM2_CH1
	GPIOA->AFR[0] |= GPIO_AFRH_AFRH5_0;

	/////////////////////////
	// DAC Output Pin Configuration (GPIOA Pin 4)
	// Set both bits in the mode register to configure port-bit to be Analogue Output (DAC)
	GPIOA->MODER |= GPIO_MODER_MODER4_0 | GPIO_MODER_MODER4_1;

	//////////////////////////
	// USART: configure the pins we need. (PA9(tx) and PA10(rx)) for relevant alternate function. (USART1 - AF7).
	GPIOA->AFR[1] |= GPIO_AFRH_AFRH1_0 | GPIO_AFRH_AFRH1_1 | GPIO_AFRH_AFRH1_2;
	GPIOA->AFR[1] |= GPIO_AFRH_AFRH2_0 | GPIO_AFRH_AFRH2_1 | GPIO_AFRH_AFRH2_2;
	GPIOA->MODER |= GPIO_MODER_MODE9_1 | GPIO_MODER_MODE10_1;

}

/***************************
 * brief Initialise_External_Clock
 * configures micro to use external 8Mhz crystal
 * @param none
 * @retval none
 */
void Initialise_External_Clock(void)
{
	//enable hse and wait for it to become ready
		RCC->CR |= RCC_CR_HSEON;
		while(!(RCC->CR & RCC_CR_HSERDY));

		//set pwr enable clock and voltage regulator
		RCC->APB1ENR |= RCC_APB1ENR_PWREN;
		PWR->CR |= PWR_CR_VOS;

		//set flash prefetch and latency settings.
		FLASH->ACR |= FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_PRFTEN | FLASH_ACR_LATENCY_2WS;

		//configure prescalars HCLK, PCLK1, PCLK2,
		//AHB prescalar.
		RCC->CFGR |= RCC_CFGR_HPRE_DIV1;
		//APB1 prescalar.
		RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;
		//APB2 Prescalar
		RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

		//enable clock access
		//RCC_TypeDef *pRCC = (RCC_TypeDef *)RCC_BASE;
		RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;

		//pll settings
		RCC->PLLCFGR = (PLL_M <<0) | (PLL_N << 6) | (PLL_P << 16) | (PLL_Q << 24) | (PLL_SRC << 22);

		//enable pll and wait for ready
		RCC->CR |= RCC_CR_PLLON;
		while (!(RCC->CR & RCC_CR_PLLRDY));

		//select clock source
		RCC->CFGR |= RCC_CFGR_SW_PLL;
		while((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);

}

/***************************
 * brief enableFPU
 * inits cp10 and cp11 of CPACR register, cortex M, this allows the sin func to access the fpu.
 * @param none
 * @retval none
 */

void enableFPU ( void ){
	 /* FPU settings ------------------------------------------------------------*/
	  #if (__FPU_PRESENT == 1) && (__FPU_USED == 1)
	    SCB->CPACR |= ((3UL << 10*2)|(3UL << 11*2));  /* set CP10 and CP11 Full Access */
	  #endif
}
