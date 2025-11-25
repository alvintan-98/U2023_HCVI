
/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "../StepBusIo.h"
#include "DdpLIDriver.h"
#include "DdpPinList.h"
#include "DdpDsqList.h"
#include "../Hvdp/HvdpIDriver.h"
#include <string>

#include <sys/types.h>
#include <sys/timeb.h>
#include <sys/stat.h>
#include <time.h>

#include <stdio.h>
#ifndef WIN32
#include <unistd.h>
#else
#include <direct.h>
#endif
#include <assert.h>


#ifndef WIN32
#define _snprintf snprintf
#endif

#ifdef WIN32
// Disable the annoying typecast warning introduced by service pack 3
#pragma warning (disable:4800)
#endif

//-----------------------------------------------------------------------------
// Ddp primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

int       numDsqs;                
int       dsqSlot[MAX_DSQ_BOARDS];

int       numDpcs;
int       dpcSlot[MAX_DPC_BOARDS];

BOOL      localMultiplexedChMap[MAX_DIG_PINS];

int maxPin;
  
BOOL        multiplexedPin[MAX_DIG_PINS];

BOOL  DDP_INIT_STATUS = FALSE;    // DON"T CHANGE EXCEPT FOR INIT

DDP_SYNBUS_STATUS SyncBusLineEx[OEM_CAGES][8] = {
{	{DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0},
	{DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}},

{	{DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0},
	{DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}},

{	{DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0},
	{DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}},

{	{DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0},
	{DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}, {DDP_ALL_BOARDS,0}}
};

/*
DDP_SYNBUS_STATUS SyncBusLine[8] = 
{
  {DDP_ALL_BOARDS,0},
  {DDP_ALL_BOARDS,0},
  {DDP_ALL_BOARDS,0},
  {DDP_ALL_BOARDS,0},
  {DDP_ALL_BOARDS,0},
  {DDP_ALL_BOARDS,0},
  {DDP_ALL_BOARDS,0},
  {DDP_ALL_BOARDS,0}
};
*/

DsqSys  *dsqInstance; //pointer to the current (current != selected) DsqSys
DsqSys  *dsq_cards[MAX_DSQ_BOARDS];
int dsq_count = 0;

DpcSys  *dpcInstance[OEM_TOTAL_SLOTS];
DpcSys  *dpcList[MAX_DPC_BOARDS+1];
DpcSys  *dpc_cards[OEM_TOTAL_SLOTS];
DsqSys *dsqSet[OEM_TOTAL_SLOTS];
int dpc_count = 0;
HVDP_MODE HVDP_Mode [MAX_DIG_PINS]; // deafault = io;

//static BOOL g_ignoreInvalidPins = FALSE;

//PatternList patternList;

unsigned int debugFlag;
unsigned int errorCode;  

//static double  cal_fudge_factor[5];

BOOL DdpIsHVDPSet ( void );
STISTATUS DdpResetSiteActivity ( void );


static void OemErrorHandler(unsigned int error, const char * fname, const char * memo)
{
  char message[512];
  if ((fname != NULL) && (memo != NULL))
    sprintf (message, "%s    %s    %s", DdpGetErrorMessage(error), fname, memo);
  else
    sprintf (message, "%s    %s", DdpGetErrorMessage(error), "NULL pointer");

  TraceDdpDriver (message);
}

 
ErrorHandler * m_ErrorHandler = OemErrorHandler;

