#pragma once

/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "LoadBoardSupport.h"
class vis72_DPS_Ganging_dv : public vis72_taskbase
{
public:
    vis72_DPS_Ganging_dv() {};
    virtual ~vis72_DPS_Ganging_dv() {};
    virtual LTXC::DCVAPI::DiagStatus RunTask();
    
 private:
    void checkClamp( UTL::PinML mypins, const VIS72_RESISTORS_IRANGES_GANGING &ranges, double IclampExpect, double actualForceV, int gang, bool positiveRange, 
                                       int testIdStepSize, int testIdStepCounter, double resistorValueReal,
                                        VIS72_DCVMETER dmmUsedDuringCalibration, VIS72_DCVMETER actualDmm );
};
