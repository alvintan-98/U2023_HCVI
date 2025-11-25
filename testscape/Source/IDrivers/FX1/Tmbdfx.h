
/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// SBA api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//
// The SBA driver is also the garbage can for generic test head functions.
// ========================================================================= 

#ifndef Tmbdfx_H
#define Tmbdfx_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "TmbdfxBoard.h"
#include "EVm_Include.h"
class IDRIVERS_API StiTmbdfx : public StiIDriver
{
public:
    BOOL    IsFacPresent    (UINT slot);
    BOOL    IsRefClkPresent (UINT slot);
    BOOL    IsTmuPresent    (UINT slot);
//    TmbdfxHardwareStatus* GetHs (UINT slot);

    // Internal
    STISTATUS BoardInit  (UINT slot);
    STISTATUS AllBoardReset  ();
    STISTATUS BoardReset  (UINT slot); // Do big box PURST 

    BOOL      IsThis (UINT slot);
    StiTmbdfxBoard* GetBoard (UINT slot);
    const char* GetTraceModule (void) {return "Tmbdfx Driver API";}
    const char* GetTraceId     (void) {return "Tmbdfx Driver";}
    // Needed by inventory
    STISTATUS ReadRiderEEPromHeader  (UINT slot, StiFlashHeader& eeProm, TMBD_RIDER rider);
    BOOL      InitRiderDtt           (UINT slot, TMBD_RIDER rider);
    BOOL      DetectRider (UINT slot, TMBD_RIDER rider);
    BOOL      DetectFac   (UINT slot);
    STEPREG   ReadInterfaceFpgaRev(UINT slot);
    STEPREG   ReadRiderFpgaRev(UINT slot, TMBD_RIDER rider);
	
    STISTATUS EnableHugeBox (UINT slot);
    STISTATUS SetupLookupTables (UINT slot);

    STISTATUS ConnTmbdToSyncBus(UINT, UINT, SYNCBUS_LINE, MSD_SYNCBUS_SLOPE, MSD_SYNCBUS_FRONTEND, MSD_SYNCBUS_SYSCLK, MSD_SYNCBUS_LINE);
    STISTATUS DisconnTmbdFromSyncBus(UINT, UINT, UINT);
    STISTATUS SetupSyncBusTrgLatch(UINT, UINT);

	STISTATUS SyncBusDrive (UINT slot, unsigned short line);
	STISTATUS SyncBusDisconnectDrive (UINT slot, unsigned short line);
	STISTATUS SyncBusDisconnectReceive (UINT slot, unsigned short line);
	STISTATUS SyncBusReceive (UINT slot, unsigned short line);

    STISTATUS ReadTMUData       (UINT slot, ULONG startSample, ULONG numSamples, ULONG* samples);
    STISTATUS ReadTMUDiagData   (UINT slot, ULONG startSample, ULONG numSamples, ULONG* samples);
    BOOL    FxTMUGoodForBurst   (UINT slot);
    BOOL    FxTMUisTMBD3        (UINT slot);
private:
    void    ReadTMUBurstDataRaw (UINT slot, ULONG startAddress, ULONG numPoints, USHORT *buffer);
    void    ReadTMUBurstDataRawDiag (UINT slot, ULONG startAddress, ULONG numPoints, USHORT *buffer);
    void    ReadTMUBurstLet     (UINT slot, ULONG startAddress, ULONG numPoints, USHORT *buffer);
    void    ReadTMUBurstLetDiag (UINT slot, ULONG startAddress, ULONG numPoints, USHORT *buffer);
};
#endif
