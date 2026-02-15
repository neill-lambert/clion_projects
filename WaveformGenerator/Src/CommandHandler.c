/****************************************************************************
 * File Name: 		CommandHandler.c										*
 * Overview:		external command handler functionality					*
 * Authors:			Neill Lambert											*
 ****************************************************************************
 * Further notes go here.													*
 * 																			*
 * 																			*
 ***************************************************************************/




/*Required header files*/
#include "stm32f429xx.h"
#include "stdio.h"
#include "string.h"
#include "ctype.h"
#include "stdlib.h"

#include "GlobalDefs.h"
#include "CommandHandler.h"
#include "USART.h"
#include "PWM.h"
#include "WaveformGenerator.h"


/***********************/
/*Local only definitions*/

#define UNKNOWN_COMMAND_RESPONSE	"Unknown Command?\r\n"
#define	COMMAND_ACTIONED_RESPONSE	"ACK\r\n"

#define	MALFORMED_COMMAND_RESPONSE	"CMD Error\r\n"
#define	COMMAND_NOT_IMPLEMENTED_YET	"NACK\r\n"
#define OUT_OF_BOUNDS				"Not Possible\r\n"

#define	COMMAND_RESPONSE_MAX_LENGTH	 128

/*Enumerations*/

/***********************/
/*Structure types*/
typedef struct
{
	const char *str_UniqueIdentifier;	//identify this command uniquely
	const char *str_HelpText;			//what to output as help for this command
	uint8_t 	c_ShowInHelp;			//flag whether this command should be included in help output
	void ( *func_ptr ) ( char * );		//func pointer to command handling function.



} _COMMAND_FORMAT;


/***********************/
/*Global variable references*/

/**************************************/
/* globally available variables*/

//pointer to current command, or null if no command running iteratively
static void (* fp_CurrentCommand)(char *) = NULL;
static char *p_CommandData = NULL;

//buffer for creating on the fly responses
static char CommandResponseBuffer[COMMAND_RESPONSE_MAX_LENGTH];

/***********************/
/*Local only function prototypes*/

void RunCommand(_RX_DATA RxData);

void cmd_SetType(char *pData);
void cmd_SetFreq(char *pData);
void cmd_SetPeriod(char *pData);
void cmd_SetAmp(char *pData);
void cmd_SetOff(char *pData);
void cmd_SetPWM(char *pData);
void cmd_SetNumPoints(char *pData);

void cmd_SetCust_Clear(char *pData);
void cmd_SetCust_Add(char *pData);
void cmd_SaveCust(char *pData);

void cmd_GetType(char *pData);
void cmd_GetFreq(char *pData);
void cmd_GetPeriod(char *pData);
void cmd_GetAmp(char *pData);
void cmd_GetOff(char *pData);
void cmd_GetPWM(char *pData);
void cmd_GetNumPoints();
void cmd_Help(char *pData);
void cmd_HandleUnknownCommands();



/**********************
 * Local only variable declarations*/

