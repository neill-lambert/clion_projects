/****************************************************************************
 * File Name: 		WaveformGenerator.c													*
 * Overview:		Waveform Generator functions									*
 * Authors:			Neill Lambert											*
 ****************************************************************************
 * Further notes go here.													*
 * 																			*
 * 																			*
 ***************************************************************************/





/*Required header files*/

#include "stm32f429xx.h"
#include "math.h"

#include "SysTick.h"
#include "WaveformGenerator.h"
#include "GlobalDefs.h"
#include "string.h"
#include "DAC.h"
#include "PWM.h"

/***********************/
/*Local only definitions*/

/*Enumerations*/

/***********************/
/*Structure types*/
typedef struct
{
	uint16_t us_NumPoints;
	uint16_t us_DataPoints[MAX_CUSTOM_DATA_LENGTH]; // 0-10000 = 0-100%
}_CUSTOM_WAVEFORM_DATA;
/***********************/
/*Global variable references*/

/**********************
 * Local only variable declarations*/
static _WAVEFORM_DESCRIPTOR CurrentWaveform;

static _CUSTOM_WAVEFORM_DATA CustomWaveform;

static uint8_t SControl;

uint8_t	whichWave = 1;

uint64_t ull_WaveformGenerator_UpdateOutputs_Timestamp;
uint64_t ull_WaveformGenerator_UpdateOutputs_Counter = 0;

float f_Wave_Call_Rate_uS;
/**************************************/
/* globally available variables*/

static uint16_t NUM_DAC_Samples	=  100;	//init value

//dac op data array
static uint16_t us_DAC_Output_Values[MAX_CUSTOM_DATA_LENGTH] = {0};

/***********************/
/*Local only function prototypes*/
float f_Interpolate_Over_Time ( uint64_t ull_Previous_uS, float f_Previous_Reading,
								uint64_t ull_Next_uS, float f_Next_Reading,
								uint64_t ull_Return_uS);

//uint8_t SetNumDacSamples (uint16_t);
uint8_t CreateDMAPattern();



/****************************
 * @brief f_Interpolate_Over_Time
 * takes 2 x,y coordinates and 3rd x coordinate, returns interpolated y
 * @param previous x,y, next x,y, interp x
 * @retval float interp y
 */
float f_Interpolate_Over_Time ( uint64_t ull_Previous_uS, float f_Previous_Reading,
								uint64_t ull_Next_uS, float f_Next_Reading,
								uint64_t ull_Return_uS){
		return f_Previous_Reading + ((f_Next_Reading - f_Previous_Reading) / (ull_Next_uS - ull_Previous_uS)) *
				(ull_Return_uS - ull_Previous_uS);
}

/****************************/

/****************************
 * @brief Create DMA Pattern
 * creates required data pattern in memory
 * starts dma transfer circular
 * uses file scope currentwaveform and custom data as data source
 * @param
 * @retval
 */

uint8_t CreateDMAPattern()
{
	uint8_t DAC_Init_DMA_Transfer_Success = FALSE;
	//extrapolate waveform to required number of data points needed for DMA-> DAC project
	// to do this we emulate taking waveform computations thru a pretend cycle.
	//at 1/1000th intervals. simulating ticks rather than uS intervals.

	_WAVEFORM_DESCRIPTOR Waveform = WaveformGenerator_Get_Waveform();

	Waveform.ull_Period_uS = NUM_DAC_Samples * 1000;
	uint64_t ull_Tick_Increment = SysTick_MicroSeconds_to_Counts(Waveform.ull_Period_uS / NUM_DAC_Samples);
	//i have commented this memset to troubleshoot. (i am not decided on it yet).)
	//memset(us_DAC_Output_Values, 0, sizeof(us_DAC_Output_Values));
	int i = 0;
	for (uint64_t ull_Timestamp = 0; ull_Timestamp < (ull_Tick_Increment * NUM_DAC_Samples); ull_Timestamp += ull_Tick_Increment)
	{
		us_DAC_Output_Values[i++] = DAC_Get_Output_For_Demand((uint32_t) (WaveformGenerator_ComputeSignal_II(&Waveform, ull_Timestamp) * 100));
	}


	if (DAC_Init_DMA_Transfer(us_DAC_Output_Values, NUM_DAC_Samples, CurrentWaveform.ull_Period_uS)) // returns true if DAC_Init_DMA_Transfer configured correctly/
	{
		DAC_Init_DMA_Transfer_Success = TRUE;
	}

	return DAC_Init_DMA_Transfer_Success;
}

