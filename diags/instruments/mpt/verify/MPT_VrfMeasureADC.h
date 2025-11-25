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
// Module: MPT_VrfMeasureADC.h
//
// Purpose:
//
// History:
//          11/25/2012 Ravi Mirakhur  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "common/MPT_AdcTransfer.h"


class utl_IPinML;

/**************************************************************************
 * this class is for ADC mesurement for verify
 ************************************************************************/
class MPT_VrfMeasureADC : public AdcTransferBase
{
	public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual bool MeasureADC(const utl_IPinML& Pins);
	virtual bool AcquireAndLogData(const utl_IPinML& ThisCagePinMl,double testpoint, int adcRange,
				       int increment_value,double specLo,double specHi,double tight_specLo,
				       double tight_specHi,double Tight_range_Lo,double Tight_range_Hi);

	virtual void TaskSetup(const utl_IPinML&);
	virtual void TaskCleanup(const utl_IPinML&);

	MPT_VrfMeasureADC();
	virtual ~MPT_VrfMeasureADC();
		int test_id;
		static int increment_value;
  	int chan;
		int tstPtIndex;
		int thctlchan;
};

/**********************************************************************************
 measure resistor for verify`
***********************************************************************************/
class MPT_VrfMeasureResistor : public AdcTransferBase
{
	public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
//	virtual void CompareCalData(); //TODO
	virtual void TaskSetup(const utl_IPinML&);
	virtual void TaskCleanup(const utl_IPinML&);
	virtual bool MeasureResistor(const utl_IPinML& iPins);
	virtual bool DisconnectResistors(const utl_IPinML& iPins);
	MPT_VrfMeasureResistor();
	virtual ~MPT_VrfMeasureResistor();

	bool CompareWithCalFileData(double measured_val);
	virtual bool MeasureResistorAndLogData(const utl_IPinML& iPins,int slot, TornadoDcvUtil::TornadoResistorHighConnections highconnection,TornadoDcvUtil::TornadoResistorLowConnections lowconnection,TornadoDcvUtil::TornadoCalBusConnections connectstate,DcvMeter::Measure_Range measure_range,DcvMeter::Measure_Type measure_type,double resolution,char* commentMsg, double expected_res_val);

	void getCalFileResistorData(int thisSlot);

	int 	test_id;
	static int 	increment_value;
	int slot;
	int chan;
	static double resistor_resolution_low;
	static double resistor_resolution_high;
	static std::vector<double>cal_resistor_results; // store results from calibration

};
