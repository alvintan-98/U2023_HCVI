/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// DSP api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), and class (StiPinMap&).
// A straight pass through call is also provided.
// ========================================================================= 

#ifndef Dsp_H
#define Dsp_H

#include "../IDriver.h"



class StiTestHeadBoard;
class StiMessageList;
class IDRIVERS_API StiDsp : public StiIDriver
{
public:

    static BOOL IsDsp (UINT slot);
    STISTATUS BoardInit (UINT slot);
    BOOL IsThis (UINT slot);
    const char* GetTraceModule (void) {return "Dsp Driver API";}
    const char* GetTraceId     (void) {return "Dsp Driver";}
    STISTATUS FPGARev (UINT slot, UINT FPGA, char* name, int* rev);
protected:
};
 
 
#endif
