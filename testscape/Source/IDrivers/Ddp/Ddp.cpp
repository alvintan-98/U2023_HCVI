/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// OVI api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#include "Ddp.h"



#ifdef WIN32
#pragma warning (disable:4800)
#endif

// Example API functions

// Required base class overrides.

STISTATUS StiDdp::BoardInit (UINT slot)
{
    STISTATUS status = DdpBoardInit(slot);
    return status;
}


BOOL StiDdp::IsThis (UINT slot)
{
    return IsDdp(slot);
}

	////////////
StiDdp::StiDdp()
{
	//
}

StiDdp::~StiDdp()
{
	//
}


STISTATUS StiDdp::InitCages()
{
	return DdpInitCages();
}

STISTATUS StiDdp::InitFromSharedMemory()
{
	return DdpInitFromSharedMemory();
}

void StiDdp::UnMap( const BOOL reMap )
{
	DdpUnMap( reMap );
}

STISTATUS StiDdp::GetDefaultPin ( const short pinNum, short * slotNum, short * chanNum )
{
  return DdpGetDefaultPin ( pinNum, slotNum, chanNum );
}

STISTATUS StiDdp::GetDefaultUnit ( short * unitNum, const short slotNum )
{
  return DdpGetDefaultUnit ( unitNum, slotNum );
}

STISTATUS StiDdp::EnableSite(const short siteNum)
{
	return DdpEnableSite(siteNum);
}

STISTATUS StiDdp::DisableSite(const short siteNum)
{
	return DdpDisableSite(siteNum);
}



STISTATUS StiDdp::MapMultiPinCard(const short site, const short unitNum, const short slotNum, BOOL checkSite)
{
	return DdpMapMultiPinCard(site, unitNum, slotNum, checkSite);
}








STISTATUS StiDdp::MapMultiDUTPin(const short site, const short pin, const short slotNumber,
								const short chanNumber, BOOL shared)
{
	return DdpMapMultiDUTPin(site, pin, slotNumber, chanNumber, shared);
}


STISTATUS StiDdp::DutPin(short * site, const short slotNumber, const short chanNumber, short * pinNumber, BOOL shared)
{
	return DdpDutNSitePin(site, slotNumber, chanNumber, pinNumber, shared);
}




STISTATUS StiDdp::GetUnitMap (short * site, const short slotNumber, short * unitNumber)
{
	return DdpGetNSiteUnitMap(site, slotNumber, unitNumber);
}

STISTATUS StiDdp::MasterClock(const DDP_MASTER_CLOCK_SRC src, const double frequency)
{
	return DdpMasterClock(src, frequency);
}








// Timing Set Programming






// Voltage Spec













// Pin Relay Control















// PMU Support








	









// HVDP Support


STISTATUS StiDdp::SetHVDP ( const char * chanMap, BOOL value )
{
	return DdpSetHVDP (chanMap, value);
}

// Pattern Management






STISTATUS StiDdp::PatternDump(const char * patternName, const char * fileName, const int flags	)
{
	 return DdpPatternDump(patternName, fileName, flags);
}










// History RAM






                     





// Failure Detection







// pattern synchronization




// Send RAM Control




//- STISTATUS StiDdp::SendSetChanMap ( const char *waveName, const char * chanMap)
//- {
//- 	return DdpSendSetChanMap (waveName, chanMap);
//- }
//- 
//- STISTATUS StiDdp::SendGetChanMap ( const char *waveName, char * chanMap)
//- {
//- 	return DdpSendGetChanMap (waveName, chanMap);
//- }

	

	







// Acquire RAM Control

















// Async RAM Control












	





STISTATUS StiDdp::PrintHRAMDump(const char * chanMap,  const int offset, const int count, char * in, char ** out, int b_size)
{
	return DdpPrintHRAMDump(chanMap,  offset, count, in, out, b_size);
}

















	













// two functions below provide access to dpc and dsq member functions 

// access to the sequencer and pin card slots





	


int StiDdp::DoPatternDump(PatternFile *patternFile, FILE *cfile, int flags)
{
	return DdpDoPatternDump(patternFile, cfile, flags);
}















//int StiDdp::ChanMapToPinList(const char *chanMap)
//{
//	return DdpChanMapToPinList(chanMap);
//}


//const int StiDdp::ChanMapToDpcList(const char *chanMap)
//{
//	return DdpChanMapToDpcList(chanMap);
//}
//
//const int StiDdp::ChanMapToPinMask(const char *chanMap)
//{
//	return DdpChanMapToPinMask(chanMap);
//}





BOOL StiDdp::IsDdp(UINT slot)
{   // ????
//    if (slot < ACTUAL_TESTHEAD_SLOTS)
//        if (DdpGetTestHeadBoard(slot))
            return TRUE; 
    return FALSE;
}

BOOL StiDdp::IsDsq()
{
    return DdpIsDsqPresent();
}





























	//DPC2










#ifdef PINMAP_IAPI 



STISTATUS StiDdp::ReadFailCounter ( const char *chanMap, MultiSiteArrayULong chanCounter )
{
	int pinNum, valPins;

	VPinList::Validate(chanMap, &pinNum, &valPins, NULL);

	if ( pinNum != valPins )
		return STISTATUS_ERROR;

	if ( chanCounter.GetSize() < (UINT) pinNum )
		return STISTATUS_ERROR;

	unsigned int * dChanCounter = new unsigned int [pinNum * VPinMap::NumberOfSites()];

	STISTATUS code = DdpReadFailCounter ( chanMap, dChanCounter);

	if ( code != STISTATUS_OK )
		return code;

	unsigned int * dPerSiteCounter = new unsigned int [chanCounter.GetSize()];

	for ( int s = 1; s <= VPinMap::MaxSite(); s++ )
		if ( VPinMap::IsSiteEnabled(s) )
		{
			memcpy (dPerSiteCounter, &(dChanCounter[(s-1)*pinNum]), sizeof (unsigned int) * pinNum);
			memset (dPerSiteCounter, 0, sizeof (unsigned int) * (chanCounter.GetSize() - pinNum) );
			chanCounter.SetValueArray((SITES)(s-1), dPerSiteCounter);
		}

	delete dChanCounter;
	delete dPerSiteCounter;

	return STISTATUS_OK;
}

#endif
