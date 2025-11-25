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

#include "dev/DcvTaskBase.h"

class HvSwitchTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	HvSwitchTest();
	virtual ~HvSwitchTest() {};

	virtual void InitParams(const utl_IPinML&);
	virtual void TaskSetup(const utl_IPinML&);
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskCleanup(const utl_IPinML&);
	virtual void UpdateCharParams(const utl_IPinML&);

	virtual void enableDiagMode(const utl_IPinML& iPins, bool enable);
	virtual void SetSTHVSwitch(LTXC::Core::Resource const & ucstRsrc,
			LTXC::Core::Resource const & gxRsrc, bool hv_state, bool lv_state);
	//virtual void setDriverBias(UTL::PinML const & gx1Pin, bool state);

private:

};

class DacAccuracy : public LTXC::DCVAPI::DcvTaskBase
{
public:
	DacAccuracy() {};
	virtual ~DacAccuracy() {};

	virtual void InitParams(const utl_IPinML&) {};
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskCleanup(const utl_IPinML&);
	virtual void UpdateCharParams(const utl_IPinML&) {};

private:

};
