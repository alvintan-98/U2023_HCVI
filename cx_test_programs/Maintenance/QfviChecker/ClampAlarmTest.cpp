//******************************************************************************
//
//  Module : ClampAlarmTest.cxx
//  Purpose: Source file for ClampAlarmTest
//
// Revision History:
//   20110622 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110426 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"

extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static UINT g_pmuChan1 = VI_CHAN1;

//File global variables initialization

void loadClampAlarmTestParams()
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
CCV_STATE ClampAlarmTest( UINT slot )
{
	loadClampAlarmTestParams();
  int channel;
  bool Clamped;
  int A_state;

  int setup_time = 20;

  char msg[256];

  bool overall_result = true;

  tester->DLogTestTitle("qfvi_ck: Clamp_Alarm_Test");

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);
  UINT sbaSlot = SbaSlotForCageSlot(slot);

  StiSba *sba = NULL;
  if (!g_sysPhx)
  {
	  sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
	  // Initialize SBA board
	  sba->BoardInit(sbaSlot);
  }

  // Initialize board
  qfvi-> BoardInit(slot);
  qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

  // **** Clamp Alarms Definitions *************
  // A_state = qfvi->ClampAlarms( slot, channel);
  //  A_state = 0, No Alarms
  //  A_state = 1, POSITIVE Alarm
  //  A_state = 2, NEGATIVE Alarm

  // Connect LF to GND
  if (!g_sysPhx)
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  /* Test +/- Voltage clamp Alarm in FI mode */
  for (channel = StartChannel ; channel <= EndChannel ; channel++)
       {

            if (RESET_PUSHED())
                break;

            // Connect Channel LF to GND
            qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

            // Set the Rail supply voltage to +/-15V
            qfvi-> SetPowerRails(slot, channel, -15.0, 15.0);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
            qfvi -> WaitForRailsReady(slot, channel);

            // Set Band Width (BW) and Cap Compensation (CC) gain
            qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

            // Set Clamps
            qfvi-> SetIClamps(slot, channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
            qfvi-> SetVClamps(slot, channel, 4.0, -1.0, (VrngeMax[QFVI_VRNGE_10V]));

            //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
            qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, 10.0);

            /* Test +Voltage clamp Alarm in FI mode */
            qfvi-> SetCurrent(slot, channel, 0.001, (IrngeMax[QFVI_IRNGE_5MA]), QFVI_AMP_METER_COMP_OFF);
            qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
			qfvi->ClearClampAlarms( slot, channel);

            if (EVt_CONNECTED_TO_TESTER)
                {
                    A_state = qfvi->ClampAlarms( slot, channel);
                }
            else
                {
                    A_state = 1;
                }

            snprintf(msg, sizeof(msg), "Plus Voltage Clamp Alarm");
			// TestID's start over on each channel
			overall_result &= tester->DLog(0, msg, A_state,
					1, 1,U_INT, "", slot, channel);
			qfvi->GateOff( slot, channel);

            qfvi-> SetVoltage(slot, channel, 0.0, 10.0, QFVI_AMP_METER_COMP_OFF);
            qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
            qfvi->ClearClampAlarms( slot, channel);

            if (EVt_CONNECTED_TO_TESTER)
                {
                    Clamped = qfvi->ClampAlarms( slot, channel);
                }
            else
                {
                    Clamped = 0;
                }

            snprintf(msg, sizeof(msg), "Plus Voltage Clamp Alarm Cleared");
			overall_result &= tester->DLog(AUTONUM, msg, Clamped,
					0, 0, U_INT, "", slot, channel);
            qfvi->GateOff( slot, channel);

            /* Test -Voltage clamp Alarm in FI mode */
            qfvi-> SetCurrent(slot, channel, -0.001, (IrngeMax[QFVI_IRNGE_5MA]), QFVI_AMP_METER_COMP_OFF);
            qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
            qfvi->ClearClampAlarms( slot, channel);

            if (EVt_CONNECTED_TO_TESTER)
                {
                    A_state = qfvi->ClampAlarms( slot, channel);
                }
            else
                {
                    A_state = 2;
                }

            snprintf(msg, sizeof(msg), "Minus Voltage Clamp");
			overall_result &= tester->DLog(AUTONUM, msg, A_state,
					2, 2, U_INT, "", slot, channel);
            qfvi->GateOff( slot, channel);

            qfvi-> SetVoltage(slot, channel, 0.0, 10.0, QFVI_AMP_METER_COMP_OFF);
            qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
            qfvi->ClearClampAlarms( slot, channel);

            if (EVt_CONNECTED_TO_TESTER)
                {
                    Clamped = qfvi->ClampAlarms( slot, channel);
                }
            else
                {
                    Clamped = 0;
                }

            snprintf(msg, sizeof(msg), "Minus Voltage Clamp Alarm Cleared");
			overall_result &= tester->DLog(AUTONUM, msg, Clamped,
					0, 0, U_INT, "", slot, channel);
            qfvi->GateOff( slot, channel);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

            // Disconnect Channel LF to GND
            qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

       }

  // Disconnect LF to GND
  if (!g_sysPhx)
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  /* Test +/- Current clamp Alarm in FV mode */


  if (g_sysPhx)
  {
	  /* Connect Qfvi channel HF to LF via the THCTL CalBus*/
	  g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
	  PhxXAdapterUtils::controlXAdapterCalRelays(slot,
			  true,  // force_hi,
			  false, // sense_hi,
			  true,  // force_low,
			  false, // sense_low,
			  false  // guard_hi
	  );
  }
  else
  {
	  /* Connect Qfvi channel to Ground and HF to LF via the SBA CalBus*/
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE);  //K4
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE);  //K3
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE); //K10
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //K8
	  //sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);  //K14
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

	  /* Connect the QFVI to the CAL bus and LF to GND*/
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
  }
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {

      if (RESET_PUSHED())
        break;

      /* Connect the channel to the CAL bus*/
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      // Set the Rail supply voltage to +/-15V
      qfvi-> SetPowerRails(slot, channel, -15.0, 15.0);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
      qfvi -> WaitForRailsReady(slot, channel);

      // Set Band Width (BW) and Cap Compensation (CC) gain
      qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

        // Set Clamps
        qfvi-> SetIClamps(slot, channel, 500.0e-6, -500.0e-6, (IrngeMax[QFVI_IRNGE_500UA]));
        qfvi-> SetVClamps(slot, channel, 10.0, -10.0, (VrngeMax[QFVI_VRNGE_25V]));

        //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
        qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, 10.0);

        /* Test +Current clamp Alarm in FV mode */
        qfvi-> SetVoltage(slot, channel, 0.5, 10.0, QFVI_AMP_METER_COMP_OFF);
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
        qfvi->ClearClampAlarms( slot, channel);

        if (EVt_CONNECTED_TO_TESTER)
            {
                A_state = qfvi->ClampAlarms( slot, channel);
            }
        else
            {
                A_state = 1;
            }

        snprintf(msg, sizeof(msg), "Plus Current Clamp Alarm");
        // TestID's start over on each channel
		overall_result &= tester->DLog(10000, msg, A_state,
				1, 1, U_INT, "", slot, channel);
        qfvi->GateOff( slot, channel);

        qfvi-> SetCurrent(slot, channel, 0.000, (IrngeMax[QFVI_IRNGE_500UA]), QFVI_AMP_METER_COMP_OFF);
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
        qfvi->ClearClampAlarms( slot, channel);

        if (EVt_CONNECTED_TO_TESTER)
            {
                Clamped = qfvi->ClampAlarms( slot, channel);
            }
        else
            {
                Clamped = 0;
            }

        snprintf(msg, sizeof(msg), "Plus Current Clamp Alarm Cleared");
		overall_result &= tester->DLog(AUTONUM, msg, Clamped,
				0, 0, U_INT, "", slot, channel);
        qfvi->GateOff( slot, channel);

        /* Test -Current clamp Alarm in FV mode */
        qfvi-> SetVoltage(slot, channel, -0.5, 10.0, QFVI_AMP_METER_COMP_OFF);
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
        qfvi->ClearClampAlarms( slot, channel);

        if (EVt_CONNECTED_TO_TESTER)
            {
                A_state = qfvi->ClampAlarms( slot, channel);
            }
        else
            {
                A_state = 2;
            }

        snprintf(msg, sizeof(msg), "Minus Current Clamp Alarm");
		overall_result &= tester->DLog(AUTONUM, msg, A_state,
				2, 2, U_INT, "", slot, channel);

        qfvi-> SetCurrent(slot, channel, 0.000, (IrngeMax[QFVI_IRNGE_500UA]), QFVI_AMP_METER_COMP_OFF);
        qfvi-> GateOn(slot, channel);

	qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
        qfvi->ClearClampAlarms( slot, channel);

        if (EVt_CONNECTED_TO_TESTER)
            {
                Clamped = qfvi->ClampAlarms( slot, channel);
            }
        else
            {
                Clamped = 0;
            }

        snprintf(msg, sizeof(msg), "Minus Current Clamp Alarm Cleared");
		overall_result &= tester->DLog(AUTONUM, msg, Clamped,
				0, 0, U_INT, "", slot, channel);
        qfvi->GateOff( slot, channel);

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


      }//channel

  /* disconnect the Calbus. */
  if (g_sysPhx)
  {
	  /* disconnect the QFVI from the CAL bus and let it float. */
	  PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
	  g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
  }
  else
  {
	  /* disconnect the QFVI from the CAL bus and let it float. */
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 & K7
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1

	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN);  //K4
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);  //K3
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); //K10
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //K8
  }
  //sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);  //K14
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  // Initialize board
  qfvi-> BoardInit(slot);
  if (!g_sysPhx)
	  sba->BoardInit(sbaSlot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);  // Let Power supply rails settle

	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // ClampAlarmTest(Slot) */

