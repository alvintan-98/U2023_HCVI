//////////////////////////////////
// DMDxTestDctmSmartMatrixLib.cpp
//////////////////////////////////

#ifndef RUNTIMEDATA_HXX
	#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include "DCVBase.h"

#include <utl_PinML.h>
#include <unit_test/LtxUtso.h>

#include "Dctm/Dctm.h"
#include "InitTester.h"
#include "manager/TesterBusIf.h"

using namespace LTXC;
namespace {

	// return true if PHX tester
	bool isPHX()
	{
		static bool isphx = (!(Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix ?
		return isphx;
	}
}

const char *sm_port_names[] = { "A",
		                        "B",
		                        "C",
		                        "D",
		                        "AltA",
		                        "AltB" };

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1337, 00, 01))); // LTXC_PHX_MAINSTREET
	bool is_phx = isPHX(); // is tester type Phoenix ?    
	if (is_phx) {
	    if (SYS.GetNumberOfIMAModules() > 1)
	        SetActiveAdapterboard("my_lb_phx_Mima");
	    else
       	    SetActiveAdapterboard("my_lb_phx");
	} else {
	    SetActiveAdapterboard("my_lb_xs");
    }      
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AC/DC Loopback
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ACDCLoopback)
{
  if ( isPHX() )
  {
	// display test
	printf("##### AC/DC Loopback #################################################\n");
	PinML pinmhac1("dctmAC_a_mh");
	PinML pinmldc1("dctmDC_a_ml");
	PinML pinmhdc1("dctmDC_a_mh");
	PinML pinhfac1("dctmAC_a_hf");
	PinML pinhfdc1("dctmDC_a_hf");
	bool staticDC = false;

	// ac test data structure
	struct TEST_AC
	{
		double            frequency;
		double            amplitude;
		double            phase;
		double            dc_offset;
		double            cm_offset;
		DSP_CONNECT_MODE  connection;
		PinML             msr_pin;
		double            sample_rate;
		signed int              samples;
		DSP_FILTER_TYPE   filter;
		double            actual;
		double            error;
		double            fft_error;
		const char*       description;
	}
	testAC[] =
	{
	//    freq  ampl phase Fs off CM off    connection         msr pin    rate  samples         filter       actual error error  desc
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "FT=2kHz A=1V PH=0.0 CM=0V DC=0V @1.375V/1.6V DIFF FS=1MHz N=10k"},
		{  1e3, 0.1,  0.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "A=100mV @1.375V/160mV"},
		{  1e3, 2.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "A=2V @2.75V/16V"},
		{  1e3, 4.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "A=4V @5.5V/16V"},
		{  1e3, 8.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "A=8V @11V/16V"},
		{  1e2, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "FT=100Hz"},
		{ 10e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "FT=10kHz"},
		{ 49e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "FT=49kHz"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1, 500e3,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "FS=500kHz"},
		{  1e3, 1.0,  1.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "PH=+1.0"},
		{  1e3, 1.0,  0.0,   0.0,   0.0,   DSP_MODE_SE_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "SE+"},
		{  1e3, 1.0,  0.0,   0.0,   1.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "CM=1V"},
		{  1e3, 1.0,  0.0,   0.0,   0.4,   DSP_MODE_SE_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "CM=0.4V SE+"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0V CM=0V DIFF"},
		{  1e3, 1.0,  0.0,   0.0, -0.11, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=-0.11V CM=0V"},
		{  1e3, 1.0,  0.0,   0.0, -0.22,   DSP_MODE_SE_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=-0.22V CM=0V SE+"},
		{  1e3, 1.0,  0.0,   0.0,  0.11, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0.11V CM=0V"},
		{  1e3, 1.0,  0.0,   0.0,  0.22,   DSP_MODE_SE_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0.22V CM=0V SE+"},
		{  1e3, 1.0,  0.0, -0.11,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0V CM=-0.11V"},
		{  1e3, 1.0,  0.0, -0.22,   0.0,   DSP_MODE_SE_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0V CM=-0.22V SE+"},
		{  1e3, 1.0,  0.0,  0.11,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0V CM=0.11V"},
		{  1e3, 1.0,  0.0,  0.22,   0.0,   DSP_MODE_SE_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0V CM=0.22V SE+"},
		{  1e3, 1.0,  0.0,  0.11,  0.11, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0.11V CM=0.11V"},
		{  1e3, 1.0,  0.0,  0.22,  0.22,   DSP_MODE_SE_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0.22V CM=0.22V SE+"},
		{  1e3, 1.0,  0.0,  0.11, -0.11, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0.11V CM=-0.11V "},
		{  1e3, 1.0,  0.0,  0.22, -0.22,   DSP_MODE_SE_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0.22V CM=-0.22V SE+"},
		{  1e3, 1.0,  0.0, -0.11,  0.11, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=-0.11V CM=0.11V "},
		{  1e3, 1.0,  0.0, -0.22,  0.22,   DSP_MODE_SE_REMOTE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "C=-0.22V CM=0.22V SE+"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6, 8000000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "N=8M"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6, 1000000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "N=1M"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,  DSP_FILTER_LOW_PASS, 1.00, 0.10, 0.10, "LOW PASS"},
		{ 49e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF_REMOTE, pinmhac1,   1e6,   10000,  DSP_FILTER_LOW_PASS, 0.98, 0.10, 0.10, "LOW PASS FT=49kHz"},
		{ 10e3, 2.0,  0.1,   0.0,   0.2,   DSP_MODE_SE_REMOTE, pinmhac1, 750e3,   75000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "FT=10kHz A=2V PH=0.1 CM=0.2V FS=750kHz N=75k"},
		{  5e3, 4.5, -0.2,   0.0,  -1.2,   DSP_MODE_SE_REMOTE, pinmhac1, 600e3,    6000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "FT=5kHz A=4.5V PH=-0.2 CM=-1.2V FS=600kHz N=6k"},
	};
	// dc test data structure
	struct TEST_DC
	{
		double             src_start;
		double             src_stop;
		unsigned int       src_steps;
		double             src_period;
		DSP_CONNECT_MODE   src_connect;
		unsigned int       msr_samples;
		unsigned int       msr_samplesPerPoint;
		DSPMeasureModeS    msr_samplesPerPointMode;
		double             msr_range;
		double             msr_period;
		double             msr_trigDelay;
		double             msr_timeout;
		double             msr_error;
		DSP_CONNECT_MODE   msr_connect;
		const char*        description;
	}

	testDC[] =
	{
		// src                                                            msr                                                                                       test
		// start  stop  steps   period     connect            samples     N/p    mode                 range  period   delay   timeout  error      connection        description
		{  -1.0,  1.0,     10,   8e-6, DSP_MODE_DIFF_REMOTE,     10,        1,  DSP_MEASURE_AVERAGE,   11.0,   8e-6,   6e-6,     0.05, 0.02,  DSP_MODE_DIFF_REMOTE, "DIFF AVERAGE -1V/+1V"},
		{  -1.0,  1.0,     10,  16e-6, DSP_MODE_DIFF_REMOTE,     10,        8,  DSP_MEASURE_SAMPLES,   11.0,  16e-6,   6e-6,     0.05, 0.02,  DSP_MODE_DIFF_REMOTE, "DIFF SAMPLES -1V/+1V"},
		{  -1.0,  1.0,     10,  50e-6,   DSP_MODE_SE_REMOTE,     10,       16,  DSP_MEASURE_AVERAGE,    2.0,  50e-6,  10e-6,     0.05, 0.02,    DSP_MODE_SE_REMOTE, "SE   -1V/+1V"},
		{  -8.0,  8.0,     16,  50e-6,   DSP_MODE_SE_REMOTE,     16,       16,  DSP_MEASURE_AVERAGE,   11.0,  50e-6,  10e-6,     0.05, 0.02,    DSP_MODE_SE_REMOTE, "SE   -8V/+8V"},
		{  -1.0,  1.0,   4096,  80e-6, DSP_MODE_DIFF_REMOTE,   4096,       64,  DSP_MEASURE_AVERAGE,  11.00,  80e-6,  10e-6,     0.05, 0.02,  DSP_MODE_DIFF_REMOTE, "Samples -1V/+1V Ramp 12 bits(4096)"},
		{ -0.15,  0.15,  8192,  80e-6, DSP_MODE_DIFF_REMOTE,   8192,       64,  DSP_MEASURE_AVERAGE,   5.50,  80e-6,  10e-6,     0.05, 0.02,  DSP_MODE_DIFF_REMOTE, "Samples -150mV/+150mV Ramp 13 bits(8192)"},
		{ -0.07,  0.07, 16536,  80e-6, DSP_MODE_DIFF_REMOTE,  16536,       64,  DSP_MEASURE_AVERAGE,   2.25,  80e-6,  10e-6,     0.05, 0.02,  DSP_MODE_DIFF_REMOTE, "Samples -70mV/+70mV Ramp 14 bits(16536)"},
		{  0.01, -0.01, 65536,  80e-6, DSP_MODE_DIFF_REMOTE,  65536,       64,  DSP_MEASURE_AVERAGE,  1.375,  80e-6,  10e-6,     0.05, 0.02,  DSP_MODE_DIFF_REMOTE, "Samples +10mV/-10mV Ramp 16 bits(65536)"},
		{  -1.0,  1.0,     16,  80e-6, DSP_MODE_DIFF_REMOTE,     16,        1,  DSP_MEASURE_SAMPLES,  11.00,  80e-6,  10e-6,     0.05, 0.02,  DSP_MODE_DIFF_REMOTE, "SamplesPerPoint -1V/+1V         1"},
		{ -0.15,  0.15,    16,  80e-6, DSP_MODE_DIFF_REMOTE,     16,       64,  DSP_MEASURE_SAMPLES,   5.50,  80e-6,  10e-6,     0.05, 0.02,  DSP_MODE_DIFF_REMOTE, "SamplesPerPoint -150mV/+150mV  64"},
		{ -0.07,  0.07,    16, 650e-6, DSP_MODE_DIFF_REMOTE,     16,      512,  DSP_MEASURE_SAMPLES,   2.25, 650e-6,  10e-6,     0.05, 0.02,  DSP_MODE_DIFF_REMOTE, "SamplesPerPoint -70mV/+70mV  512"},
		{  -1.0,  1.0,     16, 1.2e-3, DSP_MODE_DIFF_REMOTE,     16,     1024,  DSP_MEASURE_SAMPLES,  11.00, 1.2e-3,  10e-6,     0.05, 0.02,  DSP_MODE_DIFF_REMOTE, "SamplesPerPoint -1V/+1V      1024"},
	};

	short testsAC = sizeof(testAC) / sizeof(TEST_AC);
	short testsDC = sizeof(testDC) / sizeof(TEST_DC);
	short tests = (testsAC > testsDC) ? testsAC : testsDC;
	double tolerance;

	PinML dctmMsr;
	// loop tests
	for (short i = 0 ; i < tests ; i++)
	{
		// initialize dctm
		DSP.Initialize(pinhfac1);
		DSP.Initialize(testAC[i].msr_pin);
		if (i < testsDC) {
			// loopback seems to connect hf-ml and lf-mh, I'm guessing .....
			dctmMsr = ( DSP_MODE_DIFF_REMOTE == testDC[i].msr_connect ) ? pinmldc1 : pinmhdc1;
			DSP.Initialize(pinhfdc1);
			DSP.Initialize(dctmMsr);
			// set to dc
			DSP.SetFunction(pinhfdc1, DSP_FUNCTION_DC);
			DSP.SetFunction(dctmMsr, DSP_FUNCTION_DC);
		}

		// set in AC mode
		DSP.SetFunction(pinhfac1, DSP_FUNCTION_AC);
		DSP.SetFunction(testAC[i].msr_pin, DSP_FUNCTION_AC);

		// ac source waveform
		DSP.Connect(pinhfac1, DSP_TO_DUT, testAC[i].connection);
		DSP.DefineSineWaveform("Sine", pinhfac1, testAC[i].amplitude, testAC[i].dc_offset, testAC[i].frequency, testAC[i].phase, 0);
		DSP.SetCommonModeOffset(pinhfac1, testAC[i].cm_offset);
		DSP.LoadWaveform("Sine");

		// ac measure waveform
		DSP.Connect(testAC[i].msr_pin, DSP_TO_DUT, testAC[i].connection);
		DSP.DefineWaveform("CaptureAC", testAC[i].msr_pin);
		DSP.SetRange("CaptureAC", testAC[i].amplitude);
		DSP.SetSampleRate("CaptureAC", testAC[i].sample_rate);
		DSP.SetFilter("CaptureAC", testAC[i].filter, testAC[i].frequency);
		DSP.SetPoints("CaptureAC", testAC[i].samples);

		if (i < testsDC) {
			// set up ramp
			DSP.DefineRampWaveform("ramp", pinhfdc1, testDC[i].src_start, testDC[i].src_stop, testDC[i].src_steps);
			//	DSP.SetRange("ramp", testDC[i].src_range);  // FIXME ?? - should this fault?  in case ramp, it internall calculates range from stop and start vals of ramp
			DSP.SetOffsetMode(pinhfdc1, DSP_OFFSET_INTERNAL);
			//DSP.SetCommonModeOffset(pinhfdc1, testDC[i].src_offset);
			DSP.ConnectTrigger(pinhfdc1, DSP_TRIGGER_STEP, testDC[i].src_steps, testDC[i].src_period);
			DSP.Connect(pinhfdc1, DSP_TO_DUT, testDC[i].src_connect);

			// set up dc measure
			DSP.DefineWaveform("wave", dctmMsr);
			DSP.SetPoints("wave", testDC[i].msr_samples);
			DSP.SetSamplesPerPoint("wave", testDC[i].msr_samplesPerPoint, testDC[i].msr_samplesPerPointMode);
			DSP.SetRange("wave", testDC[i].msr_range);
			DSP.ConnectTrigger(dctmMsr, DSP_TRIGGER_STEP, testDC[i].msr_samples, testDC[i].msr_period);
			DSP.SetTriggerDelay(dctmMsr, testDC[i].msr_trigDelay);
			DSP.Connect(dctmMsr, DSP_TO_DUT, testDC[i].msr_connect);
		} else {
			DSP.SetTimeout(testAC[i].samples / testAC[i].sample_rate);
		}
		// capture
		DSP.Select("Sine", pinhfac1);
		DSP.Select("CaptureAC", testAC[i].msr_pin);
		if (i < testsDC) {
			DSP.Select("ramp", pinhfdc1);
			DSP.Select("wave", dctmMsr);
		}
		DSP.Prepare();
		TIME.Wait(5e-3);
		DSP.Start(pinhfac1);
		TIME.Wait(5e-3);
		DSP.Start(testAC[i].msr_pin);
		if (i < testsDC) {
			DSP.Start(pinhfdc1);
			DSP.Start(dctmMsr);
			DSP.GenerateInternalTriggers(pinhfdc1);
			DSP.Wait(dctmMsr);
		}

		// check results
		DSP.Wait(testAC[i].msr_pin);
		FloatM2D dataDC, data2DC, simDC;
		FloatM2D hi, lo, ss;
		FloatM2D sim_dataAC(testAC[i].msr_pin.GetNumPins(), testAC[i].samples, 1.23);
		FloatM2D dataAC;

		DSP.ReadWaveform("CaptureAC", testAC[i].msr_pin, dataAC, sim_dataAC);

		if (i < testsDC) {
			DSP.ReadWaveform("wave", dctmMsr, data2DC, simDC);
			DSP.ReadWaveform("wave", dctmMsr, dataDC, simDC, DSP_DATA_TYPE_ALL);
			DSP.ReadWaveform("wave", dctmMsr, hi, simDC, DSP_DATA_TYPE_HI);
			DSP.ReadWaveform("wave", dctmMsr, lo, simDC, DSP_DATA_TYPE_LO);
			DSP.ReadWaveform("wave", dctmMsr, ss, simDC, DSP_DATA_TYPE_SRC);
		}
		unsigned bin = (unsigned)(floor((testAC[i].frequency/(testAC[i].sample_rate/testAC[i].samples))));
		printf("AC----- %s\n", testAC[i].description);
		for (utl_IPinMLIter iter = utl_PinML::GetInternal(testAC[i].msr_pin)->GetInternalPinML().Begin(); !iter.End(); iter++)
		{
			int index = (*iter).GetPinIndex();
			SITE site = (*iter).GetSite();
			double value = ((testAC[i].connection == DSP_MODE_DIFF_REMOTE ? 2.0 : 1.0) * (testAC[i].amplitude + testAC[i].dc_offset) + (testAC[i].connection == DSP_MODE_SE_REMOTE ? testAC[i].cm_offset : 0.0)) * testAC[i].actual;
			CHECK_CLOSE(value, MATH.Max(dataAC[site][index] *(testAC[i].connection == DSP_MODE_DIFF_REMOTE ? 3 : 1.0)) , fabs(value) * testAC[i].error);
			value = ((testAC[i].connection == DSP_MODE_DIFF_REMOTE ? 2.0 : 1.0) * (-testAC[i].amplitude + testAC[i].dc_offset) + (testAC[i].connection == DSP_MODE_SE_REMOTE? testAC[i].cm_offset : 0.0)) * testAC[i].actual;
			CHECK_CLOSE(value, MATH.Min(dataAC[site][index]*(testAC[i].connection == DSP_MODE_DIFF_REMOTE ? 3 : 1.0)), fabs(value) * testAC[i].error);
			FloatS1D fft = MATH.MagFFT(dataAC[site][index]*(testAC[i].connection == DSP_MODE_DIFF_REMOTE ? 3 : 1.0));
			value = ((testAC[i].connection == DSP_MODE_DIFF_REMOTE ? 2.0 : 1.0) * testAC[i].amplitude) * testAC[i].actual;
			CHECK_CLOSE(value, fft[bin], fabs(value) * testAC[i].fft_error);
		}
		if (i < testsDC) {
			printf("DC----- %s\n", testDC[i].description);
			for (utl_IPinMLIter iter = utl_PinML::GetInternal(dctmMsr)->GetInternalPinML().Begin(); !iter.End(); iter++)
			{
				int             pinIndex  = (*iter).GetPinIndex();
				SITE            siteIndex = (*iter).GetSite();
				unsigned int    samplesPerPoint = ( DSP_MEASURE_AVERAGE == testDC[i].msr_samplesPerPointMode ) ? 1 : testDC[i].msr_samplesPerPoint;
				double step = (testDC[i].src_stop - testDC[i].src_start) / testDC[i].src_steps;
				for (unsigned int n = 0 ; n < testDC[i].msr_samples ; n++)
					for (unsigned int s = 0 ; s < samplesPerPoint ; s++)
					{
						tolerance = (fabs(((testDC[i].src_start + (n+1) * step) * 100e-3)) > testDC[i].msr_error) ? ((testDC[i].src_start + (n+1) * step) * 100e-3) : testDC[i].msr_error;
            CHECK_CLOSE(testDC[i].src_start + (n+1) * step, hi[siteIndex][pinIndex][n*samplesPerPoint+s] *(testDC[i].msr_connect == DSP_MODE_DIFF_REMOTE ? 3 : 1), fabs(tolerance));
						//CHECK_CLOSE(testDC[i].msr_connect == DSP_MODE_DIFF ? testDC[i].src_start + (testDC[i].msr_samples-n-1) * step : 0.0, hi[siteIndex][pinIndex][n*samplesPerPoint+s], 3e-3);
					}
			}
		}

		DSP.Stop (pinhfac1);

				// disconnect
		DSP.Disconnect(pinhfac1, DSP_TO_DUT);
		DSP.Disconnect(testAC[i].msr_pin, DSP_TO_DUT);
		if (i < testsDC) {
			DSP.Disconnect(pinhfdc1, DSP_TO_DUT, true);
			DSP.Disconnect(dctmMsr, DSP_TO_DUT, true);
			// disconnect triggers
			DSP.DisconnectTrigger(pinhfdc1, DSP_TRIGGER_STEP);
			DSP.DisconnectTrigger(dctmMsr, DSP_TRIGGER_STEP);
		}

		// delete awghr wave
		DSP.DeleteWaveform("Sine");
		DSP.DeleteWaveform("CaptureAC");
		if (i < testsDC) {
			DSP.DeleteWaveform("ramp");
			DSP.DeleteWaveform("wave");
			DSP.Initialize(pinhfdc1);
			DSP.Initialize(dctmMsr);
		}
		// initialize dctm
		DSP.Initialize(pinhfac1);
		DSP.Initialize(testAC[i].msr_pin);

	}
  }
}


TEST(DC_Source_SmartMatrix)
{
  if ( isPHX() )
  {
	printf("--------- DC Source Smart Matrix Test ---------\n");

	double meter_voltage;

	PinML PinsHF("dctmDCHF");
	PinML PinsLF("dctmDCLF");
	PinML PinMH("dctmDC_a_mh");
	PinML PinML("dctmDC_a_ml");
    SITE firstSite = ActiveSites.Begin().GetValue();    

	UINT InstSlot = PinsHF[0].GetSlotNumber()[firstSite].GetScalarValue();

	// Get pointer to instrument drivers
	Dctm* dctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);

	// initialize
	DSP.Initialize(PinsHF);
	DSP.Initialize(PinsLF);
	DSP.Initialize(PinMH);
	DSP.Initialize(PinML);

	//close SmartMatrix measure High and Low relays
	DSP.Connect(PinMH, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);
	DSP.Connect(PinML, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);

	for (int idx = 0; idx < PinsHF.GetNumPins(); ++idx)
	{
		PinM Pin(PinsHF[idx]);
		PinM Pinlf(PinsLF[idx]);

		DSP.SetOffsetMode(Pin, DSP_OFFSET_INTERNAL);
		DSP.SetCommonModeOffset(Pin, 0.0);

		//close SmartMatrix High force and Low force relays
		DSP.Connect(Pin, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);
		DSP.Connect(Pinlf, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);

		DSP.SetStaticDCOutput(Pin, 1.0);
		TIME.Wait(1 msec);

		cout << "Channel1 SmartMatrix relay " << sm_port_names[idx] << endl;
		dctmDriver->GetDCMsrValue(InstSlot, 1, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);
		CHECK_CLOSE(0.667, meter_voltage, 67e-3);

		cout << "Channel2 SmartMatrix relay " << sm_port_names[idx] << endl;
		dctmDriver->GetDCMsrValue(InstSlot, 2, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);
		CHECK_CLOSE(0.667, meter_voltage, 67e-3);

		cout << "Channel3 SmartMatrix relay " << sm_port_names[idx] << endl;
		dctmDriver->GetDCMsrValue(InstSlot, 3, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);
		CHECK_CLOSE(0.667, meter_voltage, 67e-3);

		cout << "Channel4 SmartMatrix relay " << sm_port_names[idx] << endl;
		dctmDriver->GetDCMsrValue(InstSlot, 4, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);
		CHECK_CLOSE(0.667, meter_voltage, 67e-3);

		DSP.SetStaticDCOutput(Pin, 0.0);
		TIME.Wait(1 msec);

		//open SmartMatrix High force and Low force relays
		DSP.Disconnect(Pin, DSP_TO_DUT);
		DSP.Disconnect(Pinlf, DSP_TO_DUT);
	}

	//open SmartMatrix measure High and Low relays
	DSP.Disconnect(PinMH, DSP_TO_DUT);
	DSP.Disconnect(PinML, DSP_TO_DUT);
  }
}

TEST(DC_Measure_SmartMatrix)
{
  if ( isPHX() )
  {
	printf("--------- DC Measure Smart Matrix Test ---------\n");

	double meter_voltage;

	PinML PinsMH("dctmDCMH");
	PinML PinsML("dctmDCML");
	PinML PinHF("dctmDC_a_hf");
	PinML PinLF("dctmDC_a_lf");
    SITE firstSite = ActiveSites.Begin().GetValue();    

	UINT InstSlot = PinsMH[0].GetSlotNumber()[firstSite].GetScalarValue();

	// Get pointer to instrument drivers
	Dctm* dctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);

	// initialize
	DSP.Initialize(PinsMH);
	DSP.Initialize(PinsML);
	DSP.Initialize(PinHF);
	DSP.Initialize(PinLF);

	//close SmartMatrix High and Low force relays
	DSP.Connect(PinHF, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);
	DSP.Connect(PinLF, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);

	for (int idx = 0; idx < PinsMH.GetNumPins(); ++idx)
	{
		PinM Pin(PinsMH[idx]);
		PinM Pinml(PinsML[idx]);

		DSP.SetOffsetMode(PinHF, DSP_OFFSET_INTERNAL);
		DSP.SetCommonModeOffset(PinHF, 0.0);

		//close SmartMatrix measure High and Low relays
		DSP.Connect(Pin, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);
		DSP.Connect(Pinml, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);

		DSP.SetStaticDCOutput(PinHF, 1.0);
		TIME.Wait(1 msec);

		cout << "Channel1 SmartMatrix relay " << sm_port_names[idx] << endl;
		dctmDriver->GetDCMsrValue(InstSlot, 1, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);
		CHECK_CLOSE(0.667, meter_voltage, 67e-3);

		cout << "Channel2 SmartMatrix relay " << sm_port_names[idx] << endl;
		dctmDriver->GetDCMsrValue(InstSlot, 2, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);
		CHECK_CLOSE(0.667, meter_voltage, 67e-3);

		cout << "Channel3 SmartMatrix relay " << sm_port_names[idx] << endl;
		dctmDriver->GetDCMsrValue(InstSlot, 3, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);
		CHECK_CLOSE(0.667, meter_voltage, 67e-3);

		cout << "Channel4 SmartMatrix relay " << sm_port_names[idx] << endl;
		dctmDriver->GetDCMsrValue(InstSlot, 4, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);
		CHECK_CLOSE(0.667, meter_voltage, 67e-3);

		DSP.SetStaticDCOutput(PinHF, 0.0);
		TIME.Wait(1 msec);

		//open SmartMatrix measure High and Low relays
		DSP.Disconnect(Pin, DSP_TO_DUT);
		DSP.Disconnect(Pinml, DSP_TO_DUT);
	}

	//open SmartMatrix High and Low force relays
	DSP.Disconnect(PinHF, DSP_TO_DUT);
	DSP.Disconnect(PinLF, DSP_TO_DUT);
  }
}

TEST(DZ_SmartMatrix)
{
  if ( isPHX() )
  {
	printf("--------- Ground Smart Matrix Test ---------\n");

	unsigned long long dctm_relays;
	double meter_voltage;

	PinML PinHF("dctmDC_a_hf");
	PinML PinLF("dctmDC_a_lf");
	PinML PinsHF("dctmDC_a_hf+dctmDC_b_hf+dctmDC_c_hf+dctmDC_d_hf");
    SITE firstSite = ActiveSites.Begin().GetValue();    

	UINT InstSlot = PinsHF[0].GetSlotNumber()[firstSite].GetScalarValue();

	// Get pointer to instrument drivers
	Dctm* dctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);

	// initialize
	DSP.Initialize(PinHF);
	DSP.Initialize(PinLF);
	DSP.Initialize(PinsHF);

	for (int chan = 1; chan <= 4; ++chan)
	{
		dctm_relays = (DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_BRD_HPML_GND | DCTM_DC_CONN_RELAY_BRD_CAL_HPML
				     | DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DMHD_DMLD);
	dctmDriver -> ConnectDC(InstSlot, chan, dctm_relays);
	TIME.Wait(25 msec);
	}

	//close SmartMatrix High and Low force relays
	DSP.Connect(PinHF, DSP_TO_DUT, DSP_MODE_PSEUDO_DIFF);
	DSP.Connect(PinLF, DSP_TO_DUT, DSP_MODE_PSEUDO_DIFF);

	for (int idx = 0; idx < PinsHF.GetNumPins(); ++idx)
	{
		PinM Pin(PinsHF[idx]);

		DSP.SetOffsetMode(Pin, DSP_OFFSET_INTERNAL);
		DSP.SetCommonModeOffset(Pin, 0.0);

		//close SmartMatrix DZ relay
		DSP.ConnectDZ(Pin, DSP_DZ_REMOTE);

		DSP.SetStaticDCOutput(Pin, 5.0);
		TIME.Wait(1 msec);

		cout << "Channel1 SmartMatrix relay " << sm_port_names[idx] << endl;
		dctmDriver->GetDCMsrValue(InstSlot, 1, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);
		CHECK_CLOSE(3.5, meter_voltage, 0.35);

		cout << "Channel2 SmartMatrix relay " << sm_port_names[idx] << endl;
		dctmDriver->GetDCMsrValue(InstSlot, 2, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);
		CHECK_CLOSE(3.5, meter_voltage, 0.35);

		cout << "Channel3 SmartMatrix relay " << sm_port_names[idx] << endl;
		dctmDriver->GetDCMsrValue(InstSlot, 3, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);
		CHECK_CLOSE(3.5, meter_voltage, 0.35);

		cout << "Channel4 SmartMatrix relay " << sm_port_names[idx] << endl;
		dctmDriver->GetDCMsrValue(InstSlot, 4, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);
		CHECK_CLOSE(3.5, meter_voltage, 0.35);

		DSP.SetStaticDCOutput(Pin, 0.0);
		TIME.Wait(1 msec);

		//open SmartMatrix relays
		DSP.Disconnect(Pin, DSP_TO_DUT);

		//close SmartMatrix High force relay
		DSP.Connect(PinHF, DSP_TO_DUT, DSP_MODE_PSEUDO_DIFF);
	}

	//open SmartMatrix High and Low force relays
	DSP.Disconnect(PinHF, DSP_TO_DUT);
	DSP.Disconnect(PinLF, DSP_TO_DUT);

	//Remove all AC and DC connections
	dctmDriver->SetDefault(InstSlot);
  }
}

TEST(AC_Source_SmartMatrix)
{
  if ( isPHX() )
  {
	printf("--------- AC Source Smart Matrix Test ---------\n");

	double meter_voltage;
	bool status;

	PinML PinsHF("dctmACHF");
	PinML PinsLF("dctmACLF");
	PinML PinMH("dctmAC_a_mh");
	PinML PinML("dctmAC_a_ml");

    SITE firstSite = ActiveSites.Begin().GetValue();    
	UINT InstSlot = PinsHF[0].GetSlotNumber()[firstSite].GetScalarValue();

	// Get pointer to instrument drivers
	Dctm* dctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);

	// find out if an ACTM is present
	dctmDriver->GetStatus(InstSlot, DCTM_BRD_FLAG_DC_AC_PRESENT, &status);

	if (status == 0)
	{
		cout << "AC riderboard is not present" << endl;
		return;
	}

	// initialize
	DSP.Initialize(PinsHF);
	DSP.Initialize(PinsLF);
	DSP.Initialize(PinMH);
	DSP.Initialize(PinML);

	//close SmartMatrix measure High and Low relays
	DSP.Connect(PinMH, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);
	DSP.Connect(PinML, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);

	for (int idx = 0; idx < PinsHF.GetNumPins(); ++idx)
	{
		PinM Pin(PinsHF[idx]);
		PinM Pinlf(PinsLF[idx]);

		//close SmartMatrix High force and Low force relays
		DSP.Connect(Pin, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);
		DSP.Connect(Pinlf, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);

		for (int chan = 1; chan <= 4; ++chan)
		{
			dctmDriver->SetACSrcFundamental(InstSlot, chan, 1000.0, 0.0, 0.0, 1.0);
			dctmDriver->SetACMsrCapture(InstSlot, chan, 1);
			dctmDriver->SetACSrcOffset(InstSlot, chan, 0.0);
			TIME.Wait(5 msec);

			// set the AC source to 2.0 VDC and measure with ACTM meter
			dctmDriver->StartACSrc(InstSlot, chan);
			TIME.Wait(1 msec);
			dctmDriver->StartACMsr(InstSlot, chan);
			TIME.Wait(1 msec);

			cout << "Channel" << chan << " SmartMatrix relay " << sm_port_names[idx] << endl;
			dctmDriver->ReadACMsrCapture(InstSlot, chan, &meter_voltage);
			CHECK_CLOSE(0.667, meter_voltage, 67e-3);

			dctmDriver->StopACMsr(InstSlot, chan);
			dctmDriver->StopACSrc(InstSlot, chan);
			TIME.Wait(1 msec);
		}

		//open SmartMatrix High force and Low force relays
		DSP.Disconnect(Pin, DSP_TO_DUT);
		DSP.Disconnect(Pinlf, DSP_TO_DUT);
	}

	//open SmartMatrix measure High and Low relays
	DSP.Disconnect(PinMH, DSP_TO_DUT);
	DSP.Disconnect(PinML, DSP_TO_DUT);
  }
}

TEST(AC_Measure_SmartMatrix)
{
  if ( isPHX() )
  {
	printf("--------- AC Measure Smart Matrix Test ---------\n");

	double meter_voltage;
	bool status;

	PinML PinsMH("dctmACMH");
	PinML PinsML("dctmACMH");
	PinML PinHF("dctmAC_a_hf");
	PinML PinLF("dctmAC_a_lf");
    SITE firstSite = ActiveSites.Begin().GetValue();    

	UINT InstSlot = PinsMH[0].GetSlotNumber()[firstSite].GetScalarValue();

	// Get pointer to instrument drivers
	Dctm* dctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);

	// find out if an ACTM is present
	dctmDriver->GetStatus(InstSlot, DCTM_BRD_FLAG_DC_AC_PRESENT, &status);

	if (status == 0)
	{
		cout << "AC riderboard is not present" << endl;
		return;
	}

	// initialize
	DSP.Initialize(PinsMH);
	DSP.Initialize(PinsML);
	DSP.Initialize(PinHF);
	DSP.Initialize(PinLF);

	//close SmartMatrix High and Low force relays
	DSP.Connect(PinHF, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);
	DSP.Connect(PinLF, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);

	for (int idx = 0; idx < PinsMH.GetNumPins(); ++idx)
	{
		PinM Pin(PinsMH[idx]);
		PinM Pinml(PinsML[idx]);

		//close SmartMatrix measure High and Low relays
		DSP.Connect(Pin, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);
		DSP.Connect(Pinml, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);

		for (int chan = 1; chan <= 4; ++chan)
		{
			dctmDriver->SetACSrcFundamental(InstSlot, chan, 1000.0, 0.0, 0.0, 1.0);
			dctmDriver->SetACMsrCapture(InstSlot, chan, 1);
			dctmDriver->SetACSrcOffset(InstSlot, chan, 0.0);
			TIME.Wait(5 msec);

			// set the AC source to 2.0 VDC and measure with ACTM meter
			dctmDriver->StartACSrc(InstSlot, chan);
			TIME.Wait(1 msec);
			dctmDriver->StartACMsr(InstSlot, chan);
			TIME.Wait(1 msec);

			cout << "Channel" << chan << " SmartMatrix relay " << sm_port_names[idx] << endl;
			dctmDriver->ReadACMsrCapture(InstSlot, chan, &meter_voltage);
			CHECK_CLOSE(0.667, meter_voltage, 67e-3);

			dctmDriver->StopACMsr(InstSlot, chan);
			dctmDriver->StopACSrc(InstSlot, chan);
			TIME.Wait(1 msec);
		}

		//open SmartMatrix measure High and Low relays
		DSP.Disconnect(Pin, DSP_TO_DUT);
		DSP.Disconnect(Pinml, DSP_TO_DUT);
	}

	//open SmartMatrix High and Low force relays
	DSP.Disconnect(PinHF, DSP_TO_DUT);
	DSP.Disconnect(PinLF, DSP_TO_DUT);
  }
}
