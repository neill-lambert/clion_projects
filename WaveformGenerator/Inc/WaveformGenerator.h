/****************************************************************************
 * File Name: 		WaveformGenerator.h										*
 * Overview:		Waveform Generator functions						*
 * Authors:			Neill Lambert											*
 ****************************************************************************
 * Further notes go here.													*
 * 																			*
 * 																			*
 ***************************************************************************/
#ifndef WAVEFORMGENERATOR_H_
#define WAVEFORMGENERATOR_H_


/**************************************/
/* definitions required by this module*/

/**************************************/
/* enumerations required by this module*/
typedef enum {
	eWT_Sine,
	eWT_Sawtooth,
	eWT_Triangular,
	eWT_Square,
	eWT_Custom, //not implemented yet
}	eWaveformType;


typedef enum eNumDacSampleArraySize{
	eDac10 = 0,
	eDac100,
	eDac1k,
	eDac10k,
	eDacNotAllowed,

} eNumDacSampleArraySize;

/**************************************/
/* types used by this module */
typedef struct{
	eWaveformType 	eWavetype;
	uint64_t		ull_Period_uS;
	float			f_Amplitude;
	float			f_Offset;
}_WAVEFORM_DESCRIPTOR;
/**************************************/
/* externally available variables*/

/**************************************/
/* externally available functions*/
float WaveformGenerator_ComputeSignal(_WAVEFORM_DESCRIPTOR *pWave, uint64_t ull_Timestamp);
float WaveformGenerator_ComputeSignal_II(_WAVEFORM_DESCRIPTOR *pWave, uint64_t ull_Timestamp);
void WaveformGenerator_UpdateOutputs();

_WAVEFORM_DESCRIPTOR WaveformGenerator_Get_Waveform();
uint8_t WaveformGenerator_Set_Waveform(_WAVEFORM_DESCRIPTOR NewWave);

uint8_t WaveformGenerator_Add_Custom_Data(uint16_t * p_Data, uint16_t NumData);
void WaveformGenerator_Clear_Custom_Data();

uint8_t SetNumDacSamples (uint16_t);
uint16_t GetNumDacSamples();

uint8_t WaveformCallRate_Switch_Case(_WAVEFORM_DESCRIPTOR Wave);
uint8_t Software_Control(_WAVEFORM_DESCRIPTOR NewWave, uint16_t NUM_DAC_Samples);
float WaveformCallRate();


#endif /* WAVEFORMGENERATOR_H_ */
