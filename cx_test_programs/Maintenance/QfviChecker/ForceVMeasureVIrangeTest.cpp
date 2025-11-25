//******************************************************************************
//
//  Module : ForceVMeasureVIrangeTest.cxx
//  Purpose: Source file for ForceVMeasureVIrangeTest
//
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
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
static int  NumberPoints = 1;

void loadForceVMeasureVIrangeTestParams()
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
#define TESTID(point, range, isNegative) \
	(200000*(range) + 10000*(point) + 1000*(isNegative))

//------------------------------------------------------------------------------
CCV_STATE ForceVMeasureVIrangeTest( UINT slot )
{
	loadForceVMeasureVIrangeTestParams();
  int channel;
  int irange;
  int points;
  double vmax;
  double imax;
  double forceV;
  //double vrail_pos; - unused
  //double vrail_neg; - unused

  double GuardBand;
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

	tester->DLogTestTitle("qfvi_ck: ForceV_MeasureV_Irange_Test");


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

        // Set rails to +/- 35V
        qfvi-> SetPowerRails(slot, channel, -10.0, 10.0);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);

        snprintf(msg, sizeof(msg), "Force Voltage Measure Voltage");

        vmax = VrngeMax[QFVI_VRNGE_10V]; //set voltage range to 10V

        for (irange = QFVI_IRNGE_5UA ; irange <= QFVI_IRNGE_5A ; irange++)
          {
             if (RESET_PUSHED())
                break;

             imax = IrngeMax[irange];

             /* Set Iclamps which will set the Irange in the ammeter circuit*/
             if (imax > 0.5)
                 qfvi-> SetIClamps(slot, channel, 1.49, -1.49, imax);
             else
                 qfvi-> SetIClamps(slot, channel, imax, -imax, imax);


             //------Test Positive and Negative Voltages -------
             for (points = 1 ; points <= NumberPoints ; points++)
              {

                 if (RESET_PUSHED())
                     break;

                 forceV = (double(irange + 4) / double(NumberPoints)) * double(points);

                 //------Test Positive Voltages -------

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

                snprintf(msg, sizeof(msg), "Force V Measure V %3.1f Vrange %f IRange", vmax,imax);
				testID = TESTID(points, irange, 0/*isNegative*/);
				tolerance = Get_FvmvTolerance(forceV, vmax, GuardBand);
				overall_result &= tester->DLog(testID, msg, measureV,
						forceV - tolerance,
						forceV + tolerance,
						U_V, "", slot, channel);

				qfvi-> GateOff(slot, channel);

                //------Test Negative Voltages -------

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

                snprintf(msg, sizeof(msg), "Force V Measure V %3.1f Vrange %f IRange", vmax,imax);
				testID = TESTID(points, irange, 1/*isNegative*/);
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

  // Disconnect LF to GND
  if (!g_sysPhx)
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  // Initialize board
  qfvi-> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);   // Let Power supply rails settle

	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // ForceVMeasureVIrangeTest(UINT Slot)*//

