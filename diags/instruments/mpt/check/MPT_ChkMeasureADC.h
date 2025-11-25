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
// Module: MPT_ChkMeasureADC.h
//
// Purpose: Checker ADC volatage measurement 
//          
// History:
//          11/25/2012 Ravi Mirakhur  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "common/MPT_AdcTransfer.h"

class TornadoDcvUtil;
class utl_IPinML;

// this class is for ADC mesurement for checker
class MPT_ChkMeasureADC : public AdcTransferBase
{	
	public:
		
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
	virtual void TaskSetup(const utl_IPinML&);
	virtual void TaskCleanup(const utl_IPinML&);

	virtual void InitParams(const utl_IPinML&);
	virtual bool MeasureADC(const utl_IPinML& Pins); 
	virtual bool AcquireAndLogData(const utl_IPinML& ThisCagePinMl,double testpoint, int adcRange,
				       int increment_value,double specLo,
				       double specHi,double tight_specLo,double tight_specHi,
				       double Tight_range_Lo,double Tight_range_Hi);

	virtual void UpdateCharParams(const utl_IPinML&);
	MPT_ChkMeasureADC();
	virtual ~MPT_ChkMeasureADC();

	static int increment_value;
};


// measure vref2
class MPT_ChkMeasureVref2 : public AdcTransferBase
{
	public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
	virtual void TaskSetup(const utl_IPinML&);
	virtual void TaskCleanup(const utl_IPinML&);
	virtual bool MeasureVref2(const utl_IPinML& iPins);
	MPT_ChkMeasureVref2();
	virtual	~MPT_ChkMeasureVref2();
};

// measure ressistor
class MPT_ChkMeasureResistor : public AdcTransferBase
{
	public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
	virtual void TaskSetup(const utl_IPinML&);
	virtual void TaskCleanup(const utl_IPinML&);
	virtual void InitParams(const utl_IPinML&);
	virtual bool MeasureResistors(const utl_IPinML& iPins);
	virtual bool DisconnectResistors(const utl_IPinML& Pins);
	virtual void UpdateCharParams(const utl_IPinML&);
	MPT_ChkMeasureResistor();
	virtual ~MPT_ChkMeasureResistor();
		
	private:
	double ComputeResitor(double ForcePPMUVoltage, UTL::FloatM1D& MeasuredPPMUVoltage);
	void 	 ResistorLogData(const utl_IPinML& iPins, char* comment, double forceCurrentValue, double Irange, int resistorValue);

	int	test_id;
	int 	increment_value;
	int 	slot;
	int 	chan;
	double ForceVoltage;
};