//**************************************************************************
//
// FUNCTION:    DdpInit
//
// PARAMETERS:  None
//              
// 
// RETURN VALUE:
//                        
//
// PURPOSE:     
//              
//
//**************************************************************************
STISTATUS DdpInit ( DDP_BOARD_TYPE board )
{
    // NOTE: This function should be called only after all DPC/DSQ boards in the set have been initialized.
    // NOTE: This function should be called only once and before any other member function is called.
    // NOTE: Only one instance of Ddp class should be initialized.

	DDP_INIT_STATUS = TRUE;
	bool dpc_present = false;
	bool dpc2_present = false;
	
	int i;
	StiHvdpBoard* testHeadBoard = NULL;
	
	if ( ! dsq_count )  return STISTATUS_ERROR; //no DSQ board
	
	DdpCleanPatternList(); //unload all patterns

	DdpInitCages(); //set cage_list 
	
	//init dsq hardware
	for ( i = 0; i < MAX_DSQ_BOARDS; i ++ ){
		if ( dsq_cards[i] ) {
			dsq_cards[i]->Init();
		}
	}
	
	if ( ( ! dpc_count ) || ( dpc_count > MAX_DPC_BOARDS ) ) 
			return STISTATUS_ERROR; //no DPC board, or too many boards

	// dpc/dpc2 compliance check
	for (i = 0; i < OEM_TOTAL_SLOTS; i++) {
		if ( StiGetBoardType(i) == TH_SLOT_DPC2 ) dpc2_present = true;
		if ( StiGetBoardType(i) == TH_SLOT_DPC ) dpc_present = true;
	}

	if (dpc_present && dpc2_present) {
	    errorCode = DDP_ERROR_DPC_COMPLIANCE;
		if (m_ErrorHandler) m_ErrorHandler ( errorCode, "Ddp Init", "Both DPC and DPC2 are found." );
		return STISTATUS_ERROR;
	}
	

	//init dpc hardware
	for ( i = 0; i < OEM_TOTAL_SLOTS; i ++ ){
		if (dpcInstance[i]) {
			dpcInstance[i]->Init();
		}
	}
	
	for ( i = 0; i < MAX_DIG_PINS; i ++ ) {
		localMultiplexedChMap[i] = FALSE;
		HVDP_Mode [i] = HVDP_IO;
	}
	
	// Take care of HVDP boards
	
	for ( i = 0; i < OEM_TOTAL_SLOTS; i ++ )
	{
		testHeadBoard = (StiHvdpBoard*) GetTestHeadBoard (i, TH_SLOT_HVDP);
		if (testHeadBoard) 
		{
			HvdpBoardInit (i);
			ShadowDPCSlot (i, 0);
		}
	}
	
//	VPinMap::MapDefault();      // Creates default pin mapping

	DdpMasterClock(DDP_INTERNAL_CLOCK, DSQ_MCLOCK_FREQ_MAX);  // Default Master Clock Setting
	
	// After we are done with initialization redisable sites.
	
	DdpResetSiteActivity ();
	
	return STISTATUS_OK;
}
//**************************************************************************
//
// FUNCTION:    DdpInitCages
//
// PARAMETERS:  None
//              
// 
// RETURN VALUE:
//                        
//
// PURPOSE:    Init all cage related structures
//              
//
//**************************************************************************
STISTATUS DdpInitCages()
{
	int i, cg,ndpc = 0;

	for ( i = 0; i < MAX_DSQ_BOARDS; i ++ ){
		dsqSlot[i] = 0;
		cage_list[i].selected = false;
		cage_list[i].dsq = NULL;
	}

	if ( ! dsq_count )  return STISTATUS_ERROR; //no DSQ board

	for ( i = 0; i < MAX_DSQ_BOARDS; i ++ ){
		if ( dsq_cards[i] ) {
			dsqSlot[i] = dsq_cards[i]->BaseBoard()->GetSlotNum();
			//Cage list Init
			cg = (dsqSlot[i]/OEM_TESTHEAD_SLOTS);
			cage_list[cg].selected = true;
			cage_list[cg].dsq = dsq_cards[i];
		}
	}

	dsqInstance = dsq_cards[0]; //temp
	
	dsqSlot[dsq_count] = 0;     // terminate
	numDsqs = dsq_count;


	if ( ( ! dpc_count ) || ( dpc_count > MAX_DPC_BOARDS ) ) 
			return STISTATUS_ERROR;	//no DPC board, or too many boards

	for ( i = 0; i < OEM_TOTAL_SLOTS; i ++ ){
		if (dpcInstance[i]) {
			dpcSlot[ndpc++] = ((DpcSys *)(dpcInstance[i]))->BaseBoard()->GetSlotNum();
		}
	}
	
	dpcSlot[dpc_count] = 0;         // 0 terminate dpcSlot array
	numDpcs = dpc_count;

	return STISTATUS_OK;
}


