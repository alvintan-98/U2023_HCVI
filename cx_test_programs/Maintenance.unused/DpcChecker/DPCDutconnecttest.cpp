// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2002 StepTech Inc.
// |
// | Checker Name : DPCChecker for Dynamic Digital Pin Card (956-0193-00)
// |
// | Software Module Name  :	DPCDutconnecttest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_svm_lvm_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module tests the DUT connect relay using the CALAC load board and pokee 
// | paddle test fixtures when in bench mode
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Jan-2001	DL.B created template  
// | 05-June-20002  BW	created test
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

#include "UilbDutSiteChecker.h"
#include "LbSupport.h"

enum DUTCONNECT_FACTORY {IN_FACTORY, IN_FIELD};
enum DUTCONNECT_BENCH	{BENCH_FALSE, BENCH_TRUE};

//void Fimvpmu (DDP_PMU_I_RANGE irange, double ForcemAmps, double * voltageMeasured);
//void Fvmipmu (DDP_PMU_I_RANGE irange, double ForceVolts, double * IMeasured);

//bool testDutRelaysFailed (int slot, double DutPathOhms_WhenClosed_Max, bool * allsixteenFailed);
//void shutDownOviDpc (void);

struct peBusTest{
		double 
		expectMax,
		expectMin,
		forceV;
		DDP_RELAY_STATE 
		pe_relay,
		bus_relay;
		DDP_PMU_I_RANGE PMUrange;
		char peBusTestMsg[128];
}; 

//DUT IO test function moved to UilbDpcHvdpDsqTest.cpp
//along with its local functions (Fimvpmu, Fvmipmu, testDutRelaysFailed,shutDownOviDpc)
CCV_STATE DPCDutconnecttest(int slot, int dlogNumber)
{
    trumped_result rslt = UilbHvdpOrDpcTest(slot);
    if (rslt != Fail_result)
    {
        return CCV_PASSED;
    }
    return CCV_FAILED;
} // DPCDutconnecttest

void initPeBusTestData (peBusTest *pbt)
{
	// for PE and Bus relay tests
	pbt->bus_relay = DDP_RELAY_CLOSE;
	pbt->pe_relay = DDP_RELAY_CLOSE;
	if (tester->GetModeVarBool (FACTORY_TEST_MODE))
	{
		pbt->expectMax = 55;
		pbt->expectMin = 45;
	}
	else
	{
		pbt->expectMax = 60;
		pbt->expectMin = 40;
	}

	pbt->PMUrange = DDP_I_RANGE_40MA;
	pbt->forceV = 1.0;
	sprintf (pbt->peBusTestMsg, "Pin Driver Relay closed, PMU Bus Relay closed.");
	pbt++;

	pbt->bus_relay = DDP_RELAY_CLOSE;
	pbt->pe_relay = DDP_RELAY_OPEN;
	pbt->expectMax = 1e12;
	pbt->expectMin = 1e6;
	pbt->forceV = 1.0;
	pbt->PMUrange = DDP_I_RANGE_100UA;
	sprintf (pbt->peBusTestMsg, "Pin Driver Relay open, PMU Bus Relay closed.");
	pbt++;

	pbt->bus_relay = DDP_RELAY_OPEN;
	pbt->pe_relay = DDP_RELAY_CLOSE;
	pbt->expectMax = 1e12;
	pbt->expectMin = 1e6;
	pbt->forceV = 1.0;
	pbt->PMUrange = DDP_I_RANGE_100UA;
	sprintf (pbt->peBusTestMsg, "Pin Driver Relay closed, PMU Bus Relay open.");
	pbt++;

	pbt->bus_relay = DDP_RELAY_OPEN;
	pbt->pe_relay = DDP_RELAY_OPEN;
	pbt->expectMax = 1e12;
	pbt->expectMin = 1e6;
	pbt->PMUrange = DDP_I_RANGE_100UA;
	pbt->forceV = 1.0;
	sprintf (pbt->peBusTestMsg, "Pin Driver Relay open, PMU Bus Relay open.");
}