_COMMAND_FORMAT CommandTable [] =
{
		//specific set command handlers
		{"Set Type ",							"Set Type XYZ: set waveform (Sine, Sawtooth, Triangle, Square, Custom). \r\n", 				TRUE, 		cmd_SetType},
		{"Set Freq ",							"Set Freq: set output freq in hertz (float). \r\n", 										TRUE, 		cmd_SetFreq},
		{"Set Period ",							"Set Period: set output period in seconds (float). \r\n", 									TRUE, 		cmd_SetPeriod },
		{"Set Amp ",							"Set Amp: set output amplitude (float 0-100%). \r\n", 										TRUE, 		cmd_SetAmp },
		{"Set Offset ",							"Set Offs: set output offset (float 0-100%). \r\n", 										TRUE, 		cmd_SetOff },
		{"Set PWM ",							"Set PWM: set PWM output freq (not duty cycle). \r\n", 										TRUE, 		cmd_SetPWM },
		{"Set Num Points",						"Set Num Points: sets num of points of dma waveform. 10,100,1000,10000\r\n",				TRUE,		cmd_SetNumPoints},

		{"Set Cust Clear",						"Set Custom Clear: clear custom data ready for new. \r\n", 									TRUE, 		cmd_SetCust_Clear },
		{"Set Cust Add ",						"Set Custom Add: add custom data points, d1...dn, max 1000. \r\n ", 						TRUE, 		cmd_SetCust_Add },
		{"Save Cust",							"Save Custom: save current custom waveform to flash. \r\n ", 								TRUE, 		cmd_SaveCust },

		//specific get command handlers
		{"Get Type",							"Get Type: get waveform (sin, saw, triangle, sqr, custom). \r\n ", 							TRUE, 		cmd_GetType},
		{"Get Freq",							"Get Freq: get output freq in hertz (float). \r\n ", 										TRUE, 		cmd_GetFreq},
		{"Get Period",							"Get Period: get output period in seconds (float). \r\n ", 									TRUE, 		cmd_GetPeriod},
		{"Get Amp",								"Get Amp: get output amplitude (float 0-100%). \r\n ", 										TRUE, 		cmd_GetAmp},
		{"Get Offset",							"Get Offs: get output offset (float 0-100%). \r\n ", 										TRUE, 		cmd_GetOff},
		{"Get PWM",								"Get PWM: get PWM output freq (not duty cycle). \r\n ", 									TRUE, 		cmd_GetPWM},
		{"Get Num Points",						"Get Num Points: returns num of points of dma waveform. \r\n",								TRUE,		cmd_GetNumPoints},

		//general commands
		{"Help",						"Help: Provide help for all messages\r\n", 															TRUE, 		cmd_Help },

		//catch unknown commands handler - must be last in the list
		{"NotAKnownCommand",			" ", 																								FALSE, 		cmd_HandleUnknownCommands },


};

/***********************/

/****************************
 * @brief CommandHandler_Run
 * main entryb point for all external commands
 *
 * @param none
 * @retval none
 */

void CommandHandler_Run ( void )
{
	if (fp_CurrentCommand != NULL)
	{
		fp_CurrentCommand(p_CommandData);
	}
	else
	{
		//check for new command
		_RX_DATA RxData = USART_Fetch_Rx();
		if (RxData.s_Datalen > 0)
		{
			RunCommand(RxData);
		}

	}
}

/****************************
 * @brief RunCommand
 * finds and rund required command
 *
 * @param _RX_DATA - struct contains rx command details
 * @retval none
 */

void RunCommand(_RX_DATA RxData)
{
	_COMMAND_FORMAT *pCommand;
	uint16_t s_Strlen;
	uint8_t c_CommandCalled = FALSE;
	for (int i = 0; i < sizeof(CommandTable)/sizeof(_COMMAND_FORMAT); i++)
	{
		//get a pointer to the specific command -  quicker than indexing into table
		pCommand  = &CommandTable[i];

		//check length of unique identifirer
		s_Strlen = strlen(pCommand->str_UniqueIdentifier);

		//check for a match
		if (strncmp (pCommand->str_UniqueIdentifier, RxData.pData, s_Strlen) == 0)
		{
			//command found
			//save to file scope pointer
			fp_CurrentCommand = pCommand->func_ptr;
			c_CommandCalled = TRUE;
			//save the data pointer
			p_CommandData = RxData.pData;

			//call command handler
			fp_CurrentCommand(p_CommandData);
		}
	}
	//if no command called, then run catch all.
	if (c_CommandCalled == FALSE)
	{
		fp_CurrentCommand = cmd_HandleUnknownCommands;
		fp_CurrentCommand(p_CommandData);

	}

}

/****************************
 * @brief CommandFinished
 * helper to wrap up once command is executed
 * static inline means will be compiled in line.
 * ie avoids the overhead of another function being called
 *
 * @param _none
 * @retval none
 */

static inline void CommandFinished()
{
	// declares rx command as dealt with to USART handler
	USART1_Clear_Rx();
	// set local function pointer to NULL so cammand handler not called again.
	fp_CurrentCommand = NULL;
}

/****************************
 * @brief FindNumberInString
 * helper rtns pointer to 1st number in string
 * @param * char (must be NULL terminated)
 * @retval * char
 */

char * FindNumberInString (char *Str)
{
	char *p_Num = NULL;
	for (int i = 0; i < strlen(Str); i++)
	{
		if (isdigit((int)Str[i]))
		{
			p_Num = &Str[i];
			break;
		}
	}
	return p_Num;
}


/****************************
 * @brief FindCommaInString
 * helper rtns pointer to 1st comma in string
 * @param * char (must be NULL terminated)
 * @retval * char
 */

