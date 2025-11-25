//******************************************************************************
//
//  Module : MeasAverageVoltage.cxx
//  Purpose: Source file for MeasAverageVoltage
// 
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110614 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//     Failed samples now have unique testID's. Erased highest and Lowest tests.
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

void loadMeasAverageVoltageParams()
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

#define TESTID(range, interval, isAveraged) \
  (200000*(range) + 5000*(interval) + 2000*(isAveraged))

//------------------------------------------------------------------------------
CCV_STATE MeasAverageVoltage( UINT slot )
{
	loadMeasAverageVoltageParams();
  int channel;
  int vrange;
  double vmax;
  double forceV;

  double measured1;
  double meas_average;
  double measure_array[4100];
  int sample;
  int log_count;

  double vrail_pos;
  double vrail_neg;

  double GuardBand;
  double GuardBandChecker = 0.5; //50%
  double GuardBandCal = 0.04166667;
  double tolerance;

  int setup_time = 30;

  char msg[256];

	bool overall_result = true;
  int testID;

  /* Get the OP variables */
  Get_OptoolModVars(); 

	tester->DLogTestTitle("qfvi_ck: MeasureAverageVoltage_Test");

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

  /*  Preform 4096 single measurements at 1.26us intervals */
  for (channel = StartChannel ; channel <= EndChannel ; channel++)
  {

      if (RESET_PUSHED())
          break;

      // Connect Channel LF to GND
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      // Set Band Width (BW) and Cap Compensation (CC) gain
      qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

      // Set Clamps
      qfvi-> SetIClamps(slot, channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
      qfvi-> SetVClamps(slot, channel, 25.0, -25.0, (VrngeMax[QFVI_VRNGE_25V]));

      for (vrange = QFVI_VRNGE_2P5V ; vrange <= QFVI_VRNGE_60V ; vrange++)
        {
           if (RESET_PUSHED())
               break;

           vmax = VrngeMax[vrange];

           forceV = vmax * 0.75; /* test at 75% of range*/

           //Set The Rail Supples
           if (forceV > 25.0) 
               {
                    vrail_pos = 60.0;
                    vrail_neg = 0.0;
               }
           else
               {
                    vrail_pos = 25.0;
                    vrail_neg = -25.0;
               }

           qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
           qfvi -> WaitForRailsReady(slot, channel);

           //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
           qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
           qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
           qfvi-> GateOn(slot, channel);

			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

           if (EVt_CONNECTED_TO_TESTER)
           {
               qfvi->Measure(slot, channel, measure_array, 4096, 1.26e-6);
           }
           else
               for ( sample = 0 ; sample < 4096 ; sample++)
                   measure_array[sample] = forceV;

           meas_average = 0.0;
           log_count = 0;
           tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
           double loLimit = forceV - tolerance;
           double hiLimit = forceV + tolerance;
           testID = TESTID(vrange, 0/*interval*/, 0/*isAveraged*/);

           for ( sample = 0 ; sample < 4096 ; sample++)
           {
               if (RESET_PUSHED())
                   break;

               bool failed = (measure_array[sample] < loLimit) ||
                             (measure_array[sample] > hiLimit);
               // Datalog up to 20 failing samples
               if (failed && (log_count < 20))
               {
                   snprintf(msg, sizeof(msg), "Sample %d of %d, Single Measure V on the %3.1f V Range", sample + 1, 4096, vmax);
				overall_result &= tester->DLog(testID + sample + 1, msg, measure_array[sample],
						forceV - tolerance,
						forceV + tolerance,
						U_V, "", slot, channel);
                   log_count++;
               }
               meas_average = meas_average + measure_array[sample];
           }
           meas_average = meas_average / 4096.0;

           testID = TESTID(vrange, 3/*interval*/, 0/*isAveraged*/);
           snprintf(msg, sizeof(msg), "Average of 4096 samples @ 1.26uS Interval Single Measure V on the %3.1f V Range", vmax);
		overall_result &= tester->DLog(testID, msg, meas_average,
				forceV - tolerance,
				forceV + tolerance,
				U_V, "", slot, channel);

		qfvi-> GateOff(slot, channel);

      }//vrange

		qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

      // Disconnect Channel LF to GND
      qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
      qfvi -> WaitForRailsReady(slot, channel);

  }//channel


  /*  Preform 4096 averaged measurements at 1.26us intervals */
  for (channel = StartChannel ; channel <= EndChannel ; channel++)
  {
      if (RESET_PUSHED())
          break;

      // Connect Channel LF to GND
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      // Set Band Width (BW) and Cap Compensation (CC) gain
      qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

      // Set Clamps
      qfvi-> SetIClamps(slot, channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
      qfvi-> SetVClamps(slot, channel, 25.0, -25.0, (VrngeMax[QFVI_VRNGE_60V]));

      for (vrange = QFVI_VRNGE_2P5V ; vrange <= QFVI_VRNGE_60V ; vrange++)
        {
           if (RESET_PUSHED())
               break;

           vmax = VrngeMax[vrange];

           forceV = vmax * 0.75; /* test at 75% of range*/

           //Set The Rail Supples
           if (forceV > 25.0) 
                {
                    vrail_pos = 60.0;
                    vrail_neg = 0.0;
                }
           else
               {
                    vrail_pos = 25.0;
                    vrail_neg = -25.0;
               }

           qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
           qfvi -> WaitForRailsReady(slot, channel);


           //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
           qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
           qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
           qfvi-> GateOn(slot, channel);

			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

           if (EVt_CONNECTED_TO_TESTER)
           {
               measured1 = qfvi->MeasureAverage(slot, channel, 4096, 1.26e-6);
           }
           else
               measured1 = forceV;

           snprintf(msg, sizeof(msg), "4096 samples @ 1.26uS Interval Measure V Averaged on the %3.1f V Range", vmax);
           testID = TESTID(vrange, 0/*interval*/, 1/*isAveraged*/);
           tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
		overall_result &= tester->DLog(testID, msg, measured1,
				forceV - tolerance,
				forceV + tolerance,
				U_V, "", slot, channel);

		qfvi-> GateOff(slot, channel);

      }//vrange

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

      // Disconnect Channel LF to GND
      qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
      qfvi -> WaitForRailsReady(slot, channel);

  }//channel

  /*  Preform 100 single measurements at 1.96ms intervals */
  for (channel = StartChannel ; channel <= EndChannel ; channel++)
  {
      if (RESET_PUSHED())
          break;

      // Connect Channel LF to GND
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      // Set Band Width (BW) and Cap Compensation (CC) gain
      qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

      // Set Clamps
      qfvi-> SetIClamps(slot, channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
      qfvi-> SetVClamps(slot, channel, 25.0, -25.0, (VrngeMax[QFVI_VRNGE_60V]));

      for (vrange = QFVI_VRNGE_2P5V ; vrange <= QFVI_VRNGE_60V ; vrange++)
        {
           if (RESET_PUSHED())
               break;

           vmax = VrngeMax[vrange];

           forceV = vmax * 0.85; /* test at 85% of range*/

           //Set The Rail Supples
           if (forceV > 25.0) 
                {
                    vrail_pos = 60.0;
                    vrail_neg = 0.0;
                }
           else
               {
                    vrail_pos = 25.0;
                    vrail_neg = -25.0;
               }

           qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
           qfvi -> WaitForRailsReady(slot, channel);

           //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
           qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
           qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
           qfvi-> GateOn(slot, channel);

			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

           if (EVt_CONNECTED_TO_TESTER)
           {
               qfvi->Measure(slot, channel, measure_array, 100, 1.96e-3);
           }
           else
               for ( sample = 0 ; sample < 100 ; sample++)
                   measure_array[sample] = forceV;

            meas_average = 0.0;
            log_count = 0;
            tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
            double loLimit = forceV - tolerance;
            double hiLimit = forceV + tolerance;
            testID = TESTID(vrange, 4/*interval*/, 0/*isAveraged*/);

            for ( sample = 0 ; sample < 100 ; sample++)
            {
                if (RESET_PUSHED())
                    break;

                bool failed = (measure_array[sample] < loLimit) ||
                              (measure_array[sample] > hiLimit);
                // Datalog up to 20 failing samples
                if (failed && (log_count < 20))
                {
                    snprintf(msg, sizeof(msg), "Sample %d of %d, Single Measure V on the %3.1f V Range", sample + 1, 100, vmax);
					overall_result &= tester->DLog(testID + sample + 1, msg, measure_array[sample],
							loLimit, hiLimit, U_V, "", slot, channel);
                    log_count++;
                }

                meas_average = meas_average + measure_array[sample];
            }

            meas_average = meas_average / 100.0;

           testID = TESTID(vrange, 7/*interval*/, 0/*isAveraged*/);
           snprintf(msg, sizeof(msg), "Average of 100 samples @ 1.96mS Interval Single Measure V on the %3.1f V Range", vmax);
		overall_result &= tester->DLog(testID, msg, meas_average,
				loLimit, hiLimit, U_V, "", slot, channel);

		qfvi-> GateOff(slot, channel);

      }//vrange

		qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

      // Disconnect Channel LF to GND
      qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
      qfvi -> WaitForRailsReady(slot, channel);

  }//channel

  /*  Preform 100 averaged measurements at 1.96ms intervals */
  for (channel = StartChannel ; channel <= EndChannel ; channel++)
  {

      if (RESET_PUSHED())
          break;

      // Connect Channel LF to GND
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      // Set Band Width (BW) and Cap Compensation (CC) gain
      qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

      // Set Clamps
      qfvi-> SetIClamps(slot, channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
      qfvi-> SetVClamps(slot, channel, 25.0, -25.0, (VrngeMax[QFVI_VRNGE_60V]));

      for (vrange = QFVI_VRNGE_2P5V ; vrange <= QFVI_VRNGE_60V ; vrange++)
        {
           if (RESET_PUSHED())
               break;

           vmax = VrngeMax[vrange];

           forceV = vmax * 0.85; /* test at 85% of range*/

           //Set The Rail Supples
           if (forceV > 25.0) 
           {
              vrail_pos = 60.0;
              vrail_neg = 0.0;
           }
           else{
              vrail_pos = 25.0;
              vrail_neg = -25.0;
           }

           qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
           qfvi -> WaitForRailsReady(slot, channel);

           //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
           qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
           qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
           qfvi-> GateOn(slot, channel);

			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

           if (EVt_CONNECTED_TO_TESTER)
           {
               measured1 = qfvi->MeasureAverage(slot, channel, 100, 1.96e-3);
           }
           else
               measured1 = forceV;

           snprintf(msg, sizeof(msg), "100 samples @ 1.96mS Interval Measure V Averaged on the %3.1f V Range", vmax);
           testID = TESTID(vrange, 8/*interval*/, 1/*isAveraged*/);
           tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
		overall_result &= tester->DLog(testID, msg, measured1,
				forceV - tolerance,
				forceV + tolerance,
				U_V, "", slot, channel);

		qfvi-> GateOff(slot, channel);

      }//vrange

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

      // Disconnect Channel LF to GND
      qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
      qfvi -> WaitForRailsReady(slot, channel);

  }//channel


  // Disconnect LF to GND
  if (!g_sysPhx)
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  // Initialize board
  qfvi-> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);   // Let Power supply rails settle

	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // MeasAverageVoltage(UINT Slot)*/

