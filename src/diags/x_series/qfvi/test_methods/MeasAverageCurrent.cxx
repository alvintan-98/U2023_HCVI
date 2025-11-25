//******************************************************************************
//
//  Module : MeasAverageCurrent.cxx
//  Purpose: Source file for MeasAverageCurrent
//
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110614 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//     Samples now have unique testID's.  Erased highest and Lowest tests.
//   20110429 SPR 134812 Armen Khachatryan 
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
static int  NumberPoints = 1;
static UINT g_pmuChan1 = VI_CHAN1;

void loadMeasAverageCurrentParams()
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

#define TESTID(point, range, interval, isAveraged) \
  (200000*(range) + 10000*(point) + 5000*(interval) + 2000*(isAveraged))

//------------------------------------------------------------------------------
CCV_STATE MeasAverageCurrent( UINT slot )
{
	loadMeasAverageCurrentParams();
  int channel;
  int irange;
  int points;
  double imax;
  double forceI;

  double GuardBand;
  double GuardBandChecker = 0.5; //50%
  double GuardBandCal = 0.04166667;
  double tolerance;

  int m_time = 5;
  
  double measured1;
  double meas_average;
  double measure_array[4100];
  int sample;
  int log_count;
  char msg[256];

	bool overall_result = true;
  int testID;

  /* Get the OP variables */
  Get_OptoolModVars(); 

	tester->DLogTestTitle("qfvi_ck: MeasureAverageCurrent_Test");

  /* Guardband initialization/definition */
  GuardBand = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

  UINT sbaSlot = SbaSlotForCageSlot(slot);

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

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

  if (g_sysPhx)
  {
	  /* Connect Qfvi channel HF to LF via the THCTL CalBus*/
	  g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23

	  /* Connect the QFVIx to the CAL bus */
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

	  // Connect LF to GND
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
  }
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  /*  Preform 100 single measurements at 1.26us intervals */

  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {

      if (RESET_PUSHED())
          break;

      /* Connect the channel to the CAL bus*/
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      // Set Band Width (BW) and Cap Compensation (CC) gain
      qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

        // Set Clamps
        qfvi-> SetIClamps(slot, channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
        qfvi-> SetVClamps(slot, channel, 15.0, -15.0, (VrngeMax[QFVI_VRNGE_25V]));

        // Set the Rail supply voltage to +/-13.5V
        qfvi-> SetPowerRails(slot, channel, -3.5, 3.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);

        for (irange = QFVI_IRNGE_5UA ; irange <= QFVI_IRNGE_5A ; irange++)
         {
             if (RESET_PUSHED())
                 break;

             imax = IrngeMax[irange];

 
             //------Test Positive Currents -------
             for (points = 1 ; points <= NumberPoints ; points++)
              {

                if (RESET_PUSHED())
                    break;

                if (imax > 0.5) 
                {
                    forceI = (0.7 / double(NumberPoints)) * double(points);
                }
                else
                {
                    forceI = ((imax * 0.75) / double(NumberPoints)) * double(points); /* Test at 75% of ranges*/
                }



                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
                qfvi->WaitForPulseReady(slot,channel);
                qfvi-> GateOn(slot, channel);

				qfvi->WaitWithSlotWrite(1000 * m_time, slot);
 
                if (EVt_CONNECTED_TO_TESTER)
                    {
                        qfvi->Measure(slot, channel, measure_array, 100, 1.26e-6);
                }
                else
                {
                    for ( sample = 0 ; sample < 100 ; sample++)
                        measure_array[sample] = forceI;
                }

                meas_average = 0.0;
                log_count = 0;
                tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
                double loLimit = forceI - tolerance;
                double hiLimit = forceI + tolerance;
                testID = TESTID(points, irange, 0/*interval*/, 0/*isAveraged*/);

                for ( sample = 0 ; sample < 100 ; sample++)
                {
                    meas_average += measure_array[sample];
                }
                meas_average /= 100.0;

                snprintf(msg, sizeof(msg), "Average of 100 samples @ 1.26uS Interval Single Measure I on the %f A Range", imax);
				overall_result &= tester->DLog(testID, msg, meas_average,
						loLimit, hiLimit, U_A, "", slot, channel);

				qfvi-> GateOff(slot, channel);
				qfvi->WaitForPulseReady(slot,channel);

                // Datalog up to 20 failing samples.
                // There is no option to log passing samples.
                for ( sample = 0, log_count = 0 ; log_count < 20 && sample < 100 ; sample++)
                {
                    if (RESET_PUSHED())
                        break;

                    bool failed = (measure_array[sample] < loLimit) ||
                                  (measure_array[sample] > hiLimit);
                    if (failed)
                    {
                        snprintf(msg, sizeof(msg), "Sample %d of %d, Single Measure I on the %f A Range", sample + 1, 100, imax);
						overall_result &= tester->DLog(testID + sample + 1, msg, measure_array[sample],
								loLimit, hiLimit, U_A, "", slot, channel);
                        log_count++;
                    }
                }


            }//points

        }//iranges

		qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


  }//channel





  /*  Preform 100 averaged measurements at 1.26us intervals */

  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {

      if (RESET_PUSHED())
          break;

      /* Connect the channel to the CAL bus*/
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      // Set Band Width (BW) and Cap Compensation (CC) gain
      qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

        // Set Clamps
        qfvi-> SetIClamps(slot, channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
        qfvi-> SetVClamps(slot, channel, 15.0, -15.0, (VrngeMax[QFVI_VRNGE_25V]));

        // Set the Rail supply voltage to +/-13.5V
        qfvi-> SetPowerRails(slot, channel, -3.5, 3.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);

         for (irange = QFVI_IRNGE_5UA ; irange <= QFVI_IRNGE_5A ; irange++)
         {
             if (RESET_PUSHED())
                 break;

             imax = IrngeMax[irange];


             //------Test Positive Currents -------
             for (points = 1 ; points <= NumberPoints ; points++)
              {

                if (RESET_PUSHED())
                    break;

                if (imax > 0.5) 
                {
                    forceI = (0.7 / double(NumberPoints)) * double(points);
                }
                else
                {
                    forceI = ((imax * 0.75) / double(NumberPoints)) * double(points); /* Test at 75% of ranges*/
                }



                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
                qfvi->WaitForPulseReady(slot,channel);
                qfvi-> GateOn(slot, channel);

				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                    {
                        measured1 = qfvi->MeasureAverage(slot, channel, 100, 1.26e-6);
                }
                else
                        measured1 = forceI;

                snprintf(msg, sizeof(msg), "100 samples @ 1.26uS Interval Measure I Averaged on the %f A Range", imax);
                testID = TESTID(points, irange, 0/*interval*/, 1/*isAveraged*/);
                tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
				overall_result &= tester->DLog(testID, msg, measured1,
						forceI - tolerance,
						forceI + tolerance,
						U_A, "", slot, channel);

				qfvi-> GateOff(slot, channel);

            }//points

        }//iranges

		qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


  }//channel





  /*  Preform 100 averaged measurements at 1.96ms intervals */

  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {

      /* Connect the channel to the CAL bus*/
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      // Set Band Width (BW) and Cap Compensation (CC) gain
      qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

        // Set Clamps
        qfvi-> SetIClamps(slot, channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
        qfvi-> SetVClamps(slot, channel, 15.0, -15.0, (VrngeMax[QFVI_VRNGE_25V]));

        // Set the Rail supply voltage to +/-13.5V
        qfvi-> SetPowerRails(slot, channel, -3.5, 3.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);

        for (irange = QFVI_IRNGE_5UA ; irange <= QFVI_IRNGE_5A ; irange++)
         {
             imax = IrngeMax[irange];


             //------Test Positive Currents -------
             for (points = 1 ; points <= NumberPoints ; points++)
              {

                if (imax > 0.5) 
                {
                    forceI = (0.7 / double(NumberPoints)) * double(points);
                }
                else
                {
                    forceI = ((imax * 0.75) / double(NumberPoints)) * double(points); /* Test at 75% of ranges*/
                }



                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
                qfvi->WaitForPulseReady(slot,channel);
                qfvi-> GateOn(slot, channel);

				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                    {
                        measured1 = qfvi->MeasureAverage(slot, channel, 100, 1.96e-3);
                }
                else
                        measured1 = forceI;

                snprintf(msg, sizeof(msg), "100 samples @ 1.96mS Interval Measure I Averaged on the %f A Range", imax);
                testID = TESTID(points, irange, 1/*interval*/, 1/*isAveraged*/);
                tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
				overall_result &= tester->DLog(testID, msg, measured1,
						forceI - tolerance,
						forceI + tolerance,
						U_A, "", slot, channel);

				qfvi-> GateOff(slot, channel);
				qfvi->WaitForPulseReady(slot,channel);

            }//points

        }//iranges

		qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


  }//channel

  /* disconnect the DVM. */
  if (g_sysPhx)
  {
	  PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);

	  g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
  }
  else
  {
	  // Disconnect LF to GND
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 & K7
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1

	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN);  //K4
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);  //K3
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); //K10
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //K8
//	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);  //K14
  }
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  // Initialize board
  qfvi-> BoardInit(slot);
  if (!g_sysPhx)
	  sba->BoardInit(sbaSlot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);  // Let Power supply rails settle

	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // MeasAverageCurrent(UINT Slot)*/

