//******************************************************************************
//
//  Module : IClampTest.cxx
//  Purpose: Source file for IClampTest
//
// Revision History:
//   20110622 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110426 SPR 134812 Armen Khachatryan 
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
static int  NumberPoints = 4;
static UINT g_pmuChan1 = VI_CHAN1;

//File global variables initialization
void loadIClampTestParams()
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
CCV_STATE IClampTest( UINT slot )
{
	loadIClampTestParams();
  int channel;
  int irange;
  int points;
  double imax;
  double Iclamp;

  double GuardBand;
  double GuardBandChecker = 1.0;
  double GuardBandCal = 0.04166667;
  double tolerance;

  int setup_time = 5;

  double measureI = 0.0;
  char msg[256];

	bool overall_result = true;
	int testID;

  /* Get the OP variables */
  Get_OptoolModVars(); 

	tester->DLogTestTitle("qfvi_ck: Iclamp_Test");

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

//	  sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);  //K14
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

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

        for (irange = QFVI_IRNGE_5UA ; irange <= QFVI_IRNGE_5A ; irange++)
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
                     Iclamp = (0.7 / double(NumberPoints)) * double(points);
                 }
                 else
                 {
                     Iclamp = (imax / double(NumberPoints)) * double(points);
                 }

                 qfvi-> SetIClamps(slot, channel, Iclamp, -Iclamp, imax);

                 //------Test Positive Currents -------

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetVoltage(slot, channel, 4.0, 5.0, QFVI_AMP_METER_COMP_OFF);
                qfvi-> GateOn(slot, channel);

				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                    {
                        qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
                }
                else
                {
                    measureI = Iclamp;
                }

                snprintf(msg, sizeof(msg), "Positive IClamp FV Measure I %f IRange", imax);

				testID = TESTID(points, irange, 0/*isNegative*/);
				tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
				overall_result &= tester->DLog(testID, msg, measureI,
						Iclamp,
						Iclamp + tolerance,
						U_A, "", slot, channel);

				qfvi-> GateOff(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                //------Test Negative Currents -------

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetVoltage(slot, channel, -4.0, 5.0, QFVI_AMP_METER_COMP_OFF);
                qfvi-> GateOn(slot, channel);

				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                    {
                        qfvi->Measure(slot, channel, &measureI, 1, 10e-6);
                }
                else
                {
                        measureI = -Iclamp;
                }

                snprintf(msg, sizeof(msg), "Negative IClamp FV Measure I %f IRange", imax);
				testID = TESTID(points, irange, 1/*isNegative*/);
				tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand);
				overall_result &= tester->DLog(testID, msg, measureI,
						-Iclamp - tolerance,
						-Iclamp,
						U_A, "", slot, channel);

				qfvi-> GateOff(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

            }//points

        }//iranges

		qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


  }//channel

  /* disconnect the Calbus. */
  if (g_sysPhx)
  {
	  /* disconnect the QFVI from the CAL bus and let it float. */
	  PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);

	  g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
  }
  else
  {
	  /* disconnect the QFVI from the CAL bus and let it float. */
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 & K7
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1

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
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);   // Let Power supply rails settle

	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // IClampTest(Slot)*/

