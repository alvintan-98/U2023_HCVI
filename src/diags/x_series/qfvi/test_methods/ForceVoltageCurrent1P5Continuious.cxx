//******************************************************************************
//
//  Module : ForceVoltageCurrent1P5Continuious.cxx
//  Purpose: Source file for ForceVoltageCurrent1P5Continuious
//
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110629 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//   20110614 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//     Now The load channel contributes to the testID to avoid
//    'comment change' Error is STDF file. Removed redundant comments.
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"

extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static int  NumberPoints = 1;
static bool EnableDatalog_Normal_mode_10mS = false;
static bool EnableDatalog_Normal_mode_200mS = false;
static bool EnableDatalog_FV_0V_1P5A_continuous = false;
static bool EnableDatalog_FV_0V_N1P5A_continuous = false;
static bool EnableDatalog_FV_4V_1P5A_continuous = false;
static bool EnableDatalog_FV_4V_N1P5A_continuous = false;
static bool EnableDatalog_FV_N4V_1P5A_continuous = false;

void loadForceVoltageCurrent1P5ContinuiousParams()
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
	if(tester->GParmExists("NumberPoints")){
		NumberPoints = tester->GetGParmInt("NumberPoints");
	}
	if(tester->GParmExists("EnableDatalog_Normal_mode_10mS")){
		EnableDatalog_Normal_mode_10mS = tester->GetGParmBool("EnableDatalog_Normal_mode_10mS");
	}
	if(tester->GParmExists("EnableDatalog_Normal_mode_200mS")){
		EnableDatalog_Normal_mode_200mS = tester->GetGParmBool("EnableDatalog_Normal_mode_200mS");
	}
	if(tester->GParmExists("EnableDatalog_FV_0V_1P5A_continuous")){
		EnableDatalog_FV_0V_1P5A_continuous = tester->GetGParmBool("EnableDatalog_FV_0V_1P5A_continuous");
	}
	if(tester->GParmExists("EnableDatalog_FV_0V_N1P5A_continuous")){
		EnableDatalog_FV_0V_N1P5A_continuous = tester->GetGParmBool("EnableDatalog_FV_0V_N1P5A_continuous");
	}
	if(tester->GParmExists("EnableDatalog_FV_4V_1P5A_continuous")){
		EnableDatalog_FV_4V_1P5A_continuous = tester->GetGParmBool("EnableDatalog_FV_4V_1P5A_continuous");
	}
	if(tester->GParmExists("EnableDatalog_FV_4V_N1P5A_continuous")){
		EnableDatalog_FV_4V_N1P5A_continuous = tester->GetGParmBool("EnableDatalog_FV_4V_N1P5A_continuous");
	}
	if(tester->GParmExists("EnableDatalog_FV_N4V_1P5A_continuous")){
		EnableDatalog_FV_N4V_1P5A_continuous = tester->GetGParmBool("EnableDatalog_FV_N4V_1P5A_continuous");
	}
}

