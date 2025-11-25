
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
/// \file     ExampleVIDiag.cpp
/// \brief    Example code showing how a very simple diagnostic task might
//            look.
/// 
/////////////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <cstdlib>
#include "Unison.h"
#include "UnisonDiag.h"
#include "dev/PinSupport.h"
#include "ExampleVIDiag.h"

// These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/DcvApiMeter.h"
#include "dev/DcvApiPmu.h"

#include "vi_DiagApiTemplate.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool debugPrint()
{
	// static causes local variable to be "set on first call".
	// After first call, change this variable in the debugger
	static bool debug_enable = (getenv("LTXC_DEBUG_EXAMPLEVIDIAG") != 0);
	return debug_enable;
}

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void ExampleVIDiag::InitParams(const utl_IPinML&)
{
	if (debugPrint()) std::cout << "ExampleVIDiag::InitParams(const utl_IPinML&)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void ExampleVIDiag::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "ExampleVIDiag::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus ExampleVIDiag::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "ExampleVIDiag::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);

	
	// Checking accessability of 3rd party physical driver objects from 
	// 3rd party diags library.
	
	// Calling 3rd party driver's global function.
	int iParam = UTDiagApi_GlobalFunction(20);
	
	// Calling 3rd party driver's class member function.
	UTDiagApi_Class& utDiagApiObj = UTDiagApi_Class::GetInstance();
	iParam = utDiagApiObj.MemberFunc(21);


	// Generic Driver API's require a PinML object, so convert:
	UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 

	DcvPmu *gpmu = new DcvPmu();
	PinMLIter pinIter = pins.Begin(); // 3PTODO: Isn't pinIter (or ipinIter) redundant?
	bool dlogPassed(true);
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter, ++pinIter)
	{
		int slot    = (*ipinIter).GetBoardSlot();
		int channel = (*ipinIter).GetBoardChannel();

		// The PMU only needs to be initialized once per test, not once per pin.
		// Since the slot number is related to the pin list, it's convenient, but
		// inefficient, to init the PMU here.  If the test spans multiple crates /
		// modules / IMA's, then each PMU must be initialized.  
		// Also note that the generic PMU software knows how to find the correct
		// PMU, given the 'slot' for the instrument being tested.
		gpmu->init(slot);

		// Force 5V, with current limit = 0.1A
		const double vForce      = 5.0;
		const double vForceRange = 5.0;
		const double iLimit      = 0.1;
		const double iRange      = 0.1;
		gpmu->force(slot, 1, vForce, vForceRange, iLimit, iRange,  DcvPmu::ForceVoltage);
		gpmu->close_relay_cal_bus(slot, 1);
		gpmu->gate_on(slot, 1);

		// Now, measure the PMU Voltage using the selected VI channel.
		// This example uses Unison generic driver syntax for simplicity.  It's
		// also acceptable to call physical driver properties via the property
		// manager.

		// This DMM pin is used to specify a cal bus connection.
		//PinML   MyDMMPin("Slot208_DMM_1");
		//The below code is commented out because SYS.Connect() requires an implementation
		//of the xxx_PR_ABUS_CONNECT_QUERY property, which the example physical driver is
		//lacking.
		//SYS.Connect (	*pinIter,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
		//	MyDMMPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);

		// Since the diag PMU is forcing (not the VI), there's no need to GATE_ON.
		// VI.Gate( (*pinIter), VIGateStateS(VI_GATE_ON) );

		VI.StartMeasure( (*pinIter), VIMeasureTypeS(VI_MEASURE_V),
			VIMeasureModeS(VI_MEASURE_AVERAGE),
			FloatS(vForceRange) /* Range     */,
			UnsignedS(1)        /* # samples */,
			FloatS(0.001)         /* delay     */ );

		FloatM measAverageValue  (0.0);

		// Use UTL_VOID instead of simulation value to make this call to reach 
		// dummy_VI_READ_MEASURE_AVERAGE:Read() from the physical driver. 
		// (It does not when we use simulation value)
		// That Read() method will also increment the total measurements 
		// counter used for API testing purposes.
		VI.ReadMeasureAverage( (*pinIter), measAverageValue, UTL_VOID /*FloatM(vForce)*/ /*sim Value*/);
		
		// Datalog here:
		double expect(0.0), lowLimit(0.0), highLimit(0.0);
		DiagSupportAPI::GetTaskLimits("Test100", expect, lowLimit, highLimit, 0.0, 0.0, 0.0);
		const int testID = 100;
		dlogPassed &= DLOG::DLog(testID, slot, channel,
			measAverageValue[SITE_1],       // diags are single-site
			vForce,                         // expected value
			vForce * 0.90, vForce * 1.10,   // lower & upper limits
			DLOG::DLOG_SCALE_NONE,
			DLOG::DLOG_UNIT_VOLT,
			"Vmeasure Test");

		VI.ClearMeasurements((*pinIter));

		VI.Disconnect( (*pinIter) );
		//VI.Gate((*pinIter), VI_GATE_OFF_LOZ );

	}  // for ipinIter
		
	UTDiagApi_PrintTotalMeasurementsDone();

	// This shows why and how to use the return value from DLOG::Dlog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void ExampleVIDiag::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "ExampleVIDiag::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void ExampleVIDiag::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "ExampleVIDiag::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
