
//******************************************************************************
//
//  Module : CompensationTest.cxx
//  Purpose: Source file for CompensationTest
//
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110621 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "LbSupport.h"                    // For ComputeMeanAndStddev()

extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static int  NumberPoints = 1;

void loadCompensationTestParams()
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

CCV_STATE CompensationTest( UINT slot)
{
	loadCompensationTestParams();
  int channel;
  char msg[128];
  int i;
  double measured_data[4000];
  double compensation;
  double mean, rms_voltage[3];
  StiQfvi *qfvi;
	bool overall_result = true;

  /* Get the OP variables */

  Get_OptoolModVars(); 

	tester->DLogTestTitle("qfvi_ck: CompensationTest");

  GetIDriverPointer(TH_SLOT_SBA);  
  qfvi = (StiQfvi *) GetIDriverPointer(TH_SLOT_QFVI);

  // Initialize board
  qfvi-> BoardInit(slot);
  //qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

  for (channel = StartChannel; channel <= EndChannel; channel++)
  {
    if (RESET_PUSHED())
      break;
    

	// set up QFVI to source a voltage, set the proportional gain and to measure 4000 voltage samples

    qfvi -> SetPowerRails(slot, channel, -25.0, 25.0);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
    qfvi -> WaitForRailsReady(slot, channel);

    qfvi -> SetIClamps(slot, channel, 0.100, -0.100, 0.500);
    i = 0;
    compensation = 0.0;

    do
    {
      // set break point before starting the waveform on
      
	  if(i == 2)
	  {
		  qfvi -> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, 60.0, FALSE);
	  }
	  else
	  {
		  qfvi -> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, 10.0, FALSE);
	  }
	  qfvi -> SetVoltage(slot, channel, 0.0, 2.5, FALSE);
      qfvi -> SetBandWidth(slot, channel, 5000.0, compensation);
      qfvi -> GateOn(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 20, slot);
      qfvi -> MeasureSetup(slot, channel, QFVI_INTERNAL, 4000, 0.0000033, SYNCBUS_LINE_DISABLED, TRUE);
	qfvi->WaitWithSlotWrite(1000 * 20, slot);
      qfvi -> GateOff(slot, channel);
      qfvi -> SetBandWidth(slot, channel, 5000.0, 0.0);
	qfvi->WaitWithSlotWrite(1000 * 20, slot);

      if (EVt_CONNECTED_TO_TESTER)
      {
        qfvi -> ReadMeasured(slot, channel, &measured_data[0], 4000);
        ComputeMeanAndStddev(&measured_data[0], 4000, &mean, &rms_voltage[i]);
      }

      else
        rms_voltage[i] = i;

      if (channel == EndChannel)
        break;

      else
      {
        compensation += 2.0;
        i++;
      }
    } while ( i != 3 );

    sprintf(msg, "Compensation Test, Proportional Gain = %.1f, BW = 5KHz", 0.0);
	overall_result &= tester->DLog(0, msg, rms_voltage[0],
			-0.05, 0.05, U_V, "", slot, channel);

    if ( channel != EndChannel)
    {
      sprintf(msg, "Compensation Test, Proportional Gain = %.1f, BW = 5KHz", 2.0);
		overall_result &= tester->DLog(AUTONUM, msg, rms_voltage[1] - rms_voltage[0],
			0.0, 2.0, U_V, "", slot, channel);

      sprintf(msg, "Compensation Test, Proportional Gain = %.1f, BW = 5KHz", 4.0);

		// June 11, 2009 Chuck Brooks, SPR 125669, Upper was 2.0. 30 is an somewhat arbitrary upper limit expected to be higher than the circuit will ever produce.
		// June 11, 2009 Chuck Brooks, SPR 125669, Was Logger.above. Changed to Logger.between to resolve Cpk problem.
		overall_result &= tester->DLog(AUTONUM, msg, rms_voltage[2] - rms_voltage[1],
				0.0, 30.0, U_V, "", slot, channel);
    }
  }

  qfvi -> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * 20, slot);
	return overall_result ? CCV_PASSED : CCV_FAILED;
} // CompensationTest(UINT Slot)*/

