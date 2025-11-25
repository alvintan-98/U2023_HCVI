#pragma once

/*************************************************************************\
* (c) Copyright 2022-2022, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_ForceVoltageTransients.h
//
// Purpose: Change the vRange, verify the transient.
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"


class VI100_ForceVoltageTransients : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);

    bool TransientsWhenSwitchingBetweenRanges(const utl_IPinML& iPins);
    bool TransientsWithinTheSameRange(const utl_IPinML& iPins);

    unsigned int convertTwosComplement(double coeff, double lsb, unsigned int usedBits);
    double       twosCompToFloatingPoint(unsigned int hexCode, double lsb, unsigned int usedBits);
};
