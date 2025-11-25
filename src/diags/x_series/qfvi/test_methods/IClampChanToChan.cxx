//******************************************************************************
//
//  Module : IClampChanToChan.cxx
//  Purpose: Source file for IClampChanToChan
//
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110628 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//   20110622 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//     Removed slot and channel information from the comments. Load channel
//     inserted in comment.
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCkGlobal.h"
#include "QfviCk.h"

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  NumberPoints = 4;
static int  GuardBand = 0;

void loadIClampChanToChanParams()
{
	if(tester->GParmExists("StartChannel")){
		StartChannel = tester->GetGParmInt("StartChannel");
	}
	if(tester->GParmExists("EndChannel")){
		EndChannel = tester->GetGParmInt("EndChannel");
	}
	if(tester->GParmExists("NumberPoints")){
		NumberPoints = tester->GetGParmInt("NumberPoints");
	}
	if(tester->GParmExists("GuardBand")){
		GuardBand = tester->GetGParmInt("GuardBand");
	}
}

#define TESTID(point, range, isLoadChan, isNegative) \
	(200000*(range) + 10000*(point) + 5000*(isLoadChan) + 2000*(isNegative))

//------------------------------------------------------------------------------
CCV_STATE IClampChanToChan( UINT slot )
{
	loadIClampChanToChanParams();
  int test_channel;
  int load_channel;
  int irange;
  int points;
  double imax;
  double Iclamp;

  double GuardBand_val;
  double GuardBandChecker = 0.5; //50%
  double GuardBandCal = 0.04166667;
  double tolerance;

  int setup_time = 5;

  double measured_tt_ch = 0.0;
  double measured_ld_ch = 0.0;

  char msg[256];

	int testID;
	bool overall_result = true;

  /* Get the OP variables */
  Get_OptoolModVars(); 

  tester->DLogTestSubtitle("qfvi_ck: Iclamp_ChanToChan_Test");

  /* Guardband initialization/definition */
  GuardBand_val = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

//  UINT sbaSlot = SbaSlotForCageSlot(slot);

//  StiSba *sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  // Initialize SBA board
//  sba->BoardInit(sbaSlot);

  // Initialize board
  qfvi-> BoardInit(slot);
    qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

  /* Connect the QFVI to the LF to GND*/
  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  for ( test_channel = StartChannel ; test_channel <= EndChannel ; test_channel++)
  {

      /* Setup test_channel FI mode, load_channel FV mode 0V */
      if (test_channel == 1)
          load_channel = 2;
      else 
          load_channel = 1;


      /* Connect the Test channel and the load channels together */
      qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
      qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
      qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

      // Set Band Width (BW) and Cap Compensation (CC) gain
      qfvi-> SetBandWidth(slot, test_channel, 5000.0, 0.0); // Set BW to 5K, CC to 0
      qfvi-> SetBandWidth(slot, load_channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

        // Set VClamps
        qfvi-> SetIClamps(slot, load_channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
        qfvi-> SetVClamps(slot, test_channel, 5.0, -5.0, (VrngeMax[QFVI_VRNGE_25V]));
        qfvi-> SetVClamps(slot, load_channel, 5.0, -5.0, (VrngeMax[QFVI_VRNGE_25V]));

        // Set the Rail supply voltage to +/-13.5V
        qfvi-> SetPowerRails(slot, test_channel, -3.5, 3.5);
        qfvi-> SetPowerRails(slot, load_channel, -3.5, 3.5);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

        for (irange = QFVI_IRNGE_5UA ; irange <= QFVI_IRNGE_5A ; irange++)
          {
             imax = IrngeMax[irange];

             qfvi-> SetIClamps(slot, load_channel, imax, -imax, imax);

             //------Test Positive and Negative Current Clamps -------
             for (points = 1 ; points <= NumberPoints ; points++)
              {

                 //Iclamp = (imax / double(NumberPoints)) * double(points);
                 Iclamp = (imax * 0.85 / double(NumberPoints)) * double(points);

                 // Set IClamps
                 qfvi-> SetIClamps(slot, test_channel, Iclamp, -Iclamp, imax);

                 //------Test Positive Currents -------

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetMeasure(slot, load_channel, QFVI_MODE_CURRENT, imax);

                qfvi-> SetVoltage(slot, test_channel, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
                qfvi-> SetCurrent(slot, load_channel, -imax, imax, QFVI_AMP_METER_COMP_OFF);

                qfvi-> GateOn(slot, load_channel);
                qfvi-> GateOn(slot, test_channel);

				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                    {
                        qfvi->Measure(slot, load_channel, &measured_ld_ch, 1, 10e-6);
                        qfvi->Measure(slot, test_channel, &measured_tt_ch, 1, 10e-6);
                    }
                else
                    {
                        measured_ld_ch = Iclamp;
                        measured_tt_ch = Iclamp;
                    }

                snprintf(msg, sizeof(msg), "Positive IClamp FV Measure I %f IRange", imax);
				testID = TESTID(points, irange, 0/*isLoadChan*/, 0/*isNegative*/);
				tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand_val);
				overall_result &= tester->DLog(testID, msg, measured_tt_ch,
						Iclamp,
						Iclamp + tolerance,
						U_A, "", slot, test_channel);

				snprintf(msg, sizeof(msg), "Load channel %d, FI 0.0 Measure I %f IRange", load_channel, imax);
				testID = TESTID(points, irange, 1/*isLoadChan*/, 0/*isNegative*/);
				tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand_val);
				overall_result &= tester->DLog(testID, msg, measured_ld_ch,
						-Iclamp - tolerance,
						-Iclamp,
						U_A, "", slot, test_channel);

				qfvi-> GateOff(slot, test_channel);
				//qfvi-> GateOff(slot, load_channel, QFVI_GATEOFF_HIGH_Z);
				qfvi-> GateOff(slot, load_channel);
				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                //------Test Negative Currents -------

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);
                qfvi-> SetMeasure(slot, load_channel, QFVI_MODE_CURRENT, imax);

                qfvi-> SetVoltage(slot, test_channel, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
                qfvi-> SetCurrent(slot, load_channel, imax, imax, QFVI_AMP_METER_COMP_OFF);

                qfvi-> GateOn(slot, load_channel);
                qfvi-> GateOn(slot, test_channel);

				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                    {
                        qfvi->Measure(slot, load_channel, &measured_ld_ch, 1, 10e-6);
                        qfvi->Measure(slot, test_channel, &measured_tt_ch, 1, 10e-6);
                    }
                else
                    {
                        measured_ld_ch = -Iclamp;
                        measured_tt_ch = -Iclamp;
                    }

                snprintf(msg, sizeof(msg), "Negative IClamp FV Measure I %f IRange", imax);
				testID = TESTID(points, irange, 0/*isLoadChan*/, 1/*isNegative*/);
				tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand_val);
				overall_result &= tester->DLog(testID, msg, measured_tt_ch,
						-Iclamp - tolerance,
						-Iclamp,
						U_A, "", slot, test_channel);

				snprintf(msg, sizeof(msg), "Load channel %d, Load FI 0.0 Measure I %f IRange", load_channel, imax);
				testID = TESTID(points, irange, 1/*isLoadChan*/, 1/*isNegative*/);
				tolerance = Get_IclampTolerance(Iclamp, imax, GuardBand_val);
				overall_result &= tester->DLog(testID, msg, measured_ld_ch,
						Iclamp,
						Iclamp + tolerance,
						U_A, "", slot, test_channel);

				qfvi-> GateOff(slot, test_channel);
				//qfvi-> GateOff(slot, load_channel, QFVI_GATEOFF_HIGH_Z);
				qfvi-> GateOff(slot, load_channel);
				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

            }//points

        }//iranges

	qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);


  }//channel

  /* disconnect the QFVI from GND and let it float. */
  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  // Initialize board
  qfvi-> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);   // Let Power supply rails settle

  // Initialize SBA board
//  sba->BoardInit(sbaSlot);

	return overall_result ? CCV_PASSED : CCV_FAILED;

 
} // IClampChanToChan(UINT Slot)*/

