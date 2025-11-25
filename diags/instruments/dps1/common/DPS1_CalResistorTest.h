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
// Module: DPS1_CalResistorTest.h
//
// Purpose:   DPS1 Cal Resistor check, cal, and verify
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"


class utl_IPinML;

class DPS1_CalResistorCCV : public LTXC::DCVAPI::DcvTaskBase
{
	int verbose;
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);
    DPS1_CalResistorCCV() {};
    virtual ~DPS1_CalResistorCCV() {};

private:

};