STISTATUS DdpInitFromSharedMemory( void )
{
	int i;
	DsqList dsqList;
	for (i = 0; i < OEM_CAGES; i++)
		if (dsqList.Dsq(i+1))
			dsqList.Dsq(i+1)->pList.InitFromSharedMemory(i);

    i = 0;
	WaveformRec* r = SharedWaveformData::GetWaveformRec(i);
	while (r) {
		if (dpcInstance[r->slot]) {
			switch (r->mem_type) {
			case DDP_SEND_MEMORY: 
				if (dpcInstance[r->slot]->SRAM()->VerifyWaveform (r->name, r->size, r->nbits, r->mode))
					dpcInstance[r->slot]->SRAM()->DefineWaveform (r->name, r->size, r->nbits, r->mode, r->address );
				break;
			case DDP_ACQUIRE_MEMORY: 
				if (dpcInstance[r->slot]->RRAM()->VerifyWaveform (r->name, r->size, r->nbits, r->mode))
					dpcInstance[r->slot]->RRAM()->DefineWaveform (r->name, r->size, r->nbits, r->mode, r->address );
				break;
			case DDP_ASYNC_MEMORY: 
				if (dpcInstance[r->slot]->ARAM()->VerifyWaveform (r->name, r->size))
					dpcInstance[r->slot]->ARAM()->DefineWaveform (r->name, r->size);
				break;
			}
		}
		r = SharedWaveformData::GetWaveformRec(++i);
	}

	return STISTATUS_OK;
}

void DdpUnMap( const BOOL reMap )
{
  VPinMap::UnMap( (bool) reMap );
}
//**************************************************************************
// FUNCTION:    DdpEnableSite
//
// PARAMETERS:  
//              
// RETURN VALUE:
//      DDP_SUCCESS     no errors detected
//      DDP_ERROR       arguments error
//                        
//
// PURPOSE:     Enable a site
//              
//**************************************************************************
STISTATUS DdpEnableSite( const short siteNum )
{
	if ( VPinMap::IsSiteEnabled(siteNum) )   // If site is already enabled, do nothing.
		return STISTATUS_OK;

	VPinMap::EnableSite(siteNum);

	errorCode = VPinMap::GetLastError();
	if (errorCode) {
		if (m_ErrorHandler) m_ErrorHandler ( errorCode, "EnableSite","" );
		return STISTATUS_ERROR;
	}

	short slot, chan, sslot, schan, site;
	BOOL shared = FALSE;
	bool inUse;

	for ( short pin = 1; pin <= MAX_DIG_PINS; pin++ ) {
		chan = VPinMap::chan(siteNum, pin);
		slot = VPinMap::slot(siteNum, pin);
		shared = VPinMap::shared(siteNum, pin);

		if ( !chan || !slot )
			continue;

		inUse = false;
		if (shared == TRUE) {
			for (site = 1; site <= MAX_SITES; site++ ) {
				if ( VPinMap::IsSiteEnabled(site) && (site != siteNum) ) {
					//if pin is used elsewhere don't turn it on
					schan = VPinMap::chan(site, pin); 
					sslot = VPinMap::slot(site, pin);
					if ( schan && sslot) 
						inUse = true;
				}
			}
		}

		if (inUse) continue;

		dpcInstance[slot]->Dpin(chan-1)->FailureEnable();

		if ( dpcInstance[slot]->Dpin(chan-1)->KeepAliveStatus() )
			continue;

		dpcInstance[slot]->Dpin(chan-1)->SetPinControl (DDP_DRIVER_OFF, 1);
		dpcInstance[slot]->Dpin(chan-1)->SetPinControl (DDP_DRIVER_OFF, 0);

		dpcInstance[slot]->Dpin(chan-1)->SetPinControl (DDP_DATA_LOW, 1);
		dpcInstance[slot]->Dpin(chan-1)->SetPinControl (DDP_DATA_LOW, 0);

		dpcInstance[slot]->Dpin(chan-1)->SetPinControl (DDP_LOAD_OFF, 1);
		dpcInstance[slot]->Dpin(chan-1)->SetPinControl (DDP_LOAD_OFF, 0);
	}

	return STISTATUS_OK;
}
//**************************************************************************
// FUNCTION:    DdpDisableSite
//
// PARAMETERS:  
//              
// RETURN VALUE:
//      DDP_SUCCESS     no errors detected
//      DDP_ERROR       arguments error
//                        
//
// PURPOSE:     Disable a site
//              
//**************************************************************************
STISTATUS DdpDisableSite( const short siteNum )
{
	if ( !VPinMap::IsSiteEnabled(siteNum) )   // If site is already disabled, do nothing.
		return STISTATUS_OK;

	VPinMap::DisableSite(siteNum);

	errorCode = VPinMap::GetLastError();
	if (errorCode) {
		if (m_ErrorHandler) m_ErrorHandler ( errorCode, "DisableSite","" );
		return STISTATUS_ERROR;
	}

	// As soon as site is disabled we cannot address it with pins (or call API), thus we need to go around it.
	// Disabling site sets all pin controls for this site in static mode, sets load off and masks failures.
	// if pin is SHARED pin_control should be disabled only for the last active site
	short slot, chan, site, pin, sslot, schan;
	BOOL shared = FALSE;
	bool inUse;

	for ( pin = 1; pin <= MAX_DIG_PINS; pin++ ) {
		chan = VPinMap::chan(siteNum, pin);
		slot = VPinMap::slot(siteNum, pin);
		shared = VPinMap::shared(siteNum, pin);

		if ( !chan || !slot )
			continue;

		inUse = false;
		if (shared == TRUE) {
			for (site = 1; site <= MAX_SITES; site++ ) {
				if ( VPinMap::IsSiteEnabled(site) && (site != siteNum) ) {
					//if pin is used elsewhere don't turn it off
					schan = VPinMap::chan(site, pin); 
					sslot = VPinMap::slot(site, pin);
					if ( schan && sslot) 
						inUse = true;
				}
			}
		}

		if (inUse) continue;

		dpcInstance[slot]->Dpin(chan-1)->FailureDisable();

		if ( dpcInstance[slot]->Dpin(chan-1)->KeepAliveStatus() )
			continue;

		dpcInstance[slot]->Dpin(chan-1)->SetPinControl (DDP_DRIVER_OFF, 1);
		dpcInstance[slot]->Dpin(chan-1)->SetPinControl (DDP_DATA_LOW, 1);
		dpcInstance[slot]->Dpin(chan-1)->SetPinControl (DDP_LOAD_OFF, 1);
	}

	return STISTATUS_OK;
}

