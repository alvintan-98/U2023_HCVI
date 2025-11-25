
//******************************************************************************
//
//  Module : NoiseTest.cxx
//  Purpose: Source file for NoiseTest
//
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110621 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"

#define NUM_RANGES 6

#include "LbSupport.h"                    // For ComputeMeanAndStddev()

extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static int  NumberPoints = 1;

void loadNoiseTestParams()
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

CCV_STATE NoiseTest( UINT slot )
{
	loadNoiseTestParams();
	int i;
  int channel, sample;
  char msg[256];
  double voltage[4000];
  double rms_voltage;
  double mean;
  StiQfvi *qfvi;
	bool overall_result = true;

  double range[] =
  {
    1.0,
    2.5,
    5.0,
    10.0,
    25.0,
    60.0
  };

  /* Get the OP variables */

  Get_OptoolModVars(); 
	tester->DLogTestTitle("qfvi_ck: NoiseTest");

  qfvi = (StiQfvi *) GetIDriverPointer(TH_SLOT_QFVI);

  // Initialize QFVI board
  
  qfvi -> BoardInit(slot);
  qfvi -> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

  if(!g_sysPhx)
  {
	  // Connect LF to GND
	  qfvi -> SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); // K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
  }

  for (channel = StartChannel ; channel <= EndChannel ; channel++)
  {
    if (RESET_PUSHED())
      break;

   	// Connect Channel LF to GND
   	qfvi -> SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
 
    // Set Clamps

    qfvi -> SetIClamps(slot, channel, 0.010, -0.010, 0.050);

    // set rail voltages

    qfvi -> SetPowerRails(slot, channel, -25.0, 25.0);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
    qfvi -> WaitForRailsReady(slot, channel);

    // noise voltage range loop

    i = 0;

    for (i = 0; i < NUM_RANGES; i++)
    {
      if (RESET_PUSHED())
        break;

      qfvi -> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, range[i], TRUE); // 20 Khz filter on

      if (range[i] == 1.0)
        qfvi -> SetVoltage(slot, channel, 0.0, 2.5, QFVI_AMP_METER_COMP_OFF);

      else
        qfvi -> SetVoltage(slot, channel, 0.0, range[i], QFVI_AMP_METER_COMP_OFF);

      qfvi -> GateOn(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);
      qfvi -> MeasureSetup(slot, channel, QFVI_INTERNAL, 4000, 0.000006, SYNCBUS_LINE_DISABLED, TRUE);
	qfvi->WaitWithSlotWrite(1000 * 50, slot);

      if (EVt_CONNECTED_TO_TESTER)
        qfvi -> ReadMeasured(slot, channel, &voltage[0], 4000);

      else
      {
        sample = 0;

        do
        {
          voltage[sample++] = 0.0;
        } while (sample != 4000);
      }

      ComputeMeanAndStddev(&voltage[0], 4000, &mean, &rms_voltage);
      snprintf(&msg[0], sizeof(msg), "RMS Noise Voltage on the %2.1f Volt Range", range[i]);

	overall_result &= tester->DLog( (i == 0) ? 0 : AUTONUM, msg, rms_voltage,
			-((range[i] * 0.0003) + 0.0015),
			 (range[i] * 0.0003) + 0.0015,
			 U_V, "", slot, channel);

      // set break point before gating off the channel
           
      qfvi -> GateOff(slot, channel);
    } // ranges

    // power down rail voltages

    qfvi -> SetPowerRails(slot, channel, -2.5, 2.5);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
    qfvi -> WaitForRailsReady(slot, channel);

   	// Disconnect Channel LF to GND
   	qfvi -> SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
  } // channel

  if(!g_sysPhx)
  {
	  // Disconnect LF to GND
	  qfvi -> SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); // K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
  }

  // Initialize board

  qfvi -> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * 20, slot);
	return overall_result ? CCV_PASSED : CCV_FAILED;
} // NoiseTest(UINT Slot)*/

