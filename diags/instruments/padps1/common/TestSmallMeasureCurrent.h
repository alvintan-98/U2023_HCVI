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
// Module: TestSmallMeasureCurrent.h
//
// Purpose:   PADPS1 current force check, cal, and verify
//            for current ranges less than 500uA (per sub-channel)
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class TestSmallMeasureCurrent : public LTXC::DCVAPI::DcvTaskBase
{
public:
		// inherited methods
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
		virtual void TaskSetup(const utl_IPinML&) {};
		virtual void TaskCleanup(const utl_IPinML& iPins);
		TestSmallMeasureCurrent() {};
		virtual ~TestSmallMeasureCurrent() {};
		// local methods
		static bool runtest(const utl_IPinML& iPins, int checkerMode);

private:
};


