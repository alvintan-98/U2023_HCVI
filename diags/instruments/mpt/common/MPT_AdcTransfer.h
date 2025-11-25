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
// File:        MPT_AdcTransfer.h
//
// History:     11/25/2012 Ravi Mirakhur  Rev. 1.0  Created
//
// Description:
// This file contains some of the common APIs between check,cal and verify
//
#include "dev/DcvTaskBase.h"
#include "genericDlog.h"
#include "DcvMeter.h"
#include "common/MPTDiagUtil.h"
class MPTLevelsUtil;
class TornadoDcvUtil;
class utl_IPinML;
class DcvMeter;
namespace UTL {
    class FloatM1D;
};
/*********************************************************************
 * AdcTransferBase is a base class for transfer measurement for ADC,
 * Resistirs and Vref/2 in checker, calibration and verify. Some of these
 * methods have implementation in the base class  and others are
 * implemented in the derived classes
 * *******************************************************************/
class AdcTransferBase : public LTXC::DCVAPI::DcvTaskBase
 {
	 	public:

		// served as a base for the Execute methods implemented
		// in derived classes for the diags
 		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);

		// DMM related methods
		void switch_meter_Volt_To_Ohm (void) {};
		double measure_meter_Volt (int slot,double simulated_value);
		void meter_setup();	
//		void meter_Disconnect(int slot);
		// THCTL related methods
		bool ForcePmuVoltage(const utl_IPinML& Pins,double testpoint);
		bool ForcePmuVoltage(unsigned int gpmuSlot,double testpoint);
		bool MeasurePmuVoltage(LTXC::Core::HWContext &hwc, int gpmuSlot, double& voltage);
		bool DisconnectMeterADCtoGnd(int slot, int chan);
		void DisconnectPmu(const utl_IPinML& iPins );
		void DisconnectPmu(unsigned int gpmuSlot );

		// ADC measure methods
		virtual bool MeasureADC(const utl_IPinML& Pins);
		//virtual bool MeasureVref2(const utl_IPinML& Pins);
		virtual bool MeasureResistors(const utl_IPinML& Pins);
		virtual bool DisconnectResistors(const utl_IPinML& Pins);


		//Save Calibration Data methods
		virtual void SaveCalDataToFile(int slot,int channel, double value);
		virtual void CompareCalData();  // compare the cal data with data store in cal file

		// Acquire and Log data from DMM or ADC or PPMU
		virtual bool AcquireAndLogData(const utl_IPinML& ThisCagePinMl,double testpoint,
																						int increment_value,double specLo,
																						double specHi,double tight_specLo,double tight_specHi,
			double Tight_range_Lo,double Tight_range_Hi	);


  	// PPMU measure and force methods
		bool MeasureResistorsWithMeter(const utl_IPinML& Pins,int slot);
		virtual bool MeasureResistorAndLogData(const utl_IPinML& iPins,int slot,
				 TornadoDcvUtil::TornadoResistorHighConnections highconnection,
			   TornadoDcvUtil::TornadoResistorLowConnections lowconnection,TornadoDcvUtil::TornadoCalBusConnections connectstate,
				 DcvMeter::Measure_Range measure_range,DcvMeter::Measure_Type measure_type,
				 double resolution,char* commentMsg, double expected_res_val);
		virtual bool CalculateStepsBuffer(double high_test_pt,double Low_test_pt,int number_test_pts,double *test_Buffer);
		virtual void  ConnectAnalogInToCalBus(const utl_IPinML& iPins,TornadoDcvUtil *dcvUtil);

		bool sim_mode;
	 	bool g_meterInitialized;     // flag for meter initialization
		bool status;                 // status returned true or false
		DCV::GenericDlog *dlog;      // Data log pointer
		TornadoDcvUtil *dcvUtil;     // pointer to DiagUtils
		MPTLevelsUtil  *levelsUtil;  // Levels utility class
	//	UTL::TornadoBoardCalData::FullList *calFileContainer;  // pointer to cal file container
		//constructor
		AdcTransferBase();          // construnctor for Base class
		//virtual destructor
		virtual	~AdcTransferBase();  // virtual destructor
		virtual void TaskSetup(const utl_IPinML&);
		virtual void TaskCleanup(const utl_IPinML&);
};