/****************************
 * @brief WaveformGenerator_ComputeSignal
 * takes pwavetype and timestamp, returns interpolated y
 * @param pointer to _WAVEFORM_DESCRIPTOR, timestamp
 * @retval float signal level for given timestamp
 */

float WaveformGenerator_ComputeSignal(_WAVEFORM_DESCRIPTOR *pWave, uint64_t ull_Timestamp){

	float		fResult = 0.0;
	uint8_t 	uSInTicks = SysTick_MicroSeconds_to_Counts(1);
	float 		fCalc;
	uint64_t 	ull_Calc;

	fResult = f_Interpolate_Over_Time
			(ull_Timestamp-uSInTicks,
			((ull_Timestamp-uSInTicks)/(float)SysTick_MicroSeconds_to_Counts(pWave->ull_Period_uS)),
			ull_Timestamp+uSInTicks,
			((ull_Timestamp+uSInTicks)/(float)SysTick_MicroSeconds_to_Counts(pWave->ull_Period_uS)),
			ull_Timestamp);

	switch (pWave->eWavetype)
	{
	case eWT_Sine:

		fResult = (((sin(2*M_PI*fResult))+1.0)/2.0);
		break;
	case eWT_Custom:
			//how far thru the waveform as a fraction
			fCalc = (float)ull_Timestamp / (float)SysTick_MicroSeconds_to_Counts(pWave->ull_Period_uS);

			//get closest val before timestamp
			uint16_t ul_NearestElementBefore = fCalc * (CustomWaveform.us_NumPoints - 1);

			//compute time per element
			float f_Time_Per_Element_uS = (float)pWave->ull_Period_uS/ (CustomWaveform.us_NumPoints - 1);

			//calc new timestamp ticks between elements.
			ull_Calc = ull_Timestamp - SysTick_MicroSeconds_to_Counts(ul_NearestElementBefore * f_Time_Per_Element_uS);

			//calc that as a fraction of ticks between elements.
			fCalc = (float)ull_Calc / (float) SysTick_MicroSeconds_to_Counts(f_Time_Per_Element_uS);

			//trap last element
			if (ul_NearestElementBefore < (CustomWaveform.us_NumPoints -1))
			{
				fResult = f_Interpolate_Over_Time(0,  (float) CustomWaveform.us_DataPoints[ul_NearestElementBefore], 1000, (float) CustomWaveform.us_DataPoints[ul_NearestElementBefore +1], fCalc *1000);
			}
			else
			{
				//last element value
				fResult = (CustomWaveform.us_DataPoints[ul_NearestElementBefore]);
			}

			fResult /= 10000.0;

			break;

	case eWT_Sawtooth:
		//i think this will work without any code. fresult is a ramp between 0 and 1.
		break;
	case eWT_Square:
		if (fResult >= 0.5){fResult = 1.0;}
		else {fResult = 0.0;}

		break;
	case eWT_Triangular:
		//if (fResult <= 0.5){fResult;}
		if(fResult >= 0.5){fResult = (1.0-fResult);}
		fResult*=2; // goes between 0 and 1 ??
		break;
	}
	return (fResult *pWave->f_Amplitude)+pWave->f_Offset;

}

/****************************
 * @brief WaveformGenerator_ComputeSignal_II
 * takes pwavetype and timestamp, returns interpolated y, follows sb's solution
 * @param pointer to _WAVEFORM_DESCRIPTOR, timestamp
 * @retval float signal level for given timestamp
 */