STISTATUS DdpResetSiteActivity ( void )     // Resets static mode for disabled sites.
{
  short site, slot, chan, pin;

  for ( site = 1; site <= VPinMap::NumberOfSites(); site++ )
  {
    if ( VPinMap::IsSiteEnabled(site) )
      continue;

    for ( pin = 1; pin <= MAX_DIG_PINS; pin++ )
    {
      chan = VPinMap::chan(site, pin);
      slot = VPinMap::slot(site, pin);

      if ( !chan || !slot )
        continue;

      dpcInstance[slot]->Dpin(chan-1)->FailureDisable();

      if ( dpcInstance[slot]->Dpin(chan-1)->KeepAliveStatus() )
		continue;

      dpcInstance[slot]->Dpin(chan-1)->SetPinControl (DDP_DRIVER_OFF, 1);
      dpcInstance[slot]->Dpin(chan-1)->SetPinControl (DDP_DATA_LOW, 1);
      dpcInstance[slot]->Dpin(chan-1)->SetPinControl (DDP_LOAD_OFF, 1);

    }
  }

  return STISTATUS_OK;
}



//**************************************************************************
//
// FUNCTION:    DdpMapMultiPinCard
//
// PARAMETERS:  
//      site        1-based site number
//      unitNum     1-based unit number
//      slotNum     1-based slot number
//              
//
// RETURN VALUE:
//                        
//      DDP_SUCCESS     no errors detected
//      DDP_ERROR       arguments error
//
// PURPOSE:     
//      Multisite map pin card to a unit number.
//              
//
//**************************************************************************
STISTATUS DdpMapMultiPinCard ( 
    const short siteNum, 
    const short unitNum, 
    const short slotNum,
	BOOL checkSite
    )
{
  VPinMap::MapPinCard (siteNum, unitNum, slotNum);

  errorCode = VPinMap::GetLastError();
  if (errorCode) {
	  if (!(errorCode == DDP_ERROR_SITE_CONFLICT) && (checkSite == FALSE)) {
		if (m_ErrorHandler) m_ErrorHandler ( errorCode, "MapMultiPinCard","" );
		return STISTATUS_ERROR;
	  }
  }
  return STISTATUS_OK;
}