//------------------------------------------------------------------------------
CCV_STATE ForceVoltageCurrent1P5Continuious( UINT slot )
{
	loadForceVoltageCurrent1P5ContinuiousParams();
  int test_channel;//load_channel; - unused
  int load_channelA = 0, load_channelB = 0, load_channelC = 0;
	//int irange; - unused;
	//int points; - unused
  double imax = IrngeMax[QFVI_IRNGE_5A];
  double vmax = VrngeMax[QFVI_VRNGE_10V];
  double forceV;
  double forceI;
  double Iclamp;

  double GuardBand;
  double GuardBandChecker = 0.95; //95%
  double GuardBandCal = 0.04166667;
  double tolerance;

  double measured_tt_ch = 0.0;
	//double measured_ld_ch = 0.0; - unused
  double measured_ld_chA = 0.0;
  double measured_ld_chB = 0.0;
  double measured_ld_chC = 0.0;

	//double duty_cycle = 0.0; - unused
  double duty_cycle_start = 0.0;
  double duty_cycle_wait = 0.0;
	//double duty_cycle_sample1 = 0.0; - unused
	//double duty_cycle_sample2 = 0.0; - unused
	//double duty_cycle_sample3 = 0.0; - unused
	//double duty_cycle_sample4 = 0.0; - unused
	//double duty_cycle_sample5 = 0.0; - unused
	//double duty_cycle_sample6 = 0.0; - unused
	//double duty_cycle_sample7 = 0.0; - unused

  int Clamp_Alarm_state;
  int Gate_Alarm_state;
 
  int Clamp_Alarm_stateA;
  int Gate_Alarm_stateA;
  int Clamp_Alarm_stateB;
  int Gate_Alarm_stateB;
  int Clamp_Alarm_stateC;
  int Gate_Alarm_stateC;

  int meas_time = 200;

  char msg[256];

	bool overall_result = true;

  /* Get the OP variables */
  Get_OptoolModVars(); 

  // =========================================================================
  // This test will do the following:
  //     Force 0V and source 1.5Amps into 2 load channels, when not in continuous mode for a long period of time.
  //     Force 0V and source 1.5Amps continuous into 2 load channels.
  //     Force 0V and source -1.5Amps continuous into 2 load channels.
  //     Force 3V and source 1.5Amps continuous into 2 load channels.
  //     Force -3V and source -1.5Amps continuous into 2 load channels.
  //     Force 3V and sink -1.5Amps continuous into 2 load channels, causing Alarms.
  //     Force -3V and sink 1.5Amps continuous into 2 load channels, causing Alarms.
  // 
  //    Note this test is done in Auto mode due to the VoltageSupply mode requied by the 1.5A mode
  // 
  // ========================================================================= 

  // **** Alarms Definitions *************
  // Clamp_Alarm_state = qfvi->ClampAlarms( slot, channel);
  //  Clamp_Alarm_state = 0, No Alarms
  //  Clamp_Alarm_state = 1, POSITIVE Alarm
  //  Clamp_Alarm_state = 2, NEGATIVE Alarm
  //  Clamp_Alarm_state = 3, POSITIVE and NEGATIVE Alarm
  //  Clamp_Alarm_state = 4, No change in Clamp Alarm state
  // Gate_Alarm_state = qfvi->GateAlarms( slot, channel);
  //  Gate_Alarm_state = 0, No Alarms
  //  Gate_Alarm_state = 1, Gate Alarm
  //  Gate_Alarm_state = 2, Duty Alarm
  //  Gate_Alarm_state = 3, Gate and Duty Alarm
  //  Gate_Alarm_state = 4, No change in Gate Alarm state

	tester->DLogTestTitle("qfvi_ck: ForceV_ContinuousI_1P5_Test");

  /* Guardband initialization/definition */
  GuardBand = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  // Initialize board
  qfvi-> BoardInit(slot);
    qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

  if(!g_sysPhx)
  {
	  // Connect LF to GND
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
  }

  for ( test_channel = StartChannel ; test_channel <= EndChannel ; test_channel++)
  {
      if (RESET_PUSHED())
        break;

      

      if (test_channel == 1)
          {
            load_channelA = 2;
            load_channelB = 3;
            load_channelC = 4;
          }
      else if (test_channel == 2) 
          {
            load_channelA = 3;
            load_channelB = 4;
            load_channelC = 1;
          }
      else if (test_channel == 3) 
          {
            load_channelA = 4;
            load_channelB = 1;
            load_channelC = 2;
          }
      else if (test_channel == 4) 
          {
            load_channelA = 1;
            load_channelB = 2;
            load_channelC = 3;
          }
      else if (test_channel == 5)
          {
            load_channelA = 6;
            load_channelB = 7;
            load_channelC = 8;
          }
      else if (test_channel == 6)
          {
            load_channelA = 7;
            load_channelB = 8;
            load_channelC = 5;
          }
      else if (test_channel == 7)
          {
            load_channelA = 8;
            load_channelB = 5;
            load_channelC = 6;
          }
      else if (test_channel == 8)
          {
            load_channelA = 5;
            load_channelB = 6;
            load_channelC = 7;
          }


      /* Connect the Test channel and the load channels together */
      qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      // Set Band Width (BW) and Cap Compensation (CC) gain
      qfvi-> SetBandWidth(slot, test_channel, 5000.0, 0.0); // Set BW to 5K, CC to 0
      qfvi-> SetBandWidth(slot, load_channelA, 5000.0, 0.0); // Set BW to 5K, CC to 0
      qfvi-> SetBandWidth(slot, load_channelB, 5000.0, 0.0); // Set BW to 5K, CC to 0
      qfvi-> SetBandWidth(slot, load_channelC, 5000.0, 0.0); // Set BW to 5K, CC to 0

      // Set VClamps and Iclamps
      qfvi-> SetVClamps(slot, test_channel, 6.0, -6.0, vmax);
      qfvi-> SetVClamps(slot, load_channelA, 6.0, -6.0, vmax);
      qfvi-> SetVClamps(slot, load_channelB, 6.0, -6.0, vmax);
      qfvi-> SetVClamps(slot, load_channelC, 6.0, -6.0, vmax);
      qfvi-> WaitForPulseReady(slot, test_channel);
      qfvi-> WaitForPulseReady(slot, load_channelA);
      qfvi-> WaitForPulseReady(slot, load_channelB);
      qfvi-> WaitForPulseReady(slot, load_channelC);

      qfvi-> SetIClamps(slot, test_channel, imax, -imax, imax);
      qfvi-> SetIClamps(slot, load_channelA, imax, -imax, imax);
      qfvi-> SetIClamps(slot, load_channelB, imax, -imax, imax);
      qfvi-> SetIClamps(slot, load_channelC, imax, -imax, imax);

      // Set Rails
      // In 1.5A continuos mode Rails need to be in Auto Mode

      snprintf(msg, sizeof(msg), "Slot %d ForceV_ContinuousI_1P5",slot);

      //*******************************************************************//
      //*                                                                 *//
      //* Test FV = 0V at +1.125A normal mode with 5mS wait after GateOn    *//
      //* Test will pulse at 1.125A without timing out.                     *//
      //* This test will not cause any gate or clamp alarms.              *//
      //*                                                                 *//
      //*******************************************************************//
		tester->DLogTestSubtitle("qfvi_ck: Normal mode 80mS test");

      forceV = 0.0;
      forceI = -0.375; // 3 * -0.375A = -1.125A, stay in middle of Imonitor range 0.75 - 1.5A 

      qfvi-> SetIClamps(slot, test_channel, imax, -imax, imax);
      qfvi-> SetVClamps(slot, load_channelA, 6.0, -2.0, vmax);
      qfvi-> SetVClamps(slot, load_channelB, 6.0, -2.0, vmax);
      qfvi-> SetVClamps(slot, load_channelC, 6.0, -2.0, vmax);
      qfvi-> WaitForPulseReady(slot, test_channel);
      qfvi-> WaitForPulseReady(slot, load_channelA);
      qfvi-> WaitForPulseReady(slot, load_channelB);
      qfvi-> WaitForPulseReady(slot, load_channelC);

      //**** Set channels to measure current
      qfvi-> SetMeasure(slot, load_channelA, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelB, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelC, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);

      qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelA, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelB, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelC, forceI, imax, QFVI_AMP_METER_COMP_OFF);

      qfvi->WaitForPulseReady(slot, test_channel);
      qfvi->WaitForPulseReady(slot, load_channelA);
      qfvi->WaitForPulseReady(slot, load_channelB);
      qfvi->WaitForPulseReady(slot, load_channelC);

      duty_cycle_start = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      qfvi-> GateOn(slot, test_channel);
      qfvi-> GateOn(slot, load_channelA);
      qfvi-> GateOn(slot, load_channelB);
      qfvi-> GateOn(slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * 50, slot);

      qfvi->ClearClampAlarms( slot, test_channel);
      qfvi->ClearGateAlarms( slot, test_channel);
      qfvi->ClearClampAlarms( slot, load_channelA);
      qfvi->ClearGateAlarms( slot, load_channelA);
      qfvi->ClearClampAlarms( slot, load_channelB);
      qfvi->ClearGateAlarms( slot, load_channelB);
      qfvi->ClearClampAlarms( slot, load_channelC);
      qfvi->ClearGateAlarms( slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * 30, slot);

      duty_cycle_wait = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      if (EVt_CONNECTED_TO_TESTER)
          {
              /* Put ClearClampAlarms before reading ClampAlarms Per the QFVI user manual and per Jim McGinley */
              qfvi->ClearClampAlarms( slot, test_channel);
              qfvi->ClearClampAlarms( slot, load_channelA);
              qfvi->ClearClampAlarms( slot, load_channelB);
              qfvi->ClearClampAlarms( slot, load_channelC);

              Clamp_Alarm_state = qfvi->ClampAlarms( slot, test_channel);
              Gate_Alarm_state = qfvi->GateAlarms( slot, test_channel);
              Clamp_Alarm_stateA = qfvi->ClampAlarms( slot, load_channelA);
              Gate_Alarm_stateA = qfvi->GateAlarms( slot, load_channelA);
              Clamp_Alarm_stateB = qfvi->ClampAlarms( slot, load_channelB);
              Gate_Alarm_stateB = qfvi->GateAlarms( slot, load_channelB);
              Clamp_Alarm_stateC = qfvi->ClampAlarms( slot, load_channelC);
              Gate_Alarm_stateC = qfvi->GateAlarms( slot, load_channelC);
              qfvi->Measure(slot, load_channelA, &measured_ld_chA, 1, 10e-6);
              qfvi->Measure(slot, load_channelB, &measured_ld_chB, 1, 10e-6);
              qfvi->Measure(slot, load_channelC, &measured_ld_chC, 1, 10e-6);
              qfvi->Measure(slot, test_channel, &measured_tt_ch, 1, 10e-6);
          }
      else
          {
              measured_ld_chA = forceI;
              measured_ld_chB = forceI;
              measured_ld_chC = forceI;
              measured_tt_ch = (-forceI * 3.0);
              Clamp_Alarm_state = 1;
              Gate_Alarm_state = 2;
              Clamp_Alarm_stateA = 0;
              Gate_Alarm_stateA = 0;
              Clamp_Alarm_stateB = 0;
              Gate_Alarm_stateB = 0;
              Clamp_Alarm_stateC = 0;
              Gate_Alarm_stateC = 0;
          }

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange Normal Mode 80mS delay", load_channelA, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelA, msg, measured_ld_chA,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange Normal Mode 80mS delay", load_channelB, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelB, msg, measured_ld_chB,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange Normal Mode 80mS delay", load_channelC, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelC, msg, measured_ld_chC,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "FV = %f, Measure I %f IRange Normal Mode 80mS delay", forceV, imax);
      tolerance = Get_FimiTolerance((-forceI * 3.0), imax, GuardBand);
		overall_result &= tester->DLog(1000, msg, measured_tt_ch,
				(-forceI * 3.0) - tolerance,
				(-forceI * 3.0) + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Credit Check at start Normal Mode 80mS delay");
		overall_result &= tester->DLog(2000, msg, duty_cycle_start*100.0,
				97.5, 102.0, U_PERCENT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Credit Check at wait Normal Mode 80mS delay");
		overall_result &= tester->DLog(3000, msg, duty_cycle_wait*100.0,
				0.0, 100.0, U_PERCENT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Gate Alarm Normal Mode 80mS delay");
		overall_result &= tester->DLog(4000, msg, float(Gate_Alarm_state),
				0.0, 0.0, U_INT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Clamp Alarm Normal Mode 80mS delay");
		overall_result &= tester->DLog(5000, msg, float(Clamp_Alarm_state),
				0.0, 0.0, U_INT, "", slot, test_channel);

		qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
	qfvi->WaitWithSlotWrite(1000 * 15, slot);

		if (EnableDatalog_Normal_mode_10mS)
        {
          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelA);
			overall_result &= tester->DLog(4000 + load_channelA, msg, float(Gate_Alarm_stateA),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelA);
			overall_result &= tester->DLog(5000 + load_channelA, msg, float(Clamp_Alarm_stateA),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelB);
			overall_result &= tester->DLog(4000 + load_channelB, msg, float(Gate_Alarm_stateB),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelB);
			overall_result &= tester->DLog(5000 + load_channelB, msg, float(Clamp_Alarm_stateB),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelC);
			overall_result &= tester->DLog(4000 + load_channelC, msg, float(Clamp_Alarm_stateC),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelC);
			overall_result &= tester->DLog(5000 + load_channelC, msg, float(Clamp_Alarm_stateC),
					0.0, 0.0, U_INT, "", slot, test_channel);
        }

      //*******************************************************************//
      //*                                                                 *//
      //* Test FV = 0V at +1.125A normal mode with 200mS wait after GateOn  *//
      //* Test will pulse at 1.125A for the duty cycle which is much less   *//
      //* than the 200mS. This will cause a Gate and Duty cycle Alarm.    *//
      //* This will also cause a Positive Clamp Alarm.                    *//
      //*                                                                 *//
      //*******************************************************************//
		tester->DLogTestSubtitle("qfvi_ck: Normal mode 200mS test");

      forceV = 0.0;
      forceI = -0.375; // 3 * -0.375A = -1.125A, stay in middle of Imonitor range 0.75 - 1.5A 

      qfvi-> SetIClamps(slot, test_channel, imax, -imax, imax);
      qfvi-> SetVClamps(slot, load_channelA, 6.0, -2.0, vmax);
      qfvi-> SetVClamps(slot, load_channelB, 6.0, -2.0, vmax);
      qfvi-> SetVClamps(slot, load_channelC, 6.0, -2.0, vmax);
      qfvi-> WaitForPulseReady(slot, test_channel);
      qfvi-> WaitForPulseReady(slot, load_channelA);
      qfvi-> WaitForPulseReady(slot, load_channelB);
      qfvi-> WaitForPulseReady(slot, load_channelC);

      //**** Set channels to measure current
      qfvi-> SetMeasure(slot, load_channelA, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelB, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelC, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);

      qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelA, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelB, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelC, forceI, imax, QFVI_AMP_METER_COMP_OFF);

      qfvi->WaitForPulseReady(slot, test_channel);
      qfvi->WaitForPulseReady(slot, load_channelA);
      qfvi->WaitForPulseReady(slot, load_channelB);
      qfvi->WaitForPulseReady(slot, load_channelC);

      duty_cycle_start = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      qfvi-> GateOn(slot, test_channel);
      qfvi-> GateOn(slot, load_channelA);
      qfvi-> GateOn(slot, load_channelB);
      qfvi-> GateOn(slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * 50, slot);

      qfvi->ClearClampAlarms( slot, test_channel);
      qfvi->ClearGateAlarms( slot, test_channel);
      qfvi->ClearClampAlarms( slot, load_channelA);
      qfvi->ClearGateAlarms( slot, load_channelA);
      qfvi->ClearClampAlarms( slot, load_channelB);
      qfvi->ClearGateAlarms( slot, load_channelB);
      qfvi->ClearClampAlarms( slot, load_channelC);
      qfvi->ClearGateAlarms( slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * 150, slot);

      duty_cycle_wait = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      if (EVt_CONNECTED_TO_TESTER)
          {
              /* Put ClearClampAlarms before reading ClampAlarms Per the QFVI user manual and per Jim McGinley */
              qfvi->ClearClampAlarms( slot, test_channel);
              qfvi->ClearClampAlarms( slot, load_channelA);
              qfvi->ClearClampAlarms( slot, load_channelB);
              qfvi->ClearClampAlarms( slot, load_channelC);

              Clamp_Alarm_state = qfvi->ClampAlarms( slot, test_channel);
              Gate_Alarm_state = qfvi->GateAlarms( slot, test_channel);
              Clamp_Alarm_stateA = qfvi->ClampAlarms( slot, load_channelA);
              Gate_Alarm_stateA = qfvi->GateAlarms( slot, load_channelA);
              Clamp_Alarm_stateB = qfvi->ClampAlarms( slot, load_channelB);
              Gate_Alarm_stateB = qfvi->GateAlarms( slot, load_channelB);
              Clamp_Alarm_stateC = qfvi->ClampAlarms( slot, load_channelC);
              Gate_Alarm_stateC = qfvi->GateAlarms( slot, load_channelC);
              qfvi->Measure(slot, load_channelA, &measured_ld_chA, 1, 10e-6);
              qfvi->Measure(slot, load_channelB, &measured_ld_chB, 1, 10e-6);
              qfvi->Measure(slot, load_channelC, &measured_ld_chC, 1, 10e-6);
              qfvi->Measure(slot, test_channel, &measured_tt_ch, 1, 10e-6);
          }
      else
          {
              measured_ld_chA = forceI;
              measured_ld_chB = forceI;
              measured_ld_chC = forceI;
              measured_tt_ch = (-forceI * 3.0);
              Clamp_Alarm_state = 1;
              Gate_Alarm_state = 2;
              Clamp_Alarm_stateA = 0;
              Gate_Alarm_stateA = 0;
              Clamp_Alarm_stateB = 0;
              Gate_Alarm_stateB = 0;
              Clamp_Alarm_stateC = 0;
              Gate_Alarm_stateC = 0;
          }

      Iclamp = imax;
      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange Normal Mode 200mS delay", load_channelA, forceI, imax);      
      tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelA, msg, measured_ld_chA,
				-Iclamp - tolerance,
				Iclamp + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange Normal Mode 200mS delay", load_channelB, forceI, imax);
      tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelB, msg, measured_ld_chB,
				-Iclamp - tolerance,
				Iclamp + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange Normal Mode 200mS delay", load_channelC, forceI, imax);
      tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelC, msg, measured_ld_chC,
				-Iclamp - tolerance,
				Iclamp + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "FV = %f, Measure I %f IRange Normal Mode 200mS delay", forceV, imax);
      tolerance = Get_FimiTolerance((0.0), imax, GuardBand);
		overall_result &= tester->DLog(1000, msg, measured_tt_ch,
				- tolerance, tolerance, U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Credit Check at start Normal Mode 200mS delay");
		overall_result &= tester->DLog(2000, msg, duty_cycle_start*100.0,
				97.5, 102.0, U_PERCENT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Credit Check at wait Normal Mode 200mS delay");
		overall_result &= tester->DLog(3000, msg, duty_cycle_wait*100.0,
				0.0, 0.0, U_PERCENT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Gate Alarm Normal Mode 200mS delay");
		overall_result &= tester->DLog(4000, msg, float(Gate_Alarm_state),
				3.0, 3.0, U_INT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Clamp Alarm Normal Mode 200mS delay");
		forceI = -0.375; // 3 * -0.375A = -1.125A, stay in middle of Imonitor range 0.75 - 1.5A 
		overall_result &= tester->DLog(5000, msg, float(Clamp_Alarm_state),
				1.0, 1.0, U_INT, "", slot, test_channel);

		qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
	qfvi->WaitWithSlotWrite(1000 * 15, slot);

      /* Clear alarms before starting next test */
      qfvi->ClearClampAlarms( slot, test_channel);
      qfvi->ClearGateAlarms( slot, test_channel);
      qfvi->ClearClampAlarms( slot, load_channelA);
      qfvi->ClearGateAlarms( slot, load_channelA);
      qfvi->ClearClampAlarms( slot, load_channelB);
      qfvi->ClearGateAlarms( slot, load_channelB);
      qfvi->ClearClampAlarms( slot, load_channelC);
      qfvi->ClearGateAlarms( slot, load_channelC);

		if (EnableDatalog_Normal_mode_200mS)
        {
          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelA);
			overall_result &= tester->DLog(4000 + load_channelA, msg, float(Gate_Alarm_stateA),
					0.0, 3.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelA);
			overall_result &= tester->DLog(5000 + load_channelA, msg, float(Clamp_Alarm_stateA),
					0.0, 3.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelB);
			overall_result &= tester->DLog(4000 + load_channelB, msg, float(Gate_Alarm_stateB),
					0.0, 3.0, U_INT, "", slot, test_channel);
            
          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelB);
			overall_result &= tester->DLog(5000 + load_channelB, msg, float(Clamp_Alarm_stateB),
					0.0, 3.0, U_INT, "", slot, test_channel);
            
          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelC);
			overall_result &= tester->DLog(4000 + load_channelC, msg, float(Gate_Alarm_stateC),
					0.0, 3.0, U_INT, "", slot, test_channel);
            
          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelC);
			overall_result &= tester->DLog(5000 + load_channelC, msg, float(Clamp_Alarm_stateC),
					0.0, 3.0, U_INT, "", slot, test_channel);
        }


      //*******************************************************************//
      //*                                                                 *//
      //* Test FV = 0V at +1.5A continuous mode and wait 200mS after      *//
      //* GateOn to ensure it's in continuous mode.                       *//
	  //* In VoltageSupply mode, the driver overrides the programmed Iclamp
      //* and sets the Iclamp on the test channel to +1.5A and -1.5A.
      //* This will not cause any Gate or Clamp Alarms.                   *//
      //*                                                                 *//
      //*******************************************************************//
		tester->DLogTestSubtitle("qfvi_ck: FV 0V 1.5A Continuous test");

      forceV = 0.0;
      forceI = -0.5;

      //**** Set channels to measure current
      qfvi-> SetMeasure(slot, load_channelA, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelB, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelC, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);

      //qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF, QFVI_VOLTAGE_SUPPLY_MODE_ON);
      qfvi-> SetCurrent(slot, load_channelA, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelB, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelC, forceI, imax, QFVI_AMP_METER_COMP_OFF);

      qfvi-> SetIClamps(slot, test_channel, imax, -imax, imax);
      qfvi-> SetVClamps(slot, load_channelA, 6.0, -2.0, vmax);
      qfvi-> SetVClamps(slot, load_channelB, 6.0, -2.0, vmax);
      qfvi-> SetVClamps(slot, load_channelC, 6.0, -2.0, vmax);
      qfvi-> WaitForPulseReady(slot, test_channel);
      qfvi-> WaitForPulseReady(slot, load_channelA);
      qfvi-> WaitForPulseReady(slot, load_channelB);
      qfvi-> WaitForPulseReady(slot, load_channelC);

      duty_cycle_start = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      qfvi-> GateOn(slot, test_channel);
      qfvi-> GateOn(slot, load_channelA);
      qfvi-> GateOn(slot, load_channelB);
      qfvi-> GateOn(slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * 50, slot);

      qfvi->ClearClampAlarms( slot, test_channel);
      qfvi->ClearGateAlarms( slot, test_channel);
      qfvi->ClearClampAlarms( slot, load_channelA);
      qfvi->ClearGateAlarms( slot, load_channelA);
      qfvi->ClearClampAlarms( slot, load_channelB);
      qfvi->ClearGateAlarms( slot, load_channelB);
      qfvi->ClearClampAlarms( slot, load_channelC);
      qfvi->ClearGateAlarms( slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * meas_time, slot);

      duty_cycle_wait = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      if (EVt_CONNECTED_TO_TESTER)
          {
              /* Put ClearClampAlarms before reading ClampAlarms Per the QFVI user manual and per Jim McGinley */
              qfvi->ClearClampAlarms( slot, test_channel);
              qfvi->ClearClampAlarms( slot, load_channelA);
              qfvi->ClearClampAlarms( slot, load_channelB);
              qfvi->ClearClampAlarms( slot, load_channelC);

              Clamp_Alarm_state = qfvi->ClampAlarms( slot, test_channel);
              Gate_Alarm_state = qfvi->GateAlarms( slot, test_channel);
              Clamp_Alarm_stateA = qfvi->ClampAlarms( slot, load_channelA);
              Gate_Alarm_stateA = qfvi->GateAlarms( slot, load_channelA);
              Clamp_Alarm_stateB = qfvi->ClampAlarms( slot, load_channelB);
              Gate_Alarm_stateB = qfvi->GateAlarms( slot, load_channelB);
              Clamp_Alarm_stateC = qfvi->ClampAlarms( slot, load_channelC);
              Gate_Alarm_stateC = qfvi->GateAlarms( slot, load_channelC);
              qfvi->Measure(slot, load_channelA, &measured_ld_chA, 1, 10e-6);
              qfvi->Measure(slot, load_channelB, &measured_ld_chB, 1, 10e-6);
              qfvi->Measure(slot, load_channelC, &measured_ld_chC, 1, 10e-6);
              qfvi->Measure(slot, test_channel, &measured_tt_ch, 1, 10e-6);
          }
      else
          {
              measured_ld_chA = forceI;
              measured_ld_chB = forceI;
              measured_ld_chC = forceI;
              measured_tt_ch = (-forceI * 3.0);
              Clamp_Alarm_state = 1;
              Gate_Alarm_state = 2;
              Clamp_Alarm_stateA = 0;
              Gate_Alarm_stateA = 0;
              Clamp_Alarm_stateB = 0;
              Gate_Alarm_stateB = 0;
              Clamp_Alarm_stateC = 0;
              Gate_Alarm_stateC = 0;
          }

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelA, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelA, msg, measured_ld_chA,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelB, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelB, msg, measured_ld_chB,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);


      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelC, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelC, msg, measured_ld_chC,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "FV = %f, Measure I %f IRange", forceV, imax);
      tolerance = Get_FimiTolerance((-forceI * 3.0), imax, GuardBand);
		overall_result &= tester->DLog(1000, msg, measured_tt_ch,
				(-forceI * 3.0) - tolerance,
				(-forceI * 3.0) + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Credit Check at start");
		overall_result &= tester->DLog(2000, msg, duty_cycle_start*100.0,
				97.5, 102.0, U_PERCENT, "", slot, test_channel);

		snprintf(msg, sizeof(msg), "Credit Check at wait %dmS", 50 + meas_time);
		overall_result &= tester->DLog(3000, msg, duty_cycle_wait*100.0,
				0.0, 0.0, U_PERCENT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Gate Alarm");
		overall_result &= tester->DLog(4000, msg, float(Gate_Alarm_state),
				0.0, 0.0, U_INT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Clamp Alarm");
		overall_result &= tester->DLog(5000, msg, float(Clamp_Alarm_state),
				0.0, 0.0, U_INT, "", slot, test_channel);

		qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
	qfvi->WaitWithSlotWrite(1000 * 15, slot);

		if (EnableDatalog_FV_0V_1P5A_continuous)
		{
			snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelA);
			overall_result &= tester->DLog(4000 + load_channelA, msg, float(Gate_Alarm_stateA),
					0.0, 0.0, U_INT, "", slot, test_channel);

			snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelA);
			overall_result &= tester->DLog(5000 + load_channelA, msg, float(Clamp_Alarm_stateA),
					0.0, 0.0, U_INT, "", slot, test_channel);

			snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelB);
			overall_result &= tester->DLog(4000 + load_channelB, msg, float(Gate_Alarm_stateB),
					0.0, 0.0, U_INT, "", slot, test_channel);

			snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelB);
			overall_result &= tester->DLog(5000 + load_channelB, msg, float(Clamp_Alarm_stateB),
					0.0, 0.0, U_INT, "", slot, test_channel);

			snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelC);
			overall_result &= tester->DLog(4000 + load_channelC, msg, float(Clamp_Alarm_stateC),
					0.0, 0.0, U_INT, "", slot, test_channel);

			snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelC);
			overall_result &= tester->DLog(5000 + load_channelC, msg, float(Clamp_Alarm_stateC),
					0.0, 0.0, U_INT, "", slot, test_channel);

        }

      //*******************************************************************//
      //*                                                                 *//
      //* Test FV = 0V at -1.5A continuous mode and wait 200mS after      *//
      //* GateOn to ensure it's in continuous mode.                       *//
	  //* In VoltageSupply mode, the driver overrides the programmed Iclamp
      //* and sets the Iclamp on the test channel to +1.5A and -1.5A.   *//
      //* This will not cause any Gate or Clamp Alarms.                   *//
      //*                                                                 *//
      //*******************************************************************//
		tester->DLogTestSubtitle("qfvi_ck: FV 0V -1.5A Continuous test");

      forceV = 0.0;
      forceI = 0.5;

      //**** Set channels to measure current
      qfvi-> SetMeasure(slot, load_channelA, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelB, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelC, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);

      //qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF, QFVI_VOLTAGE_SUPPLY_MODE_ON);
      qfvi-> SetCurrent(slot, load_channelA, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelB, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelC, forceI, imax, QFVI_AMP_METER_COMP_OFF);

      qfvi-> SetIClamps(slot, test_channel, imax, -imax, imax);
      qfvi-> SetVClamps(slot, load_channelA, 2.0, -6.0, vmax);
      qfvi-> SetVClamps(slot, load_channelB, 2.0, -6.0, vmax);
      qfvi-> SetVClamps(slot, load_channelC, 2.0, -6.0, vmax);
      qfvi-> WaitForPulseReady(slot, test_channel);
      qfvi-> WaitForPulseReady(slot, load_channelA);
      qfvi-> WaitForPulseReady(slot, load_channelB);
      qfvi-> WaitForPulseReady(slot, load_channelC);

      duty_cycle_start = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      qfvi-> GateOn(slot, test_channel);
      qfvi-> GateOn(slot, load_channelA);
      qfvi-> GateOn(slot, load_channelB);
      qfvi-> GateOn(slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * 50, slot);

      qfvi->ClearClampAlarms( slot, test_channel);
      qfvi->ClearGateAlarms( slot, test_channel);
      qfvi->ClearClampAlarms( slot, load_channelA);
      qfvi->ClearGateAlarms( slot, load_channelA);
      qfvi->ClearClampAlarms( slot, load_channelB);
      qfvi->ClearGateAlarms( slot, load_channelB);
      qfvi->ClearClampAlarms( slot, load_channelC);
      qfvi->ClearGateAlarms( slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * meas_time, slot);

      duty_cycle_wait = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      if (EVt_CONNECTED_TO_TESTER)
          {
               /* Put ClearClampAlarms before reading ClampAlarms Per the QFVI user manual and per Jim McGinley */
               qfvi->ClearClampAlarms( slot, test_channel);
               qfvi->ClearClampAlarms( slot, load_channelA);
               qfvi->ClearClampAlarms( slot, load_channelB);
               qfvi->ClearClampAlarms( slot, load_channelC);

               Clamp_Alarm_state = qfvi->ClampAlarms( slot, test_channel);
               Gate_Alarm_state = qfvi->GateAlarms( slot, test_channel);
               Clamp_Alarm_stateA = qfvi->ClampAlarms( slot, load_channelA);
               Gate_Alarm_stateA = qfvi->GateAlarms( slot, load_channelA);
               Clamp_Alarm_stateB = qfvi->ClampAlarms( slot, load_channelB);
               Gate_Alarm_stateB = qfvi->GateAlarms( slot, load_channelB);
               Clamp_Alarm_stateC = qfvi->ClampAlarms( slot, load_channelC);
               Gate_Alarm_stateC = qfvi->GateAlarms( slot, load_channelC);
               qfvi->Measure(slot, load_channelA, &measured_ld_chA, 1, 10e-6);
               qfvi->Measure(slot, load_channelB, &measured_ld_chB, 1, 10e-6);
               qfvi->Measure(slot, load_channelC, &measured_ld_chC, 1, 10e-6);
               qfvi->Measure(slot, test_channel, &measured_tt_ch, 1, 10e-6);
          }
      else
          {
              measured_ld_chA = forceI;
              measured_ld_chB = forceI;
              measured_ld_chC = forceI;
              measured_tt_ch = (-forceI * 3.0);
              Clamp_Alarm_state = 1;
              Gate_Alarm_state = 2;
              Clamp_Alarm_stateA = 0;
              Gate_Alarm_stateA = 0;
              Clamp_Alarm_stateB = 0;
              Gate_Alarm_stateB = 0;
              Clamp_Alarm_stateC = 0;
              Gate_Alarm_stateC = 0;
          }


      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelA, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelA, msg, measured_ld_chA,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelB, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelB, msg, measured_ld_chB,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelC, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelC, msg, measured_ld_chC,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "FV = %f, Measure I %f IRange", forceV, imax);
      tolerance = Get_FimiTolerance((-forceI * 3.0), imax, GuardBand);
		overall_result &= tester->DLog(1000, msg, measured_tt_ch,
				(-forceI * 3.0) - tolerance,
				(-forceI * 3.0) + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Credit Check at start");
		overall_result &= tester->DLog(2000, msg, duty_cycle_start*100.0,
				97.5, 102.0, U_PERCENT, "", slot, test_channel);

		snprintf(msg, sizeof(msg), "Credit Check at wait %dmS", 50 + meas_time);
		overall_result &= tester->DLog(3000, msg, duty_cycle_wait*100.0,
				0.0, 0.0, U_PERCENT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Gate Alarm");
		overall_result &= tester->DLog(4000, msg, float(Gate_Alarm_state),
				0.0, 0.0, U_INT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Clamp Alarm");
		overall_result &= tester->DLog(5000, msg, float(Clamp_Alarm_state),
				0.0, 0.0, U_INT, "", slot, test_channel);

		qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
		qfvi->WaitWithSlotWrite(1000 * 15, slot);

		if (EnableDatalog_FV_0V_N1P5A_continuous)
		{
			snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelA);
			overall_result &= tester->DLog(4000 + load_channelA, msg, float(Gate_Alarm_stateA),
					0.0, 0.0, U_INT, "", slot, test_channel);

			snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelA);
			overall_result &= tester->DLog(5000 + load_channelA, msg, float(Clamp_Alarm_stateA),
					0.0, 0.0, U_INT, "", slot, test_channel);

			snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelB);
			overall_result &= tester->DLog(4000 + load_channelB, msg, float(Gate_Alarm_stateB),
					0.0, 0.0, U_INT, "", slot, test_channel);

			snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelB);
			overall_result &= tester->DLog(5000 + load_channelB, msg, float(Clamp_Alarm_stateB),
					0.0, 0.0, U_INT, "", slot, test_channel);

			snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelC);
			overall_result &= tester->DLog(4000 + load_channelC, msg, float(Clamp_Alarm_stateC),
					0.0, 0.0, U_INT, "", slot, test_channel);

			snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelC);
			overall_result &= tester->DLog(5000 + load_channelC, msg, float(Clamp_Alarm_stateC),
					0.0, 0.0, U_INT, "", slot, test_channel);
        }

      //*******************************************************************//
      //*                                                                 *//
      //* Test FV = 4V at +1.5A continuous mode and wait 200mS after      *//
      //* GateOn to ensure it's in continuous mode.                       *//
	  //* In VoltageSupply mode, the driver overrides the programmed Iclamp
      //* and sets the Iclamp on the test channel to +1.5A and -0.75A.
      //* This will not cause any Gate or Clamp Alarms.                   *//
      //*                                                                 *//
      //*******************************************************************//
		tester->DLogTestSubtitle("qfvi_ck: FV 4V 1.5A Quadrant I Continuous test");

      forceV = 4.0;
      forceI = -0.5;

      //**** Set channels to measure current
      qfvi-> SetMeasure(slot, load_channelA, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelB, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelC, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);

      //qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF, QFVI_VOLTAGE_SUPPLY_MODE_ON);
      qfvi-> SetCurrent(slot, load_channelA, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelB, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelC, forceI, imax, QFVI_AMP_METER_COMP_OFF);

      qfvi-> SetIClamps(slot, test_channel, imax, -imax, imax);
      qfvi-> SetVClamps(slot, load_channelA, 6.0, -2.0, vmax);
      qfvi-> SetVClamps(slot, load_channelB, 6.0, -2.0, vmax);
      qfvi-> SetVClamps(slot, load_channelC, 6.0, -2.0, vmax);
      qfvi-> WaitForPulseReady(slot, test_channel);
      qfvi-> WaitForPulseReady(slot, load_channelA);
      qfvi-> WaitForPulseReady(slot, load_channelB);
      qfvi-> WaitForPulseReady(slot, load_channelC);

      duty_cycle_start = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      qfvi-> GateOn(slot, test_channel);
      qfvi-> GateOn(slot, load_channelA);
      qfvi-> GateOn(slot, load_channelB);
      qfvi-> GateOn(slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * 50, slot);

      qfvi->ClearClampAlarms( slot, test_channel);
      qfvi->ClearGateAlarms( slot, test_channel);
      qfvi->ClearClampAlarms( slot, load_channelA);
      qfvi->ClearGateAlarms( slot, load_channelA);
      qfvi->ClearClampAlarms( slot, load_channelB);
      qfvi->ClearGateAlarms( slot, load_channelB);
      qfvi->ClearClampAlarms( slot, load_channelC);
      qfvi->ClearGateAlarms( slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * meas_time, slot);

      duty_cycle_wait = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      if (EVt_CONNECTED_TO_TESTER)
          {
              /* Put ClearClampAlarms before reading ClampAlarms Per the QFVI user manual and per Jim McGinley */
              qfvi->ClearClampAlarms( slot, test_channel);
              qfvi->ClearClampAlarms( slot, load_channelA);
              qfvi->ClearClampAlarms( slot, load_channelB);
              qfvi->ClearClampAlarms( slot, load_channelC);

              Clamp_Alarm_state = qfvi->ClampAlarms( slot, test_channel);
              Gate_Alarm_state = qfvi->GateAlarms( slot, test_channel);
              Clamp_Alarm_stateA = qfvi->ClampAlarms( slot, load_channelA);
              Gate_Alarm_stateA = qfvi->GateAlarms( slot, load_channelA);
              Clamp_Alarm_stateB = qfvi->ClampAlarms( slot, load_channelB);
              Gate_Alarm_stateB = qfvi->GateAlarms( slot, load_channelB);
              Clamp_Alarm_stateC = qfvi->ClampAlarms( slot, load_channelC);
              Gate_Alarm_stateC = qfvi->GateAlarms( slot, load_channelC);
              qfvi->Measure(slot, load_channelA, &measured_ld_chA, 1, 10e-6);
              qfvi->Measure(slot, load_channelB, &measured_ld_chB, 1, 10e-6);
              qfvi->Measure(slot, load_channelC, &measured_ld_chC, 1, 10e-6);
              qfvi->Measure(slot, test_channel, &measured_tt_ch, 1, 10e-6);
          }
      else
          {
              measured_ld_chA = forceI;
              measured_ld_chB = forceI;
              measured_ld_chC = forceI;
              measured_tt_ch = (-forceI * 3.0);
              Clamp_Alarm_state = 1;
              Gate_Alarm_state = 2;
              Clamp_Alarm_stateA = 0;
              Gate_Alarm_stateA = 0;
              Clamp_Alarm_stateB = 0;
              Gate_Alarm_stateB = 0;
              Clamp_Alarm_stateC = 0;
              Gate_Alarm_stateC = 0;
          }

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelA, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelA, msg, measured_ld_chA,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelB, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelB, msg, measured_ld_chB,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelC, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelC, msg, measured_ld_chC,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);
      
      snprintf(msg, sizeof(msg), "FV = %f, Measure I %f IRange", forceV, imax);
      tolerance = Get_FimiTolerance((-forceI * 3.0), imax, GuardBand);
		overall_result &= tester->DLog(1000, msg, measured_tt_ch,
				(-forceI * 3.0) - tolerance,
				(-forceI * 3.0) + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Credit Check at start");
		overall_result &= tester->DLog(2000, msg, duty_cycle_start*100.0,
				97.5, 102.0, U_PERCENT, "", slot, test_channel);

		snprintf(msg, sizeof(msg), "Credit Check at wait %dmS", 50 + meas_time);
		overall_result &= tester->DLog(3000, msg, duty_cycle_wait*100.0,
				0.0, 0.0, U_PERCENT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Gate Alarm");
		overall_result &= tester->DLog(4000, msg, float(Gate_Alarm_state),
				0.0, 0.0, U_INT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Clamp Alarm");
		overall_result &= tester->DLog(5000, msg, float(Clamp_Alarm_state),
				0.0, 0.0, U_INT, "", slot, test_channel);

		qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
	qfvi->WaitWithSlotWrite(1000 * 15, slot);

		if (EnableDatalog_FV_4V_1P5A_continuous)
		{
          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelA);
			overall_result &= tester->DLog(4000 + load_channelA, msg, float(Gate_Alarm_stateA),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelA);
			overall_result &= tester->DLog(5000 + load_channelA, msg, float(Clamp_Alarm_stateA),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelB);
			overall_result &= tester->DLog(4000 + load_channelB, msg, float(Gate_Alarm_stateB),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelB);
			overall_result &= tester->DLog(5000 + load_channelB, msg, float(Clamp_Alarm_stateB),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelC);
			overall_result &= tester->DLog(4000 + load_channelC, msg, float(Gate_Alarm_stateC),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelC);
			overall_result &= tester->DLog(5000 + load_channelC, msg, float(Clamp_Alarm_stateC),
					0.0, 0.0, U_INT, "", slot, test_channel);
		}

      //*******************************************************************//
      //*                                                                 *//
      //* Test FV = -4V at -1.5A continuous mode and wait 200mS after     *//
      //* GateOn to ensure it's in continuous mode.                       *//
	  //* In VoltageSupply mode, the driver overrides the programmed Iclamp
      //* and sets the Iclamp on the test channel to +0.75A and -1.5A.
      //* This will not cause any Gate or Clamp Alarms.                   *//
      //*                                                                 *//
      //*******************************************************************//
		tester->DLogTestSubtitle("qfvi_ck: FV -4V -1.5A Quadrant III Continuous test");

      forceV = -4.0;
      forceI = 0.5;

      //**** Set channels to measure current
      qfvi-> SetMeasure(slot, load_channelA, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelB, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelC, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);

      //qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF, QFVI_VOLTAGE_SUPPLY_MODE_ON);
      qfvi-> SetCurrent(slot, load_channelA, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelB, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelC, forceI, imax, QFVI_AMP_METER_COMP_OFF);

      qfvi-> SetIClamps(slot, test_channel, imax, -imax, imax);
      qfvi-> SetVClamps(slot, load_channelA, 2.0, -6.0, vmax);
      qfvi-> SetVClamps(slot, load_channelB, 2.0, -6.0, vmax);
      qfvi-> SetVClamps(slot, load_channelC, 2.0, -6.0, vmax);
      qfvi-> WaitForPulseReady(slot, test_channel);
      qfvi-> WaitForPulseReady(slot, load_channelA);
      qfvi-> WaitForPulseReady(slot, load_channelB);
      qfvi-> WaitForPulseReady(slot, load_channelC);

      duty_cycle_start = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      qfvi-> GateOn(slot, test_channel);
      qfvi-> GateOn(slot, load_channelA);
      qfvi-> GateOn(slot, load_channelB);
      qfvi-> GateOn(slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * 50, slot);

      qfvi->ClearClampAlarms( slot, test_channel);
      qfvi->ClearGateAlarms( slot, test_channel);
      qfvi->ClearClampAlarms( slot, load_channelA);
      qfvi->ClearGateAlarms( slot, load_channelA);
      qfvi->ClearClampAlarms( slot, load_channelB);
      qfvi->ClearGateAlarms( slot, load_channelB);
      qfvi->ClearClampAlarms( slot, load_channelC);
      qfvi->ClearGateAlarms( slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * meas_time, slot);

      duty_cycle_wait = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      if (EVt_CONNECTED_TO_TESTER)
          {
              /* Put ClearClampAlarms before reading ClampAlarms Per the QFVI user manual and per Jim McGinley */
              qfvi->ClearClampAlarms( slot, test_channel);
              qfvi->ClearClampAlarms( slot, load_channelA);
              qfvi->ClearClampAlarms( slot, load_channelB);
              qfvi->ClearClampAlarms( slot, load_channelC);

              Clamp_Alarm_state = qfvi->ClampAlarms( slot, test_channel);
              Gate_Alarm_state = qfvi->GateAlarms( slot, test_channel);
              Clamp_Alarm_stateA = qfvi->ClampAlarms( slot, load_channelA);
              Gate_Alarm_stateA = qfvi->GateAlarms( slot, load_channelA);
              Clamp_Alarm_stateB = qfvi->ClampAlarms( slot, load_channelB);
              Gate_Alarm_stateB = qfvi->GateAlarms( slot, load_channelB);
              Clamp_Alarm_stateC = qfvi->ClampAlarms( slot, load_channelC);
              Gate_Alarm_stateC = qfvi->GateAlarms( slot, load_channelC);
              qfvi->Measure(slot, load_channelA, &measured_ld_chA, 1, 10e-6);
              qfvi->Measure(slot, load_channelB, &measured_ld_chB, 1, 10e-6);
              qfvi->Measure(slot, load_channelC, &measured_ld_chC, 1, 10e-6);
              qfvi->Measure(slot, test_channel, &measured_tt_ch, 1, 10e-6);
          }
      else
          {
              measured_ld_chA = forceI;
              measured_ld_chB = forceI;
              measured_ld_chC = forceI;
              measured_tt_ch = (-forceI * 3.0);
              Clamp_Alarm_state = 1;
              Gate_Alarm_state = 2;
              Clamp_Alarm_stateA = 0;
              Gate_Alarm_stateA = 0;
              Clamp_Alarm_stateB = 0;
              Gate_Alarm_stateB = 0;
              Clamp_Alarm_stateC = 0;
              Gate_Alarm_stateC = 0;
          }

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelA, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelA, msg, measured_ld_chA,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelB, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelB, msg, measured_ld_chB,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelC, forceI, imax);
      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelC, msg, measured_ld_chC,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);
      
      snprintf(msg, sizeof(msg), "FV = %f, Measure I %f IRange", forceV, imax);
      tolerance = Get_FimiTolerance((-forceI * 3.0), imax, GuardBand);
		overall_result &= tester->DLog(1000, msg, measured_tt_ch,
				(-forceI * 3.0) - tolerance,
				(-forceI * 3.0) + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Credit Check at start");
		overall_result &= tester->DLog(2000, msg, duty_cycle_start*100.0,
				97.5, 102.0, U_PERCENT, "", slot, test_channel);

		snprintf(msg, sizeof(msg), "Credit Check at wait %dmS", 50 + meas_time);
		overall_result &= tester->DLog(3000, msg, duty_cycle_wait*100.0,
				0.0, 0.0, U_PERCENT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Gate Alarm");
		overall_result &= tester->DLog(4000, msg, float(Gate_Alarm_state),
				0.0, 0.0, U_INT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Clamp Alarm");
		overall_result &= tester->DLog(5000, msg, float(Clamp_Alarm_state),
				0.0, 0.0, U_INT, "", slot, test_channel);

		qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
	qfvi->WaitWithSlotWrite(1000 * 15, slot);

		if (EnableDatalog_FV_4V_1P5A_continuous)
		{
          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelA);
			overall_result &= tester->DLog(4000 + load_channelA, msg, float(Gate_Alarm_stateA),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelA);
			overall_result &= tester->DLog(5000 + load_channelA, msg, float(Clamp_Alarm_stateA),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelB);
			overall_result &= tester->DLog(4000 + load_channelB, msg, float(Gate_Alarm_stateB),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelB);
			overall_result &= tester->DLog(5000 + load_channelB, msg, float(Clamp_Alarm_stateB),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelC);
			overall_result &= tester->DLog(4000 + load_channelC, msg, float(Gate_Alarm_stateC),
					0.0, 0.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelC);
			overall_result &= tester->DLog(5000 + load_channelC, msg, float(Clamp_Alarm_stateC),
					0.0, 0.0, U_INT, "", slot, test_channel);

      }

      //*******************************************************************//
      //*                                                                 *//
      //* Test FV = 4V at -750mA continuous mode and wait 200mS after
      //* GateOn to ensure it's in continuous mode.                       *//
	  //* In VoltageSupply mode, the driver overrides the programmed Iclamp
      //* and sets the Iclamp on the test channel to +1.5A and -0.75A.
      //* This will not cause any Gate or Clamp Alarms.                   *//
      //*                                                                 *//
      //*******************************************************************//
		tester->DLogTestSubtitle("qfvi_ck: FV 4V -750mA Quadrant II Continuous test");

      forceV = 4.0;
      forceI = 0.750/3.0;

      //**** Set channels to measure current
      qfvi-> SetMeasure(slot, load_channelA, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelB, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelC, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);

      //qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF, QFVI_VOLTAGE_SUPPLY_MODE_ON);
      qfvi-> SetCurrent(slot, load_channelA, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelB, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelC, forceI, imax, QFVI_AMP_METER_COMP_OFF);

      qfvi-> SetIClamps(slot, test_channel, imax, -imax, imax);
      qfvi-> SetVClamps(slot, load_channelA, 6.0, -2.0, vmax);
      qfvi-> SetVClamps(slot, load_channelB, 6.0, -2.0, vmax);
      qfvi-> SetVClamps(slot, load_channelC, 6.0, -2.0, vmax);
      qfvi-> WaitForPulseReady(slot, test_channel);
      qfvi-> WaitForPulseReady(slot, load_channelA);
      qfvi-> WaitForPulseReady(slot, load_channelB);
      qfvi-> WaitForPulseReady(slot, load_channelC);

      duty_cycle_start = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      qfvi-> GateOn(slot, test_channel);
      qfvi-> GateOn(slot, load_channelA);
      qfvi-> GateOn(slot, load_channelB);
      qfvi-> GateOn(slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * 50, slot);

      qfvi->ClearClampAlarms( slot, test_channel);
      qfvi->ClearGateAlarms( slot, test_channel);
      qfvi->ClearClampAlarms( slot, load_channelA);
      qfvi->ClearGateAlarms( slot, load_channelA);
      qfvi->ClearClampAlarms( slot, load_channelB);
      qfvi->ClearGateAlarms( slot, load_channelB);
      qfvi->ClearClampAlarms( slot, load_channelC);
      qfvi->ClearGateAlarms( slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * meas_time, slot);

      duty_cycle_wait = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      if (EVt_CONNECTED_TO_TESTER)
          {
              /* Put ClearClampAlarms before reading ClampAlarms Per the QFVI user manual and per Jim McGinley */
              qfvi->ClearClampAlarms( slot, test_channel);
              qfvi->ClearClampAlarms( slot, load_channelA);
              qfvi->ClearClampAlarms( slot, load_channelB);
              qfvi->ClearClampAlarms( slot, load_channelC);

              Clamp_Alarm_state = qfvi->ClampAlarms( slot, test_channel);
              Gate_Alarm_state = qfvi->GateAlarms( slot, test_channel);
              Clamp_Alarm_stateA = qfvi->ClampAlarms( slot, load_channelA);
              Gate_Alarm_stateA = qfvi->GateAlarms( slot, load_channelA);
              Clamp_Alarm_stateB = qfvi->ClampAlarms( slot, load_channelB);
              Gate_Alarm_stateB = qfvi->GateAlarms( slot, load_channelB);
              Clamp_Alarm_stateC = qfvi->ClampAlarms( slot, load_channelC);
              Gate_Alarm_stateC = qfvi->GateAlarms( slot, load_channelC);
              qfvi->Measure(slot, load_channelA, &measured_ld_chA, 1, 10e-6);
              qfvi->Measure(slot, load_channelB, &measured_ld_chB, 1, 10e-6);
              qfvi->Measure(slot, load_channelC, &measured_ld_chC, 1, 10e-6);
              qfvi->Measure(slot, test_channel, &measured_tt_ch, 1, 10e-6);
          }
      else
          {
              measured_ld_chA = forceI;
              measured_ld_chB = forceI;
              measured_ld_chC = forceI;
              measured_tt_ch = (-forceI * 3.0);
              Clamp_Alarm_state = 1;
              Gate_Alarm_state = 2;
              Clamp_Alarm_stateA = 0;
              Gate_Alarm_stateA = 0;
              Clamp_Alarm_stateB = 0;
              Gate_Alarm_stateB = 0;
              Clamp_Alarm_stateC = 0;
              Gate_Alarm_stateC = 0;
          }

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelA, forceI, imax);
      tolerance = Get_IclampTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelA, msg, measured_ld_chA,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelB, forceI, imax);
      tolerance = Get_IclampTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelB, msg, measured_ld_chB,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelC, forceI, imax);
      tolerance = Get_IclampTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelC, msg, measured_ld_chC,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      Iclamp = -forceI * 3.0;
      snprintf(msg, sizeof(msg), "FV = %f, Measure I %f IRange", forceV, imax);
      tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
		overall_result &= tester->DLog(1000, msg, measured_tt_ch,
				Iclamp - tolerance,
				Iclamp + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Credit Check at start");
		overall_result &= tester->DLog(2000, msg, duty_cycle_start*100.0,
				97.5, 102.0, U_PERCENT, "", slot, test_channel);

		snprintf(msg, sizeof(msg), "Credit Check at wait %dmS", 50 + meas_time);
		overall_result &= tester->DLog(3000, msg, duty_cycle_wait*100.0,
				0.0, 0.0, U_PERCENT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Gate Alarm");
		overall_result &= tester->DLog(4000, msg, float(Gate_Alarm_state),
				0.0, 0.0, U_INT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Clamp Alarm");
		overall_result &= tester->DLog(5000, msg, float(Clamp_Alarm_state),
				0.0, 0.0, U_INT, "", slot, test_channel);

		qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
	qfvi->WaitWithSlotWrite(1000 * 15, slot);

		if (EnableDatalog_FV_4V_N1P5A_continuous)
        {
          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelA);
			overall_result &= tester->DLog(4000 + load_channelA, msg, float(Gate_Alarm_stateA),
					0.0, 3.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelA);
			overall_result &= tester->DLog(5000 + load_channelA, msg, float(Clamp_Alarm_stateA),
					0.0, 3.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelB);
			overall_result &= tester->DLog(4000 + load_channelB, msg, float(Gate_Alarm_stateB),
					0.0, 3.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelB);
			overall_result &= tester->DLog(5000 + load_channelB, msg, float(Clamp_Alarm_stateB),
					0.0, 3.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelC);
			overall_result &= tester->DLog(4000 + load_channelC, msg, float(Gate_Alarm_stateC),
					0.0, 3.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelC);
			overall_result &= tester->DLog(5000 + load_channelC, msg, float(Clamp_Alarm_stateC),
					0.0, 3.0, U_INT, "", slot, test_channel);

        }

      //*******************************************************************//
      //*                                                                 *//
      //* Test FV = -4V at 750mA continuous mode and wait 200mS after
      //* GateOn to ensure it's in continuous mode.                       *//
	  //* In VoltageSupply mode, the driver overrides the programmed Iclamp
      //* and sets the Iclamp on the test channel to +0.75A and -1.5A.
      //* This will not cause any Gate or Clamp Alarms.                   *//
      //*                                                                 *//
      //*******************************************************************//
		tester->DLogTestSubtitle("qfvi_ck: FV -4V 750mA Quadrant IV Continuous test");

      forceV = -4.0;
      forceI = -0.750/3.0;

      //**** Set channels to measure current
      qfvi-> SetMeasure(slot, load_channelA, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelB, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, load_channelC, QFVI_MODE_CURRENT, imax);
      qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);

      //qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF, QFVI_VOLTAGE_SUPPLY_MODE_ON);
      qfvi-> SetCurrent(slot, load_channelA, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelB, forceI, imax, QFVI_AMP_METER_COMP_OFF);
      qfvi-> SetCurrent(slot, load_channelC, forceI, imax, QFVI_AMP_METER_COMP_OFF);

      qfvi-> SetIClamps(slot, test_channel, imax, -imax, imax);
      qfvi-> SetVClamps(slot, load_channelA, 2.0, -6.0, vmax);
      qfvi-> SetVClamps(slot, load_channelB, 2.0, -6.0, vmax);
      qfvi-> SetVClamps(slot, load_channelC, 2.0, -6.0, vmax);
      qfvi-> WaitForPulseReady(slot, test_channel);
      qfvi-> WaitForPulseReady(slot, load_channelA);
      qfvi-> WaitForPulseReady(slot, load_channelB);
      qfvi-> WaitForPulseReady(slot, load_channelC);

      duty_cycle_start = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      qfvi-> GateOn(slot, test_channel);
      qfvi-> GateOn(slot, load_channelA);
      qfvi-> GateOn(slot, load_channelB);
      qfvi-> GateOn(slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * 50, slot);

      qfvi->ClearClampAlarms( slot, test_channel);
      qfvi->ClearGateAlarms( slot, test_channel);
      qfvi->ClearClampAlarms( slot, load_channelA);
      qfvi->ClearGateAlarms( slot, load_channelA);
      qfvi->ClearClampAlarms( slot, load_channelB);
      qfvi->ClearGateAlarms( slot, load_channelB);
      qfvi->ClearClampAlarms( slot, load_channelC);
      qfvi->ClearGateAlarms( slot, load_channelC);

	qfvi->WaitWithSlotWrite(1000 * meas_time, slot);

      duty_cycle_wait = qfvi-> ReadDutyCycleCredit(slot, test_channel);

      if (EVt_CONNECTED_TO_TESTER)
          {
              /* Put ClearClampAlarms before reading ClampAlarms Per the QFVI user manual and per Jim McGinley */
              qfvi->ClearClampAlarms( slot, test_channel);
              qfvi->ClearClampAlarms( slot, load_channelA);
              qfvi->ClearClampAlarms( slot, load_channelB);
              qfvi->ClearClampAlarms( slot, load_channelC);

              Clamp_Alarm_state = qfvi->ClampAlarms( slot, test_channel);
              Gate_Alarm_state = qfvi->GateAlarms( slot, test_channel);
              Clamp_Alarm_stateA = qfvi->ClampAlarms( slot, load_channelA);
              Gate_Alarm_stateA = qfvi->GateAlarms( slot, load_channelA);
              Clamp_Alarm_stateB = qfvi->ClampAlarms( slot, load_channelB);
              Gate_Alarm_stateB = qfvi->GateAlarms( slot, load_channelB);
              Clamp_Alarm_stateC = qfvi->ClampAlarms( slot, load_channelC);
              Gate_Alarm_stateC = qfvi->GateAlarms( slot, load_channelC);
              qfvi->Measure(slot, load_channelA, &measured_ld_chA, 1, 10e-6);
              qfvi->Measure(slot, load_channelB, &measured_ld_chB, 1, 10e-6);
              qfvi->Measure(slot, load_channelC, &measured_ld_chC, 1, 10e-6);
              qfvi->Measure(slot, test_channel, &measured_tt_ch, 1, 10e-6);
          }
      else
          {
              measured_ld_chA = forceI;
              measured_ld_chB = forceI;
              measured_ld_chC = forceI;
              measured_tt_ch = (-forceI * 3.0);
              Clamp_Alarm_state = 1;
              Gate_Alarm_state = 2;
              Clamp_Alarm_stateA = 0;
              Gate_Alarm_stateA = 0;
              Clamp_Alarm_stateB = 0;
              Gate_Alarm_stateB = 0;
              Clamp_Alarm_stateC = 0;
              Gate_Alarm_stateC = 0;
          }

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelA, forceI, imax);
      tolerance = Get_IclampTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelA, msg, measured_ld_chA, 
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelB, forceI, imax);
      tolerance = Get_IclampTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelB, msg, measured_ld_chB,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Load Chan %d FI %f, Measure I %f IRange", load_channelC, forceI, imax);
      tolerance = Get_IclampTolerance(forceI, imax, GuardBand);
		overall_result &= tester->DLog(0 + load_channelC, msg, measured_ld_chC,
				forceI - tolerance,
				forceI + tolerance,
				U_A, "", slot, test_channel);

      Iclamp = -forceI * 3.0;
      snprintf(msg, sizeof(msg), "FV = %f, Measure I %f IRange", forceV, imax);
      tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
		overall_result &= tester->DLog(1000, msg, measured_tt_ch,
				Iclamp - tolerance,
				Iclamp + tolerance,
				U_A, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Credit Check at start");
		overall_result &= tester->DLog(2000, msg, duty_cycle_start*100.0,
				97.5, 102.0, U_PERCENT, "", slot, test_channel);

		snprintf(msg, sizeof(msg), "Credit Check at wait %dmS", 50 + meas_time);
		overall_result &= tester->DLog(3000, msg, duty_cycle_wait*100.0,
				0.0, 0.0, U_PERCENT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Gate Alarm");
		overall_result &= tester->DLog(4000, msg, float(Gate_Alarm_state),
				0.0, 0.0, U_INT, "", slot, test_channel);

      snprintf(msg, sizeof(msg), "Clamp Alarm");
		overall_result &= tester->DLog(5000, msg, float(Clamp_Alarm_state),
				0.0, 0.0, U_INT, "", slot, test_channel);

		qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
	qfvi->WaitWithSlotWrite(1000 * 15, slot);

		if (EnableDatalog_FV_N4V_1P5A_continuous)
        {
          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelA);
			overall_result &= tester->DLog(4000 + load_channelA, msg, float(Gate_Alarm_stateA),
					0.0, 3.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelA);
			overall_result &= tester->DLog(5000 + load_channelA, msg, float(Clamp_Alarm_stateA),
					0.0, 3.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelB);
			overall_result &= tester->DLog(4000 + load_channelB, msg, float(Gate_Alarm_stateB),
					0.0, 3.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelB);
			overall_result &= tester->DLog(5000 + load_channelB, msg, float(Clamp_Alarm_stateB),
					0.0, 3.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Gate Alarm", load_channelC);
			overall_result &= tester->DLog(4000 + load_channelC, msg, float(Gate_Alarm_stateC),
					0.0, 3.0, U_INT, "", slot, test_channel);

          snprintf(msg, sizeof(msg), "load Chan %d Clamp Alarm", load_channelC);
			overall_result &= tester->DLog(5000 + load_channelC, msg, float(Clamp_Alarm_stateC),
					0.0, 3.0, U_INT, "", slot, test_channel);

        }



      //------- End of test, set hardware to a good state ------------//

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

      /* disconnect the channel from the CAL bus and let it float. */
      qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

		qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_LOW_Z);
		qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_LOW_Z);
		qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_LOW_Z);
	qfvi->WaitWithSlotWrite(1000 * 15, slot);
  }//channel

  if(!g_sysPhx)
  {
	  // Disconnect LF to GND
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
  }

  // Initialize board
  qfvi-> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);   // Let Power supply rails settle


	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // ForceVoltageCurrent1P5Continuious(UINT Slot)*/

