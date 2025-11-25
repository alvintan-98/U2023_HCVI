#pragma once

/*************************************************************************\
* (c) Copyright 2012, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_VrfLevels.h
//
// Purpose:
//
// History:
//          03/25/2013 Ravi Mirakhur  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "common/MPT_AdcTransfer.h"
#include "instruments/mpt/common/MPT_LevelsUtil.h"


class utl_IPinML;

class MPT_LevelsVIHVrf : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_LevelsVIHVrf();
		virtual ~MPT_LevelsVIHVrf();
};
class MPT_LevelsVILVrf : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_LevelsVILVrf();
		virtual ~MPT_LevelsVILVrf();

};

class MPT_LevelsVTTVrf : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_LevelsVTTVrf();
		virtual ~MPT_LevelsVTTVrf();
};
class MPT_LevelsANINVrf : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void ConnectAnalogInToCalBus(const utl_IPinML& iPins,TornadoDcvUtil *dcvUtil);
		void DisConnectAnalogInToCalBus(const utl_IPinML& iPins,TornadoDcvUtil *dcvUtil);
		bool MeasureANINLevels(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_LevelsANINVrf();
		virtual ~MPT_LevelsANINVrf();
};
class MPT_LevelsCVVrf : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		bool MeasureCVLevels(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_LevelsCVVrf();
		virtual ~MPT_LevelsCVVrf();
};

bool MeasureLevels(const utl_IPinML& Pins,DCV::GenericDlog *dlog,TornadoDcvUtil *dcvUtil,
MPTLevelsUtil  *levelsUtil, char * comment1,double voltage, double highrange, double lowrange  );
void set_pinConfiguration(const utl_IPinML& pins,int wrData);
void ComputeLimits(double measVolts, double specLo,double specHi,double tight_specLo,double tight_specHi,
                double Tight_range_Lo,double Tight_range_Hi,double& high_Limit ,double& low_Limit );

bool MeasureVrfLevels(const utl_IPinML& Pins,DCV::GenericDlog *dlog,TornadoDcvUtil *dcvUtil,MPTLevelsUtil  *levelsUtil, char * comment1,MPTLevelsUtil::LevelType LT, AdcTransferBase *pAdcbase, double voltage,std::vector<double> expectedValues1D,double specLo,double specHi,double tight_specLo,double tight_specHi,double Tight_range_Lo,double Tight_range_Hi,int testIndex	);

