//******************************************************************************
//
//  Module : PrePowerTest.cxx
//  Purpose: Source file for PrePowerTest
//
// Revision History:
//   20110622 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//     Fixed uninitialized variable using
//   20110622 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110421 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"

#define TESTID(point, range, isNegative) \
  (200000*(range) + 10000*(point) + 2000*(isNegative))

extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static int  NumberPoints = 1;

//File global variables initialization
void loadPrePowerTestParams()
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

//------------------------------------------------------------------------------
CCV_STATE PrePowerTest( UINT slot )
{
  loadPrePowerTestParams();
  int channel;
  int vrange;
  int points;
  double vmax;
  double forceV;
  double vrail_pos;
  double vrail_neg;
  double Pvclamp;
  double Nvclamp;
  double vclamp;

  double GuardBand;
  double GuardBand_val;
  double GuardBandChecker = 0.5; //50%
  double GuardBandCal = 0.04166667;
  double tolerance;

  int setup_time = 15;

  double measureV = 0.0;
  char msg[256];

	bool overall_result = true;
	int testID;

  /* Get the OP variables */
  Get_OptoolModVars(); 

  tester->DLogTestTitle("qfvi_ck: PrePower_Test");

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  /* Guardband initialization/definition */
  GuardBand = Get_GuardBandValue(GuardBandChecker, GuardBandCal);
  GuardBand_val = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

  // Initialize board
  qfvi-> BoardInit(slot);
  qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

  // Connect LF to GND
  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  //*******************************************************************//
  //*                                                                 *//
  //* Amplifier Short test.                                           *//
  //*                                                                 *//
  //*******************************************************************//

	tester->DLogTestSubtitle("qfvi_ck: Amplifier Short test");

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

        snprintf(msg, sizeof(msg), "Force Voltage Measure Voltage");

             if (RESET_PUSHED())
               break;

             vmax = VrngeMax[QFVI_VRNGE_10V];

             forceV = 0.0;

             qfvi-> SetPowerRails(slot, channel, -0.0, 60.0);
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
             qfvi -> WaitForRailsReady(slot, channel);

             //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
             qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

             if (EVt_CONNECTED_TO_TESTER)
                 {
                     qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
                 }
             else
                     measureV = forceV;

             snprintf(msg, sizeof(msg), "Amplifier output voltage with +73.0V/-10.0V Rails");

			testID = TESTID(1/*points*/, 1, 0/*isNegative*/);
			tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
			overall_result &= tester->DLog(testID, msg, measureV,
					forceV - tolerance,
					forceV + tolerance,
					U_V, "", slot, channel);


             qfvi-> SetPowerRails(slot, channel, -60.0, 0.0);
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
             qfvi -> WaitForRailsReady(slot, channel);

             //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
             qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

             if (EVt_CONNECTED_TO_TESTER)
                 {
                     qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
                 }
             else
                     measureV = forceV;

             snprintf(msg, sizeof(msg), "Amplifier output voltage with +10.0V/-73.0V Rails");

			testID = TESTID(0/*points*/, 1, 0/*isNegative*/);
			tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
			overall_result &= tester->DLog(testID, msg, measureV,
					forceV - tolerance,
					forceV + tolerance,
					U_V, "", slot, channel);



        // Disconnect Channel LF to GND
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);

    }//channel


  //*******************************************************************//
  //*                                                                 *//
  //* FVMV test.                                                      *//
  //*                                                                 *//
  //*******************************************************************//

  tester->DLogTestSubtitle("qfvi_ck: FVMV test");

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

        snprintf(msg, sizeof(msg), "Force Voltage Measure Voltage");

        for (vrange = QFVI_VRNGE_10V ; vrange <= QFVI_VRNGE_10V ; vrange++)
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

             if (EVt_CONNECTED_TO_TESTER)
                 {
                     qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
                 }
             else
                     measureV = forceV;

             snprintf(msg, sizeof(msg), "Force V Measure V %3.1f VRange", vmax);

			testID = TESTID(0/*points*/, vrange, 0/*isNegative*/);
			tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
			overall_result &= tester->DLog(testID, msg, measureV,
					forceV - tolerance,
					forceV + tolerance,
					U_V, "", slot, channel);

			qfvi-> GateOff(slot, channel);

             //------Test Positive and Negative Voltages -------
             for (points = 1 ; points <= NumberPoints ; points++)
               {
                    if (RESET_PUSHED())
                      break;

                    forceV = (vmax / double(NumberPoints)) * double(points);

                    //------Test Positive Voltages -------

                    //Set The Rail Supples
                    if (forceV > 25.0) 
                        {
                            vrail_pos = forceV;
                            vrail_neg = -0.0;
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
                            qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
                        }
                    else
                            measureV = forceV;

					testID = TESTID(points, vrange, 0/*isNegative*/);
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
                            qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
                        }
                    else
                            measureV = -forceV;

					testID = TESTID(points, vrange, 1/*isNegative*/);
					tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
					overall_result &= tester->DLog(testID, msg, measureV,
							-forceV - tolerance,
							-forceV + tolerance,
							U_V, "", slot, channel);

					qfvi-> GateOff(slot, channel);

               }//points

          }//vranges

		qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        // Disconnect Channel LF to GND
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);

    }//channel

  //*******************************************************************//
  //*                                                                 *//
  //* Vclamp test.                                                    *//
  //*                                                                 *//
  //*******************************************************************//
  
	tester->DLogTestSubtitle("qfvi_ck: Vclamp test");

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

      snprintf(msg, sizeof(msg), "Force Voltage Measure Voltage");

      for (vrange = QFVI_VRNGE_10V ; vrange <= QFVI_VRNGE_10V ; vrange++)
        {
           vmax = VrngeMax[vrange];


           //------Test Positive and Negative Voltages -------
           for (points = 1 ; points <= NumberPoints ; points++)
            {

              //------Test Positive Voltages -------
              vclamp = (vmax / double(NumberPoints)) * double(points);

              //Set The Rail Supples
              if (vclamp > 25.0) 
                  {
                      vrail_pos = 60.0;
                      vrail_neg = 0.0;
                      Pvclamp = vclamp;
                      Nvclamp = 0.0;
              }
              else{
                      vrail_pos = 25.0;
                      vrail_neg = -25.0;
                      Pvclamp = vclamp;
                      Nvclamp = -vclamp;
              }

              qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
				qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
              qfvi -> WaitForRailsReady(slot, channel);

              // Set the Vclamps
              qfvi-> SetVClamps(slot, channel, Pvclamp, Nvclamp, vmax);

              //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
              qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
              qfvi-> SetCurrent(slot, channel, 0.001, (IrngeMax[QFVI_IRNGE_5MA]), QFVI_AMP_METER_COMP_OFF);
              qfvi-> GateOn(slot, channel);

				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

              if (EVt_CONNECTED_TO_TESTER)
                  {
                      qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
              }
              else
                      measureV = Pvclamp;

                snprintf(msg, sizeof(msg), "Positive Vclamp FI Measure V %3.1f VRange", vmax);

				testID = TESTID(points, vrange, 0/*isNegative*/);
				tolerance = Get_VclampTolerance(Pvclamp, GuardBand_val);
				overall_result &= tester->DLog(testID, msg, measureV,
						Pvclamp,
						Pvclamp + tolerance,
						U_V, "", slot, channel);

				qfvi-> GateOff(slot, channel);

              //------Test Negative Voltages -------
              vclamp = (-1)*((vmax / double(NumberPoints)) * double(points));

              //Set The Rail Supples
              if (vclamp < -25.0) 
                  {
                      vrail_pos = 0.0;
                      vrail_neg = -60.0;
                      Pvclamp = 0.0;
                      Nvclamp = vclamp;
              }
              else{
                      vrail_pos = -25.0;
                      vrail_neg = 25.0;
                      Pvclamp = -vclamp;
                      Nvclamp = vclamp;
              }

              qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
				qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
              qfvi -> WaitForRailsReady(slot, channel);

              // Set the Vclamps
              qfvi-> SetVClamps(slot, channel, Pvclamp, Nvclamp, vmax);

              //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
              qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
              qfvi-> SetCurrent(slot, channel, -0.001, (IrngeMax[QFVI_IRNGE_5MA]), QFVI_AMP_METER_COMP_OFF);
              qfvi-> GateOn(slot, channel);

				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

              if (EVt_CONNECTED_TO_TESTER)
                  {
                      qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
              }
              else
                      measureV = Nvclamp;

                snprintf(msg, sizeof(msg), "Negative Vclamp FI Measure V %3.1f VRange", vmax);

				testID = TESTID(points, vrange, 1/*isNegative*/);
				tolerance = Get_VclampTolerance(Nvclamp, GuardBand_val);
				overall_result &= tester->DLog(testID, msg, measureV,
						Nvclamp - tolerance,
						Nvclamp,
						U_V, "", slot, channel);

				qfvi-> GateOff(slot, channel);

          }//points

      }//vranges

		qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

      // Disconnect Channel LF to GND
      qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
      qfvi -> WaitForRailsReady(slot, channel);


  }//channel



    // Disconnect LF to GND
    qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

    // Initialize board
    qfvi-> BoardInit(slot); 
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);  // Let Power supply rails settle

    //SPR 122914 Display meassage indicating program terminated early
	if (!overall_result)
		tester->DLogTestMessage(0, "qfvi_ck: Terminated early due to inital power failures");


	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // PrePowerTest(Slot)*/

