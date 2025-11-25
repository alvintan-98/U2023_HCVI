#ifndef DDP_ASSERT_H
#define DDP_ASSERT_H

#ifdef _AFXDLL
#else
#ifdef _QT
#else
#endif //_QT
#endif //_AFXDLL

#define WAVELIB		"Waveform"
#define SNMLIB		"Symbolic Name Manager"
#define PMMLIB		"Pattern Memory Manager"
#define DPCLIB		"Pin Card Interface"
#define DDPLIB		"Dynamic Digital Library"

//////////////////////////////////////////////////
// Ddp Error Codes
/////////////////////////////////////////////////

typedef enum {
	DDP_SUCCESS = 0,							//0
	DDP_ERROR,									//1
	DDP_WARNING,								//2
	DDP_ERROR_SITE_NUMBER,						//3
	DDP_ERROR_UNIT_NUMBER,						//4
	DDP_ERROR_SLOT_NUMBER,						//5
	DDP_ERROR_PIN_NUMBER,						//6
	DDP_ERROR_CHANNEL_NUMBER,					//7
	DDP_ERROR_TSET_NAME,						//8
	DDP_ERROR_CHANNEL_MAP_NAME,					//9
	DDP_ERROR_PATTERN_NOT_LOADED,				//10
	DDP_ERROR_PATTERN_RUNNING,					//11
	DDP_ERROR_PATTERN_NAME,						//12
	DDP_ERROR_FILE_NAME,						//13
	DDP_ERROR_LABEL_NAME,						//14
	DDP_ERROR_VECTOR_ID,						//15
	DDP_ERROR_FILE_ACCESS,						//16
	DDP_ERROR_SVM_ALLOC,						//17
	DDP_ERROR_LVM_ALLOC,						//18
	DDP_ERROR_SRAM_ALLOC,						//19
	DDP_ERROR_RRAM_ALLOC,						//20
	DDP_ERROR_NUMARG,							//21
	DDP_ERROR_WAVEFORM_IO,						//22
	DDP_ERROR_WAVEFORM_PARAM,					//23
	DDP_ERROR_WAVEFORM_ALREADY_DEFINED,			//24
	DDP_ERROR_WAVEFORM_NOT_DEFINED,				//25
	DDP_ERROR_WAVEFORM_INVALID_MODE,			//26
	DDP_ERROR_WAVEFORM_ALLOCATION_FAILED,		//27
	DDP_ERROR_WAVEFORM_BLOCK_OUT_OF_RANGE,		//28
	DDP_ERROR_WAVEFORM_INVALID_TRIGGER,			//29
	DDP_ERROR_WAVEFORM_ACQUIRE_IN_PROGRESS,		//30
	DDP_ERROR_BREAK_NOT_REACHED,				//31
	DDP_ERROR_DUMP_MEMORY_ALLOCATION_FAILED,	//32
	DDP_ERROR_ARAM_ALLOC,						//33
	DDP_ERROR_BOARD_NOT_FOUND,					//34
	DDP_ERROR_HRAM_INVALID_MODE,                //35
	DDP_ERROR_HRAM_ROLL_OVER,					//36
	DDP_ERROR_NO_SEQUENCER,						//37
	DDP_ERROR_SITE_CONFLICT,					//38
	DDP_ERROR_ALREADY_MAPPED,					//39
	DDP_ERROR_CAGE_NUMBER,						//40
	DDP_ERROR_DPC_COMPLIANCE					//41
} DdpErrorCode;

//if you add new errorCode don't forget to add string into table in DdpDIDriver.cpp -> Ddp::GetErrorMessage

#ifdef WIN32
#define DDPASSERT(cond,message,library) \
	if (!(cond)) { char assertionbuffer[30]; \
		MessageBox ( NULL, CString ( (message) ) + CString ( "\nFile: ") + \
						   CString (__FILE__) + CString ("; Line: ") + CString (itoa(__LINE__,assertionbuffer,10)) + \
						   CString ("\nDate released: ") + CString (__TIMESTAMP__), \
						   CString ( (library) ) + CString ( " Library Exception" ), MB_OK ); \
		raise (SIGILL); }

#else
#define DDPASSERT(cond,message,library)	if (!(cond)) { printf("-->>Allocation failure!<<-- \n"); raise (SIGILL);}
#endif


#endif //DDP_ASSERT_H