char * FindCommaInString (char *Str)
{
	char *p_Com = NULL;
	for (int i = 0; i < strlen(Str); i++)
	{
		if (Str[i] == ',')
		{
			p_Com = &Str[i];
			break;
		}
	}
	return p_Com;
}

/****************************
 * @brief cmd_SetType
 * specific command handler
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_SetType(char *pData){
	uint8_t c_CommandActioned = FALSE;
	_WAVEFORM_DESCRIPTOR Waveform = WaveformGenerator_Get_Waveform();
	// extract the type required from the string. nb: 'Set Type XYZ', thus XYZ starts at index 9.
	if (strncmp(&pData[9], "Sine", 4) == 0)
	{
		//sine wave requested
		Waveform.eWavetype = eWT_Sine;
		c_CommandActioned = TRUE;
	}

	if (strncmp(&pData[9], "Triangle", 4) == 0)
	{
		//sine wave requested
		Waveform.eWavetype = eWT_Triangular;
		c_CommandActioned = TRUE;
	}

	if (strncmp(&pData[9], "Sawtooth", 4) == 0)
	{
		//sine wave requested
		Waveform.eWavetype = eWT_Sawtooth;
		c_CommandActioned = TRUE;
	}

	if (strncmp(&pData[9], "Square", 4) == 0)
	{
		//sine wave requested
		Waveform.eWavetype = eWT_Square;
		c_CommandActioned = TRUE;
	}

	if (strncmp(&pData[9], "Custom", 4) == 0)
	{
		//sine wave requested
		Waveform.eWavetype = eWT_Custom;
		c_CommandActioned = TRUE;
	}

	if (c_CommandActioned)
	{
		//command processed ok
		WaveformGenerator_Set_Waveform(Waveform);
		USART_Request_Tx((char*) COMMAND_ACTIONED_RESPONSE, strlen (COMMAND_ACTIONED_RESPONSE));
	}
	else
	{
		USART_Request_Tx((char*) MALFORMED_COMMAND_RESPONSE, strlen (MALFORMED_COMMAND_RESPONSE));

	}
	CommandFinished();

}

/****************************
 * @brief cmd_SetFreq
 * specific command handler
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_SetFreq(char *pData)
{
	char *p_Num = FindNumberInString(pData);

	if (p_Num != NULL)
	{

		_WAVEFORM_DESCRIPTOR Waveform = WaveformGenerator_Get_Waveform();

		Waveform.ull_Period_uS = (uint64_t) ((1.0/atof(p_Num))*1000000); // 1/f period. so say 100hz input value = 10000uS.

		uint8_t Success = WaveformGenerator_Set_Waveform(Waveform); //true if cdma true

		if	(Success == 0)
		{
			// cdmap used but fails (out of bounds)
			USART_Request_Tx((char*) OUT_OF_BOUNDS, strlen (OUT_OF_BOUNDS));

		}

		else
		{
			//provide ack for waveform construction
			USART_Request_Tx((char*) COMMAND_ACTIONED_RESPONSE, strlen (COMMAND_ACTIONED_RESPONSE)); // sw generated waveform ack
		}

	}
	CommandFinished();

}

/****************************
 * @brief cmd_SetPeriod
 * specific command handler
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_SetPeriod(char *pData){

	char * p_Num = FindNumberInString(pData);

	if (p_Num != NULL)
	{
		//then process number
		_WAVEFORM_DESCRIPTOR Waveform = WaveformGenerator_Get_Waveform();
		//transform number from hz value input to ???
		Waveform.ull_Period_uS = (uint64_t) (atof(p_Num)*1000000); // convert S to uS.
		WaveformGenerator_Set_Waveform(Waveform);

		//provide ack
		USART_Request_Tx((char*) COMMAND_ACTIONED_RESPONSE, strlen (COMMAND_ACTIONED_RESPONSE));
	}
	else
	{
		USART_Request_Tx((char*) MALFORMED_COMMAND_RESPONSE, strlen (MALFORMED_COMMAND_RESPONSE));

	}

		CommandFinished();
}

/****************************
 * @brief cmd_SetAmp
 * specific command handler
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_SetAmp(char *pData){

	char * p_Num = FindNumberInString(pData);

	if (p_Num != NULL)
	{
		float Num = atof(p_Num);
			if (Num >= 0.0 && Num <= 100.0)
			{
				//then process number
				_WAVEFORM_DESCRIPTOR Waveform = WaveformGenerator_Get_Waveform();

				Waveform.f_Offset = Num; // 0-100%,
				if(WaveformGenerator_Set_Waveform(Waveform))
				{
					//provide ack
					USART_Request_Tx((char*) COMMAND_ACTIONED_RESPONSE, strlen (COMMAND_ACTIONED_RESPONSE));
				}
			}
	}
	else
	{
		USART_Request_Tx((char*) MALFORMED_COMMAND_RESPONSE, strlen (MALFORMED_COMMAND_RESPONSE));

	}

		CommandFinished();
}

/****************************
 * @brief cmd_SetOff
 * specific command handler
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_SetOff(char *pData)
{
	char * p_Num = FindNumberInString(pData);

	if (p_Num != NULL)
	{
		float Num = atof(p_Num);
		if (Num >= 0.0 && Num <= 100.0)
		{
			//then process number
			_WAVEFORM_DESCRIPTOR Waveform = WaveformGenerator_Get_Waveform();
			//transform number from hz value input to ???
			Waveform.f_Offset = Num; // 0-100%,
			if(WaveformGenerator_Set_Waveform(Waveform))
				{
					//provide ack
					USART_Request_Tx((char*) COMMAND_ACTIONED_RESPONSE, strlen (COMMAND_ACTIONED_RESPONSE));
				}
		}
	}
	else
	{
		USART_Request_Tx((char*) MALFORMED_COMMAND_RESPONSE, strlen (MALFORMED_COMMAND_RESPONSE));

	}

		CommandFinished();
}

/****************************
 * @brief cmd_SetOff
 * specific command handler
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_SetPWM(char *pData){

	char * p_Num = FindNumberInString(pData);

	if (p_Num != NULL)
	{
		//then process number
		PWM_Init(atoi(p_Num));

		//provide ack
		USART_Request_Tx((char*) COMMAND_ACTIONED_RESPONSE, strlen (COMMAND_ACTIONED_RESPONSE));
	}
	else
	{
		USART_Request_Tx((char*) MALFORMED_COMMAND_RESPONSE, strlen (MALFORMED_COMMAND_RESPONSE));

	}

		CommandFinished();
}

/****************************
 * @brief cmd_SetNum
 * specific command handler sets num dma points waveform will use.
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_SetNumPoints(char *pData){

	char * p_Num = FindNumberInString(pData);

	if ((p_Num) != NULL)

		{
			int numPoints = (atoi(p_Num));
			if (numPoints >= 10 && numPoints <= MAX_CUSTOM_DATA_LENGTH)
			{
				if (SetNumDacSamples(numPoints))
					USART_Request_Tx((char*) COMMAND_ACTIONED_RESPONSE, strlen (COMMAND_ACTIONED_RESPONSE));

				else
					USART_Request_Tx((char*) MALFORMED_COMMAND_RESPONSE, strlen (MALFORMED_COMMAND_RESPONSE));
			}
			else
			{
				USART_Request_Tx((char*) OUT_OF_BOUNDS, strlen (OUT_OF_BOUNDS));
			}

		}

		CommandFinished();
}


/****************************
 * @brief cmd_SetCust_Clear
 * specific command handler - clear waveform
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_SetCust_Clear(char *pData){

	//clear custom data
	WaveformGenerator_Clear_Custom_Data();

	//ack
	USART_Request_Tx((char*) COMMAND_ACTIONED_RESPONSE, strlen (COMMAND_ACTIONED_RESPONSE));

	CommandFinished();

}

/****************************
 * @brief cmd_SetCust_Add
 * specific command handler - add data points to current waveform
 *
 * nb this function is iterative, needs to be called until all data points added.
 * then commandfinished called.
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */

#define CUST_ADD__INDEX_OF_START_OF_DATA			12	//
#define CUST_ADD__POINTS_TO_PROCESS_PER_PASS		10	//avoids hogging main loop

//states
#define CUST_ADD__START								0
#define CUST_ADD__PROCESSING						1

void cmd_SetCust_Add(char *pData){

	static uint8_t uc_Complex_Command_State; //state machine
	static char * p_RxDataPtr; // pointer to current index in data
	static uint16_t us_NumPointsAdded; //counter for num points added.
	uint16_t DataPoints[CUST_ADD__POINTS_TO_PROCESS_PER_PASS]; // data points array per pass

	switch (uc_Complex_Command_State)

	{

	case CUST_ADD__START:
		//init to process the command
		p_RxDataPtr = FindNumberInString(&pData[CUST_ADD__INDEX_OF_START_OF_DATA]);

		// at least 1 data point found??
		if (p_RxDataPtr != NULL)
		{
			//init to process datapoints
			us_NumPointsAdded = 0;

			//set processing state
			uc_Complex_Command_State = CUST_ADD__PROCESSING;

			//recurse to start adding data
			cmd_SetCust_Add(pData);
		}
		else
		{
			USART_Request_Tx((char*) MALFORMED_COMMAND_RESPONSE, strlen (MALFORMED_COMMAND_RESPONSE));

			//reset state machine for another go at this command
			CommandFinished();
		}

	case CUST_ADD__PROCESSING:
	{
		//nb: parentheses here allow for local vars within this state
		//process up to 10 data points
		uint8_t uc_PointIndex = 0;

		//loop processing data points until limit exceeded ot no data left

		while((uc_PointIndex < CUST_ADD__POINTS_TO_PROCESS_PER_PASS) && (p_RxDataPtr != NULL))
		{
			//find number in data
			p_RxDataPtr = FindNumberInString(p_RxDataPtr);

			//check for end of string
			if (p_RxDataPtr != NULL)
			{
				//process next datapoints
				DataPoints[uc_PointIndex++] = atoi(p_RxDataPtr);
				us_NumPointsAdded++;

				p_RxDataPtr = FindCommaInString(p_RxDataPtr);

				//if not NULL there should be more data, thus...
				if (p_RxDataPtr != NULL)
				{
					p_RxDataPtr ++;
				}
			}

		}

		//any data processed above passed to waveform generator?
		if (uc_PointIndex > 0)
		{
			//add data rx to data set, check all ok
			if(WaveformGenerator_Add_Custom_Data(DataPoints, uc_PointIndex)== FALSE)
			{
				//unable to add data
				// setting p_RxDataPtr = NULL && us_NumPointsAdded = 0 will cause malformed expression
				p_RxDataPtr = NULL;
				us_NumPointsAdded = 0;
			}
		}
		// check for end of command string
		if (p_RxDataPtr == NULL)
		{
			if (us_NumPointsAdded > 0)
			{
				USART_Request_Tx((char*) COMMAND_ACTIONED_RESPONSE, strlen (COMMAND_ACTIONED_RESPONSE));
			}
			else
			{
				USART_Request_Tx((char*) MALFORMED_COMMAND_RESPONSE, strlen (MALFORMED_COMMAND_RESPONSE));
			}
			//reset state machine for another go at this command
			CommandFinished();
			uc_Complex_Command_State = CUST_ADD__START;
		}
		//else come back here, process more data

	 } // case CUST_ADD__PROCESSING

	 break;
	} //outside switch case

}