float WaveformGenerator_ComputeSignal_II(_WAVEFORM_DESCRIPTOR *pWave, uint64_t ull_Timestamp){

	float		fResult = 0.0;
	float 		fCalc;
	uint64_t 	ull_Calc;


	switch (pWave->eWavetype)
	{
	case eWT_Sine:
		fCalc = pWave->f_Amplitude/2;
		fResult = fCalc + (fCalc * sin (f_Interpolate_Over_Time(0, 0, SysTick_MicroSeconds_to_Counts(pWave->ull_Period_uS),2*M_PI, ull_Timestamp)));

		break;
	case eWT_Custom:
		//how far thru the waveform as a fraction
		fCalc = (float)ull_Timestamp / (float)SysTick_MicroSeconds_to_Counts(pWave->ull_Period_uS);

		//get closest val before timestamp
		uint16_t ul_NearestElementBefore = fCalc * (CustomWaveform.us_NumPoints - 1);

		//compute time per element
		float f_Time_Per_Element_uS = (float)pWave->ull_Period_uS/ (CustomWaveform.us_NumPoints - 1);

		//calc new timestamp ticks between elements.
		ull_Calc = ull_Timestamp - SysTick_MicroSeconds_to_Counts(ul_NearestElementBefore * f_Time_Per_Element_uS);

		//calc that as a fraction of ticks between elements.
		fCalc = (float)ull_Calc / (float) SysTick_MicroSeconds_to_Counts(f_Time_Per_Element_uS);

		//trap last element
		if (ul_NearestElementBefore < (CustomWaveform.us_NumPoints -1))
		{
			fResult = f_Interpolate_Over_Time(0,  (float) CustomWaveform.us_DataPoints[ul_NearestElementBefore], 1000, (float) CustomWaveform.us_DataPoints[ul_NearestElementBefore +1], fCalc *1000);
		}
		else
		{
			//last element value
			fResult = (CustomWaveform.us_DataPoints[ul_NearestElementBefore]);
		}

		fResult = (fResult / 10000.0) * pWave->f_Amplitude;

		break;

	case eWT_Sawtooth:
		fResult = f_Interpolate_Over_Time(0, 0, SysTick_MicroSeconds_to_Counts(pWave->ull_Period_uS), pWave->f_Amplitude, ull_Timestamp);

		break;
	case eWT_Square:
		ull_Calc = SysTick_MicroSeconds_to_Counts(pWave->ull_Period_uS/2);
		if (ull_Timestamp < ull_Calc)
		{fResult = pWave->f_Amplitude;}
		else {fResult = 0.0;}

		break;
	case eWT_Triangular:
		ull_Calc = SysTick_MicroSeconds_to_Counts(pWave->ull_Period_uS/2);
		if (ull_Timestamp < ull_Calc)
		{
			fResult = f_Interpolate_Over_Time(0, 0, ull_Calc, pWave->f_Amplitude, ull_Timestamp);
		}
		else
		{
			fResult = f_Interpolate_Over_Time(ull_Calc, pWave->f_Amplitude, SysTick_MicroSeconds_to_Counts(pWave->ull_Period_uS), 0,ull_Timestamp);
		}
		break;
	}
	return fResult + pWave->f_Offset;

}

/****************************
 * @brief WaveformGenerator_Clear_Custom_Data
 * clears custom waveform data ready for reloading
 * @param none
 * @retval none
 */

void WaveformGenerator_Clear_Custom_Data()
{

	// set customwaveform count to zero
	CustomWaveform.us_NumPoints = 0;
	// clear out dma data if currently in use.
	if ((CurrentWaveform.eWavetype == eWT_Custom) && (Software_Control(CurrentWaveform, NUM_DAC_Samples)))
	//if ((CurrentWaveform.eWavetype == eWT_Custom) && (CurrentWaveform.ull_Period_uS > (WaveformCallRate_Switch_Case(CurrentWaveform) * NUM_DAC_Samples)))
	{
		//data has to be processed for use with DMA
		CreateDMAPattern(); // all zeros in this instance;
	}
}

/****************************
 * @brief WaveformGenerator_Add_Custom_Data
 * adds custom data to memory ready for outputting
 * @param uint8_t * pointer to data, number of datapoints??
 * @retval uint8_t TRUE = success, otherwise FALSE
 */