STISTATUS DdpGetNSiteUnitMap (
    short * site,           // 1-based site number
    const short slotNumber,     // 1-based slot number
    short * unitNumber      // result
    )
{
  *unitNumber = VPinMap::Unit (site, slotNumber);

  errorCode = VPinMap::GetLastError();

  if (errorCode)
  {
    *unitNumber = -1;
    if (m_ErrorHandler) m_ErrorHandler ( errorCode, "GetUnitMap","" );
    return STISTATUS_ERROR;
  }
  else
    return STISTATUS_OK;
}





////////////////////////////////////////////////////// 
//Sequencer mapping is not implemented !!!
//Will be required for a multi sequencer configuration.
//
//////////////////////////////////////////////////////

//**************************************************************************
//
// FUNCTION:    DdpMapMultiDUTPin
//
// PARAMETERS:  
//              
//
// RETURN VALUE:
//      DDP_SUCCESS     no errors detected
//      DDP_ERROR       arguments error
//                        
//
// PURPOSE:     
//              
//
//**************************************************************************
STISTATUS DdpMapMultiDUTPin (
    const short siteNum,        // 1-based site number
    const short pinNum,         // 1-based DUT pin number
    const short slotNum,        // 1-based slot number
    const short chanNum,         // 1-based pin card channel number
	BOOL shared
    )
{
  VPinMap::MapPin (siteNum, pinNum, slotNum, chanNum, shared);

  errorCode = VPinMap::GetLastError();
  if (errorCode)
  {
    if (m_ErrorHandler) m_ErrorHandler ( errorCode, "MapMultiDUTPin","" );
    return STISTATUS_ERROR;
  }

  if ( !VPinMap::IsSiteEnabled(siteNum) )     // Disable pin (put it into static mode) if mapped to not active site.
  {
    dpcInstance[slotNum]->Dpin(chanNum-1)->SetPinControl (DDP_DRIVER_OFF, 1);
    dpcInstance[slotNum]->Dpin(chanNum-1)->SetPinControl (DDP_DATA_LOW, 1);
    dpcInstance[slotNum]->Dpin(chanNum-1)->SetPinControl (DDP_LOAD_OFF, 1);

    dpcInstance[slotNum]->Dpin(chanNum-1)->FailureDisable();
  }

  return STISTATUS_OK;
}

STISTATUS DdpGetDefaultPin ( const short pinNum, short * slotNum, short * chanNum )
{
  VPinMap::GetDefaultPin ( pinNum, slotNum, chanNum );

  errorCode = VPinMap::GetLastError();
  if (errorCode)
  {
    *slotNum = -1;
    *chanNum = -1;
    if (m_ErrorHandler) m_ErrorHandler ( errorCode, "GetDefaultPin","" );
    return STISTATUS_ERROR;
  }
  else
    return STISTATUS_OK;
}

STISTATUS DdpGetDefaultUnit ( short * unitNum, const short slotNum )
{
  VPinMap::GetDefaultUnit ( unitNum, slotNum );

  errorCode = VPinMap::GetLastError();
  if (errorCode)
  {
    *unitNum = -1;
    if (m_ErrorHandler) m_ErrorHandler ( errorCode, "GetDefaultUnit","" );
    return STISTATUS_ERROR;
  }
  else
    return STISTATUS_OK;
}


STISTATUS DdpDutNSitePin (
    short * site,           // 1-based site number
    const short slotNumber,     // 1-based slot number
    const short chanNumber,     // 1-based pin card channel number
    short * pinNumber,       // result
	BOOL shared
    )
{
  *pinNumber = VPinMap::Pin (site, slotNumber, chanNumber, shared);

  errorCode = VPinMap::GetLastError();
  if (errorCode)
  {
    *pinNumber = -1;
    if (m_ErrorHandler) m_ErrorHandler ( errorCode, "DutPin","" );
    return STISTATUS_ERROR;
  }
  else
    return STISTATUS_OK;
}



////////////////////////////////////////////////////////////////////
// clocks programming
////////////////////////////////////////////////////////////////////