/****************************
 * @brief cmd_SaveCust
 * specific command handler - save data points from current waveform to flash

 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_SaveCust(char *pData){
	//just ack for now. implement later
	USART_Request_Tx((char*) COMMAND_NOT_IMPLEMENTED_YET, strlen (COMMAND_NOT_IMPLEMENTED_YET));
	CommandFinished();
}

/****************************
 * @brief cmd_GetType
 * specific command handler
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_GetType(char *pData){
	//respond with current wavetype
	_WAVEFORM_DESCRIPTOR Waveform = WaveformGenerator_Get_Waveform();
	switch (Waveform.eWavetype)
	{
	case eWT_Sine:
		sprintf(CommandResponseBuffer, "Sine\r\n");
		break;

	case eWT_Sawtooth:
			sprintf(CommandResponseBuffer, "Sawtooth\r\n");
			break;

	case eWT_Square:
			sprintf(CommandResponseBuffer, "Square\r\n");
			break;

	case eWT_Triangular:
			sprintf(CommandResponseBuffer, "Triangle\r\n");
			break;

	case eWT_Custom:
			sprintf(CommandResponseBuffer, "Custom\r\n");
			break;
	}
	USART_Request_Tx(CommandResponseBuffer, strlen(CommandResponseBuffer));
	CommandFinished();
}

/****************************
 * @brief cmd_GetFreq
 * specific command handler
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_GetFreq(char *pData){
	//respond with current wavetype
	_WAVEFORM_DESCRIPTOR Waveform = WaveformGenerator_Get_Waveform();

	sprintf(CommandResponseBuffer, "%lf\r\n", (1.0/((float)Waveform.ull_Period_uS / 1000000.0)));

//	sprintf(CommandResponseBuffer, (itoa(Waveform.ull_Period_uS, CommandResponseBuffer, 10))); //not sure about this??

	USART_Request_Tx(CommandResponseBuffer, strlen(CommandResponseBuffer));
	CommandFinished();
}

/****************************
 * @brief cmd_GetPeriod
 * specific command handler
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_GetPeriod(char *pData){
	//respond with current wavetype
	_WAVEFORM_DESCRIPTOR Waveform = WaveformGenerator_Get_Waveform();

	sprintf(CommandResponseBuffer, "%lf\r\n", (float)Waveform.ull_Period_uS / 1000000.0);

	USART_Request_Tx(CommandResponseBuffer, strlen(CommandResponseBuffer));
	CommandFinished();
}

/****************************
 * @brief cmd_GetAmp
 * specific command handler
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_GetAmp(char *pData){
	//respond with current wavetype
	_WAVEFORM_DESCRIPTOR Waveform = WaveformGenerator_Get_Waveform();

	sprintf(CommandResponseBuffer, "%lf\r\n", Waveform.f_Amplitude);

	USART_Request_Tx(CommandResponseBuffer, strlen(CommandResponseBuffer));
	CommandFinished();
}

/****************************
 * @brief cmd_GetOff
 * specific command handler
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_GetOff(char *pData){
	//respond with current wavetype
	_WAVEFORM_DESCRIPTOR Waveform = WaveformGenerator_Get_Waveform();

	sprintf(CommandResponseBuffer, "%lf\r\n", Waveform.f_Offset);

	USART_Request_Tx(CommandResponseBuffer, strlen(CommandResponseBuffer));
	CommandFinished();
}

/****************************
 * @brief cmd_GetPWM
 * specific command handler
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_GetPWM(char *pData){

	// get pwm base freq
	sprintf(CommandResponseBuffer, "%lu\r\n", PWMGetBaseFrequency());

	USART_Request_Tx(CommandResponseBuffer, strlen(CommandResponseBuffer));
	CommandFinished();
}

/****************************
 * @brief cmd_GetNumPoints
 * specific command handler gets num dma points waveform will use.
 *
 * @param none
 * @retval uint16_t number of dma points used in waveform. (NUM_DAC_Samples, from waveform generator.c))
 */
