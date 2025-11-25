
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     VS1KDiagLib.cpp
/// \brief    Routine to execute when loading this library
/// 
/////////////////////////////////////////////////////////////////////////////////////


// temporary stuff
#include "linked/VS1KCheckAll.h"
#include "linked/VS1KCalAll.h"
#include "linked/VS1KVerifyAll.h"

#include "check/VS1KCheckIDProm.h"
#include "check/VS1KCheckFPGARev.h"
#include "check/VS1KCheckTemperature.h"
#include "check/VS1KCheckDatabusUniqueness.h"
#include "check/VS1KCheckResetTest.h"
#include "check/VS1KCheckAddressBusUniqueness.h"
#include "check/VS1KCheckBulkInterlock.h"
#include "check/VS1KCheckCableInterlock.h"
#include "check/VS1KCheckDUTSiteOn.h"
#include "check/VS1KCheckChannelDACUniqueness.h"
#include "check/VS1KCheckTemperatureSensor.h"
#include "check/VS1KCheckMeasureGround.h"
#include "check/VS1KCheckMeasureVREFs.h"
#include "check/VS1KCheckMeasureSupplies.h"
#include "check/VS1KCheckISinkTest.h"
#include "check/VS1KCheckBulkRef.h"
#include "check/VS1KCheckVProgIProg.h"
#include "check/VS1KCheckBulkHVEN.h"
#include "check/VS1KCheckSweepVProg.h"
#include "check/VS1KCheckSourceVRanges.h"
#include "check/VS1KCheckMeterFilter.h"
#include "check/VS1KCheckSourceBandwidthSettings.h"
#include "check/VS1KCheckIntegrOut.h"
#include "check/VS1KCheckSourceBandwidthRiseTime.h"
#include "check/VS1KCheckSourceBandwidthFallTime.h"
#include "check/VS1KCheckIClampEnable.h"
#include "check/VS1KCheckIClampGain.h"
#include "check/VS1KCheckCurrentMeasurement.h"
#include "check/VS1KCheckCurrentRanges.h"
#include "check/VS1KCheckAmmeterSupplyStability.h"
#include "check/VS1KCheckLoopbackSourceAndVoltmeter.h"
#include "check/VS1KCheckLoopbackBandwidthSettings.h"
#include "check/VS1KCheckSmallVoltages.h"
#include "check/VS1KCheckEnergyReserve.h"
#include "check/VS1KCheckEnergyThreshold.h"
#include "check/VS1KCheckDUTIO.h"

#include "cal/VS1KCalFV.h"
#include "cal/VS1KCalMV.h"
#include "cal/VS1KCalMI.h"

#include "verify/VS1KVerifyFV.h"
#include "verify/VS1KVerifyMV.h"
#include "verify/VS1KVerifyMI.h"




// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is called from the Dispatcher,
// when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
    // temporary
    taskFactory.Register<VS1KCheckAll> ("VS1KCheckAll");
    taskFactory.Register<VS1KCalAll> ("VS1KCalAll");
    taskFactory.Register<VS1KVerifyAll> ("VS1KVerifyAll");

	taskFactory.Register<VS1KCheckIDProm /*diagnostic class*/>
		("VS1KCheckIDProm");	// String that associated with diagnostic class. 
							// This string appears in xml file in DCV_TEST_CLASS field.

    taskFactory.Register<VS1KCheckFPGARev> ("VS1KCheckFPGARev");
    taskFactory.Register<VS1KCheckTemperature> ("VS1KCheckTemperature");
    taskFactory.Register<VS1KCheckDatabusUniqueness> ("VS1KCheckDatabusUniqueness");
    taskFactory.Register<VS1KCheckResetTest> ("VS1KCheckResetTest");
    taskFactory.Register<VS1KCheckAddressBusUniqueness> ("VS1KCheckAddressBusUniqueness");
    taskFactory.Register<VS1KCheckBulkInterlock> ("VS1KCheckBulkInterlock");
    taskFactory.Register<VS1KCheckCableInterlock> ("VS1KCheckCableInterlock");
    taskFactory.Register<VS1KCheckDUTSiteOn> ("VS1KCheckDUTSiteOn");
    taskFactory.Register<VS1KCheckChannelDACUniqueness> ("VS1KCheckChannelDACUniqueness");
    taskFactory.Register<VS1KCheckTemperatureSensor> ("VS1KCheckTemperatureSensor");
    taskFactory.Register<VS1KCheckMeasureGround> ("VS1KCheckMeasureGround");
    taskFactory.Register<VS1KCheckMeasureVREFs> ("VS1KCheckMeasureVREFs");
    taskFactory.Register<VS1KCheckMeasureSupplies> ("VS1KCheckMeasureSupplies");
    taskFactory.Register<VS1KCheckISinkTest> ("VS1KCheckISinkTest");
    taskFactory.Register<VS1KCheckBulkRef> ("VS1KCheckBulkRef");
    taskFactory.Register<VS1KCheckVProgIProg> ("VS1KCheckVProgIProg");
    taskFactory.Register<VS1KCheckBulkHVEN> ("VS1KCheckBulkHVEN");
    taskFactory.Register<VS1KCheckSweepVProg> ("VS1KCheckSweepVProg");
    taskFactory.Register<VS1KCheckSourceVRanges> ("VS1KCheckSourceVRanges");
    taskFactory.Register<VS1KCheckMeterFilter> ("VS1KCheckMeterFilter");
    taskFactory.Register<VS1KCheckSourceBandwidthSettings> ("VS1KCheckSourceBandwidthSettings");
    taskFactory.Register<VS1KCheckIntegrOut> ("VS1KCheckIntegrOut");
    taskFactory.Register<VS1KCheckSourceBandwidthRiseTime> ("VS1KCheckSourceBandwidthRiseTime");
    taskFactory.Register<VS1KCheckSourceBandwidthFallTime> ("VS1KCheckSourceBandwidthFallTime");
    taskFactory.Register<VS1KCheckIClampEnable> ("VS1KCheckIClampEnable");
    taskFactory.Register<VS1KCheckIClampGain> ("VS1KCheckIClampGain");
    taskFactory.Register<VS1KCheckCurrentMeasurement> ("VS1KCheckCurrentMeasurement");
    taskFactory.Register<VS1KCheckCurrentRanges> ("VS1KCheckCurrentRanges");
    taskFactory.Register<VS1KCheckAmmeterSupplyStability> ("VS1KCheckAmmeterSupplyStability");
    taskFactory.Register<VS1KCheckLoopbackSourceAndVoltmeter> ("VS1KCheckLoopbackSourceAndVoltmeter");
    taskFactory.Register<VS1KCheckLoopbackBandwidthSettings> ("VS1KCheckLoopbackBandwidthSettings");
    taskFactory.Register<VS1KCheckSmallVoltages> ("VS1KCheckSmallVoltages");
    taskFactory.Register<VS1KCheckEnergyReserve> ("VS1KCheckEnergyReserve");
    taskFactory.Register<VS1KCheckEnergyThreshold> ("VS1KCheckEnergyThreshold");
    taskFactory.Register<VS1KCheckDUTIO> ("VS1KCheckDUTIO");

	taskFactory.Register<VS1KCalFV> ("VS1KCalFV");
	taskFactory.Register<VS1KCalMV> ("VS1KCalMV");
	taskFactory.Register<VS1KCalMI> ("VS1KCalMI");
    
	taskFactory.Register<VS1KVerifyFV> ("VS1KVerifyFV");
	taskFactory.Register<VS1KVerifyMV> ("VS1KVerifyMV");
	taskFactory.Register<VS1KVerifyMI> ("VS1KVerifyMI");

	return true;
}


// OnLibraryUnload is optional.
extern "C" bool OnLibraryUnload()
{
	return true;
}