//**************************************************************************
//
// FUNCTION:    DdpMasterClock
//
// PARAMETERS:  
//              
//
// RETURN VALUE:
//      DDP_SUCCESS     no errors detected
//      DDP_ERROR       arguments error
//                        
//
// PURPOSE:     
//              
//
//**************************************************************************
STISTATUS DdpMasterClock ( 
    const DDP_MASTER_CLOCK_SRC src,
    const double frequency 
    )
{
  if (DdpIsDsq(TRUE, FALSE, TRUE) == FALSE)
  {
    errorCode = DDP_ERROR_NO_SEQUENCER;
    m_ErrorHandler ( errorCode, "MasterClock", "" );
    return STISTATUS_ERROR;
  }
//  check if frequency is out of range
  char buf[512];
  DsqList dsqList;

  errorCode = DDP_SUCCESS;

  if (src != DDP_DISABLE_CLOCK) {
  	if ((frequency>DSQ_MCLOCK_FREQ_MAX)||(frequency<DSQ_MCLOCK_FREQ_MIN))  {
		  errorCode = DDP_ERROR_NUMARG;
		  if (m_ErrorHandler){
			  sprintf(buf,"%g", frequency);
			  m_ErrorHandler ( errorCode, "MasterClock", buf );
		  }
		  return STISTATUS_ERROR;
	}
  }

  
  do {
	  if (src == DDP_DISABLE_CLOCK) {
		  dsqList.Dsq()->Control()->SetMasterClock(src, 0);
		  continue;
	  }
	  
	  dsqList.Dsq()->Control()->SetMasterClock(src, frequency);

  } while (++dsqList);

    return STISTATUS_OK;
}

//////////////////////////////////////////////////////////
// Timing Set Programming
//////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////
// Multiplex and HVDP
//////////////////////////////////////////////////////////////
//**************************************************************************
//
// FUNCTION:    DdpSetHVDP
//
// PARAMETERS:  
//              
//
// RETURN VALUE:
//                        
//
// PURPOSE:     
//              
//
//**************************************************************************
STISTATUS DdpSetHVDP (const char * chanMap, BOOL value)
{
	if (DdpIsDsq() == FALSE) return STISTATUS_ERROR;
	errorCode = DDP_SUCCESS;    // Clear errorCode
	
	VPinList pinList = VPinList ( chanMap );
	if (!pinList) {
		errorCode = DDP_ERROR_CHANNEL_MAP_NAME;
		if (m_ErrorHandler)  m_ErrorHandler ( errorCode, "SetHVDP", chanMap );
		return STISTATUS_ERROR;
	}
	
	pinList.OneSite();
	
	do {
		if ( value )
			VPinMap::ConnectHVDP(&pinList);
		else
			VPinMap::DisconnectHVDP(&pinList);
	} while (++pinList);
	
	return STISTATUS_OK;
}

//////////////////////////////////////////////////////////////
// Clock
//////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////
// KeepAlive Mode Programming
//////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////
// Pin Relay Control
//////////////////////////////////////////////////////////////



//////////////////////////////////////////////////////////////
// PMU Support
//////////////////////////////////////////////////////////////



/////////////////////////////////////////////////////////////////////////////////
// TMU Usage
// 
//  NOTE 1:
//  TMU BUS NAME    TMU FUNCTION
//  START       =   ARM enables the START (STOP1) signal.
//  STOP1       =   START   signals the beginning of the time measurement.
//  STOP2       =   STOP    signals the ending of the time measurement.
//
//  NOTE 2:
//  All Calibration Constants are measured referenced to signal from Channel 1
//
//  NOTE 3:
//  mode = 0 - Frequency
//  mode = 1 - Time, Rising edge
//  mode = 2 - Time, Falling edge
//  mode = 3 - Time, Pulse
//  mode = 4 - Time, Delay
//
/////////////////////////////////////////////////////////////////////////////////

//NOTE A.S. TMU can work only with one site, m_currentSite

// TMUPinList iterates over channel map passed into TMU calls
// Takes care of multiplex pins by always choosing the ODD pin,
// takes care of not going to the same cage twice if cage is used 
// for more than one site. If more than one site is on the same cage,
// the current site is used. If more than one pin is specified for
// that site, the last pin value is used.
class TMUPinList
{
public:
   
// Creates pin list out of the string.
// If string contains .chmap name the multisite notation will be applied.
// Otherwise, if string consists of numbers, no multisite notations will be applied.
   TMUPinList ( const char * channelMap );
  
   ~TMUPinList () {}
   
   const TMUPinList &operator ++ ( void );
   operator bool ( void ) const;

