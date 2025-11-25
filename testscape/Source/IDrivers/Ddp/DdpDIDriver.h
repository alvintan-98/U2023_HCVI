
/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//-----------------------------------------------------------------------------
// Ddp primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

#ifndef DDP_DIDRIVER_H
#define DDP_DIDRIVER_H
#include "DdpIDriver.h"

#define MAX_DPC_BOARD_STATUS 16 //number of dpc board properties

	typedef struct {
		char name[16];
		char value[16];
	} PinCode;

	typedef struct {
		char name [64];
	} BoardCode;

	typedef PinCode PinStatus[256];
	typedef BoardCode BoardStatus[MAX_DPC_BOARDS+1][MAX_DPC_BOARD_STATUS];

	C_DRIVER_API IDRIVERS_API  STISTATUS DdpBoardInit (UINT slot);

#ifdef __cplusplus
	C_DRIVER_API IDRIVERS_API  STISTATUS DdpPrintHRAMDump(const char * chanMap,  const int offset, const int count, char * in = NULL, char ** out = NULL, int b_size = -1);
#endif //__cplusplus
	

#ifdef __cplusplus
#endif //__cplusplus




	
	


// History RAM

#ifdef __cplusplus
	  C_DRIVER_API IDRIVERS_API  STISTATUS DdpGetHRAMSetup ( DDP_HRAM_STORAGE_MODE *storageMode, DDP_HRAM_DATA_MODE *dataMode,
		  DDP_HRAM_STORE_TYPE   *storeType,BOOL *rollover, int *count, int *fcount);
#endif //__cplusplus




                     
    C_DRIVER_API IDRIVERS_API  unsigned int DdpHRAMNumberFailures( void );
    
	C_DRIVER_API IDRIVERS_API  const int DdpHRAMCounter( void );
    
	C_DRIVER_API IDRIVERS_API  const int DdpHRAMReadSeqData( DDP_HRAM_RECORD *hramRecord, const int offset, const int count);

    C_DRIVER_API IDRIVERS_API  const int DdpHRAMReadPinData( const char *chanMap, unsigned short data[], const int offset,
																			const int count);

//    C_DRIVER_API IDRIVERS_API  const int  DdpChanMapToPinList (const char *channelMap);
	

//    C_DRIVER_API IDRIVERS_API  const int  DdpChanMapToDpcList (const char *chanMap);
    
//	C_DRIVER_API IDRIVERS_API  const int  DdpChanMapToPinMask (const char *chanMap);
	

	C_DRIVER_API IDRIVERS_API  const int DdpGetPatternLocation (const int SVMAddress, const int LVMAddress,
														char *vecLabel, int *vecOffset);




	C_DRIVER_API IDRIVERS_API  STISTATUS DdpHRAM (int location, int *vecOffset, int *cycleCount, const char *chanMap, BOOL data[]);
	


#endif //DDP_AIDRIVER_H

