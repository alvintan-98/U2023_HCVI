#pragma once

/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_CurrentClamp.h
//
// Purpose:   DPS1 Current Clamp check, cal, and verify
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"


class utl_IPinML;

class Dps1CurrentClampCCV : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);
    Dps1CurrentClampCCV() {};
    virtual ~Dps1CurrentClampCCV() {};

private:

};
