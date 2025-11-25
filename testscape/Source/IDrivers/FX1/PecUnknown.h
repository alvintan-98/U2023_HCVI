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

#ifndef PecUnknown_H
#define PecUnknown_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "PecUnknownBoard.h"

class IDRIVERS_API StiPecUnknown : public StiIDriver
{
public:

       BOOL      IsPecUnknown (UINT slot);
/*     BOOL      IsPechv (UINT slot); */
/*     BOOL      IsPechs (UINT slot); */
/*     BOOL      IsPechd (UINT slot); */
    //PecfxHardwareStatus* GetHs (UINT slot);

    // Internal
    STISTATUS BoardInit  (UINT slot);
	STISTATUS AllBoardReset  ();
	STISTATUS BoardReset  (UINT slot);
	void SetupBoards (void);
    BOOL      IsThis (UINT slot);
    StiPecUnknownBoard* GetBoard (UINT slot);
    StiPecUnknownBoard* GetBoard (UINT slot, TESTHEAD_SLOT_TYPE slot_type);
    const char* GetTraceModule (void) {return "PecUnknown Driver API";}
    const char* GetTraceId     (void) {return "PecUnknown Driver";}

    STEPREG ReadInterfaceFpgaRev(UINT slot);
    STISTATUS FPGARev (UINT slot, UINT FPGA, char* name, int* rev);
	void SetVirtualSlot(int slot, int virtSlot);
	int GetVirtualSlot(int slot);
	STISTATUS DisableHugeBox (UINT slot);
	
	STISTATUS SyncBusDrive(UINT slot, unsigned short line);
	STISTATUS SyncBusReceive(UINT slot, unsigned short line);
	STISTATUS SyncBusDisconnectDrive (UINT slot, unsigned short line); 
	STISTATUS SyncBusDisconnectReceive (UINT slot, unsigned short line);
private:
};
#endif
