#pragma once

/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_CurrentMeasure.h
//
// Purpose:   DPS1 Current measure check, cal, and verify
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;

class Dps1CurrentMeasureCommon : public LTXC::DCVAPI::DcvTaskBase
{
public:
		// inherited methods
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);
    Dps1CurrentMeasureCommon() {};
    virtual ~Dps1CurrentMeasureCommon() {};
		// local methods
    static bool runtest(const utl_IPinML& iPins, int checkerMode);

private:
};

