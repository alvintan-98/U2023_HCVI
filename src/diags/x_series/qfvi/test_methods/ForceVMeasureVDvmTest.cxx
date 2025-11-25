//******************************************************************************
//
//  Module : ForceVMeasureVDvmTest.cxx
//  Purpose: Source file for ForceVMeasureVDvmTest
//
// Revision History:
//   20110707 - SPR 136087 vkurkchi
//      ovi->g_pmu and meterMan->g_dcv_meter conversion
//   20110706 SPR 135749 vkurkchi
//      test_method to testscape refactor
//   20110421 SPR 134812 Armen Khachatryan 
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

void loadForceVMeasureVDvmTestParams()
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
CCV_STATE ForceVMeasureVDvmTest( UINT slot )
{
	loadForceVMeasureVDvmTestParams();
  int channel;
  int vrange;
  int points;
  double vmax;
  double forceV;
  double vrail_pos;
  double vrail_neg;

  double GuardBand;
  double GuardBandChecker = 0.5; //50%
  double GuardBandCal = 0.04166667;
  double tolerance;

  //int g_meterInitialized = 0;

  int setup_time = 15;

  double DVMmeasureV = 0.0;
  double measureV = 0.0;
  char msg[256];

	bool overall_result = true;
	int testID;

  /* Get the OP variables */
  Get_OptoolModVars(); 

  if (FactoryTestMode && FactoryBenchTest)
  {
		tester->DLogTestTitle("qfvi_ck: ForceV_MeasureV_DVM_Test");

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

      /* connect System DVM (Voltage mode) to the CAL bus with reference to GND. */
      g_dcv_meter->ConnectDVMVoltage(slot);
      //sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);  //K14
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      /* Connect the QFVI to the CAL bus and LF to GND*/
      if (!g_sysPhx)
      {
    	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7
    	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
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

            /* Connect the channel to the CAL bus and GND reference */
            qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
            qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
			qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
			qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

            // Set Band Width (BW) and Cap Compensation (CC) gain
            qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

            // Set Clamps
            qfvi-> SetIClamps(slot, channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
            qfvi-> SetVClamps(slot, channel, 25.0, -25.0, (VrngeMax[QFVI_VRNGE_25V]));

            snprintf(msg, sizeof(msg), "Force Voltage DVM Measure Voltage");

            for (vrange = QFVI_VRNGE_2P5V ; vrange <= QFVI_VRNGE_60V ; vrange++)
              {
                 if (RESET_PUSHED())
                  break;

                 vmax = VrngeMax[vrange];

                 //------Test Vrange  at Zero Voltage -------
                 forceV = 0.0;

                 //Set The Rail Supples
                 if (vmax > 25.0) 
                     {
                         vrail_pos = vmax;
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
				Set_Meter_Config(DcvMeter::DCVM_VOLTS_DC, vmax);

                 if (EVt_CONNECTED_TO_TESTER)
                     {
						DVMmeasureV = MeterMeasureVoltage ();
                         qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
                     }
                 else
                     {
                        DVMmeasureV = forceV;
                        measureV = forceV;
                     }

                 snprintf(msg, sizeof(msg), "Force V DVM Measure V %3.1f VRange", vmax);
				testID = TESTID(0/*points*/, vrange, 0/*isQfviMeas*/, 0/*isNegative*/);
                 tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
				overall_result &= tester->DLog(testID, msg, DVMmeasureV,
						-tolerance, tolerance, U_V, "", slot, channel);

                 snprintf(msg, sizeof(msg), "Measure V %3.1f VRange", vmax);
				testID = TESTID(0/*points*/, vrange, 1/*isQfviMeas*/, 0/*isNegative*/);
                 tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
				overall_result &= tester->DLog(testID, msg, measureV,
						-tolerance, tolerance, U_V, "", slot, channel);

				qfvi-> GateOff(slot, channel);

                 //------Test Positive and Negative Voltages -------
                 for (points = 1 ; points <= NumberPoints ; points++)
                   {

                        if (RESET_PUSHED())
                            break;

                        //------Test Positive Voltages -------
                        forceV = (vmax / double(NumberPoints)) * double(points);

                        //Set The Rail Supples
                        if (forceV > 25.0)
                            {
                                vrail_pos = forceV;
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
                                DVMmeasureV = MeterMeasureVoltage ();
                                qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
                            }
                        else
                            {
                                DVMmeasureV = forceV;
                                measureV = forceV;
                            }

                        snprintf(msg, sizeof(msg), "Force V DVM Measure V %3.1f VRange", vmax);
						testID = TESTID(points, vrange, 0/*isQfviMeas*/, 0/*isNegative*/);
                        tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
						overall_result &= tester->DLog(testID, msg, DVMmeasureV,
								forceV - tolerance,
								forceV + tolerance,
								U_V, "", slot, channel);

                        snprintf(msg, sizeof(msg), "Measure V %3.1f VRange", vmax);
						testID = TESTID(points, vrange, 1/*isQfviMeas*/, 0/*isNegative*/);
                        tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
						overall_result &= tester->DLog(testID, msg, measureV,
								forceV - tolerance,
								forceV + tolerance,
								U_V, "", slot, channel);

						qfvi-> GateOff(slot, channel);

                        //------Test Negative Voltages -------

                        //Set The Rail Supples
                        if (-forceV < -25.0) 
                            {
                                vrail_pos = 0.0;
                                vrail_neg = -forceV;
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
                        qfvi-> SetVoltage(slot, channel, -forceV, vmax, QFVI_AMP_METER_COMP_OFF);
                        qfvi-> GateOn(slot, channel);

						qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                        if (EVt_CONNECTED_TO_TESTER)
                            {
                                DVMmeasureV = MeterMeasureVoltage ();
                                qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
                            }
                        else
                            {
                                DVMmeasureV = -forceV;
                                measureV = -forceV;
                            }

                        snprintf(msg, sizeof(msg), "Force V DVM Measure V %3.1f VRange", vmax);
						testID = TESTID(points, vrange, 0/*isQfviMeas*/, 1/*isNegative*/);
                        tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
						overall_result &= tester->DLog(testID, msg, DVMmeasureV,
								-forceV - tolerance,
								-forceV + tolerance,
								U_V, "", slot, channel);

                        snprintf(msg, sizeof(msg), "Measure V %3.1f VRange", vmax);
						testID = TESTID(points, vrange, 1/*isQfviMeas*/, 1/*isNegative*/);
                        tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
						overall_result &= tester->DLog(testID, msg, measureV,
								-forceV - tolerance,
								-forceV + tolerance,
								U_V, "", slot, channel);

						qfvi-> GateOff(slot, channel);
                        qfvi-> SetVoltage(slot, channel, 0.0, vmax, QFVI_AMP_METER_COMP_OFF);

                   }//points

              }//vranges

			qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

              /* disconnect the channel from the CAL bus and let it float. */
				qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);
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
        //sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);  //K14
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        // Initialize board
        qfvi-> BoardInit(slot);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);   // Let Power supply rails settle


		return overall_result ? CCV_PASSED : CCV_FAILED;
  }

	return CCV_NOT_RUN;
} // ForceVMeasureVDvmTest(UINT Slot)*/