uint8_t WaveformGenerator_Add_Custom_Data(uint16_t *p_Data, uint16_t us_NumData)
{
	uint8_t c_DataUpdated = FALSE;
	// safety check. within data bounds??
	if(us_NumData <= (MAX_CUSTOM_DATA_LENGTH - CustomWaveform.us_NumPoints))
	{
		// copy data across
		memcpy ((void* )&CustomWaveform.us_DataPoints[CustomWaveform.us_NumPoints], (void *) p_Data, us_NumData *2); //nb *2 memcpy cpoies in bytes, we are handling 16 bit data, ie 2 bytes per datapoint.
		CustomWaveform.us_NumPoints += us_NumData;
		c_DataUpdated = TRUE;
		//if ((CurrentWaveform.eWavetype == eWT_Custom) && (CurrentWaveform.ull_Period_uS > (WaveformCallRate_Switch_Case(CurrentWaveform) * NUM_DAC_Samples)))
		if ((CurrentWaveform.eWavetype == eWT_Custom) && (Software_Control(CurrentWaveform, NUM_DAC_Samples)))
		{
			//data has to be processed for use with DMA
			CreateDMAPattern(); // all zeros in this instance;
		}

	}
	// else will naturally return false.
	return c_DataUpdated;
}

/****************************
 * @brief WaveformGenerator_UpdateOutputs
 * called from main loop to update op.
 * nb, only works if freq < 200Hz, otherwise it is handled by dma
 *
 * @param none
 * @retval none
 */

void WaveformGenerator_UpdateOutputs ()
{

	static uint64_t ull_Timestamp;
	static uint64_t ull_Wavestamp;
	float fWaveSignal;
//	WaveformCallRate();
	SControl = (Software_Control(CurrentWaveform, NUM_DAC_Samples));
	if (Software_Control(CurrentWaveform, NUM_DAC_Samples))
	{

		ull_Timestamp = SysTick_Get_Timestamp();

		while (ull_Timestamp > (ull_Wavestamp + SysTick_MicroSeconds_to_Counts(CurrentWaveform.ull_Period_uS)))

		{
			ull_Wavestamp += SysTick_MicroSeconds_to_Counts(CurrentWaveform.ull_Period_uS);
		}


		if (whichWave)
		{
			//get signal level for now
			fWaveSignal = WaveformGenerator_ComputeSignal_II(&CurrentWaveform, ull_Timestamp - ull_Wavestamp);
		}

		else
		{
			//get signal level for now from sb compute signal
			fWaveSignal = WaveformGenerator_ComputeSignal(&CurrentWaveform, ull_Timestamp - ull_Wavestamp);

		}
		//set dac output

		DAC_Set_Output_x100((uint32_t)(fWaveSignal * 100));

				//set pwm output
		PWM_Set_Duty_x10((uint16_t)(fWaveSignal * 10));
	}
	else
	{
		//PWM must be switched off as freq too high
		PWM_Set_Duty_x10(0);
	}
}

/****************************
 * @brief WaveformGenerator_Get_Waveform
 * returns a copy of the current waveform
 *
 * @param none
 * @retval _WAVEFORM_DESCRIPTOR
 */

_WAVEFORM_DESCRIPTOR WaveformGenerator_Get_Waveform()
{

	return CurrentWaveform;
}


/****************************
 * @brief WaveformGenerator_Set_Waveform
 * configures current output to waveform provided
 *
 * @param _WAVEFORM_DESCRIPTOR
 * @retval uint8_t flag. success = 1, fail = 0..
 */

