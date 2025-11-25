
/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef DDP_AIDRIVER_H
#define DDP_AIDRIVER_H

#include "DdpIDriver.h"

	C_DRIVER_API IDRIVERS_API  STISTATUS DdpInit (DDP_BOARD_TYPE board);
	C_DRIVER_API IDRIVERS_API  STISTATUS DdpInitCages();
	C_DRIVER_API IDRIVERS_API  STISTATUS DdpInitFromSharedMemory( void );
	C_DRIVER_API IDRIVERS_API  void DdpUnMap( const BOOL reMap);
	C_DRIVER_API IDRIVERS_API  void DdpCleanPatternList( void );
	C_DRIVER_API IDRIVERS_API  STISTATUS DdpEnableSite(const short siteNum );
	C_DRIVER_API IDRIVERS_API  STISTATUS DdpDisableSite( const short siteNum );

	C_DRIVER_API IDRIVERS_API  STISTATUS DdpGetDefaultPin ( const short pinNum, short * slotNum, short * chanNum );
	C_DRIVER_API IDRIVERS_API  STISTATUS DdpGetDefaultUnit ( short * pinNum, const short slotNum );



	C_DRIVER_API IDRIVERS_API  STISTATUS DdpGetNSiteUnitMap( short * site, const short slotNumber, short * unitNumber );

	C_DRIVER_API IDRIVERS_API  STISTATUS DdpMapMultiPinCard( const short site, const short unitNum, const short slotNum, BOOL checkSite );




/*
	C_DRIVER_API IDRIVERS_API  STISTATUS DdpMapTset( const char *TsetName, const short actTset );

	C_DRIVER_API IDRIVERS_API  STISTATUS DdpMapTset( const char *TsetName, const short actTset,  const short site );
*/

	C_DRIVER_API IDRIVERS_API  STISTATUS DdpMapMultiDUTPin(const short site, const short pin, const short slotNumber,
								const short chanNumber, BOOL shared = FALSE);

    C_DRIVER_API IDRIVERS_API  STISTATUS DdpDutNSitePin(short * site, const short slotNumber, const short chanNumber, short * pinNumber, BOOL shared = FALSE);


// clocks programming

	C_DRIVER_API IDRIVERS_API  STISTATUS DdpMasterClock( const DDP_MASTER_CLOCK_SRC src, const double frequency );




    C_DRIVER_API IDRIVERS_API  STISTATUS DdpC0Clock( const unsigned short TsetNum, const int divisor );





// Timing Set Programming





// HVDP Settings

	C_DRIVER_API IDRIVERS_API  STISTATUS DdpSetHVDP (const char * ChanMap, BOOL value);

//Clock settings


// KeepAlive mode Programming



// Pin Relay Control





// PMU Support




    C_DRIVER_API IDRIVERS_API  STISTATUS DdpPMUMeasureM(const char * chanMap, double results[], const BOOL  );

// TMU Usage


	





// Pattern Management

	C_DRIVER_API IDRIVERS_API  STISTATUS DdpPatternCurrent( const char * patternName );

	C_DRIVER_API IDRIVERS_API  STISTATUS DdpPatternDump( const char * patternName, const char * fileName, const int flags	);


	C_DRIVER_API IDRIVERS_API  const BOOL DdpBurstInProgress(unsigned short *status);

// Failure Detection








// pattern synchronization

	//C_DRIVER_API IDRIVERS_API  STISTATUS DdpClearCPUFlag ( const DDP_CPU_FLAG flag );

// Send RAM Control




//	C_DRIVER_API IDRIVERS_API  STISTATUS DdpSendSetChanMap ( const char *waveName, const char * chanMap);

//	C_DRIVER_API IDRIVERS_API  STISTATUS DdpSendGetChanMap ( const char *waveName, char * chanMap);

	





// Acquire RAM Control









	// Async RAM Control









	
	// Monitoring and Debugging




	//cage selection



#ifdef __cplusplus
    C_DRIVER_API IDRIVERS_API  const int DdpDumpMsg ( MsgList *ml);

#endif

	//Sync Bus Control







	C_DRIVER_API IDRIVERS_API  BOOL DdpIsDsq(BOOL checkCage = TRUE, BOOL checkSite = TRUE, BOOL checkDdp = TRUE);
	C_DRIVER_API IDRIVERS_API  BOOL DdpIsDsqPresent();

	//DPC2
	C_DRIVER_API IDRIVERS_API  BOOL DdpIsDPC2();

	C_DRIVER_API IDRIVERS_API  STISTATUS DdpGetDCLClampHi (char * chanMap, double *value);
	C_DRIVER_API IDRIVERS_API  STISTATUS DdpGetDCLClampLo (char * chanMap, double *value);



#ifdef __cplusplus
	C_DRIVER_API IDRIVERS_API  BOOL ddpIsPinHVDP(const char * chanMap, DpcSys * dpc, short chanNum);
#endif

#endif //DDP_AIDRIVER_H
