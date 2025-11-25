/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Ddp api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#ifndef Ddp_H
#define Ddp_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "DdpAIDriver.h"
#include "DdpDIDriver.h"
#include "DdpLIDriver.h"
#include "DdpVCDExport.h"

#define DDWAVE DdpPrintVCDWaveforms(1024,1,NULL,1,NULL);

class StiTestHeadBoard;
class StiMessageList;
class IDRIVERS_API StiDdp : public StiIDriver
{
    public:

	StiDdp();
	~StiDdp();

#ifdef PINMAP_IAPI 

	STISTATUS ReadFailCounter ( const char *chanMap, MultiSiteArrayULong chanCounter );

#endif

// virtual object mapping functions
	void SetCageCenter (int val);
//	void DefaultMap();
	void UnMap( const BOOL reMap = true );

	STISTATUS InitCages ();
	STISTATUS InitHVDP( int SlotNum );
//	STISTATUS ClearSharedMemory();
	STISTATUS InitFromSharedMemory();
//	STISTATUS ConnectToSharedMemory();
//	STISTATUS SetMsite ( const short numSites );
  STISTATUS EnableSite(const short siteNum );
  STISTATUS DisableSite( const short siteNum );

  STISTATUS GetDefaultPin ( const short pinNum, short * slotNum, short * chanNum );
  STISTATUS GetDefaultUnit ( short * unitNum, const short slotNum );

///

	STISTATUS MapMultiPinCard( const short site, const short unitNum, const short slotNum, BOOL checkSite);




/*
	STISTATUS MapTset( const char *TsetName, const short actTset );

	STISTATUS MapTset( const short site, const char *TsetName, const short actTset );
*/
	

	STISTATUS MapMultiDUTPin(const short site, const short pin, const short slotNumber,
								const short chanNumber, BOOL shared = FALSE );

	STISTATUS DutPin (short * site, const short slotNumber, const short chanNumber, short * pinNumber, BOOL shared = FALSE );
	STISTATUS GetUnitMap (short * site, const short slotNumber, short * unitNumber);


// clocks programming

	STISTATUS MasterClock( const DDP_MASTER_CLOCK_SRC src, const double frequency );









// Timing Set Programming





// Voltage Spec



//Multiplex


//Clock



	
	
	
	

// Pin Relay Control


	





// Pin Control


// PMU Support





// TMU Usage




	








// HVDP Usage

	STISTATUS SetHVDP ( const char * chanMap, BOOL value );

// Pattern Management





	STISTATUS PatternDump( const char * patternName, const char * fileName, const int flags	);



	// cage == 0 is special case to iterate through all selected cages

// History RAM






                     

// Failure Detection








// pattern synchronization

	//STISTATUS ClearCPUFlag ( const DDP_CPU_FLAG flag );

// Send RAM Control


//	STISTATUS SendSetChanMap ( const char *waveName, const char * chanMap);
//	STISTATUS SendGetChanMap ( const char *waveName, char * chanMap);

	





// Acquire RAM Control











// Async RAM Control








	


	STISTATUS PrintHRAMDump(const char * chanMap,  const int offset, const int count, char * in = NULL, char ** out = NULL, int b_size = -1);










	






//	STISTATUS StartSVMSeq ( const Pattern *pattern );

//	STISTATUS StartLVMSeq (const Pattern *pattern );

//	STISTATUS SetChannelMapList ( const ChannelMapList * mapList );

  

	unsigned int GetErrorCode(void) { return errorCode; };

// two functions below provide access to dpc and dsq member functions 
/*
	const DpcSys *GetDpc(const int slot) {return dpcInstance[slot]; };
	const DsqSys *GetDsq(void) {return dsqInstance; };

// access to the sequencer and pin card slots
//	int * GetDpcSlots (void) {return &dpcSlot[0]; };
//	int * GetDsqSlots (void) {return &dsqSlot[0]; };

*/
/*
//	static unsigned int IsBoardFlagSet (const unsigned int flag);
//	static void SetBoardFlag (const unsigned int flag, const unsigned int mask);
//	void SetDebugFlag (const unsigned int flag) {debugFlag = flag;}


private:

*/	
	int DoPatternDump   ( PatternFile *patternFile, FILE *cfile, int flags );

//    int  ChanMapToPinList (const char *chanMap);

//    const int  ChanMapToDpcList (const char *chanMap);
//    const int  ChanMapToPinMask (const char *chanMap);


    


	//SyncBus Control






	//DPC2




	//Hardware Status Shadow
    static BOOL      IsDdp (UINT slot);
	BOOL IsDsq();
    
    // Required overrides.
    STISTATUS BoardInit (UINT slot);
    BOOL IsThis (UINT slot);
    const char* GetTraceModule (void) {return "Ddp Driver API";}
    const char* GetTraceId     (void) {return "Ddp Driver";}

	
private:

};
 
#endif  //DDP_H
