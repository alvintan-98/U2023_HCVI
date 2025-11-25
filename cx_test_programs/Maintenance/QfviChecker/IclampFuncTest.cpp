//******************************************************************************
//
//  Module : IclampFuncTest.cxx
//  Purpose: Source file for IclampFuncTest
//
// Revision History:
//   20110707 - SPR 136087 vkurkchi
//      ovi->g_pmu and meterMan->g_dcv_meter conversion
//   20110706 SPR 135749 vkurkchi
//      test_method to testscape refactor
//   20110609 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//     Now testID's aren't changed when channel changes.
//   20110429 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"

#include "PhxXAdapterUtils.h"

extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static int  NumberPoints = 1;

void loadIclampFuncTestParams()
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

#define TESTID(point, range, isQfviMeas, isNegative) \
  (200000*(range) + 10000*(point) + 1000*(isQfviMeas) + 2000*(isNegative))

//------------------------------------------------------------------------------
CCV_STATE IclampFuncTest( UINT slot )
{
	loadIclampFuncTestParams();
  int channel;
  int irange;
  int points;
  double imax, vmax = 6.0;
  double Iclamp;

  //double GuardBand;
  //double GuardBandChecker = 0.5; //50%
  //double GuardBandCal = 0.04166667;
//  double tolerance;

  //int g_meterInitialized = 0;

  int setup_time = 30;

  double DVMmeasureI = 0.0;
  double measureI = 0.0;
  char msg[256];

	bool overall_result = true;
	int testID;

  /* Get the OP variables */
  Get_OptoolModVars(); 

  if (FactoryTestMode && FactoryBenchTest)
  {

		tester->DLogTestTitle("qfvi_ck: Iclamp_Func_Test");
    
      /* Guardband initialization/definition */
      //GuardBand = Get_GuardBandValue(GuardBandChecker, GuardBandCal);
    
      StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);
    
      // Initialize board
      qfvi-> BoardInit(slot);
      qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

      // Initialize DVM  ---This code will later be mover to QFVI_INT
      if (g_dcv_meter->meter_reset() == true)
      {
    	  ;//g_meterInitialized = (g_dcv_meter->rear_terminals_connected()) ? 1 : -1;
      }
      //else
      //  g_meterInitialized = 0;


      /* connect System DVM (Current mode) to the CAL bus with reference to GND. */
      //sba->ConnectDVMCurrent(slot);
      g_dcv_meter->ConnectDVMCurrent(slot);
      //sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);	//K14
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      /* Connect the QFVI to the CAL bus and LF to GND*/
      if (!g_sysPhx)
      {
    	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);			//K6 & K7
    	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND);		//K1
      }
      else
    	  PhxXAdapterUtils::controlXAdapterCalRelays(slot,
    			  true,  // force_hi,
    			  false, // sense_hi,
    			  true,  // force_low,
    			  false, // sense_low,
    			  false  // guard_hi
    	  );
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
    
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
            qfvi-> SetVClamps(slot, channel, vmax, -vmax, (VrngeMax[QFVI_VRNGE_25V]));
    
            // Set the Rail supply voltage to +/-13.5V
            qfvi-> SetPowerRails(slot, channel, -vmax, vmax);
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
            qfvi -> WaitForRailsReady(slot, channel);

            for (irange = QFVI_IRNGE_5UA ; irange <= QFVI_IRNGE_500MA ; irange++)
              {
                 if (RESET_PUSHED())
                     break;

                 imax = IrngeMax[irange];
    
                 //------Test Positive and Negative Current Clamps -------
                 for (points = 1 ; points <= NumberPoints ; points++)
                  {
    
                     if (RESET_PUSHED())
                         break;

                     if (imax > 0.5) 
                     {
                         Iclamp = g_sysPhx ? (0.5 / double(NumberPoints)) * double(points) : (0.7 / double(NumberPoints)) * double(points);
                     }
                     else
                     {
                         Iclamp = (imax / double(NumberPoints)) * double(points);
                     }
                     double toleranceLower = Get_IclampToleranceLower(imax);
                     double toleranceUpper = Get_IclampToleranceUpper(Iclamp, imax);
    
                     qfvi-> SetIClamps(slot, channel, Iclamp, -Iclamp, imax);
    
                     //------Test Positive Currents -------
    
                    //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                    qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                    qfvi-> SetVoltage(slot, channel, vmax, vmax, QFVI_AMP_METER_COMP_OFF);
                    qfvi-> GateOn(slot, channel);
    
					qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
					Set_Meter_Config(DcvMeter::DCVM_CURRENT_DC, imax);
    
                    if (EVt_CONNECTED_TO_TESTER)
                        {
                            if (irange == QFVI_IRNGE_5UA ) 
                                {
                                    //DVMmeasureI = MeterMeasureCurrent (); // 5ua range to low for 34410A for reliable measurements
                                    measureI = qfvi-> MeasureAverage(slot, channel, 100, 1.26e-6); // Average on 5uA range due to noise
                                }
                            else
                                {
                                    DVMmeasureI = MeterMeasureCurrent ();
                                    qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
                                }
                        }
                    else
                        {
                            DVMmeasureI = Iclamp;
                            measureI = Iclamp;
                        }
    
                    if (irange != QFVI_IRNGE_5UA ) 
                        {
                            snprintf(msg, sizeof(msg), "Positive IClamp FV DVM Measure I %f IRange channel %d", imax, channel);
							testID = TESTID(points, irange, 0/*isQfviMeas*/, 0/*isNegative*/);
//							tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
							overall_result &= tester->DLog(testID, msg, DVMmeasureI,
									Iclamp + toleranceLower,
									Iclamp + toleranceUpper,
									U_A, "", slot, channel);
                        }
    
                    snprintf(msg, sizeof(msg), "Positive IClamp FV Measure I %f IRange channel %d", imax, channel);
					testID = TESTID(points, irange, 1/*isQfviMeas*/, 0/*isNegative*/);
//					tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
					overall_result &= tester->DLog(testID, msg, measureI,
							Iclamp + toleranceLower,
							Iclamp + toleranceUpper,
							U_A, "", slot, channel);

					qfvi-> GateOff(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                    //------Test Negative Currents -------
    
                    //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                    qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                    qfvi-> SetVoltage(slot, channel, -vmax, vmax, QFVI_AMP_METER_COMP_OFF);
                    qfvi-> GateOn(slot, channel);
    
					qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
    
                    if (EVt_CONNECTED_TO_TESTER)
                        {
                            if (irange == QFVI_IRNGE_5UA ) 
                                {
									//DVMmeasureI = MeterMeasureCurrent (); // 5ua range to low for 34410A for reliable measurements
                                    measureI = qfvi-> MeasureAverage(slot, channel, 100, 1.26e-6); // Average on 5uA range due to noise
                                }
                            else
                                {
									DVMmeasureI = MeterMeasureCurrent ();
                                    qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
                                }
                        }
                    else
                        {
                            DVMmeasureI = -Iclamp;
                            measureI = -Iclamp;
                        }
    
                    if (irange != QFVI_IRNGE_5UA ) 
                        {
                            snprintf(msg, sizeof(msg), "Negative IClamp FV DVM Measure I %f IRange channel %d", imax, channel);
							testID = TESTID(points, irange, 0/*isQfviMeas*/, 1/*isNegative*/);
//							tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
							overall_result &= tester->DLog(testID, msg, measureI,
									-Iclamp - toleranceUpper,
									-Iclamp - toleranceLower,
									U_A, "", slot, channel);
						}

					snprintf(msg, sizeof(msg), "Negative IClamp FV Measure I %f IRange channel %d", imax, channel);
					testID = TESTID(points, irange, 1/*isQfviMeas*/, 1/*isNegative*/);
//					tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
					overall_result &= tester->DLog(testID, msg, measureI,
							-Iclamp - toleranceUpper,
							-Iclamp - toleranceLower,
							U_A, "", slot, channel);

					qfvi-> GateOff(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
                    qfvi-> SetVoltage(slot, channel, 0.0, vmax, QFVI_AMP_METER_COMP_OFF);
    
                }//points
    
            }//iranges
    
			qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

            /* disconnect the channel from the CAL bus and let it float. */
            qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
            qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
			qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
    
    
      }//channel
    
      /* disconnect the QFVI from the CAL bus and let it float. */
      if (!g_sysPhx)
      {
    	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 & K7
    	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
      }
      else
    	  PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);

      /* disconnect the DVM. */
      g_dcv_meter->DisconnectDVM(slot);
      //sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN); //K14
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
    
      // Initialize board
      qfvi-> BoardInit(slot);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);   // Let Power supply rails settle
    
		return overall_result ? CCV_PASSED : CCV_FAILED;
  }

	return CCV_NOT_RUN;
} // IclampFuncTest(UINT Slot)*/

