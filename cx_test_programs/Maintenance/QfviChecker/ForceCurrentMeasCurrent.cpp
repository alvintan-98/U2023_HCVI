//******************************************************************************
//
//  Module : ForceCurrentMeasCurrent.cxx
//  Purpose: Source file for ForceCurrentMeasCurrent
//
// Revision History:
//   20110622 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110422 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"

extern bool g_sysPhx;

#define TESTID(point, range, isNegative) \
	(200000*(range) + 10000*(point) + 2000*(isNegative))

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static int  NumberPoints = 1;
static UINT g_pmuChan1 = VI_CHAN1;

//File global variables initialization
void loadForceCurrentMeasCurrentParams()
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
CCV_STATE ForceCurrentMeasCurrent( UINT slot )
{
	loadForceCurrentMeasCurrentParams();
  int channel;
  int irange;
  int points;
  double imax;
  double forceI;

  double GuardBand;
  double GuardBandChecker = 0.5; //50%
  double GuardBandCal = 0.04166667;
  double tolerance;

  int setup_time = 5;

  double measureI = 0.0;
  char msg[256];

	bool overall_result = true;
	int testID;

  /* Get the OP variables */
  Get_OptoolModVars(); 

	tester->DLogTestTitle("qfvi_ck: ForceI_MeasureI_Test");

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  /* Guardband initialization/definition */
  GuardBand = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

  UINT sbaSlot = SbaSlotForCageSlot(slot);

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
	  /* Connect the QFVI to the CAL bus */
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

	  /* Connect the QFVI to the CAL bus and LF to GND*/
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
  }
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
        qfvi-> SetVClamps(slot, channel, 3.5, -3.5, (VrngeMax[QFVI_VRNGE_25V]));

        // Set the Rail supply voltage to +/-13.5V
        qfvi-> SetPowerRails(slot, channel, -3.5, 3.5);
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

             if (EVt_CONNECTED_TO_TESTER)
                 {
                    qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
             }
             else
             {
                    measureI = forceI;
             }

             snprintf(msg, sizeof(msg), "Measure I %f IRange", imax);
			testID = TESTID(0/*points*/, irange, 0/*isNegative*/);
             tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
			overall_result &= tester->DLog(testID, msg, measureI,
                                            - tolerance, tolerance, U_A, "", slot, channel);

			qfvi-> GateOff(slot, channel);
			qfvi-> WaitForPulseReady(slot,channel);


             //------Test Positive and Negative Currents -------
             for (points = 1 ; points <= NumberPoints ; points++)
              {

                if (RESET_PUSHED())
                    break;

                //------Test Positive Currents -------

                if (imax > 0.5) 
                {
                    forceI = (0.7 / double(NumberPoints)) * double(points);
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
                        qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
                }
                else
                {
                    measureI = forceI;
                }

                snprintf(msg, sizeof(msg), "Measure I %f IRange", imax);
				testID = TESTID(points, irange, 0/*isNegative*/);
                tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
				overall_result &= tester->DLog(testID, msg, measureI,
						forceI - tolerance,
						forceI + tolerance,
						U_A, "", slot, channel);

				qfvi-> GateOff(slot, channel);
				qfvi-> WaitForPulseReady(slot,channel);

                //------Test Negative Currents -------
                if (imax > 0.5) 
                {
                    forceI = (-0.7 / double(NumberPoints)) * double(points);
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
                        qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
                }
                else
                {
                        measureI = forceI;
                }

                snprintf(msg, sizeof(msg), "Measure I %f IRange", imax);
				testID = TESTID(points, irange, 1/*isNegative*/);
                tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
				overall_result &= tester->DLog(testID, msg, measureI,
						forceI - tolerance,
						forceI + tolerance,
						U_A, "", slot, channel);

				qfvi-> GateOff(slot, channel);
				qfvi-> WaitForPulseReady(slot,channel);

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

  if (g_sysPhx)
  {
	  /* disconnect the QFVI from the CAL bus and let it float. */
	  PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);

	  /* disconnect the DVM. */
	  g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
  }
  else
  {
	  /* disconnect the QFVI from the CAL bus and let it float. */
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 & K7
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1

	  /* disconnect the DVM. */
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN);  //K4
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);  //K3
	  sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); //K10
	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //K8
  }
  //sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);  //K14
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  // Initialize board
  qfvi-> BoardInit(slot);
  if (!g_sysPhx)
	  sba->BoardInit(sbaSlot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);  // Let Power supply rails settle


	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // ForceCurrentMeasCurrent(Slot)*/

