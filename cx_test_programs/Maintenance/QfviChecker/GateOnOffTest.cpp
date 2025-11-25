//******************************************************************************
//
//  Module : GateOnOffTest.cxx
//  Purpose: Source file for GateOnOffTest
//
// Revision History:
//   20110622 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110421 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"

extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;

//File global variables initialization
void loadGateOnOffTestParams()
{
	if(tester->GParmExists("StartChannel")){
		StartChannel = tester->GetGParmInt("StartChannel");
	}
	if (!g_sysPhx)
	{
		if(tester->GParmExists("EndChannel"))
			EndChannel = tester->GetGParmInt("EndChannel");
	}
	else
	{
		if(tester->GParmExists("EndChannel_QFVIx"))
			EndChannel = tester->GetGParmInt("EndChannel_QFVIx");
		else
			EndChannel = EndChannel_QFVIx;
	}
}

//------------------------------------------------------------------------------
CCV_STATE GateOnOffTest( UINT slot )
{
	loadGateOnOffTestParams();
  int channel;
  BOOL Gate_off_state, Gate_on_state;
  double forceV;
  double vmax;
  double vrail_pos;
  double vrail_neg;

  double GuardBand_val;
  double GuardBandChecker = 1.0;
  double GuardBandCal = 1.0;
  double tolerance;

  int setup_time = 15;

  double measureV = 0.0;
  char msg[512];

	bool overall_result = true;
	int testID;

  /* Get the OP variables */
  Get_OptoolModVars(); 

	tester->DLogTestTitle("qfvi_ck: Gate_Test");

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  /* Guardband initialization/definition */
  GuardBand_val = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

  // Initialize board
  qfvi-> BoardInit(slot);
    qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

  /* Check inital state of Gate On/Off */
  for (channel = StartChannel ; channel <= EndChannel ; channel++)
  {

      if (RESET_PUSHED())
        break;

      snprintf(msg, sizeof(msg), "Gate ON_OFF state, IsGatedOn");

      Gate_on_state = qfvi->IsGatedOn( slot, channel);
		// Use the same TestID's for each channel
		overall_result &= tester->DLog(0, msg, Gate_on_state,
				0, 0, U_INT, "", slot, channel);

      snprintf(msg, sizeof(msg), "Gate ON_OFF state, IsGatedOff");

      Gate_off_state = qfvi->IsGatedOff( slot, channel);
		overall_result &= tester->DLog(AUTONUM, msg, Gate_off_state,
				1, 1, U_INT, "", slot, channel);

  }

  // Connect LF to GND
  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {
        if (RESET_PUSHED())
            break;

        // Connect Channel LF to GND
        qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        // Set Band Width (BW) and Cap Compensation (CC) gain
        qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

        forceV = 2.0;
        vmax = 2.5;

        //Set The Rail Supples
        vrail_pos = 25.0;
        vrail_neg = -25.0;

        qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);

        // Set Clamps
        qfvi-> SetIClamps(slot, channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
        qfvi-> SetVClamps(slot, channel, 25.0, -25.0, (VrngeMax[QFVI_VRNGE_25V]));


        //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
        qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);

        /* Check Measurement and Gate status with Gate OFF*/

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
           {
                qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
           }
        else
                measureV = 0.0;


        snprintf(msg, sizeof(msg), "Force V with Gate OFF");

		testID = 10000; // Use the same TestID's for each channel
        tolerance = Get_FvmvTolerance(0.0, vmax, GuardBand_val);
		overall_result &= tester->DLog(testID, msg, measureV,
				-tolerance, tolerance, U_V, "", slot, channel);

        snprintf(msg, sizeof(msg), "Gate ON_OFF state, IsGatedOn");

        Gate_on_state = qfvi->IsGatedOn( slot, channel);
		overall_result &= tester->DLog(AUTONUM, msg, Gate_on_state,
				0, 0, U_INT, "", slot, channel);

        snprintf(msg, sizeof(msg), "Gate ON_OFF state, IsGatedOff");

        Gate_off_state = qfvi->IsGatedOff( slot, channel);
		overall_result &= tester->DLog(AUTONUM, msg, Gate_off_state,
				1, 1, U_INT, "", slot, channel);

        /* Check Measurement and Gate status with Gate ON*/
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

        if (EVt_CONNECTED_TO_TESTER)
           {
               qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
           }
        else
              measureV = forceV;

        snprintf(msg, sizeof(msg), "Force V with Gate ON");

        tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand_val);
		overall_result &= tester->DLog(AUTONUM, msg, measureV,
				forceV - tolerance,
				forceV + tolerance,
				U_V, "", slot, channel);

        snprintf(msg, sizeof(msg), "Gate ON_OFF state, IsGatedOn");

        Gate_on_state = qfvi->IsGatedOn( slot, channel);
		overall_result &= tester->DLog(AUTONUM, msg, Gate_on_state,
				1, 1, U_INT, "", slot, channel);

        snprintf(msg, sizeof(msg), "Gate ON_OFF state, IsGatedOff");

        Gate_off_state = qfvi->IsGatedOff( slot, channel);
		overall_result &= tester->DLog(AUTONUM, msg, Gate_off_state,
				0, 0, U_INT, "", slot, channel);

        qfvi-> GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        // Disconnect Channel LF to GND
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        // Set  Rails and Clamps low
        qfvi-> SetPowerRails(slot, channel, -1.0, 1.0); //Set rails to low voltage
        qfvi-> SetVClamps(slot, channel, 1.0, -1.0, (VrngeMax[QFVI_VRNGE_2P5V]));
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);

  }//channel

  // Disconnect LF to GND
  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


  // Initialize board
  qfvi-> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // GateOnOffTest(Slot)*/

