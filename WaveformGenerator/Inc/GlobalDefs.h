/****************************************************************************
 * File Name: 		GlobalDefs.h											*
 * Overview:		globaldefinitions										*
 * Authors:			Neill Lambert											*
 ****************************************************************************
 * Further notes go here.													*
 * 																			*
 * 																			*
 ***************************************************************************/
#ifndef GLOBALDEFS_H
#define GLOBALDEFS_H

/**************************************/
/* global definitions */
#define SYS_CLOCK_FREQ					72000000

#define	NUM_DMA_DATA_POINTS				300

//custom waveform definitions
#define MAX_CUSTOM_DATA_LENGTH			10000		//max # 16bit values in custom waveform data this feeds RX_BUFF_SIZE (usart rx of data)
#define MAX_FREQ_MANUALLY_OUTPUTTED_uS	5000		//5ms/200hz max freq for manually op via main loop



#ifndef FALSE
#define FALSE							0
#endif

#ifndef TRUE
#define TRUE	!FALSE
#endif
/**************************************/
/* global types */



/**************************************/
/* globally available functions*/


#endif