uint8_t WaveformGenerator_Set_Waveform(_WAVEFORM_DESCRIPTOR NewWave)
{
	uint8_t Success = 0;
	_WAVEFORM_DESCRIPTOR Rollback = CurrentWaveform;
	if (Software_Control(NewWave, NUM_DAC_Samples))
	{
		// wave still in sw mode
		//copy new waveform into our structure
		memcpy ((void*) &CurrentWaveform, (void*) &NewWave, sizeof(_WAVEFORM_DESCRIPTOR));
		Success = 1;
	}

	else
	{
		if (inside_Timer_Boundaries(NUM_DAC_Samples, NewWave.ull_Period_uS) == 1)
		{
			//copy new waveform into our structure
			memcpy ((void*) &CurrentWaveform, (void*) &NewWave, sizeof(_WAVEFORM_DESCRIPTOR));
			if(CreateDMAPattern()) //returns true if dac_init_dma_transfer configures correctly
				{
				Success = 1;
				}
			else {
				//rollback to last waveform.
				memcpy ((void*) &Rollback, (void*) &CurrentWaveform, sizeof(_WAVEFORM_DESCRIPTOR));

			}
		}
	}
	return Success;

}


/****************************
 * @brief SetNumDacSamples
 * return per success of setting NUM_DAC_Samples. nl
 * @param 16 bit num dac samps requested
 * @retval uint8_t flag. success 0 = fail , 1 = waveform set successfully..
 */

uint8_t SetNumDacSamples (uint16_t NumDacSamples){
	uint8_t Success = 0;

	uint16_t RollBack = NUM_DAC_Samples;

	_WAVEFORM_DESCRIPTOR Waveform = WaveformGenerator_Get_Waveform();
	NUM_DAC_Samples = NumDacSamples;
	if(WaveformGenerator_Set_Waveform(Waveform)!=0)
	{
		Success = 1;
	}
	else
	{
		NUM_DAC_Samples = RollBack;
	}
	return Success;
}


/****************************
 * @brief GetNumDacSamples
 * return NUM_DAC_Samples. nl
 * @param none
 * @retval 16bit value eNumDacSampleArraySize enum.
 */
uint16_t GetNumDacSamples(){

	return NUM_DAC_Samples;
}

/****************************
 * @brief WaveformCallRate
 * return per uSecond call rate of waveform value depending on waveform type. nl
 * @param none
 * @retval float Cycles_per_uS
 */


float WaveformCallRate()
{
	ull_WaveformGenerator_UpdateOutputs_Counter++;

	// 1 second = 1,000,000 uS

	if ((SysTick_Get_Timestamp() - ull_WaveformGenerator_UpdateOutputs_Timestamp) >= SysTick_MicroSeconds_to_Counts(1000000))
	{
		//1 sec passed. this is the counter value of interest.

		f_Wave_Call_Rate_uS = 1.0/(ull_WaveformGenerator_UpdateOutputs_Counter/1000000.0);
		ull_WaveformGenerator_UpdateOutputs_Counter = 0;
		ull_WaveformGenerator_UpdateOutputs_Timestamp = SysTick_Get_Timestamp();
	}
	return f_Wave_Call_Rate_uS;
}

/****************************
 * @brief Software_Control
 * return is the period >= call rate * num dac samples. if so sw control (returns 1). nl
 * @param   _WAVEFORM_DESCRIPTOR NewWave
 * 			uint16_t NUM_DAC_Samples
 * @retval uint8_t returns true(1) if Period >= (WaveformCallRate_Switch_Case(NewWave) * NUM_DAC_Samples) ie. sw control NOT dma.
 */

uint8_t Software_Control(_WAVEFORM_DESCRIPTOR NewWave, uint16_t NUM_DAC_Samples)
{
	return NewWave.ull_Period_uS >= (WaveformCallRate_Switch_Case(NewWave) * NUM_DAC_Samples);
}


/****************************
 * @brief WaveformCallRate_Switch_Case
 * return uS call rate of waveform value depending on waveform type. nl
 * @param none
 * @retval uint8_t uS call rate
 */


uint8_t WaveformCallRate_Switch_Case(_WAVEFORM_DESCRIPTOR Wave)
{
	uint8_t wcr;

	switch(Wave.eWavetype){

	case 0:
		wcr = 55;
		break;
	case 1:
		wcr = 19;
		break;

	case 2:
		wcr = 20;
		break;

	case 3:
		wcr = 16;
		break;
	case 4:
		wcr = 48; //value for custom???
		break;

	}
	return wcr;
}



/*End of file*/
