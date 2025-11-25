#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "HvdpChecker.h"

#ifndef WIN32
#include "TraceMessage.h"
#include "DLog.h"
#endif

// Local Utility programs

int HvdpDriveMode (int slot, double pin_vil, double pin_vih, DDP_PIN_VALUE pin_data);
void HvdpDriveModeCleanUp (void);

/////////////////////////////////////////////////////////////////////////////
//  
// The Hvdp DC Gain Accuracy Test in the Drive mode.
// If the input is connected to dpc output and driven by forcing voltage on a dpc pin.  
// The expected gain is 5, so the output measured should be 2.5 (i.e. 5 x 0.5)
// The drive voltages are measured through all the PMU output connections 
//
//		CONNECT_DUT_LOAD	i.e. PMU to DUT Load,
//		CONNECT_CAL_FORCEH	i.e. PMU to Force High,
//		CONNECT_PMU_ABUS4	i.e. PMU to Analog Bus 4,
//		CONNECT_PMU_ABUS3	i.e. PMU to Analog Bus 3,
//		CONNECT_PMU_ABUS2	i.e. PMU to Analog Bus 2,
//		CONNECT_PMU_ABUS1	i.e. PMU to Analog Bus 1, 
//
//		with CONNECT_CAL_FORCEL	i.e. PMU to Force Low,
//
////////////////////////////////////////////////////////////////////////////////

void HvdpDCGainTest (int slot)
{
	return;
} 

// Local Utility programs

int HvdpDriveMode (int slot, double pin_vil, double pin_vih, DDP_PIN_VALUE pin_data)
{
	return TRUE;
}


void HvdpDriveModeCleanUp (void)
{
}

BOOL HvdpCompModeStart(void)
{
	return TRUE;
}
