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
// Module: MPT_CalMeasureADC.h
//
// Purpose:
//
// History:
//          11/25/2012 Ravi Mirakhur  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "MPT_CalSupport.h"
#include "common/MPT_AdcTransfer.h"


class utl_IPinML;
class DcvMeter;

// this class is for ADC mesurement for cal
class MPT_CalMeasureADC : public AdcTransferBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual bool MeasureADC(const utl_IPinML& Pins);
//		virtual bool AcquireAndLogData(const utl_IPinML& Pins,double testpoint, double lowrange, double highrange,int increment_value);
		virtual bool AcquireAndLogData(const utl_IPinML& ThisCagePinMl, double testpoint, int adcRange,
					       int increment_value, double specLo, double specHi, DCV::MptCalfactorBase &MptAdcCalData);

		virtual void SaveCalDataToFile(int slot,int channel, double value);
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
		MPT_CalMeasureADC();
		virtual ~MPT_CalMeasureADC();
		int test_id;
		static int increment_value;
		//int slot;
  	int chan;
		int vectorIndex;
		int tstPtIndex;
		//int thctlslot;
		int thctlchan;


	private:

		bool CalculateOffsetandSave( const utl_IPinML& ThisSlotPinMl,UTL::FloatS1D& results,std::vector<double> meter_results,DCV::MptCalfactorBase &MptAdcCalData );
};

// measure ressistor
class MPT_CalMeasureResistor : public AdcTransferBase
{

	public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
	//virtual void InitParams(const utl_IPinML&);
	virtual bool MeasureResistor(const utl_IPinML& iPins);
	virtual void SaveCalDataToFile(int slot,int channel, double value);
	virtual bool DisconnectResistors(const utl_IPinML& iPins);
	virtual void TaskSetup(const utl_IPinML&);
	virtual void TaskCleanup(const utl_IPinML&);
	MPT_CalMeasureResistor();
	virtual ~MPT_CalMeasureResistor();

virtual bool MeasureResistorAndLogData(const utl_IPinML& iPins,int slot, TornadoDcvUtil::TornadoResistorHighConnections highconnection,TornadoDcvUtil::TornadoResistorLowConnections lowconnection,TornadoDcvUtil::TornadoCalBusConnections connectstate,DcvMeter::Measure_Range,DcvMeter::Measure_Type,double resolution,char* commentMsg,double res_val);
	int 	test_id;
	static int 	increment_value;
	int 	slot;
	int 	chan;
	static double resistor_resolution_low;
	static double resistor_resolution_high;
	static std::vector<double>resistor_results;

	private:
	bool saveResistorValuesToCalFile(const utl_IPinML& iPins,DCV::MptCalfactorBase &MptResistorCalData);

};

