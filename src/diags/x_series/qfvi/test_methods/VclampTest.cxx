//******************************************************************************
//
//  Module : VclampTest.cxx
//  Purpose: Source file for VclampTest
//
// Revision History:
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
static int  NumberPoints = 6;

//File global variables initialization
void loadVclampTestParams()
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
CCV_STATE VclampTest( UINT slot )
{
	loadVclampTestParams();
  int channel;
  int vrange;
  int points;
  double vmax;
  double Pvclamp;
  double Nvclamp;
  double vclamp;
  double vrail_pos;
  double vrail_neg;

  double GuardBand_val;
  double GuardBandChecker = 1.0;
  double GuardBandCal = 0.04166667;
  double tolerance;

  int setup_time = 15; // May have to change this to 12-15, due to Auto power rail setup

  double measureV = 0.0;
  char msg[256];

	bool overall_result = true;
	int testID;

  /* Get the OP variables */
  Get_OptoolModVars(); 

  tester->DLogTestTitle("qfvi_ck: Vclamp_Test");

  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  /* Guardband initialization/definition */
  GuardBand_val = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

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

      snprintf(msg, sizeof(msg), "Force Voltage Measure Voltage");

      for (vrange = QFVI_VRNGE_2P5V ; vrange <= QFVI_VRNGE_60V ; vrange++)
        {
           if (RESET_PUSHED())
             break;

           vmax = VrngeMax[vrange];


           //------Test Positive and Negative Voltages -------
           for (points = 1 ; points <= NumberPoints ; points++)
            {

               if (RESET_PUSHED())
                 break;

              //------Test Positive Voltages -------
              vclamp = (vmax / double(NumberPoints)) * double(points);
              double vMeasRange = vmax;
              if (points == NumberPoints && vrange != QFVI_VRNGE_60V)
            	  vMeasRange = VrngeMax[vrange+1];

              //Set The Rail Supples
              if (vclamp > 25.0) 
                  {
                      vrail_pos = 60.0;
                      vrail_neg = 0.0;
                      Pvclamp = vclamp;
                      Nvclamp = -1.0;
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
              qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vMeasRange);
              qfvi-> SetCurrent(slot, channel, 0.001, (IrngeMax[QFVI_IRNGE_5MA]), QFVI_AMP_METER_COMP_OFF);
              qfvi-> GateOn(slot, channel);

				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

              if (EVt_CONNECTED_TO_TESTER)
                  {
                      qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
              }
              else
                      measureV = Pvclamp;

                snprintf(msg, sizeof(msg), "Positive Vclamp FI Measure V %3.1f VRange channel %d testpoint %d", vmax, channel, points);

				testID = TESTID(points, vrange, 0/*isNegative*/);
                tolerance = Get_VclampTolerance(Pvclamp, GuardBand_val, g_sysPhx);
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
                      Pvclamp = 1.0;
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
              qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vMeasRange);
              qfvi-> SetCurrent(slot, channel, -0.001, (IrngeMax[QFVI_IRNGE_5MA]), QFVI_AMP_METER_COMP_OFF);
              qfvi-> GateOn(slot, channel);

				qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

              if (EVt_CONNECTED_TO_TESTER)
                  {
                      qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
              }
              else
                      measureV = Nvclamp;

                snprintf(msg, sizeof(msg), "Negative Vclamp FI Measure V %3.1f VRange channel %d testpoint %d", vmax, channel, points);

				testID = TESTID(points, vrange, 1/*isNegative*/);
                tolerance = Get_VclampTolerance(Nvclamp, GuardBand_val, g_sysPhx);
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
  if (!g_sysPhx)
	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

  // Initialize board
  qfvi-> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

	return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // VclampTest(Slot)*/

