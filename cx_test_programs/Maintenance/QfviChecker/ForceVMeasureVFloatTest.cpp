//******************************************************************************
//
//  Module : ForceVMeasureVFloatTest.cxx
//  Purpose: Source file for ForceVMeasureVFloatTest
//
// Revision history:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110616 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//     Now testID's aren't changed when channel changes. Load channel inserted
//     in comment.
//   20110426 SPR 134812 Armen Khachatryan 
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

void loadForceVMeasureVFloatTestParams()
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

#define TESTID(point, range) \
  (400000 + 60000*(range) + 10000*(point));

//------------------------------------------------------------------------------
CCV_STATE ForceVMeasureVFloatTest( UINT slot )
{
	loadForceVMeasureVFloatTestParams();
  int test_channel, load_channel;
  int vrange;
  //int start_vrange;
  int points;
  double vmax, imax;
  double forceV;
  double i_not_float;

  //bool FactoryTest;
  //bool BenchTest;

  bool FactoryGuardBand;
  int GuardBand;
  double GuardBandMax;
  double GuardBandMin;
  double GuardBandOffset;

  int setup_time = 50;

  //double measureV = 0.0; - unused
  double measure_testV = 0.0;
  double measure_loadV = 0.0;
  double measure_testI = 0.0;
  double measure_loadI = 0.0;
  double total_v = 0.0;
  char msg[256];

	bool overall_result = true;
	int testID;

  //FactoryTest = Get_FactoryTestMode();
  //BenchTest = Get_FactoryBenchTestMode();

	tester->DLogTestTitle("qfvi_ck: ForceV_MeasureV_Float_Test");

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  /* Guardband initialization/definition */
  FactoryGuardBand = Get_FactoryGuardBand();
  GuardBand = 100; /* Factory Guard Banding for this test in Percent */
  GetGuardBand (FactoryGuardBand, GuardBand, &GuardBandMin, &GuardBandMax, &GuardBandOffset);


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

      /* Connect the channel to the CAL bus*/
      qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29

      qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_GND_COMM);
      qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_GND_COMM);
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      // Set Band Width (BW) and Cap Compensation (CC) gain
      qfvi-> SetBandWidth(slot, test_channel, 5000.0, 0.0); // Set BW to 5K, CC to 0
      qfvi-> SetBandWidth(slot, load_channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

      // Set Clamps
      imax = (IrngeMax[QFVI_IRNGE_5MA]);
      qfvi-> SetIClamps(slot, test_channel, 5.0e-3, -5.0e-3, imax);
//      qfvi-> SetVClamps(slot, test_channel, 10.0, -10.0, (VrngeMax[QFVI_VRNGE_60V]));
      qfvi-> SetIClamps(slot, load_channel, 5.0e-3, -5.0e-3, imax);
//      qfvi-> SetVClamps(slot, load_channel, 10.0, -10.0, (VrngeMax[QFVI_VRNGE_60V]));

      //if (FactoryTest && BenchTest)
      //    start_vrange = QFVI_VRNGE_2P5V;
      //else
      //    start_vrange = QFVI_VRNGE_60V;


      //for (vrange = start_vrange ; vrange <= QFVI_VRNGE_60V ; vrange++)
        for (vrange =  QFVI_VRNGE_60V; vrange <= QFVI_VRNGE_60V ; vrange++)
          {
             if (RESET_PUSHED())
                 break;

             vmax = VrngeMax[vrange];
             
             for (points = 1 ; points <= NumberPoints ; points++)
               {
                    if (RESET_PUSHED())
                        break;

					testID = TESTID(points, vrange);

                    //------Test Floating Voltages -------
                    forceV = (vmax / double(NumberPoints)) * double(points);

                    //Set The Rail Supples
                    if (forceV > 25.0) 
                        {
                            qfvi-> SetPowerRails(slot, test_channel, 0.0, 60.0);
                            qfvi-> SetPowerRails(slot, load_channel, -60.0, 0.0);
                            qfvi-> WaitForRailsReady(slot, test_channel);
                            qfvi-> WaitForRailsReady(slot, load_channel);
                        }
                    else
                        {
                            qfvi-> SetPowerRails(slot, test_channel, -25.0, 25.0);
                            qfvi-> SetPowerRails(slot, load_channel, -25.0, 25.0);
                            qfvi-> WaitForRailsReady(slot, test_channel);
                            qfvi-> WaitForRailsReady(slot, load_channel);
                        }

					qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
					qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

                    //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                    qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_VOLTAGE, vmax);
                    qfvi-> SetMeasure(slot, load_channel, QFVI_MODE_VOLTAGE, vmax);
                    qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
                    qfvi-> SetVoltage(slot, load_channel, -forceV, vmax, QFVI_AMP_METER_COMP_OFF);
                    qfvi-> GateOn(slot, test_channel);
                    qfvi-> GateOn(slot, load_channel);

					qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                    if (EVt_CONNECTED_TO_TESTER)
                        {
                            qfvi-> Measure(slot, test_channel, &measure_testV, 1, 10e-6);
                            qfvi-> Measure(slot, load_channel, &measure_loadV, 1, 10e-6);
                            qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);
                            qfvi-> SetMeasure(slot, load_channel, QFVI_MODE_CURRENT, imax);
							qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
                            //qfvi-> Measure(slot, test_channel, &measure_testI, 1, 10e-6);
                            //qfvi-> Measure(slot, load_channel, &measure_loadI, 1, 10e-6);
                            measure_testI = qfvi-> MeasureAverage(slot, test_channel, 3000, 10e-6); // have to average due to floating noise issue
                            measure_loadI = qfvi-> MeasureAverage(slot, load_channel, 3000, 10e-6); // have to average due to floating noise issue
                        }
                    else
                        {
                            measure_testV = forceV;
                            measure_loadV = -forceV;
                            measure_testI = 0.0;
                            measure_loadI = 0.0;
                        }

                    snprintf(msg, sizeof(msg), "Floating Force V Measure V %3.1f VRange", vmax);

					overall_result &= tester->DLog(testID, msg, measure_testV,
							GuardBandMin * (forceV * 0.95),
							GuardBandMax * (forceV * 1.05),
							U_V, "", slot, test_channel);

                    snprintf(msg, sizeof(msg), "Test Measure I %f IRange", imax);

					overall_result &= tester->DLog(AUTONUM, msg, measure_testI,
							GuardBandMin * (0.0 - 0.0005),
							GuardBandMax * (0.0 + 0.0005),
							U_A, "", slot, test_channel);


                    snprintf(msg, sizeof(msg), "Load channel %d, Reference Force -V Measure V %3.1f VRange", load_channel, vmax);

					overall_result &= tester->DLog(AUTONUM, msg, measure_loadV,
							GuardBandMax * (-forceV * 1.05),
							GuardBandMin * (-forceV * 0.95),
							U_V, "", slot, test_channel);

                    snprintf(msg, sizeof(msg), "Load channel %d, Load Measure I %f IRange", load_channel, imax);

					overall_result &= tester->DLog(AUTONUM, msg, measure_loadI,
							GuardBandMin * (0.0 - 0.0005),
							GuardBandMax * (0.0 + 0.0005),
							U_A, "", slot, test_channel);

                    total_v = measure_loadV - measure_testV;
                    snprintf(msg, sizeof(msg), "Total Force V with LF to GND");

					overall_result &= tester->DLog(AUTONUM, msg, total_v,
							GuardBandMax * ((-2.0*forceV) * 1.05),
							GuardBandMin * ((-2.0*forceV) * 0.95),
							U_V, "", slot, test_channel);

					qfvi-> GateOff(slot, test_channel);
					qfvi-> GateOff(slot, load_channel);

					qfvi->WaitForPulseReady(slot,test_channel);
					qfvi->WaitForPulseReady(slot,load_channel);

                    /* Check the GND_COMM relays works */
                    if (vrange == QFVI_VRNGE_60V) 
                        {
                            i_not_float = (forceV * 2.0) / 100000.0; // forceV*2 / 100K, the R in the GND_COMM path

                            qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_GND_COMM);
							qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

                            qfvi-> GateOn(slot, test_channel);
                            qfvi-> GateOn(slot, load_channel);

							qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                            if (EVt_CONNECTED_TO_TESTER)
                                {
                                    qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_VOLTAGE, vmax);
                                    qfvi-> SetMeasure(slot, load_channel, QFVI_MODE_VOLTAGE, vmax);
									qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
                                    qfvi-> Measure(slot, test_channel, &measure_testV, 1, 10e-6);
                                    qfvi-> Measure(slot, load_channel, &measure_loadV, 1, 10e-6);
                                    qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);
                                    qfvi-> SetMeasure(slot, load_channel, QFVI_MODE_CURRENT, imax);
									qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
                                    //qfvi-> Measure(slot, test_channel, &measure_testI, 1, 10e-6);
                                    //qfvi-> Measure(slot, load_channel, &measure_loadI, 1, 10e-6);
                                    measure_testI = qfvi->MeasureAverage(slot, test_channel, 3000, 10e-6); // have to average due to floating noise issue
                                    measure_loadI = qfvi->MeasureAverage(slot, load_channel, 3000, 10e-6); // have to average due to floating noise issue
                                }
                            else
                                {
                                    measure_testV = forceV;
                                    measure_loadV = -forceV;
                                    measure_testI = i_not_float;
                                    measure_loadI = -i_not_float;
                                }

                            qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_GND_COMM);

                            snprintf(msg, sizeof(msg), "GND_COMM closed Floating Force V Measure V %3.1f VRange", vmax);

							overall_result &= tester->DLog(AUTONUM, msg, measure_testV,
									GuardBandMin * (forceV * 0.95),
									GuardBandMax * (forceV * 1.05),
									U_V, "", slot, test_channel);

                            snprintf(msg, sizeof(msg), "GND_COMM closed Test Measure I %f IRange", imax);

							overall_result &= tester->DLog(AUTONUM, msg, measure_testI,
									GuardBandMin * (i_not_float * 0.83),
									GuardBandMax * (i_not_float * 1.17),
									U_A, "", slot, test_channel);


                            snprintf(msg, sizeof(msg), "Load channel %d, GND_COMM closed Reference Force -V Measure V %3.1f VRange", load_channel, vmax);

							overall_result &= tester->DLog(AUTONUM, msg, measure_loadV,
									GuardBandMax * (-forceV * 1.05),
									GuardBandMin * (-forceV * 0.95),
									U_V, "", slot, test_channel);

                            snprintf(msg, sizeof(msg), "Load channel %d, GND_COMM closed Load Measure I %f IRange", load_channel, imax);

							overall_result &= tester->DLog(AUTONUM, msg, measure_loadI,
									GuardBandMax * (-i_not_float * 1.17),
									GuardBandMin * (-i_not_float * 0.83),
									U_A, "", slot, test_channel);

                            total_v = measure_loadV - measure_testV;
                            snprintf(msg, sizeof(msg), "GND_COMM closed Total Force V with LF to GND");

							overall_result &= tester->DLog(AUTONUM, msg, total_v,
									GuardBandMax * ((-2.0*forceV) * 1.05),
									GuardBandMin * ((-2.0*forceV) * 0.95),
									U_V, "", slot, test_channel);

							qfvi-> GateOff(slot, test_channel);
							qfvi-> GateOff(slot, load_channel);

							qfvi->WaitForPulseReady(slot,test_channel);
							qfvi->WaitForPulseReady(slot,load_channel);

                        }


               }//points

          }//vranges

		qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /* Disonnect the channel to the CAL bus*/
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29

        qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27

        qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_GND_COMM);
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_GND_COMM);
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


          qfvi-> SetPowerRails(slot, load_channel, -2.5, 2.5);
          qfvi-> SetPowerRails(slot, test_channel, -2.5, 2.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
          qfvi-> WaitForRailsReady(slot, test_channel);
          qfvi-> WaitForRailsReady(slot, load_channel);

    }//channel

  // Disconnect LF to GND
  if (!g_sysPhx)
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


  // Initialize board
    qfvi-> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);   // Let Power supply rails settle

	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // ForceVMeasureVFloatTest(UINT Slot)*/

