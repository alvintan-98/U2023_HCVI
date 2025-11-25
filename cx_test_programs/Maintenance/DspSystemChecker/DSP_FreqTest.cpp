#include "stdafx.h"
#include "TestExecApi.h"
#include "DspSystemChecker.h"
#include "CheckDspSystem.h"
#include "MathLib.h"
//
// Frequency Test  7/21/04
//
// Notes:
// 1.  This test uses the DUT connections through the analog bus, as DIG -01 is AC coupled on the coaxial paths and
//     will not allow for proper detection of frequency values below 200KHz.
//
// 2.  DUT connections are high impedance.  Frequency tests do not qualify amplitude, so impedance
//     differences between DIG variants will not affect test.
//
// 3.  AWG does not have high impedance connection available.  All output paths are driving 50 Ohms.
//     The high impedance qualifier applies to the requested voltage setting.  The mapping is as such:
//            4V    High Impedance
//            2V    50 Ohm           -- use this range and impedance for high output settings
//            1V    High Impedance
//            0.5V  50 Ohm           -- use this range and impedance for low output settings
//
//     Furthermore, the DUT connection outputs are half that of the coaxial.
//     2V range, coax connection begets 2V peak into 50 Ohm termination.
//     2V range, DUT connection begets 1V peak into 50 Ohm termination.
//

float GetFrequency(int digPoints, float waveChan [], float awgClock, int nPoints);
float GetDigFrequency(int digPoints, float waveChan [], float digClock, int nPoints);

float awgWaveform [50000];	
float digWaveform [8192];

const DSP_CLOCKSELECT AWG_CLOCK[2] = {DSP_CLOCK_A,DSP_CLOCK_B};
const DSP_CLOCKSELECT DIG_CLOCK[2] = {DSP_CLOCK_A,DSP_CLOCK_B};

#define AWG_TESTS 9
#define DIG_TESTS 10
struct AWG_STRUCT
{
	double awgFreq;
	UINT   nPoints;
};

struct DIG_STRUCT
{
	double digFreq;
	double digPoints;
	double awgFreq;
	UINT   nPoints;
};

const struct AWG_STRUCT AWG_T[AWG_TESTS] =
{
	{10.0,5}, 
	{100.0,50}, 
	{1.0E+03,500}, 
	{10.0E+03,5000}, 
	{100.0E+03,50000}, 
	{1.0E+06,50000}, 
	{10.0E+06,50000}, 
	{20.0E+06,50000}, 
	{25.0E+06,50000}
};

const struct DIG_STRUCT DIG_T[DIG_TESTS] = 
{
	{25.6e+06,2048,25.0E+06,2500}, 
	{20.48E+06,2048,25.0E+06,2500}, 
	{10.24E+06,1024,25.0E+06,2500}, 
	{1.024E+06,1024,250.0E+03,250}, 
	{102.4E+03,1024,250.0E+03,2500}, 
	{10.24E+03,1024,250.0E+03,25000}, 
	{1.024E+03,1024,1.0E+03,1000}, 
	{128.0,128,10.0E+03,10000}, 
	{32.0,32,10.0E+03,10000}, 
	{16.0,16,10.0E+03,10000}
};

