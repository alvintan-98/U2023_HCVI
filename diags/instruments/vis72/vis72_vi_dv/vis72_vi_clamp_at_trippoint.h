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

#include "vis72_taskbase.h"

class vis72_vi_clamp_at_trippoint : public vis72_taskbase
{
public:
    vis72_vi_clamp_at_trippoint() {};
    virtual ~vis72_vi_clamp_at_trippoint() {};
    
    int calculateTestIdClamp(   const int rangeCounter,
                                const int ClampStepSize, 
                                const int clampStepCounter,
                                const int VoltageStepCounter,
                                const int KeithleyStepSize,
                                const bool currentMeasurement  );

    virtual LTXC::DCVAPI::DiagStatus RunTask();

};
