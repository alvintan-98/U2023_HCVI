#pragma once

/*************************************************************************\
* (c) Copyright 2021-2021, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_VoltageClampCal.cpp
//
// Purpose: Calibration of the VI100 voltage clamp of each channel.
//
// History:
//          09/14/2021  -Wayne Wang  -Rev. 1.0 Created
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"


class VI100_VoltageClampCal : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);
};