extern "C" TESTAPP_API BOOL DSP_FreqTest(UINT digSlot, UINT awgSlot)
{
	BOOL	testFailed = FALSE;

	char	buff[128],
			testNameBuff[128],
			slotNumBuff[128],
			subTestBuff[128];

	UINT	digPoints, 
			parmChan, 
			parmUut,
			iTest,
			iChan; 

	float	testResult,
			upperLimit, 
			lowerLimit, 
			digClock;

	double  tolerance;

	STI_UNITS units;

	// Initialize
	parmChan = tester->GetParmInt("Channel");
	parmUut	 = tester->GetParmInt("Instrument");

	if (parmChan > 2)
		parmChan = 0;

	if (parmUut > 2)
		parmUut = 0;

	failures = 0;
	digClock = 2.048E+03;  //1Hz bin setup
	digPoints = 2048;

	// create trace log
	sprintf (buff,"DIG/ AWG DDS Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	// create dlog test name, comment, and dlog beginning of test
	sprintf (testNameBuff, "DIG / AWG DDS Test");
	sprintf (slotNumBuff, "DIG / AWG in SLOTS %d/ %d", digSlot, awgSlot);
	tester->DLog(g_dlogTestNum, testNameBuff, slotNumBuff);

	// if AWG tests selected
	if (parmUut == 0 || parmUut == 1)
	{
	   // perform AWG tests
	   // loop through AWG channels
	   for (iChan=1; (iChan<3 && (parmChan==0 || iChan==parmChan)); iChan++)
	   {
           //Select the AWG clock
           //connect analog bus differential, no AC coupling on DIG-01
           awg->Connect(awgSlot,iChan,AWG_ABUS_DIFFERENTIAL,AWG_FILTER_5MHZ);

           // frequency tests need analog bus for DC coupled path (DIG -01 coax is AC coupled)
           dig->Connect(digSlot,iChan,DIG_ABUS_DIFFERENTIAL,DIG_NO_FILTER,DIG_RANGE_4V,DIG_DC_COUPLED,DIG_IMPED_HIGH);
           awg->SetFS(awgSlot,iChan,AWG_RANGE_2V, 2.00,AWG_50OHM,AWG_ABUS_DIFFERENTIAL);
	       
		   dig->MeasureSetup(digSlot,iChan,DIG_FREQ,0,digClock);
		   awg->SelectClock(awgSlot,iChan,AWG_CLOCK[iChan-1]);

		   // loop through AWG subtests
	       for (iTest=0;iTest<AWG_TESTS;iTest++)
		   {
			   awg->SetClock(awgSlot, iChan, AWG_CLOCK[iChan-1], AWG_T[iTest].awgFreq);

               Create_Sine_Wave (AWG_T[iTest].nPoints, awgWaveform);
               awg->LoadWaveform(awgSlot, iChan,0,AWG_T[iTest].nPoints, awgWaveform);
               awg->Start(awgSlot, iChan, 0x00000, AWG_T[iTest].nPoints,AWG_TRIGGER_CPU);

			   if (iTest==0)
                   tester->WaitmSec(550);
			   else
				   tester->WaitmSec(200);

               dig->Start(digSlot,iChan,0x0000,digPoints,DIG_TRIGGER_CPU);
               dig->ReadArray(digSlot,iChan,0x0000,digPoints,digWaveform,NULL);
		
               sprintf(subTestBuff, "  AWG Chan %d - %.1lf Hz DDS Freq Test",iChan, AWG_T[iTest].awgFreq);
			   tolerance = AWG_T[iTest].awgFreq * 0.1;
               upperLimit = AWG_T[iTest].awgFreq+tolerance;
               lowerLimit = AWG_T[iTest].awgFreq-tolerance;

               testResult = GetFrequency(digPoints, digWaveform, AWG_T[iTest].awgFreq, AWG_T[iTest].nPoints);
			   if (AWG_T[iTest].awgFreq >= 1.0e+06)
				   units = U_MHz;
			   else if (AWG_T[iTest].awgFreq >= 1.0e+03)
				   units = U_KHz;
			   else
				   units = U_Hz;

               Test_Check (awgSlot, digSlot, testResult, lowerLimit, upperLimit, units, subTestBuff, slotNumBuff);
		   }
           awg->Disconnect(awgSlot, iChan);
		   dig->Disconnect(digSlot, iChan);
	   }
	}

	// if DIG tests selected
	if (parmUut == 0 || parmUut == 2)
	{
	    // disconnect both instruments
		awg->Disconnect(awgSlot, AWG_DUAL_CHAN);
		dig->Disconnect(digSlot, DIG_DUAL_CHAN);


	    // loop through DIG channels
	    for (iChan=1; (iChan < 3 && (parmChan==0 || iChan == parmChan)); iChan++)
	    {
			//set the signal path for the AWG to analog bus
			awg->Connect(awgSlot,iChan,AWG_ABUS_DIFFERENTIAL,AWG_FILTER_5MHZ);

			// set the signal path for the digitizer to analog bus
			// high impedance as DIG -00 does not have 50 Ohm termination on DUT connections
			dig->Connect(digSlot,iChan,DIG_ABUS_DIFFERENTIAL,DIG_NO_FILTER,DIG_RANGE_4V,DIG_DC_COUPLED,DIG_IMPED_HIGH);

			awg->SetFS(awgSlot, iChan,AWG_RANGE_2V, 2.00,AWG_50OHM, AWG_ABUS_DIFFERENTIAL);

			awg->SelectClock(awgSlot, iChan, AWG_CLOCK[iChan-1]);
			dig->SelectClock(digSlot, iChan, DIG_CLOCK[iChan-1]);

	        // loop through DIG subtests
	        for (iTest=0;iTest<DIG_TESTS;iTest++)
		    {
				awg->SetClock(awgSlot, iChan, AWG_CLOCK[iChan-1], DIG_T[iTest].awgFreq);	
				Create_Sine_Wave (DIG_T[iTest].nPoints, awgWaveform);
				awg->LoadWaveform(awgSlot, iChan , 0, DIG_T[iTest].nPoints, awgWaveform);
				awg->Start(awgSlot, iChan, 0x00000, DIG_T[iTest].nPoints, AWG_TRIGGER_CPU);

				dig->MeasureSetup(digSlot,iChan ,DIG_FREQ,0, DIG_T[iTest].digFreq);
				tester->WaitmSec(100);

				dig->Start(digSlot, iChan, 0x0000, DIG_T[iTest].digPoints, DIG_TRIGGER_CPU);
				dig->ReadArray(digSlot, iChan, 0x0000, DIG_T[iTest].digPoints, digWaveform, NULL);
		
				sprintf(subTestBuff, "  Dig Chan %d - %.1lf Hz DDS Freq Test",iChan, DIG_T[iTest].digFreq);
				tolerance = 0.1 * DIG_T[iTest].digFreq;
				upperLimit = DIG_T[iTest].digFreq + tolerance;
				lowerLimit = DIG_T[iTest].digFreq - tolerance;

				testResult = GetDigFrequency(DIG_T[iTest].digPoints, digWaveform, DIG_T[iTest].digFreq, AWG_T[iTest].nPoints);
				if (DIG_T[iTest].digFreq > 1.0e+06)
					units = U_MHz;
				else if (DIG_T[iTest].digFreq > 1.0e+03)
					units = U_KHz;
				else
					units = U_Hz;

				Test_Check (awgSlot, digSlot, testResult, lowerLimit, upperLimit, units, subTestBuff, slotNumBuff);
		    }
			dig->Disconnect(digSlot, iChan);
			awg->Disconnect(awgSlot, iChan);
	    }
	}
	return testResult;
}


float GetFrequency(int digPoints, float waveChan [], float awgClock, int nPoints)

{
	int i, max = 0;
	float freq_Result;
	
	for (i = 0; i < digPoints/2; i++)
	{
		if (waveChan[i] > waveChan[max])
			max=i;
	}
	freq_Result = max;
	freq_Result = freq_Result * (nPoints/awgClock)*awgClock;

	return freq_Result;
}




float GetDigFrequency(int digPoints, float waveChan [], float digClock, int nPoints)

{
	int i, max = 0;
	float freq_Result;
	
	for (i = 0; i < digPoints/2; i++)
	{
		if (waveChan[i] > waveChan[max])
			max=i;
	}
	freq_Result = max;
	freq_Result = freq_Result * digClock;

	return freq_Result;
}
