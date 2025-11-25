
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

// Background and Objective: 

// The AWGHSB board uses a PLL-driven clock synthesizer
// to precisely control the sample rate of the synthesizing
// process. This clocking system has a range from 75 MHz
// to 250 MHz with a resolution less than 1 Hz.  
 
// Implementation:
 
// 1. Load a pulse into the AWGHSB RAM.  
// 2. Use the OVI to measure the pulse width.
// 3. By letting the number of samples divided
//    by the frequency be a constant, the pulse
//    width at any frequency will be constant.
//    The pulse width choosen is 1 ms.
//    The OVI is used to measure the pulse
//    width. time = samples * sample rate.
 
#include <sstream>
#include "TestExecApi.h"
#include "DcvPmu.h"
#include "AwgHsbChecker.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

struct testFrequencySamples
{
  double testFrequency;
  int numberOfSamples;
};

static bool ClkGenTest(UINT slot, UINT channel);

extern "C" TESTAPP_API CCV_STATE AWGHSB_ClkGenTest(void) 
{
	bool testPassed = TRUE;
	if (g_initialized == 0)
	return CCV_NOT_RUN;

	tester->DLogTestTitle("awghsb: Clock Generator Test.");

	g_pmuSlot = OviSlotForCageSlot(g_slot);
	if ( g_pmuSlot== 0){
		tester->DLogFailMessage(g_slot,0,0, "AWGHSB_ClkGenTest failed", "pmuSlot not found");
		return  CCV_FAILED;
	}
	
	g_pmu->close_relay_analog_bus_hi(g_slot, g_pmuChan1, 1); 

	g_pmu->close_local_ground_sense(g_slot);
	g_pmu->gate_on(g_slot, g_pmuChan1);

	if (g_testChan1 == true) 
		testPassed &= ClkGenTest(g_slot, AWGHSB_CHAN_1);

	if (g_testChan2 == true)
		testPassed &= ClkGenTest(g_slot, AWGHSB_CHAN_2);

	g_pmu->gate_off(g_slot, g_pmuChan1);
	g_pmu->open_local_ground_sense(g_slot);
	g_pmu->disconnect_channel(g_slot, g_pmuChan1);
	g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 1); 

	return testPassed ? CCV_PASSED : CCV_FAILED;
}

static bool ClkGenTest(UINT slot, UINT channel)
{
  char MesBuf[128];
  float *pulse = new float [750000];
  std::vector<double> pmu_data;
  int testIndex;
  ULONG dataIndex;
  ULONG numberOfPoints;
  int sample_count;
  double pulse_width;
  bool testPassed = true;


  // Test parameters for Xseries
  unsigned int NUM_SAMPLES = 600;
  double SAMPLE_PERIOD = SAMPLE_PERIOD_MINIMUM;  // from ViFifo.h
  const double expect = 0.001;    // expected pulse width, in seconds
  double low_limit  = expect * 0.95;
  double high_limit = expect * 1.05;

  if (g_sysPhx) {  // For DiamondX

    // Note:  for Xseries, SAMPLE_PERIOD_MINIMUM = 5.04 microsec.  For DMDx,
    // it will be an integer multiple of 500 nanosec.

    // Use wider limits for DiamondX, due to lower sample rate.
    // TODO:  Change back to +/- 5% tolerance when the sample rate is restored
    // to 5 usec.
    low_limit  = expect * 0.575;
    high_limit = expect * 1.425;
  }

    static struct testFrequencySamples clockTestData[] =
  {
    {  75000000.0,  75000 },
    {  86000000.0,  86000 },
    {  98000000.0,  98000 },
    { 112000000.0, 112000 },
    { 128000000.0, 128000 },
    { 146000000.0, 146000 },
    { 167000000.0, 167000 },
    { 191000000.0, 191000 },
    { 219000000.0, 219000 },
    { 250000000.0, 250000 },
    { 0, 0 }
  };

  // Connect the AWGHSB channel to the ABUS in single ended
  // positive mode with a range of 2.5 volts and filter bypass.
  // Connect the OVI to the AWGHSB channel. Program the sample
  // clock and load the sample memory with the appropriate number
  // of points representing a pulse from 0 to 2.5 volts in 1 ms.

  awghsb -> Connect(slot, channel, AWGHSB_CONN_ABUS_SE_P, AWGHSB_RANGE_MAX, AWGHSB_FILTER_BYPASS);
  AwgHsbSetOffsetReference(slot, channel, AWGHSB_OFFSET_GND, 0);
   
  for ( testIndex = 0; clockTestData[testIndex].testFrequency != 0; testIndex++ )
  {
    // initialize the pulse
    
    numberOfPoints = clockTestData[testIndex].numberOfSamples;
    sample_count = 0;

    for ( dataIndex = 0; dataIndex < numberOfPoints; dataIndex++ )
      pulse[sample_count++] = 0;

    for ( dataIndex = 0; dataIndex < numberOfPoints; dataIndex++ )
      pulse[sample_count++] = 0.5;

    for ( dataIndex = 0; dataIndex < numberOfPoints; dataIndex++ )
      pulse[sample_count++] = 0;
 
#if 1
    tester -> ClearSequencer();
    tester -> StartSequenceRecording("pulse");
#endif

    awghsb -> SetSampleRate(slot, AWGHSB_CLKSEL_DDS, clockTestData[testIndex].testFrequency);
    WaitWithSlotWrite(20000, slot);
    awghsb -> Start(slot, channel, 0, (numberOfPoints * 3), 1, FALSE, FALSE);
    g_pmu -> measure_setup(g_pmuSlot, g_pmuChan1, 1 /*instance*/,
            NUM_SAMPLES, SAMPLE_PERIOD, true);
    WaitWithSlotWrite(6000, slot);

#if 1
    tester -> EndSequenceRecording();
#endif
 
    awghsb -> LoadWaveform(slot, channel, 0, (numberOfPoints * 3), FALSE, &pulse[0], NULL);

#if 1
    tester -> StartSequence("pulse");
    unsigned int retval = tester->WaitForSequencer(3.0);  // default = 10.0 sec
    if (retval != 1) {
        std::ostringstream buff;
        buff << "Sequencer timeout or other Sequencer error, error code = "
             << static_cast<int>(retval) ;
        tester->DLogTestMessage(1, buff.str());
        testPassed = false;
    }

    // Clean up if sequence did not finish
    tester->AbortSequence();
#endif
    awghsb -> Stop(slot, channel);
	// TODO: no API finction to implement this yet
    g_pmu -> read_measured(g_pmuSlot, g_pmuChan1, 1 /*instance*/, NUM_SAMPLES, pmu_data);

    // check the data

    sample_count = 0;

    for ( dataIndex = 0; dataIndex < pmu_data.size(); dataIndex++ )
    {
      if ( pmu_data[dataIndex] > 1.25 )
        sample_count++;
    }
 
    pulse_width = sample_count * SAMPLE_PERIOD;
    sprintf (MesBuf, "Waveform Pulse Width at %.f MHz Sample Clock Frequency",     
             clockTestData[testIndex].testFrequency/1000000);
    testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, MesBuf, pulse_width,
                                  low_limit, high_limit, U_ms, "", slot, channel);
  }

  awghsb -> Disconnect(slot, channel);
  delete [] pulse;

  g_testPassed &= testPassed;
  return testPassed;
}