   DpcSys * Dpc() const {return dpcInstance[slot()];}
   DsqSys * Dsq() const {return cage_list[slot()/OEM_TESTHEAD_SLOTS].dsq;}

   int GetCage() const {return (slot()/OEM_TESTHEAD_SLOTS) + 1;}
   //spr:161388 - Klocwork (ABV.MEMBER)
   char * GetCageStr() {snprintf(cageStr, sizeof(cageStr), "%d", GetCage());return cageStr;}
   //char * GetCageStr() {sprintf(cageStr,"%d", GetCage());return cageStr;}

   // Resets current value to the first pin in the sequence
   void Reset ( void );

   short slot() const {return sel_slots[currentIndex];}
   short chan() const {return sel_chans[currentIndex];}
   const unsigned int Count ( void ) const {return count;}

   char cageStr[8];
protected:
// Default constructor. Should NOT be used.
   TMUPinList (); 

private:
   short sel_chans[OEM_CAGES];
   short sel_slots[OEM_CAGES];
   short count;
   
   short currentIndex;   
};

TMUPinList::TMUPinList( const char * channelMap ) : count(0), currentIndex(0)
{
	for (int i = 0; i < OEM_CAGES; i++) {
		sel_chans[i] = -1;
		sel_slots[i] = -1;
	}

	VPinList pinList(channelMap);
	if (!pinList) {
		Reset();
		return;
	}

	short chanNum;
	do {
		chanNum = pinList.chan-1;
	
		// If we are dealing with multiplexed pair select the odd channel ALWAYS
		if ((pinList.Dpc()->Dpin(chanNum)->GetShadowMultiplexStatus()) && ((chanNum%2) == 1))  // Virtual EVEN Channel = Phys ODD
			chanNum --;                                 // becomes virtual ODD, phys EVEN
	
		if ((sel_chans[pinList.GetCage()-1] == -1) || (pinList.site == VPinMap::CurrentSite())) {
			sel_chans[pinList.GetCage()-1] = chanNum;
			sel_slots[pinList.GetCage()-1] = pinList.slot;
			count++;
		}
	} while (++pinList);

	Reset();
}

TMUPinList::TMUPinList () : count(0), currentIndex(0)
{
	for (int i = 0; i < OEM_CAGES; i++) {
		sel_chans[i] = -1;
		sel_slots[i] = -1;
	}
}

const TMUPinList &TMUPinList::operator ++ ( void )
{
	while (++currentIndex < OEM_CAGES && chan() == -1);

	return *this;
}

TMUPinList::operator bool ( void ) const
{
	return (currentIndex < OEM_CAGES);
}

void TMUPinList::Reset ( void ) {
	currentIndex = 0;
	while (chan() == -1 && ++currentIndex < OEM_CAGES);
}



//////////////////////////////////
// Pattern Management   
//////////////////////////////////


//**************************************************************************
//
// FUNCTION:    DdpPatternDump
//
// PARAMETERS:  
//      patternName     loaded pattern to be dumped
//      dumpFile        where to dump the pattern memories
//      flags           logical OR of the following bit fields:
//                      0x01    - dump sequencer memories
//                      0x02    - dump pin card memories        
//              
//
// RETURN VALUE:
//                        
//
// PURPOSE:     
//              
//
//**************************************************************************
//
// dump pattern into memory file
//
STISTATUS DdpPatternDump ( const char * patternName, const char * dumpFile, const int flags)
{
	if (DdpIsDsq() == FALSE) return STISTATUS_ERROR;
    PatternFile *patternFile;
    FILE       *cFile = NULL;
	DsqList dsqList;
	
    do {
		if (dumpFile) {
			cFile = fopen(dumpFile,"w");
			if (!cFile){
				fprintf(stderr,"Error: File '%s' could not be opened\n",dumpFile);
				errorCode = DDP_ERROR_FILE_ACCESS;
				if (m_ErrorHandler) m_ErrorHandler ( errorCode, "PatternDump", "" );
				return STISTATUS_ERROR;
			}
		}
		fprintf(cFile, "//file: %s\n", dumpFile);
		// find requested Pattern File
		patternFile = (PatternFile*)dsqList.pList()->FindPatternFile(patternName);
		
		if (patternFile) {
			dsqInstance = dsqList.Dsq();
			DdpDoPatternDump (patternFile, cFile, flags);
			break;
		}

	} while (++dsqList);

	if (dumpFile) fclose(cFile);
	
    return STISTATUS_OK;
}

