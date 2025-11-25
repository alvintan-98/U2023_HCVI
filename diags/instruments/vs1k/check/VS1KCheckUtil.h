#pragma once

/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//#include "dev/DcvTaskBase.h"

#include "BasicVars.h"
#include "IterVars.h"
#include "typeinfo"
#include "MSVSDefs.h"

class VS1KCheckUtil
{
public:

    UINT FallTime(UTL::FloatS1D, UINT, double, double, UINT);
    UINT RiseTime(UTL::FloatS1D, UINT, double, double, UINT);
    bool TestOneVoltage(UTL::PinM, UINT, UINT, double, double, bool, double, bool, int&);
};
