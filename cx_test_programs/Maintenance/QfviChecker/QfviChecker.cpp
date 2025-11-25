/*************************************************************************\
* (c) Copyright 2011-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// =========================================================================
// Qfvi Checker Test Program file
// ========================================================================= 

#include "StdAfx.h"
#include "QfviChecker.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "UilbDutSiteChecker.h"

#include "TestIDRegistry.h"
#include "DcvPmu.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

bool g_sysPhx = false;

static bool g_disableFurtherTests = false;
static int  g_slot = -1;

static UINT GetSlotNumber();

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
	testExec = testExecutive;
	tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void InitializeTest() 
{
	const DcvPmu::PmuInfo *pmu_info;

	for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
	{
		if (qfvi->IsQfvi(i))
		{
		      g_slot=i; // initialize g_slot to the first available slot.
		      break;
		}
	}

	if (g_pmu != NULL)
	{
		if (g_pmu->init(g_slot) == true)
		{
			pmu_info = g_pmu->get_pmu_info();
			g_sysPhx = (pmu_info->pmu_type == DcvPmu::PHX_THCTL) ? true : false;
		}
	}
	setDcvDlogPntrs(localRegistry);
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{
	g_slot = slot;
	InitState( slot );
}


extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed at the end of each slot
	UINT slot = GetSlotNumber();
	return EndState( slot );
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
	delete tester;
}

static UINT GetSlotNumber()
{
	if (g_slot < 0) {
		g_disableFurtherTests = true;
	}
	return g_slot;
}

//------------------------------------
// QFVI Checker
//------------------------------------

extern "C" TESTAPP_API CCV_STATE ClampAlarmTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return ClampAlarmTest( slot );
}

extern "C" TESTAPP_API CCV_STATE DiagnosticRegisterTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return DiagnosticRegisterTest( slot );
}

extern "C" TESTAPP_API CCV_STATE EEPromTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return EEPromTest( slot );
}

extern "C" TESTAPP_API CCV_STATE FifoTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return FifoTest( slot );
}

extern "C" TESTAPP_API CCV_STATE ForceCurrentMeasCurrent()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return ForceCurrentMeasCurrent( slot );
}

extern "C" TESTAPP_API CCV_STATE FpgaIdTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return FpgaIdTest( slot );
}

extern "C" TESTAPP_API CCV_STATE GateOnOffTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return GateOnOffTest( slot );
}

extern "C" TESTAPP_API CCV_STATE IClampTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return IClampTest( slot );
}

extern "C" TESTAPP_API CCV_STATE InterlockFanTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	CCV_STATE testState = InterlockFanTest( slot );
	if(testState == CCV_FAILED)
	{
		g_disableFurtherTests = true;
		return CCV_ABORTED;
	}
	return testState;
}

extern "C" TESTAPP_API CCV_STATE MeasureVrangeTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return MeasureVrangeTest( slot );
}

extern "C" TESTAPP_API CCV_STATE PrePowerTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	CCV_STATE testState = PrePowerTest( slot );
	if(testState == CCV_FAILED)
	{
		g_disableFurtherTests = true;
		return CCV_ABORTED;
	}
	return testState;
}

extern "C" TESTAPP_API CCV_STATE RailTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	CCV_STATE testState = RailTest( slot );
	if(testState == CCV_FAILED)
	{
		g_disableFurtherTests = true;
		return CCV_ABORTED;
	}
	return testState;
}

extern "C" TESTAPP_API CCV_STATE TemperatureTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return TemperatureTest( slot );
}

extern "C" TESTAPP_API CCV_STATE VclampAutoTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return VclampAutoTest( slot );
}

extern "C" TESTAPP_API CCV_STATE VclampTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return VclampTest( slot );
}

extern "C" TESTAPP_API CCV_STATE VmonitorTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return VmonitorTest( slot );
}

extern "C" TESTAPP_API CCV_STATE BandwidthTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return BandwidthTest ( slot );
}

extern "C" TESTAPP_API CCV_STATE CalRelayDVMTest()
{
	//UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return CCV_NOT_RUN;//CalRelayDVMTest( slot );
}

extern "C" TESTAPP_API CCV_STATE CalRelayTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	CCV_STATE testState = CalRelayTest( slot );
	if(testState == CCV_FAILED)
	{
		g_disableFurtherTests = true;
		return CCV_ABORTED;
	}
	return testState;
}

extern "C" TESTAPP_API CCV_STATE CalResRelayTest()
{
	//UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return CCV_NOT_RUN;//CalResRelayTest( slot );
}

extern "C" TESTAPP_API CCV_STATE CompensationTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	if (!g_sysPhx)
	    return CompensationTest( slot );
	else
		return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE CreditCheck()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return CreditCheck( slot );
}

extern "C" TESTAPP_API CCV_STATE DutIoTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	CCV_STATE testState = DutIoTest( slot );
	if(testState == CCV_FAILED)
	{
		g_disableFurtherTests = true;
		if (!g_sysPhx)
			return CCV_ABORTED;
	}
	return testState;
}

extern "C" TESTAPP_API CCV_STATE ContactResistance()
{
	UINT slot = GetSlotNumber();
	CCV_STATE testState = ContactResistance( slot );
	if(testState == CCV_FAILED)
		g_disableFurtherTests = true;
	return testState;
}

extern "C" TESTAPP_API CCV_STATE Resistance()
{
	UINT slot = GetSlotNumber();
	CCV_STATE testState = Resistance( slot );
	if(testState == CCV_FAILED)
		g_disableFurtherTests = true;
	return testState;
}

extern "C" TESTAPP_API CCV_STATE ForceCurrentMeasCurrentCalR()
{
	//UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return CCV_NOT_RUN;//ForceCurrentMeasCurrentCalR( slot );
}

extern "C" TESTAPP_API CCV_STATE ForceCurrentMeasCurrentChanToChan()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return ForceCurrentMeasCurrentChanToChan( slot );
}

extern "C" TESTAPP_API CCV_STATE ForceCurrentMeasCurrentDVM()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return ForceCurrentMeasCurrentDVM( slot );
}

extern "C" TESTAPP_API CCV_STATE ForceCurrentMeasCurrentOVI()
{
	//UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return CCV_NOT_RUN;//ForceCurrentMeasCurrentOVI( slot );
}

extern "C" TESTAPP_API CCV_STATE ForceVMeasureVAutoTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return ForceVMeasureVAutoTest( slot );
}

extern "C" TESTAPP_API CCV_STATE ForceVMeasureVDvmTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return ForceVMeasureVDvmTest( slot );
}

extern "C" TESTAPP_API CCV_STATE ForceVMeasureVFloatTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return ForceVMeasureVFloatTest( slot );
}

extern "C" TESTAPP_API CCV_STATE ForceVMeasureVIrangeTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return ForceVMeasureVIrangeTest( slot );
}

extern "C" TESTAPP_API CCV_STATE ForceVMeasureVTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return ForceVMeasureVTest( slot );
}

extern "C" TESTAPP_API CCV_STATE ForceVMeasZeroITest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return ForceVMeasZeroITest( slot );
}

extern "C" TESTAPP_API CCV_STATE ForceVoltageCurrent1P5Continuious()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return ForceVoltageCurrent1P5Continuious( slot );
}

extern "C" TESTAPP_API CCV_STATE FullLoadTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return FullLoadTest( slot );
}

extern "C" TESTAPP_API CCV_STATE IClampChanToChan()
{
	//UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return CCV_NOT_RUN;//IClampChanToChan( slot );
}

extern "C" TESTAPP_API CCV_STATE IclampFuncTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return IclampFuncTest( slot );
}

extern "C" TESTAPP_API CCV_STATE ImonitorTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return ImonitorTest( slot );
}

extern "C" TESTAPP_API CCV_STATE MeasAverageCurrent()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return MeasAverageCurrent( slot );
}

extern "C" TESTAPP_API CCV_STATE MeasAverageVoltage()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return MeasAverageVoltage( slot );
}

extern "C" TESTAPP_API CCV_STATE MeasureFilterTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return MeasureFilterTest( slot );
}

extern "C" TESTAPP_API CCV_STATE NoiseTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return NoiseTest( slot );
}

extern "C" TESTAPP_API CCV_STATE ParallelIshareTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	if (g_sysPhx)
		return ParallelIshareTestQFVIx( slot );
	else
		return ParallelIshareTest( slot );
}

extern "C" TESTAPP_API CCV_STATE SyncBusTest()
{
	UINT slot = GetSlotNumber();
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}
	return SyncBusTest( slot );
}

extern "C" TESTAPP_API CCV_STATE CheckerInit() 
{
	// This is the first test; it is Mandatory
	g_disableFurtherTests = false; // The rest of the tasks will not run without this
	UINT slot = GetSlotNumber();
	CCV_STATE testState = CheckerInit( slot );
	if(testState == CCV_FAILED)
	{
		g_disableFurtherTests = true;
		return CCV_ABORTED;
	}
	return testState;
}

extern "C" TESTAPP_API CCV_STATE CheckerCleanUp() 
{
	UINT slot = GetSlotNumber();
	return CheckerCleanUp( slot );
}

extern "C" TESTAPP_API CCV_STATE SmartMatrixTest()
{
        UINT slot = GetSlotNumber();
        if(g_disableFurtherTests){
                return CCV_NOT_RUN;
        }
        return SmartMatrixTest( slot );
}

extern "C" TESTAPP_API CCV_STATE TransientDetectTest()
{
        UINT slot = GetSlotNumber();
        if(g_disableFurtherTests){
                return CCV_NOT_RUN;
        }
        return TransientDetectTest( slot );
}

extern "C" TESTAPP_API CCV_STATE CurrentLimiterTest()
{
        UINT slot = GetSlotNumber();
        if(g_disableFurtherTests){
                return CCV_NOT_RUN;
        }
        return CurrentLimiterTest( slot );
}