void cmd_GetNumPoints(){

	sprintf(CommandResponseBuffer, "%d \r\n", GetNumDacSamples());
	USART_Request_Tx(CommandResponseBuffer, strlen(CommandResponseBuffer));
	CommandFinished();
}
/****************************
 * @brief cmd_GetHelp
 * specific command handler
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_Help(char *pData){

	static uint16_t CommandIndex;

	//tx another command detail/ help text??
	if (CommandIndex < (sizeof (CommandTable) / sizeof (_COMMAND_FORMAT)))
	{
		//can we tx next detail?
		const char * p_Str = CommandTable[CommandIndex].str_HelpText;
		if (USART_Request_Tx ((char *)p_Str, strlen(p_Str)))
		{
			//tx underway... set up next
			do
			{
				CommandIndex++;

				if (CommandIndex > sizeof (CommandTable)/ sizeof (_COMMAND_FORMAT))
				{
					// all commands exhausted
					CommandIndex = 0;
					CommandFinished();
				}
			}while (CommandTable[CommandIndex].c_ShowInHelp == FALSE);
		}
		//else loop thru again
	}
	else
	{
		CommandIndex = 0;
		CommandFinished();
	}
}

/****************************
 * @brief cmd_HandleUnknownCommands
 * specific command handler
 *
 * @param *pData pointer to command message (after unique identifier)
 * @retval none
 */
void cmd_HandleUnknownCommands(){

	USART_Request_Tx((char *) UNKNOWN_COMMAND_RESPONSE, strlen(UNKNOWN_COMMAND_RESPONSE));
	CommandFinished();
}


/*End of file*/

