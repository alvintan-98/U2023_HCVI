//******************************************************************************
//
//  Module : ForceCurrentMeasCurrentDVM.cxx
//  Purpose: Source file for ForceCurrentMeasCurrentDVM
//
// Revision History:
//   20110707 - SPR 136087 vkurkchi
//      ovi->g_pmu and meterMan->g_dcv_meter conversion
//   20110706 SPR 135749 vkurkchi
//      test_method to testscape refactor
//   201105027 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//     Fix wrong argument in SETTESTID.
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

void loadForceCurrentMeasCurrentDVMParams()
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
	(200000*(range) + 10000*(point) + 5000*(isQfviMeas) + 2000*(isNegative))

//------------------------------------------------------------------------------
CCV_STATE ForceCurrentMeasCurrentDVM( UINT slot )
{
	loadForceCurrentMeasCurrentDVMParams();
  int channel;
  int irange;
  int points;
  double imax, vmax = 5.0;
  double forceI;

  double GuardBand;
  double GuardBandChecker = 0.5; //50%
  double GuardBandCal = 0.04166667;
  double tolerance;

  //int g_meterInitialized = 0;

//  int setup_time = 15;
  int setup_time = 5;
                  
  double DVMmeasureI = 0.0;
  double measureI = 0.0;
  char msg[256];

	bool overall_result = true;
	int testID;

  /* Get the OP variables */
  Get_OptoolModVars(); 

  if (FactoryTestMode && FactoryBenchTest)
  {
    
		tester->DLogTestTitle("qfvi_ck: ForceI_MeasureI_DVM_Test");

      /* Guardband initialization/definition */
      GuardBand = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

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
      g_dcv_meter->ConnectDVMCurrent(slot),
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
          qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); //K15, K19, K23, or K27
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

            snprintf(msg, sizeof(msg), "Force Current DVM Measure Current");
    
            for (irange = QFVI_IRNGE_5UA ; irange <= QFVI_IRNGE_5A ; irange++)
             {
                 if (RESET_PUSHED())
                     break;

                 imax = IrngeMax[irange];
    
                 //------Test Irange  at Zero Current -------
                 forceI = 0.0;

                 //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                 qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                 qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
                 qfvi-> WaitForPulseReady(slot,channel);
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
                        DVMmeasureI = forceI;
                        measureI = forceI;
                 }
    
                 if (irange != QFVI_IRNGE_5UA ) 
                     {
                         snprintf(msg, sizeof(msg), "Force I DVM Measure I %f IRange", imax);
						testID = TESTID(0/*points*/, irange, 0/*isQfviMeas*/, 0/*isNegative*/);
                         tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
						overall_result &= tester->DLog(testID, msg, DVMmeasureI,
                                                        - tolerance, tolerance, U_A, "", slot, channel);
                     }
    
				testID = TESTID(0/*points*/, irange, 1/*isQfviMeas*/, 0/*isNegative*/);
                 snprintf(msg, sizeof(msg), "Measure I %f IRange", imax);
                 tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
				overall_result &= tester->DLog(testID, msg, measureI,
						- tolerance, tolerance, U_A, "", slot, channel);
    
				qfvi-> GateOff(slot, channel);
				qfvi->WaitForPulseReady(slot,channel);

    
                 //------Test Positive and Negative Currents -------
                 for (points = 1 ; points <= NumberPoints ; points++)
                  {
    
                    if (RESET_PUSHED())
                        break;

                    //------Test Positive Currents -------
    
                    if (imax > 0.5) 
                    {
                        forceI = g_sysPhx ? (0.5 / double(NumberPoints)) * double(points) : (0.7 / double(NumberPoints)) * double(points);
                    }
                    else
                    {
                        forceI = (imax / double(NumberPoints)) * double(points);
                    }
    
    
    
                    //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                    qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                    qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
                    qfvi-> WaitForPulseReady(slot,channel);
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
                        DVMmeasureI = forceI;
                        measureI = forceI;
                    }
    
                    if (irange != QFVI_IRNGE_5UA ) 
                        {
                            snprintf(msg, sizeof(msg), "Force I DVM Measure I %f IRange", imax);
							testID = TESTID(points, irange, 0/*isQfviMeas*/, 0/*isNegative*/);
                            tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
							overall_result &= tester->DLog(testID, msg, DVMmeasureI,
									forceI - tolerance,
									forceI + tolerance,
									U_A, "", slot, channel);
                        }
    
                    snprintf(msg, sizeof(msg), "Measure I %f IRange", imax);
					testID = TESTID(points, irange, 1/*isQfviMeas*/, 0/*isNegative*/);
                    tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
					overall_result &= tester->DLog(testID, msg, measureI,
							forceI - tolerance,
							forceI + tolerance,
							U_A, "", slot, channel);
    
					qfvi-> GateOff(slot, channel);
					qfvi->WaitForPulseReady(slot,channel);

                    //------Test Negative Currents -------
                    if (imax > 0.5) 
                    {
                        forceI = g_sysPhx ? (-0.5 / double(NumberPoints)) * double(points) : (-0.7 / double(NumberPoints)) * double(points);
                    }
                    else
                    {
                        forceI = (-1)*((imax / double(NumberPoints)) * double(points));
                    }
    
    
                    //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                    qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                    qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
                    qfvi-> WaitForPulseReady(slot,channel);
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
                            DVMmeasureI = forceI;
                            measureI = forceI;
                    }
    
                    if (irange != QFVI_IRNGE_5UA ) 
                        {
                            snprintf(msg, sizeof(msg), "Force I DVM Measure I %f IRange", imax);
							testID = TESTID(points, irange, 0/*isQfviMeas*/, 1/*isNegative*/);
                            tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
							overall_result &= tester->DLog(testID, msg, DVMmeasureI,
									forceI - tolerance,
									forceI + tolerance,
									U_A, "", slot, channel);
                        }
    
                    snprintf(msg, sizeof(msg), "Measure I %f IRange", imax);
					testID = TESTID(points, irange, 1/*isQfviMeas*/, 1/*isNegative*/);
                    tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
					overall_result &= tester->DLog(testID, msg, measureI,
							forceI - tolerance,
							forceI + tolerance,
							U_A, "", slot, channel);

					qfvi-> GateOff(slot, channel);
					qfvi->WaitForPulseReady(slot,channel);
	                qfvi-> SetCurrent(slot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
    
    
                }//points
    
            }//iranges
    
			qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

            /* disconnect the channel from the CAL bus and let it float. */
            qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
            qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
			qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

            qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
            qfvi -> WaitForRailsReady(slot, channel);
    
    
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
      //sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);	//K14
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
    
      // Initialize board
      qfvi-> BoardInit(slot);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);  // Let Power supply rails settle
    
    
      return overall_result ? CCV_PASSED : CCV_FAILED;
  }

  return CCV_NOT_RUN;
 
} // ForceCurrentMeasCurrentDVM(UINT Slot)*/

