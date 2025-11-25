//******************************************************************************
//
//  Module : ForceCurrentMeasCurrentChanToChan.cxx
//  Purpose: Source file for ForceCurrentMeasCurrentChanToChan
//
// Revision history:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110616 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//     Now testID's aren't changed when channel changes. Load channel inserted
//     in comment.
//   20110505 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"

extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static int  NumberPoints = 1;

void loadForceCurrentMeasCurrentChanToChanParams()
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
}

#define TESTID(point, range, isLoadChan, isNegative) \
	(200000*(range) + 10000*(point) + 5000*(isLoadChan) + 2000*(isNegative))

//------------------------------------------------------------------------------
CCV_STATE ForceCurrentMeasCurrentChanToChan( UINT slot )
{
	loadForceCurrentMeasCurrentChanToChanParams();
  int test_channel, load_channel;
  int irange;
  int points;
  double imax;
  double forceI;

  double GuardBand;
  double GuardBandChecker = 0.95; //95%
  double GuardBandCal = 0.04166667;
  double tolerance;

  double measured_tt_ch = 0.0;
  double measured_ld_ch = 0.0;

  int meas_time = 5;

  char msg[256];

	bool overall_result = true;
	int testID;

  /* Get the OP variables */
  Get_OptoolModVars(); 

  // =========================================================================
  // This test will Force Current Measure current on all the force current 
  // ranges (5uA, 50uA, 500uA, 5mA, 50mA,500mA, 5A). Two Channels on the QFVI will be
  // used for this test, 1 channel will be used as a load channel and will be 
  // in FV mode forcing 0V, the test channel will be in FI mode. Current 
  // measurements will be done with both the load channel and the test channel.
  // ========================================================================= 


	tester->DLogTestTitle("qfvi_ck: ForceI_MeasureI_ChanToChan_Test");

  /* Guardband initialization/definition */
  GuardBand = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  // Initialize board
  qfvi-> BoardInit(slot);
    qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

  // Connect LF to GND
  if (!g_sysPhx)
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  for ( test_channel = StartChannel ; test_channel <= EndChannel ; test_channel++)
  {

      if (RESET_PUSHED())
          break;

      /* Setup test_channel FI mode, load_channel FV mode 0V */
      if (test_channel % 4 == 1)
          load_channel = 2;
      else 
          load_channel = 1;
      if (test_channel > 4)
    	  load_channel += 4;


      /* Connect the Test channel and the load channels together */
      qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      // Set Band Width (BW) and Cap Compensation (CC) gain
      qfvi-> SetBandWidth(slot, test_channel, 5000.0, 0.0); // Set BW to 5K, CC to 0
      qfvi-> SetBandWidth(slot, load_channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

        // Set VClamps
        qfvi-> SetVClamps(slot, test_channel, 3.5, -3.5, (VrngeMax[QFVI_VRNGE_25V]));
        qfvi-> SetVClamps(slot, load_channel, 3.5, -3.5, (VrngeMax[QFVI_VRNGE_25V]));

        // Set the Rail supply voltage to +/-13.5V
        qfvi-> SetPowerRails(slot, test_channel, -3.5, 3.5);
        qfvi-> SetPowerRails(slot, load_channel, -3.5, 3.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, test_channel);
        qfvi -> WaitForRailsReady(slot, load_channel);

        snprintf(msg, sizeof(msg), "Slot %d Force Current Measure Current",slot);

        for (irange = QFVI_IRNGE_5UA ; irange <= QFVI_IRNGE_5A ; irange++)
          {
             if (RESET_PUSHED())
                 break;

             imax = IrngeMax[irange];

             qfvi-> SetIClamps(slot, test_channel, imax, -imax, imax);
             qfvi-> SetIClamps(slot, load_channel, imax, -imax, imax);

             //------Test Irange  at Zero Current -------

             forceI = 0.0;

             //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
             qfvi-> SetMeasure(slot, load_channel, QFVI_MODE_CURRENT, imax);
             qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);

             qfvi-> SetVoltage(slot, load_channel, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
             qfvi-> SetCurrent(slot, test_channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);

             qfvi-> WaitForPulseReady(slot, test_channel);
             qfvi-> WaitForPulseReady(slot, load_channel);

             qfvi-> GateOn(slot, load_channel);
             qfvi-> GateOn(slot, test_channel);

			qfvi->WaitWithSlotWrite(1000 * meas_time, slot);

             if (EVt_CONNECTED_TO_TESTER)
             {
                     qfvi->Measure(slot, load_channel, &measured_ld_ch, 1, 10e-6);
                     qfvi->Measure(slot, test_channel, &measured_tt_ch, 1, 10e-6);
             }
             else
             {
                    measured_ld_ch = -forceI;
                    measured_tt_ch = forceI;
             }

             snprintf(msg, sizeof(msg), "Load channel %d, FVMI %f IRange", load_channel, imax);
			testID = TESTID(0/*points*/, irange, 1/*isLoadChan*/, 0/*isNegative*/);
             tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
			overall_result &= tester->DLog(testID, msg, measured_ld_ch,
					- tolerance, tolerance, U_A, "", slot, test_channel);

             snprintf(msg, sizeof(msg), "Test channel, FIMI %f IRange", imax);
			testID = TESTID(0/*points*/, irange, 0/*isLoadChan*/, 0/*isNegative*/);
             tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
			overall_result &= tester->DLog(testID, msg, measured_tt_ch,
					- tolerance, tolerance, U_A, "", slot, test_channel);

			qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, load_channel, QFVI_GATEOFF_LOW_Z);

			qfvi-> WaitForPulseReady(slot, test_channel);
			qfvi-> WaitForPulseReady(slot, load_channel);

             //------Test Positive and Negative Currents -------
             for (points = 1 ; points <= NumberPoints ; points++)
              {

                if (RESET_PUSHED())
                    break;

                //------Test Positive Currents -------

                forceI = (imax / double(NumberPoints)) * double(points);

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, load_channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);

                qfvi-> SetVoltage(slot, load_channel, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
                qfvi-> SetCurrent(slot, test_channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);

                qfvi-> WaitForPulseReady(slot, test_channel);
                qfvi-> WaitForPulseReady(slot, load_channel);

                qfvi-> GateOn(slot, load_channel);
                qfvi-> GateOn(slot, test_channel);

				qfvi->WaitWithSlotWrite(1000 * meas_time, slot);

               if (EVt_CONNECTED_TO_TESTER)
                    {
                        qfvi->Measure(slot, load_channel, &measured_ld_ch, 1, 10e-6);
                        qfvi->Measure(slot, test_channel, &measured_tt_ch, 1, 10e-6);
                }
                else
                {
                       measured_ld_ch = -forceI;
                       measured_tt_ch = forceI;
                }

                snprintf(msg, sizeof(msg), "Load channel %d, FVMI %f IRange", load_channel, imax);
				testID = TESTID(points, irange, 1/*isLoadChan*/, 0/*isNegative*/);
                tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
				overall_result &= tester->DLog(testID, msg, measured_ld_ch,
						-forceI - tolerance,
						-forceI + tolerance,
						U_A, "", slot, test_channel);

                snprintf(msg, sizeof(msg), "Test channel, FIMI %f IRange", imax);
				testID = TESTID(points, irange, 0/*isLoadChan*/, 0/*isNegative*/);
                tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
				overall_result &= tester->DLog(testID, msg, measured_tt_ch,
						forceI - tolerance,
						forceI + tolerance,
						U_A, "", slot, test_channel);

				qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_HIGH_Z);
				qfvi-> GateOff(slot, load_channel, QFVI_GATEOFF_LOW_Z);

				qfvi-> WaitForPulseReady(slot, test_channel);
				qfvi-> WaitForPulseReady(slot, load_channel);

                //------Test Negative Currents -------

                forceI = (-1)*((imax / double(NumberPoints)) * double(points));

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, load_channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);

                qfvi-> SetVoltage(slot, load_channel, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
                qfvi-> SetCurrent(slot, test_channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);

                qfvi-> WaitForPulseReady(slot, test_channel);
                qfvi-> WaitForPulseReady(slot, load_channel);

                qfvi-> GateOn(slot, load_channel);
                qfvi-> GateOn(slot, test_channel);

				qfvi->WaitWithSlotWrite(1000 * meas_time, slot);

               if (EVt_CONNECTED_TO_TESTER)
                    {
                        qfvi->Measure(slot, load_channel, &measured_ld_ch, 1, 10e-6);
                        qfvi->Measure(slot, test_channel, &measured_tt_ch, 1, 10e-6);
                }
                else
                {
                       measured_ld_ch = -forceI;
                       measured_tt_ch = forceI;
                }

                snprintf(msg, sizeof(msg), "Load channel %d, FVMI %f IRange", load_channel, imax);
				testID = TESTID(points, irange, 1/*isLoadChan*/, 1/*isNegative*/);
                tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
				overall_result &= tester->DLog(testID, msg, measured_ld_ch,
						-forceI - tolerance,
						-forceI + tolerance,
						U_A, "", slot, test_channel);

                snprintf(msg, sizeof(msg), "Test channel, FIMI %f IRange", imax);
				testID = TESTID(points, irange, 0/*isLoadChan*/, 1/*isNegative*/);
                tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
				overall_result &= tester->DLog(testID, msg, measured_tt_ch,
						forceI - tolerance,
						forceI + tolerance,
						U_A, "", slot, test_channel);

				qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_HIGH_Z);
				qfvi-> GateOff(slot, load_channel, QFVI_GATEOFF_LOW_Z);

				qfvi-> WaitForPulseReady(slot, test_channel);
				qfvi-> WaitForPulseReady(slot, load_channel);

            }//points

        }//iranges

		qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  }//channel

  for ( test_channel = StartChannel ; test_channel <= EndChannel ; test_channel++)
  {
		qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
  }

  // Disconnect LF to GND
  if (!g_sysPhx)
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  // Initialize board
  qfvi-> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);   // Let Power supply rails settle


	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // ForceCurrentMeasCurrentChanToChan(UINT Slot)*/

