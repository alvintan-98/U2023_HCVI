//******************************************************************************
//
//  Module : ForceVMeasZeroITest.cxx
//  Purpose: Source file for ForceVMeasZeroITest
//
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110527 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//     Changed algorithm to generate unique test ID's.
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

void loadForceVMeasZeroITestParams()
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

#define TESTID(point, vrange, irange, isNegative) \
	(100000*(irange) + 10000*(vrange) + 1000*(point) + 200*(isNegative))

//------------------------------------------------------------------------------
CCV_STATE ForceVMeasZeroITest( UINT slot )
{
	loadForceVMeasZeroITestParams();
  int channel;
  int vrange;
  int irange;
  int points;
  double vmax;
  double imax;
  double forceV;
  double vrail_pos;
  double vrail_neg;

  double GuardBand;
  double GuardBandChecker = 1.0; //100%
  double GuardBandCal = 0.04166667;
  double tolerance;

  int setup_time = 60; //Fix for SPR 118698

  double measureI = 0.0;
  char msg[256];

	bool overall_result = true;
	int testID;

  /* Get the OP variables */
  Get_OptoolModVars(); 

	tester->DLogTestTitle("qfvi_ck: ForceV_Measure_ZeroI_Test");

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

        for (irange = QFVI_IRNGE_5UA ; irange <= QFVI_IRNGE_5A ; irange++)
          {
            for (vrange = QFVI_VRNGE_2P5V ; vrange <= QFVI_VRNGE_60V ; vrange++)
              {
                if (RESET_PUSHED())
                    break;

                vmax = VrngeMax[vrange];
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

                    //------Test Positive Voltages -------
                    forceV = (vmax / double(NumberPoints)) * double(points);

                    //Set The Rail Supples
                    if (forceV > 25.0) 
                        {
                            vrail_pos = forceV;
                            vrail_neg = -0.0;
                            setup_time = 60; //Fix for SPR 118698

                    }
                    else{
                            vrail_pos = 25.0;
                            vrail_neg = -25.0;
                            setup_time = 15;

                    }

                    qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
					qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                    qfvi -> WaitForRailsReady(slot, channel);


                    //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                    qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                    qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
                    qfvi-> GateOn(slot, channel);

					qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                    if (EVt_CONNECTED_TO_TESTER)
                        {
                            //qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
                            measureI = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                    }
                    else
                            measureI = 0.0;

                    snprintf(msg, sizeof(msg), "Force %3.1fV Measure ZeroI %f IRange %3.1f Vrange", forceV,imax, vmax);

					testID = TESTID(points, vrange, irange, 0/*isNegative*/);
					tolerance = Get_FimiTolerance(0.0, imax, GuardBand);
					overall_result &= tester->DLog(testID, msg, measureI,
							-tolerance, tolerance, U_A, "", slot, channel);

					qfvi-> GateOff(slot, channel);

                    //------Test Negative Voltages -------
                    forceV = (-1)*((vmax / double(NumberPoints)) * double(points));

                    //Set The Rail Supples
                    if (forceV < -25.0) 
                        {
                            vrail_pos = 0.0;
                            vrail_neg = forceV;
                            setup_time = 60; //Fix for SPR 118698
                    }
                    else{
                            vrail_pos = 25.0;
                            vrail_neg = -25.0;
                            setup_time = 15;
                    }

                    qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);
					qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                    qfvi -> WaitForRailsReady(slot, channel);

                    //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                    qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                    qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
                    qfvi-> GateOn(slot, channel);

					qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                    if (EVt_CONNECTED_TO_TESTER)
                        {
                            //qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
                            measureI = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
                    }
                    else
                            measureI = 0.0;

                    snprintf(msg, sizeof(msg), "Force %3.1fV Measure ZeroI %f IRange %3.1f Vrange", forceV,imax, vmax);

					testID = TESTID(points, vrange, irange, 1/*isNegative*/);
					tolerance = Get_FimiTolerance(0.0, imax, GuardBand);
					overall_result &= tester->DLog(testID, msg, measureI,
							-tolerance, tolerance, U_A, "", slot, channel);

					qfvi-> GateOff(slot, channel);

                }//points
            }//vrange

        }//iranges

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
 
} // ForceVMeasZeroITest(UINT Slot)*/