//**************************************************************************
//
// FUNCTION:    Ddp
//
// PARAMETERS:  
//              
//
// RETURN VALUE:
//                        
//
// PURPOSE:     
//              
//
//**************************************************************************
//Alex: someone has to set dsqInstance
const BOOL DdpBurstInProgress (unsigned short *status)
{
	if (DdpIsDsq() == FALSE || NULL == dsqInstance) return FALSE;
//	DsqList dsqList;
	errorCode = DDP_SUCCESS;    // clear errorCode
	
	if (status != NULL) {
		*status = dsqInstance->Control()->Status ();
	}
	
	return dsqInstance->Control()->IsBurstRunning();
	
	return FALSE;
}
//////////////////////////////////////////////////////////////
// Failure Detection
//////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////
// Send RAM Control
//////////////////////////////////////////////////////////////////////////







////////////////////////////////////////////////////////////////////////////
// Acquire RAM Control
////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
// Async RAM Control
//////////////////////////////////////////////////////////////////////////

//**************************************************************************
//
// FUNCTION:    DdpDumpMsg
//
// PARAMETERS:  
//              
//
// RETURN VALUE:
//                        
//
// PURPOSE:     
//              
//
//**************************************************************************
const int DdpDumpMsg (MsgList *ml)
{
	int verbose  =1;
	int errCount = 0, warnCount = 0;
	int ret;
	
	const Msg *msg = ml->FirstMsg();
	
	while(msg) {
        if (verbose) {
            fprintf(stderr, 
                "Module:      %s\n"
                "Source File: %s\n"
                "Source Line: %lu\n"
                "Message    : ",
                msg->ModName(),
                msg->FileName(),
                msg->Line());
        }
		
        if (msg->Type() == MSG_ERROR || msg->Type() == MSG_FATAL) {
            fprintf(stderr,  "%s\n%s", msg->Message(), (verbose) ? "\n" : "");
            errCount++;
        }
        else if (msg->Type() == MSG_WARNING) {
            fprintf(stderr,  "%s\n%s",  msg->Message(), (verbose) ? "\n" : "");
            warnCount++;
        } else if (verbose) {
            fprintf(stderr,  "%s\n\n",  msg->Message());
        }
        msg = (const Msg *)msg->Next();
	}
	ret = errCount;
	
	return (ret);
}
//**************************************************************************
//
// FUNCTION:    DdpCleanPatternList
//
// PARAMETERS:  
//              
//
// RETURN VALUE:
//                        
//
// PURPOSE:     
//              
//
//**************************************************************************
void DdpCleanPatternList( void )
{
	int i;
	if (DdpIsDsq(TRUE, FALSE, TRUE) == FALSE) return;
	const PatternFile * pf;
	PatternList * pList;
	for ( i = 0; i < MAX_DSQ_BOARDS; i ++ ){
		if ( dsq_cards[i] ) {
			pList = &dsq_cards[i]->pList;
			pf = pList->FirstPatternFile();
			while (pf != NULL){
				pList->DeletePatternFile(pf->GetName(), TRUE);
				pf = pList->FirstPatternFile();
			}
		}
	}
}



BOOL DdpIsDsq(BOOL checkCage, BOOL checkSite, BOOL checkDdp)
{
        DsqList dsqList(true);
        if ( (!dsqList) && (checkCage == TRUE) ){
		errorCode = DDP_ERROR;
		if (m_ErrorHandler) m_ErrorHandler ( errorCode, "All cages are disabled.", "" );
		return FALSE;	
	}
	
	if ( (VPinMap::SitesEnabled() == 0) && (checkSite == TRUE) ){
		errorCode = DDP_ERROR;
		if (m_ErrorHandler) m_ErrorHandler ( errorCode, "All sites are disabled.", "" );
		return FALSE;	
	}

	if ( (dsq_count <=0) && (checkDdp == TRUE) ) {		
		errorCode = DDP_ERROR;
		if (m_ErrorHandler) m_ErrorHandler ( errorCode, "Ddp Not Found.", "" );
		return FALSE;
	}
	
	return TRUE;
}

BOOL DdpIsDsqPresent()
{
	if (dsqInstance != NULL)
		return TRUE;
	else
		return FALSE;
}



