/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Dsq api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#ifndef Dsq_H
#define Dsq_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "DsqBoard.h"
#include "../DynamicDigital/Include/DsqSys.h"

class IDRIVERS_API StiDsq : public StiIDriver
{
public:
    static BOOL IsDsq (UINT slot);
    StiDsq() {};
    ~StiDsq() {};
    // Required overrides.
    STISTATUS BoardInit (UINT slot);
    STISTATUS FPGARev (UINT slot, UINT FPGA, char* name, int* rev);
    BOOL IsThis (UINT slot);
    StiDsqBoard* GetBoard (UINT slot);
    void SetupBoards(void);
    const char* GetTraceModule (void) {return "Dsq Driver API";}
    const char* GetTraceId     (void) {return "Dsq Driver";}

    STISTATUS ReadTmuEEPromHeader (UINT slot, StiFlashHeader& eeProm);
    BOOL      DetectTmu (UINT slot);
    BOOL      SyncShadow(UINT slot);
private:
    void SetBoard   (UINT slot, BOOL);
};
 
 
#endif
