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
// Module: MPT_ChkLevels.h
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
 
class MPT_LevelsVIHChk : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_LevelsVIHChk();
		virtual ~MPT_LevelsVIHChk();
	};
class MPT_LevelsVILChk : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_LevelsVILChk();
		virtual ~MPT_LevelsVILChk();

};

class MPT_LevelsVTTChk : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_LevelsVTTChk();
		virtual ~MPT_LevelsVTTChk();
};
class MPT_LevelsANINChk : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual bool ConnectAnalogInToCalBus(const utl_IPinML& iPins,TornadoDcvUtil *dcvUtil, bool connect = true);
		virtual bool DisconnectAnalogInToCalBus(const utl_IPinML& iPins, TornadoDcvUtil *dcvUtil);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_LevelsANINChk();
		virtual ~MPT_LevelsANINChk();
};

class MPT_ComparatorChk : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_ComparatorChk();
		virtual ~MPT_ComparatorChk();
};



bool MeasureLevels(const utl_IPinML& iPins,DCV::GenericDlog *dlog,
				TornadoDcvUtil *dcvUtil,MPTLevelsUtil  *levelsUtil,AdcTransferBase 
				*pAdcXbase,char * comment1,double specLo,double specHi,double tight_specLo,
				double tight_specHi,double Tight_range_Lo,double Tight_range_Hi,
		   double voltage,int increment_value, MPTLevelsUtil::LevelType levelType);


void set_pinConfiguration(const utl_IPinML& pins,int wrData);
//void getStepBuffer(double high_test_pt,double Low_test_pt,int number_test_pts,double *test_Buffer);

