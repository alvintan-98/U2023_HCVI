/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"

#include "CheckHvdp.h"

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:		Test_HVDP_ByPass_Mode_Output_Accuracy
//
// PARAMETERS:		Slot Number
//
// RETURN VALUE:	None
//
// PURPOSE:			
//              
//
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
CCV_STATE Test_HVDP_ByPass_Mode_Output_Accuracy ( UINT slot )
{
  double 	expectedHigh, expectedLow;
  double	ovi_measured_volts[1];
  double	amplitude, error;
  int		channel;
  char		buff[128], buff2[128], buff3[128];

  BOOL		testPassed = TRUE;

  if (tester->GetModeVarBool (BENCH_MODE))
  {
	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	ddp->ClearRelays ();
	hvdp->BoardInit (slot);	
	ovi->BoardInit (oviBoardSlot);
	ovi->ConnectLocalGroundSense (oviBoardSlot, OVI_RELAY_CLOSE);
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	ovi->SetCurrent (oviBoardSlot, 1, 0.0, 5.5, -2);
	ovi->GateOn(oviBoardSlot, 1);
	for (channel = 1; channel <= 16; channel = channel + 1) {
		sprintf (buff, "%d", channel);
		ddp->SetHVDPMode (buff, HVDP_BYPASS);
		ddp->PinRelayState (buff, DDP_DUT_DRV_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_DUT, DDP_RELAY_OPEN);
		ddp->PinRelay (buff, HVDP_CONNECT_BUS, DDP_RELAY_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_CLOSE);
		ddp->BurstEnableAt ("dc_level");
//		for (amplitude = -2.5; amplitude <= 24.5; amplitude = amplitude + 0.014) {	// 14mV is spec's resolution
		for (amplitude = -3; amplitude <= 26; amplitude = amplitude + 1) {			// 1 Volt increasement
			ddp->SetRef (buff, DDP_VIH, amplitude );
			WaitmSec(3);
			if (amplitude < 0) {
//				expectedHigh	= ((amplitude * 0.9875)	+ 0.250) / 5;   // Published Spec's
//				expectedLow		= ((amplitude * 1.0125)	- 0.250) / 5;   // Published Spec's
				expectedHigh	= ((amplitude * 0.99375) + 0.125) / 5;  // Manufacturing Spec (?) @ 50% Published Spec
				expectedLow		= ((amplitude * 1.00625) - 0.125) / 5;  // Manufacturing Spec (?) @ 50% Published Spec
			}
			else {
//				expectedLow		= ((amplitude * 0.9875)	- 0.250) / 5;   // Published Spec's
//				expectedHigh	= ((amplitude * 1.0125)	+ 0.250) / 5;   // Published Spec's
				expectedLow		= ((amplitude * 0.99375) - 0.125) / 5;  // Manufacturing Spec (?) @ 50% Published Spec
				expectedHigh	= ((amplitude * 1.00625) + 0.125) / 5;  // Manufacturing Spec (?) @ 50% Published Spec
			}
			ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
			error = 100 * ((ovi_measured_volts[0]) - (amplitude/5)) / (amplitude/5);
			sprintf (buff2, "ByPass Mode Ch %d Output Accuracy", channel);
			sprintf (buff3, "%% Gross Gain + Offsset Error = %.4f , At Input = %.4f V",error,amplitude/5);
			testPassed &= tester->DLog(AUTONUM, buff2, ovi_measured_volts[0], expectedLow, expectedHigh, U_V, buff3, slot, channel);
			if (!testPassed)
				break;
		}
		ddp->SetRef (buff, DDP_VIH, 0.0);
		ddp->ForceIdle ();
		ddp->PinRelay (buff, HVDP_CONNECT_DUT, DDP_RELAY_OPEN);
		ddp->PinRelay (buff, HVDP_CONNECT_BUS, DDP_RELAY_OPEN);
	}
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	ovi->GateOff(oviBoardSlot, 1);
	ovi->BoardInit (oviBoardSlot);
	ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN);
	ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_OPEN);

  }
  else
  { 
	tester->DLogTestMessage(0, "  Skipping Test_HVDP_ByPass_Mode_Output_Accuracy due to bench mode = FALSE");
  }

	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
