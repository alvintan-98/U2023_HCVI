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
// Module: MPT_CalLevels.h
//
// Purpose: 
//
// History:
//          03/25/2013 Ravi Mirakhur  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#pragma once

#include "MPT_CalSupport.h"
#include "common/MPT_AdcTransfer.h"
#include "instruments/mpt/common/MPT_LevelsUtil.h"

//class MptCalfactorBase;


//class utl_IPinML;
//class TornadoDcvUtil; 
 
class MPT_LevelsVIHCal : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_LevelsVIHCal();
		virtual ~MPT_LevelsVIHCal();
};

class MPT_LevelsVILCal : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_LevelsVILCal();
		virtual ~MPT_LevelsVILCal();

};

class MPT_LevelsVTTCal : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_LevelsVTTCal();
		virtual ~MPT_LevelsVTTCal();
};
class MPT_LevelsANINCal : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void ConnectAnalogInToCalBus(const utl_IPinML& iPins,TornadoDcvUtil *dcvUtil);
	  void DisConnectAnalogInToCalBus(const utl_IPinML& iPins,TornadoDcvUtil *dcvUtil);

		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_LevelsANINCal();
		virtual ~MPT_LevelsANINCal();
};
class MPT_LevelsCVCal : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_LevelsCVCal();
		virtual ~MPT_LevelsCVCal();
};

bool MeasureCalLevels(const utl_IPinML& Pins,DCV::GenericDlog *dlog,TornadoDcvUtil *dcvUtil,
			MPTLevelsUtil  *levelsUtil, char * comment1,MPTLevelsUtil::LevelType LT,
			DCV::MptCalfactorBase &LevelsCalData, AdcTransferBase *pAdcbase, double voltage,
			std::vector<double> expectedValues1D,double specLo,double specHi,double tight_specLo,double tight_specHi,
			double Tight_range_Lo,double Tight_range_Hi,int testIndex, bool loadDftCal = true);

void ComputeLimits(double measVolts, double specLo,double specHi,double tight_specLo,double tight_specHi,
				double Tight_range_Lo,double Tight_range_Hi,double& high_Limit ,double& low_Limit );

void set_pinConfiguration(const utl_IPinML& pins,int wrData);
//void ConnectAnalogInToCalBus(const utl_IPinML& iPins,TornadoDcvUtil *dcvUtil);
void getStepBuffer(double high_test_pt,double Low_test_pt,int number_test_pts,double *test_Buffer);
//virtual void ConnectAnalogInToCalBus(const utl_IPinML& iPins,TornadoDcvUtil *dcvUtil);



