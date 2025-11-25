/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Dpc api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#ifndef Dpc_H
#define Dpc_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "DpcBoard.h"
#include "../DynamicDigital/Include/DpcSys.h"

class IDRIVERS_API StiDpc : public StiIDriver
{
public:
	static BOOL      IsDpc (UINT slot);
    StiDpc() {};
    ~StiDpc() {};
    // Required overrides.
    STISTATUS BoardInit (UINT slot);
    STISTATUS FPGARev (UINT slot, UINT FPGA, char* name, int* rev);
    BOOL      SyncShadow(UINT slot);
    BOOL IsThis (UINT slot);
    void SetupBoards(void);
    StiDpcBoard* GetBoard (UINT slot);
    const char* GetTraceModule (void) {return "Dpc Driver API";}
    const char* GetTraceId     (void) {return "Dpc Driver";}


	DpcSys * GetDpcBoard(UINT slot);
private:
    void SetBoard   (UINT slot, BOOL);
};
 
 
#endif
