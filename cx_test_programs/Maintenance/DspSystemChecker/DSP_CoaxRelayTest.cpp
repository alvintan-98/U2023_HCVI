#include "stdafx.h"
#include "TestExecApi.h"
#include "DspSystemChecker.h"
#include "CheckDspSystem.h"

float awgWave[8192];

const float VOLTS_PEAK_INTO_50_OHMS = 0.9f;
const float TARGET_MAGNITUDE = VOLTS_PEAK_INTO_50_OHMS * (float) (sqrt(2.0)/2.0);
const float MAG_TOLERANCE = TARGET_MAGNITUDE * 0.2f;
const double N_PERIODS = 64.0;

void Test_Coax_Relay(int, int, int, int, AWG_CONNECTIONTYPE, DIG_CONNECTIONTYPE, DIG_COUPLERTYPE, DIG_IMPEDTYPE,
					 char [128], char [128], float, float); 

const float TWO_PI = 8.0f * (float) atan(1.0);
static void FillArray(void)
{
	int i;

	for (i=0;i<8192;i++)
		awgWave[i] = 1.0f * (float) sin(TWO_PI * (double) i * N_PERIODS / 8192.0);
}


extern "C" TESTAPP_API BOOL DSP_CoaxRelayTest(UINT digSlot, UINT awgSlot)
{

	bool	test_failed = false;
	char	buff[128],
			test_name_buff[128],
			slot_num_buff[128],
			subtest_buff[128];

	int		awg_chan, dig_chan, parm_chan, parm_relay; 
	float	upperLimit, lowerLimit;

	failures = 0;

	parm_chan	  = tester->GetParmInt("Channel");
	parm_relay	  = tester->GetParmInt("Relay");

	if ((parm_chan != 0) || (parm_chan != 1) || (parm_chan != 2))
	{
		parm_chan =  0;
	}


	if ((parm_relay != 0) || (parm_relay != 1) || (parm_relay != 2))
	{
		parm_relay = 0;
	}


	FillArray();

	// create trace log
	sprintf (buff,"DIG/ AWG Coax Relay Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	// create dlog test name, comment, and dlog
	sprintf (test_name_buff, "DIG/ AWG Coax Relay Test");
	sprintf (slot_num_buff, "DIG/ AWG in SLOTS %d/ %d", digSlot, awgSlot);
	//tester->DLog(g_dlogTestNum, test_name_buff, slot_num_buff);

	//Init the Boards
	dig->BoardInit(digSlot);
	awg->BoardInit(awgSlot);

	Wait(1);

	//Set the Digitizer DDS Clocks
	dig->SetClock(digSlot, DIG_CHAN1, DIG_CLOCK_A, 20.480e06);
	dig->SetClock(digSlot, DIG_CHAN2, DIG_CLOCK_B, 20.480e06);


	//Select the Digitizer clock
	dig->SelectClock(digSlot,DIG_CHAN1,DIG_CLOCK_A);
	dig->SelectClock(digSlot,DIG_CHAN2,DIG_CLOCK_B);
	dig->MeasureSetup(digSlot,DIG_DUAL_CHAN,DIG_MAG/*DIG_TIME*/,(UINT)N_PERIODS,20.48E+006);

	//Set the AWG DDS Clocks
	awg->SetClock(awgSlot, AWG_CHAN1, AWG_CLOCK_A, 20.480e06);
	awg->SetClock(awgSlot, AWG_CHAN2, AWG_CLOCK_B, 20.480e06);

	//Select the AWG clock
	awg->SelectClock(awgSlot,AWG_CHAN1,AWG_CLOCK_A);
	awg->SelectClock(awgSlot,AWG_CHAN2,AWG_CLOCK_B);

	awg->LoadWaveform(awgSlot,AWG_CHAN1,0,8192,awgWave);
	awg->LoadWaveform(awgSlot,AWG_CHAN2,0,8192,awgWave);

	awg_chan = AWG_CHAN1;
	dig_chan = DIG_CHAN1;

	if ((parm_chan == 1 || parm_chan == 0) && (parm_relay == 0 || parm_relay == 1))
	{
		lowerLimit = TARGET_MAGNITUDE - MAG_TOLERANCE;
		upperLimit = TARGET_MAGNITUDE + MAG_TOLERANCE;
	
		sprintf(subtest_buff, "  DIG/ AWG & Dig Chan 1 J1 Relay Closed Test");
	
		Test_Coax_Relay(awgSlot, digSlot, awg_chan, dig_chan, AWG_AUX_J1, DIG_AUX_J1, DIG_DC_COUPLED, DIG_50OHM,  subtest_buff, slot_num_buff, upperLimit, lowerLimit); 
	
		awg->Disconnect(awgSlot, awg_chan);
	
		lowerLimit = -0.05f;
		upperLimit =  0.05f;
	
		sprintf(subtest_buff, "  DIG/ AWG Chan 1 J1 Relay Open Test");
	
		Test_Coax_Relay(awgSlot, digSlot, awg_chan, dig_chan, AWG_AUX_J2, DIG_AUX_J1, DIG_DC_COUPLED, DIG_50OHM,  subtest_buff, slot_num_buff, upperLimit, lowerLimit); 
	}


	if ((parm_chan == 1 || parm_chan == 0) && (parm_relay == 0 || parm_relay == 2))
	{

		lowerLimit = TARGET_MAGNITUDE - MAG_TOLERANCE;
		upperLimit = TARGET_MAGNITUDE + MAG_TOLERANCE;
	
		sprintf(subtest_buff, "  DIG/ AWG & Dig Chan 1 J2 Relay Closed Test");
		Test_Coax_Relay(awgSlot, digSlot, awg_chan, dig_chan, AWG_AUX_J2, DIG_AUX_J2, DIG_DC_COUPLED, DIG_50OHM, subtest_buff, slot_num_buff, upperLimit, lowerLimit); 
	
		sprintf(subtest_buff, "  DIG/ AWG Chan 1 J2 Relay Open Test");
		awg->Disconnect(awgSlot, awg_chan);
		lowerLimit = -0.05f;
		upperLimit =  0.05f;
		Test_Coax_Relay(awgSlot, digSlot, awg_chan, dig_chan, AWG_AUX_J1, DIG_AUX_J2, DIG_DC_COUPLED, DIG_50OHM, subtest_buff, slot_num_buff, upperLimit, lowerLimit); 
	}


	if ((parm_chan == 2 || parm_chan == 0) && (parm_relay == 0 || parm_relay == 1))
	{
		lowerLimit = TARGET_MAGNITUDE - MAG_TOLERANCE;
		upperLimit = TARGET_MAGNITUDE + MAG_TOLERANCE;
	
		awg_chan = AWG_CHAN2;
		dig_chan = DIG_CHAN2;
		
		sprintf(subtest_buff, "  DIG/ AWG & Dig Chan 2 J1 Relay Closed Test");
		Test_Coax_Relay(awgSlot, digSlot, awg_chan, dig_chan, AWG_AUX_J1, DIG_AUX_J1, DIG_DC_COUPLED, DIG_50OHM, subtest_buff, slot_num_buff, upperLimit, lowerLimit); 
	
		awg->Disconnect(awgSlot, awg_chan);
		lowerLimit = -0.05f;
		upperLimit =  0.05f;
	
		sprintf(subtest_buff, "  DIG/ AWG Chan 2 J1 Relay Open Test");
		Test_Coax_Relay(awgSlot, digSlot, awg_chan, dig_chan, AWG_AUX_J2, DIG_AUX_J1, DIG_DC_COUPLED, DIG_50OHM,  subtest_buff, slot_num_buff, upperLimit, lowerLimit); 
	}


	if ((parm_chan == 2 || parm_chan == 0) && (parm_relay == 0 || parm_relay == 2))
	{
		awg_chan = AWG_CHAN2;
		dig_chan = DIG_CHAN2;
	
		lowerLimit = TARGET_MAGNITUDE - MAG_TOLERANCE;
		upperLimit = TARGET_MAGNITUDE + MAG_TOLERANCE;
		awg->Disconnect(awgSlot, awg_chan);
		sprintf(subtest_buff, "  DIG/ AWG & Dig Chan 2 J2 Relay Closed Test");
		Test_Coax_Relay(awgSlot, digSlot, awg_chan, dig_chan, AWG_AUX_J2, DIG_AUX_J2, DIG_DC_COUPLED, DIG_50OHM,  subtest_buff, slot_num_buff, upperLimit, lowerLimit); 
		
		lowerLimit = -0.05f;
		upperLimit =  0.05f;
		awg->Disconnect(awgSlot, awg_chan);
		sprintf(subtest_buff, "  DIG/ AWG Chan 2 J2 Relay Open Test");
		Test_Coax_Relay(awgSlot, digSlot, awg_chan, dig_chan, AWG_AUX_J1, DIG_AUX_J2, DIG_DC_COUPLED, DIG_50OHM,  subtest_buff, slot_num_buff, upperLimit, lowerLimit); 
	}


	if ((parm_chan == 1 || parm_chan == 0) && (parm_relay == 0 || parm_relay == 1))
	{
		awg_chan = AWG_CHAN1;
		dig_chan = DIG_CHAN1;
	
		lowerLimit = -0.05f;
		upperLimit =  0.05f;
	
		awg->Disconnect(awgSlot, awg_chan);
		sprintf(subtest_buff, "  DIG/ Dig Chan 1 J1 Relay Open Test");
		Test_Coax_Relay(awgSlot, digSlot, awg_chan, dig_chan, AWG_AUX_J1, DIG_AUX_J2, DIG_DC_COUPLED, DIG_50OHM,  subtest_buff, slot_num_buff, upperLimit, lowerLimit); 
	}


	if ((parm_chan == 1 || parm_chan == 0) && (parm_relay == 0 || parm_relay == 2))
	{
		awg_chan = AWG_CHAN2;
		dig_chan = DIG_CHAN2;
	
		lowerLimit = -0.05f;
		upperLimit =  0.05f;
	
		awg->Disconnect(awgSlot, awg_chan);
		sprintf(subtest_buff, "  DIG/ Dig Chan 1 J2 Relay Open Test");
		Test_Coax_Relay(awgSlot, digSlot, awg_chan, dig_chan, AWG_AUX_J2, DIG_AUX_J1, DIG_DC_COUPLED, DIG_50OHM,  subtest_buff, slot_num_buff, upperLimit, lowerLimit); 
	}
	
	// clean up
	if (failures > 0) 
	{
		test_failed = true;
		tester->SetFailed();
		sprintf (buff,"...DIG/ AWG Coax Relay Test in SLOTS %d/ %d FAILED", digSlot, awgSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);

	} // if test_failed
	else 
	{
		sprintf (buff,"...DIG/ AWG Coax Relay Test in SLOTS %d/ %d PASSED", digSlot, awgSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	tester->DLog(g_dlogTestNum, test_name_buff, slot_num_buff);

	g_dlogTestNum += 100;

	return test_failed;
}


float waveChan[8192];

void Test_Coax_Relay(int awgSlot, int digSlot, int awg_chan, int dig_chan, AWG_CONNECTIONTYPE connect, 
					 DIG_CONNECTIONTYPE connect2, DIG_COUPLERTYPE coupled, DIG_IMPEDTYPE imped,
					 char subtest_buff [128], char slot_num_buff [128], float upperLimit, float lowerLimit) 
{
	float	result;//, upperLimit, lowerLimit;
	float	array[8192];
	char	buff[128];

	awg->SetFS(awgSlot,awg_chan,AWG_RANGE_2V,VOLTS_PEAK_INTO_50_OHMS,AWG_50OHM,connect);

	awg->SetOffset(awgSlot,awg_chan,AWG_RANGE_2V,0.0,AWG_50OHM,connect);


	//set the signal path for the AWG coax output of J2
	awg->Connect(awgSlot,awg_chan,connect,AWG_FILTER_5MHZ);
	//set the signal path for the digitizer coax input of J1
	dig->Connect(digSlot,dig_chan,connect2,DIG_NO_FILTER,DIG_RANGE_1V,coupled, imped);
    //set the full-scale output and offset on the Chan1 AWG 

/*  Debug code for filter response measurements
	int i,k;
	double arg;
	//Set the AWG DDS Clocks
	awg->SetClock(awgSlot, AWG_CHAN1, AWG_CLOCK_A, 24.576e6);
	awg->SetClock(awgSlot, AWG_CHAN2, AWG_CLOCK_B, 24.576e6);

	//Select the AWG clock
	awg->SelectClock(awgSlot,AWG_CHAN1,AWG_CLOCK_A);
	awg->SelectClock(awgSlot,AWG_CHAN2,AWG_CLOCK_B);
	for (i=1;i<=4095;(i=i+20))
	{
		awg->Stop(awgSlot,awg_chan);
		for(k=0;k<8192;k++)
		{
			arg = (8.0*atan(1.0)*(double)(i*k))/8192.0;
			array[k] = (float)cos(arg);
		}
		awg->LoadWaveform(awgSlot,awg_chan,0,8192, array);
		Wait(0.025);
		awg->Start(awgSlot,awg_chan,0,8192);
		Wait(0.200);
	}
*/

	awg->Start(awgSlot,awg_chan,0,8192);

	Wait(0.5);
	dig->Start(digSlot,dig_chan,0x0000,8192,DIG_TRIGGER_CPU);
	dig->ReadWaveform(digSlot,dig_chan,0x00000,8192, waveChan);

	result = waveChan[0];

	// Check Limits; Show Trace Message
	if (result < lowerLimit || result > upperLimit) 
	{
		++failures;
		tester->SetFailed();
		sprintf (buff, "   %s in Slots %d/ %d FAILED", subtest_buff, digSlot, awgSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
	}
	else 
	{
		sprintf (buff, "  %s in Slots %d/ %d PASSED", subtest_buff, digSlot, awgSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
	}
	
	awg->Stop(awgSlot,awg_chan);
	dig->Disconnect(digSlot,dig_chan);

	// Show DLOG
	tester->DLog(AUTONUM,subtest_buff,result, lowerLimit, upperLimit,U_V, slot_num_buff);
}







