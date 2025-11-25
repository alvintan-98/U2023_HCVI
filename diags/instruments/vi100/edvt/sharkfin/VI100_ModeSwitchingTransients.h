#pragma once

/*************************************************************************\
* (c) Copyright 2023-2023, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_ModeSwitchingTransients.h
//
// Purpose: Switching mode between FV and FI on various ranges and program settings. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"


class VI100_ModeSwitchingTransients : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);

    bool TransientsWhenSwitchingBetweenRanges(const utl_IPinML& iPins);
};
