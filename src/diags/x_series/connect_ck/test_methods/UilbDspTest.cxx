// tests all flavors of the DSP instruments
// Dig, AWG, HSdig, HSAWG and the plethroa of high resolution boards
// which end up using the low speed Dig and AWG tests since they use the same base board


// Date     Revision Label    Engineer's Name    Description of Change
// ======   ================  =================  =====================================================================
// 050606   R12.3.0            McFarland          Added rev -02 Digitizer. 
// 102706   R14.3.2            Kasiecki           Added DIGHSB support

#include "UilbDutSiteChecker.h" // DutSiteCommon includes

#include "AwgHsb/AwgHsbRegisterMap.h"

#include "DcvPmu.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // for Core::TesterBusIf
#include "PhxXAdapterUtils.h"
#include "XDB/Phoenix/derived/registers/SDU.h"                  // SDU ABUS DUT relay reg's

#include <string>

#include "Multipliers.h" // Should be the last #include

#undef  AUTONUM
#define AUTONUM -10000

#include <climits>

#include "genericDlog.h"                                        // for GenericDLog
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"              // for Phx_digitalUtils

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::Cosmos;
using namespace DCV;                    // for GenericDlog

//////////////////////////////////////////////////////////////////////
// This module was formerly for UILB (Chicklet-style) loadboards only;
// As of Oct 2008 the CX_ILB_LB code is combined into the same functions
// to reduce code duplication.
//
// All of the instruments in this module use the 956-0287 chicklet.
// The 956-0287 chicklet has separate control bits which are enabled
// "just in time" before each test, and are disabled after, since the 
// each chicklet-style loadboard has a minimum number of Ovi channels available.
// The following shows how to write to the chicklet control bits.
// e.g. Chick->WritePort(IO_BIT_LED, IO_BIT_ENABLE);
// e.g. Chick->WritePort(IO_BIT_POSMARKER, IO_BIT_ENABLE);

#define IO_BIT_LED        IO_BIT_0  /* Turns on the Chicklet LED   */
#define IO_BIT_CHANNELS   IO_BIT_1  /* Enable channels             */
#define IO_BIT_REFERENCE  IO_BIT_2  /* Enable references           */
#define IO_BIT_POSMARKER  IO_BIT_3  /* Enable marker POS           */
#define IO_BIT_NEGMARKER  IO_BIT_4  /* Enable marker NEG           */
#define IO_BIT_PCLK       IO_BIT_5  /* Enable PCLK                 */
#define IO_BIT_OSCILLATOR IO_BIT_6  /* Enable chicklet oscillator  */
#define IO_BIT_HILO_CROSS IO_BIT_7  /* ON = Hi speed, OFF = Lo     */

#define IO_BIT_ENABLE     OFF       /* Signals are inverted */
#define IO_BIT_DISABLE    ON

#define HISPEED           true      /* Use High Speed DSP chicklet setting*/ 
#define LOWSPEED          false     /* Use Low Speed DSP chicklet setting*/

//////////////////////////////////////////////////////////////////////
// CX_ILB_LB:
// The CX_ILB_LB does not have separate enable bits.
// LbSupportDSPSlotEnable() enables all channels, markers,
// PCLK, and references for the specified slot.
// It also handles the Hi-speed/Lo-speed crossover internally.
// See sheet 14, 912-0209
// The enables don't interfere with each other because there are 5 Ovi channels available
// for channels, markers (pos and neg), references, and PCLK.  Where as the
// CX_UILB_LB only has 2 channels available to share with channels, markers,
// references, and PCLK. 
//////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////
//  DSPChicklet Class
//
//  Local class that uses the Chicklet class to combine code that manipulates the 
//  DSP chicklet (956-0287) control bits to initiatie the chicklet, set up the chicklet 
//  for the DUT IO tests, and clean up the chicklet object after testing each DSP instrument.
//
class DSPChicklet:public Chicklet
{
private:
	//  Stores the setting of chicklet, true == HISPEED or false == LOWSPEED
	bool HISpeed; 

public:
	//  Creates Chicklet object, turns on LED on chicklet, and sets speed setting
	DSPChicklet(int ILBTMSlot, bool hiSpeed):Chicklet(ILBTMSlot), HISpeed(hiSpeed)
	{
		WritePort(IO_BIT_LED, IO_BIT_ENABLE);  //Turn on LED
		if ( !HISpeed) {
			WritePort(IO_BIT_HILO_CROSS, IO_BIT_ENABLE);
		}
	}

	//  Clears Chicklet control bits, deletes Chicklet object
	~DSPChicklet()
	{
		WritePort(0xFF);	
	}

	//  Enables the control bit IO_BIT_CHANNELS.
	//  Enables the control bit IO_BIT_REFERENCE if the DSP chicklet is set to HISPEED  
	void setupChannelTest()
	{
		WritePort(IO_BIT_CHANNELS, IO_BIT_ENABLE);
		if(HISpeed)
		{
			WritePort(IO_BIT_REFERENCE, IO_BIT_ENABLE);
		}
	}
	//  Disables control bits IO_BIT_CHANNELS and IO_BIT_REFERENCES if applicable 
	void cleanupChannelTest()
	{
		WritePort(IO_BIT_CHANNELS, IO_BIT_DISABLE);
		if(HISpeed)
		{
			WritePort(IO_BIT_REFERENCE, IO_BIT_DISABLE);
		}
	}

	//  Enables control bit IO_BIT_PCLK
	void setupPCLKTest()
	{
		WritePort(IO_BIT_PCLK, IO_BIT_ENABLE);
	}
	//  Disables control bit IO_BIT_PCLK
	void cleanupPCLKTest()
	{
		WritePort(IO_BIT_PCLK, IO_BIT_ENABLE);
	}

	//  Enables control bits IO_BIT_POSMARKER and IO_BIT_NEGMARKER
	void setupMarkerTest()
	{
		WritePort(IO_BIT_POSMARKER, IO_BIT_ENABLE);
		WritePort(IO_BIT_NEGMARKER, IO_BIT_ENABLE);
	}
	//  Disables control bits IO_BIT_POSMARKER and IO_BIT_NEGMARKER
	void cleanupMarkerTest()
	{
		WritePort(IO_BIT_POSMARKER, IO_BIT_DISABLE);
		WritePort(IO_BIT_NEGMARKER, IO_BIT_DISABLE);
	}

	//  Enables control bits IO_BIT_CHANNELS and IO_BIT_OSCILLATOR
	void setupDutClkTest()
	{
		WritePort(IO_BIT_CHANNELS, IO_BIT_ENABLE);
		WritePort(IO_BIT_OSCILLATOR, IO_BIT_ENABLE);
	}
	//  Disables control bits IO_BIT_CHANNELS and IO_BIT_OSCILLATOR
	void cleanupDutClkTest()
	{
		WritePort(IO_BIT_CHANNELS, IO_BIT_DISABLE);
		WritePort(IO_BIT_OSCILLATOR, IO_BIT_DISABLE);	
	}
};
///////////  End DSPChicklet Class implementation///////////////////////////

// local functions

// determine which PMU channel to use for each measurement
// This is a feature of the loadboard and chicklet
static void set_pmu_channels(
	bool           is_UILB,
	unsigned int  *masterVIDut, 
	unsigned int  *masterVIp, 
	unsigned int  *masterVIn, 
	unsigned int  *masterVIref, 
	unsigned int  *PCLKchan)
{
	const DcvPmu::PmuInfo *pmu_info;
	pmu_info = g_pmu->get_pmu_info();
	UINT PMU_CHAN1 = pmu_info->first_channel_num;
	UINT PMU_CHAN2 = PMU_CHAN1 + (pmu_info->num_channels > 1);

	// LB_CX_ILB uses OVI channels 1..5
	// UILB's use the first 2 PMU channels

	// Caller can pass NULL for uninteresting channels

	if ( masterVIDut ) *masterVIDut = (is_UILB) ? PMU_CHAN1 : 1;
	if ( masterVIp   ) *masterVIp   = (is_UILB) ? PMU_CHAN1 : 2;
	if ( masterVIn   ) *masterVIn   = (is_UILB) ? PMU_CHAN2 : 3;
	if ( masterVIref ) *masterVIref = (is_UILB) ? PMU_CHAN2 : 5;
	if ( PCLKchan    ) *PCLKchan    = (is_UILB) ? PMU_CHAN2 : 4;
}




trumped_result UilbAwgHrTest(int InstSlot)
{
	// waveName avoids warning: deprecated conversion from string constant
	char    waveName[32];
	sprintf(waveName, "wave");

	int     ILBTMSlot    = instrumentSlotToLbSlot(InstSlot);

  // local variables
  UINT            masterVIp;
  UINT            masterVIn;
  UINT            masterVIDut;
  UINT            masterVIRef;
  UINT            PCLKchan;  
  UINT            viChannel;

  char            comment[64];
  char            outStr[128];

	bool passFlag = true;

	tester->DLogTestTitle("AwgHR DUT IO Test");
	bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(InstSlot);
	if (!lbOK) {
		tester->DLogTestMessage(1, "  Skipping AwgHR DUT IO Test - Wrong or Missing Loadboard");
		return Skipped_result;
	}
	bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(InstSlot);
	if (!chickletOK) {
#ifndef   WIN32
		tester->DLogFailMessage(InstSlot,0,0, "Chicklet Compatibility", "Failed");
		return Fail_result;
#else  /* WIN32 */
		tester->DLogTestMessage(1,
			"  Skipping AwgHR DUT IO Test - Wrong or Missing chicklet");
		return Skipped_result;
#endif /* WIN32 */
	}
	else
	{
#ifndef   WIN32
		tester->DLogPassMessage(InstSlot,0,0, "Chicklet Compatibility", "Passed"); // SPR_164040
#endif /* WIN32 */
	}

	if (!g_pmu)
	{
		tester->DLogTestMessage(0,"DIGHR Checker: PMU not Detected");
		return Fail_result;
	}
	if (!g_pmu->init(InstSlot))
	{	
		tester->DLogTestMessage(0,"DIGHR Checker: Failure to Initalize PMU");
		return Fail_result;
	}

	bool useChicklet = DcvLoadboardInterface::IsChickletStyle();
	DSPChicklet *AwgHRChicklet = NULL;
	if (useChicklet) {
		AwgHRChicklet = new DSPChicklet(ILBTMSlot, LOWSPEED);
	}
	else {
		LbSupportDspSlotEnable(InstSlot);
	} 

	// determine which PMU channel to use for each measurement
	set_pmu_channels(useChicklet, &masterVIDut, &masterVIp, &masterVIn, &masterVIRef, &PCLKchan);

  awghr->BoardInit(InstSlot, false);

  // local variables
  short  pin, i, j;
  double result, min, max;
  double level[2] = {2.0,2.0};

  tester->DLogTestMessage(0, "Differential Outputs Test");

  // setup pmu  // channels use DVI F0/S0
  g_pmu->gate_off(InstSlot, masterVIDut);
  g_pmu->force(InstSlot, masterVIDut,5.0,5.0,0.001,0.005,DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(InstSlot, masterVIDut,5.0);
  // TODO no API function to implement this yet
  //ovi->MeasureSetup(InstSlot, 1, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
  g_pmu->connect_channel(InstSlot, masterVIDut);
  g_pmu->gate_on(InstSlot, masterVIDut);
  g_pmu->close_local_ground_sense(InstSlot);           

	if(useChicklet)
	{
		AwgHRChicklet->setupChannelTest();
	}

  // setup awghr
  awghr->SetClock(InstSlot, DSPHR_DDS_A, 100e3);

  // check each channel
  for (pin = 1 ; pin <= AWGHR_CHANS_PER_SLOT ; pin++)
  {
    // setup awghr
	awghr->SetOffset(InstSlot, pin, 0.0);
    awghr->SelectClock(InstSlot, pin, DSPHR_CLOCK_A);
    awghr->LoadWaveform(InstSlot, pin, waveName, 2, level);
    awghr->Start(InstSlot, pin, waveName);
    //awghr->SetDCOutput(InstSlot, pin, level[0]);
	awghr->SetFilter(InstSlot, pin, AWGHR_FILTER_BYPASS);

    // check positive and negative
    for (i = 1 ; i <= 2 ; i++)
    {
	  g_pmu->gate_off(InstSlot, masterVIDut);
	  g_pmu->force(InstSlot, masterVIDut,5.0* (i==1?+1.0:-1.0),5.0,0.001 * (i==1?+1.0:-1.0),0.005,DcvPmu::ForceCurrent);
	  g_pmu->set_measure_mode_voltage(InstSlot, masterVIDut,5.0);
	  g_pmu->gate_on(InstSlot, masterVIDut);
      // connect awghr
      awghr->Connect(InstSlot, pin, i == 1 ? AWGHR_SINGLE_ENDED_POS_LOC : AWGHR_SINGLE_ENDED_NEG);
      sba->WaitmSec(5);

      // measure with pmu
	  g_pmu->measure(InstSlot, masterVIDut, &result);
	  // Limits use 10% tolerance - 5% is too tight for a checker (no calibration)
      min = (level[0]+1.0) * (i == 1 ? 0.90 : -1.10);
      max = (level[0]+1.0) * (i == 1 ? 1.10 : -0.90);
      sprintf(outStr, "Differential Output %s", i == 1 ? "Pos" : "Neg");
      passFlag &= tester->DLog(abs(AUTONUM*i),outStr,result,min,max,U_V,"",InstSlot,pin); 

      // disconnect awghr
      awghr->Disconnect(InstSlot, pin);
      awghr->Stop(InstSlot, pin);
    }
  }
  // clean up after channels test
  g_pmu->gate_off(InstSlot, masterVIDut);
	if(useChicklet) {
		AwgHRChicklet->cleanupChannelTest();
		AwgHRChicklet->setupPCLKTest();
 	} 
 
  tester->DLogTestMessage(0, "P Clock Test");

  // setup pmu
  // PCLK uses F2/S2 with UILB and F4/S4 with hardwired loadboard (974-0223)
  g_pmu->gate_on(InstSlot, PCLKchan);
  // TODO: no API finction to implement this yet
  //ovi->SetRelays(oviSlot, PCLKchan, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
  g_pmu->force(InstSlot, PCLKchan, 4.5, 5.0, 1e-6, 5e-6, DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(InstSlot, PCLKchan, 5.0);
  // TODO no API function to implemet this yet
  //ovi->MeasureSetup(InstSlot, PCLKchan, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
  g_pmu->connect_channel(InstSlot, PCLKchan);
  g_pmu->close_local_ground_sense(InstSlot);           // SPR103780

  awghr->SetPClock(InstSlot, DSPHR_PCLOCK_SQUARE, 1e6);
  awghr->WaitmSec(5);
	g_pmu->measure(InstSlot,PCLKchan, &result);
  passFlag &= tester->DLog(50000, "", result,  0.50, 1.35, U_V, "PCLK Square", InstSlot, 0);

	awghr->SetPClock(InstSlot, DSPHR_PCLOCK_SINE, 1e6);
  awghr->WaitmSec(5);
	g_pmu->measure(InstSlot,PCLKchan, &result);
  passFlag &= tester->DLog(60000, "", result,  0.40, 1.28, U_V, "PCLK Sine",   InstSlot, 0);

	awghr->SetPClock(InstSlot, DSPHR_PCLOCK_OFF, 1e6);
  awghr->WaitmSec(5);
	g_pmu->measure(InstSlot,PCLKchan, &result);
  passFlag &= tester->DLog(70000, "", result, -0.10, 0.12, U_V, "PCLK Off",    InstSlot, 0);

  // clean up after PCLK test
	if(useChicklet) {
		AwgHRChicklet->cleanupPCLKTest();
	}
	g_pmu->gate_off(InstSlot, PCLKchan);

  // bypass MARKER BITS test for now  SLM 10/26/04.  See SPR#94487 and SPR#94489
	int stubbed_out = 1;  //temp var for debugging -m.e-c.
  if (stubbed_out == 0)
  {
     double    low = -2.2;
     double    high = -0.2;
     double    iHigh = 0.005;
  
     // marker bits test
  
     awghr->SetClock(InstSlot, DSPHR_DDS_A, 100e3);
     awghr->SelectClock(InstSlot, 1, DSPHR_CLOCK_A);
     awghr->SelectClock(InstSlot, 2, DSPHR_CLOCK_A);
  
     USHORT  markerDataHi[1] = {3},
             markerDataLo[1] = {0},
             markerData[2]={3,0};
     double  resultM;
 
     //Set up marker Test
     if(useChicklet) {
	AwgHRChicklet->setupMarkerTest();
     }
     // marker positive, negative iteration
     for (i=1;i<3;i++)
     {
        viChannel =      (i==1?masterVIp:masterVIn);
        g_pmu->gate_on      (InstSlot, viChannel);
		// TODO no API function to implemet this yet
        //g_pmu->SetRelays   (InstSlot, viChannel,	OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
		g_pmu->force(InstSlot,viChannel,6.0,6.0,iHigh,0.05,DcvPmu::ForceCurrent);
		g_pmu->set_measure_mode_voltage(InstSlot,viChannel,6.0);
        // TODO no API function to implemet this yet
        //g_pmu->MeasureSetup(InstSlot, viChannel, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
        g_pmu->connect_channel(InstSlot, viChannel);
        g_pmu->close_local_ground_sense(InstSlot);           // SPR103780

        // both channels MRKR == 1
        //awghr->LoadMarker (InstSlot, 1, DSPHR_MARKER_BOTH, waveName, 1, markerDataHi);
        //awghr->LoadMarker (InstSlot, 2, DSPHR_MARKER_BOTH, waveName, 1, markerDataHi); 
        awghr->LoadMarker (InstSlot, 1, DSPHR_MARKER_BOTH, waveName, 2, markerData);
        awghr->LoadMarker (InstSlot, 2, DSPHR_MARKER_BOTH, waveName, 2, markerData); 
        awghr->EnableMarker(InstSlot, 1, DSPHR_MARKER_BOTH);
        awghr->EnableMarker(InstSlot, 2, DSPHR_MARKER_BOTH);
  
        awghr->Start(InstSlot, 1, waveName);
        awghr->Start(InstSlot, 2, waveName);
  
        tester->WaitmSec(10);
		g_pmu->measure(InstSlot,masterVIp, &resultM);
        sprintf(comment,"All set High");
        sprintf(outStr,"Chan 1&2 %s Marker", (i==1?"POS":"NEG"));
        passFlag &= tester->DLog(AUTONUM, outStr, resultM, 3.3, 6.5, U_V, comment, InstSlot, 0);
        awghr->Stop(InstSlot,1);
        awghr->Stop(InstSlot,2);
  
        UINT chanMap[4]={1,1,2,2};
        DSPHR_MARKERTYPE mrkrMap[4]={DSPHR_MARKER_1,DSPHR_MARKER_2,DSPHR_MARKER_1,DSPHR_MARKER_2};
        const char *testStr="%s Marker %d Swing";
        for (j=0;j<4;j++)
        {
           // pre load both channels, all markers logic 1
           awghr->LoadMarker (InstSlot, 1, DSPHR_MARKER_BOTH, waveName, 1, markerDataHi);
           awghr->LoadMarker (InstSlot, 2, DSPHR_MARKER_BOTH, waveName, 1, markerDataHi);
           // load channel (n), marker (n) with logic 0
           awghr->LoadMarker (InstSlot, chanMap[j],mrkrMap[j],waveName, 1, markerDataLo);
           awghr->Start(InstSlot, 1, waveName);
           awghr->Start(InstSlot, 2, waveName);
  
		   g_pmu->measure(InstSlot,viChannel, &result);
           sprintf(comment,"MRK set Low");
           sprintf(outStr, testStr, i==1 ? "POS":"NEG",mrkrMap[j]+1);
           passFlag &= tester->DLog(AUTONUM, outStr, result-resultM, low, high, U_V, comment, InstSlot, chanMap[j]);
           awghr->Stop(InstSlot, 1);
           awghr->Stop(InstSlot, 2);
        }
        g_pmu->gate_off(InstSlot, viChannel);
     }
  } // end marker test

	if(useChicklet) 
	{
		delete AwgHRChicklet;
	}
	else
	{
		LbSupportDspSlotDisable();
	}

  // reset pmu
  awghr->BoardInit(InstSlot,false);

	return passFlag ? Pass_result: Fail_result;

}	/* end of UilbAwgHrTest() */





trumped_result UilbDigHrTest(int InstSlot)
{
	int             ILBTMSlot    = instrumentSlotToLbSlot(InstSlot);

	// +/- 10%
const double	POS_LIMITS[2] = {1.8,2.2};
const double	NEG_LIMITS[2] = {-2.2,-1.8};
const int       NUMPOINTS = 32;

    char            tname[64], comment[64];
	double          result = 0.0;
	//double          freq   = 1e6;
	double          Vhigh, Vlow;
	UINT            pin; 
	UINT            i;
	UINT            masterVIp; 
	UINT            masterVIn;
	UINT            masterVIDut;
	UINT            masterVIRef;
	UINT            PCLKchan;
	bool            passFlag = true;

	short           mrk1Arry[NUMPOINTS];		
	float	        chanArry[NUMPOINTS];

	tester->DLogTestTitle("DigHR DUT IO Test");
	bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(InstSlot); 
	if (!lbOK) {
		tester->DLogTestMessage(1, "  Skipping DigHR DUT IO Test - Wrong or Missing Loadboard");
		return Skipped_result;
	}
	bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(InstSlot);
	if (!chickletOK) {
#ifndef   WIN32
		tester->DLogFailMessage(InstSlot,0,0, "Chicklet Compatibility", "Failed");
		return Fail_result;
#else  /* WIN32 */
		tester->DLogTestMessage(1,
			"  Skipping DigHR DUT IO Test - Wrong or Missing chicklet");
		return Skipped_result;
#endif /* WIN32 */
	}
	else
	{
#ifndef   WIN32
		tester->DLogPassMessage(InstSlot,0,0, "Chicklet Compatibility", "Passed"); // SPR_164040
#endif /* WIN32 */
	}

	if (!g_pmu)
	{
		tester->DLogTestMessage(0,"DIGHR Checker: PMU not Detected");
		return Fail_result;
	}
	if (!g_pmu->init(InstSlot))
	{	
		tester->DLogTestMessage(0,"DIGHR Checker: Failure to Initalize PMU");
		return Fail_result;
	}

	bool useChicklet = DcvLoadboardInterface::IsChickletStyle();
	DSPChicklet *DigHRChicklet = NULL;
	if (useChicklet) {
		DigHRChicklet = new DSPChicklet(ILBTMSlot, LOWSPEED);
	}
	else {
		LbSupportDspSlotEnable(InstSlot);  //Enable channel, markers, references, and PCLK for CX ILB
	}

	// determine which PMU channel to use for each measurement
	set_pmu_channels(useChicklet, &masterVIDut, &masterVIp, &masterVIn, &masterVIRef, &PCLKchan);

	dighr->BoardInit  (InstSlot);
	if(useChicklet) {
		DigHRChicklet->setupChannelTest();
	}

	for (pin=1;pin<3;pin++)
	{
		dighr->SetClock   (InstSlot, DSPHR_DDS_A, 500.0E3);
		dighr->SelectClock(InstSlot, pin, DSPHR_CLOCK_A);
		dighr->SetRange  (InstSlot, pin, 6.0);
		dighr->SetFilter (InstSlot, pin, DIGHR_FILTER_LP_BYPASS_BR_BYPASS);
		
        g_pmu->gate_off(InstSlot,masterVIDut);
		// TODO no API function to implement this yet
        //ovi->SetRelays(masterVISlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
        g_pmu->connect_channel(InstSlot, masterVIDut);
		Vhigh = 2.0 V;
		//Set to 0 volts before turning gate on
		g_pmu->force(InstSlot,masterVIDut,0.0,16.0,0.005,0.005,DcvPmu::ForceVoltage);
		g_pmu->set_measure_mode_current(InstSlot,masterVIDut,0.005);
		// TODO no API function to implement this yet

        g_pmu->gate_on(InstSlot, masterVIDut);
		for (i=0;i<2;i++)
		{
			/* Chan 1 & 2 POS inputs */
			dighr->Connect   (InstSlot, pin, i==0?DIGHR_SINGLE_ENDED_POS:DIGHR_SINGLE_ENDED_NEG);
		
			g_pmu->force(InstSlot,masterVIDut,Vhigh,16.0,0.005,0.005,DcvPmu::ForceVoltage);
			g_pmu->set_measure_mode_current(InstSlot,masterVIDut,0.005);
			WaitmSec(4);

			// CHANNELS
			dighr->Start      (InstSlot, pin, NUMPOINTS, DSPHR_TRIGGER_CPU); 
			dighr->ReadWaveform (InstSlot, pin, NUMPOINTS, chanArry);	
		
			result = chanArry[0];
			sprintf(tname,"Chan 1 %s",i==0?"POS":"NEG");
			passFlag &= tester->DLog( (i==0) ? abs(AUTONUM*2):AUTONUM, tname, result, i==0?POS_LIMITS[0]:NEG_LIMITS[0], i==0?POS_LIMITS[1]:NEG_LIMITS[1], U_V, NULL, InstSlot, pin);
			
       		//Set to 0 volts before moving on to next channel
			g_pmu->force(InstSlot,masterVIDut,0.0,16.0,0.005,0.005,DcvPmu::ForceVoltage);
			g_pmu->set_measure_mode_current(InstSlot,masterVIDut,0.005);
			dighr->Disconnect   (InstSlot, pin);
		}

		//reset pmu
		g_pmu->gate_off     (InstSlot, masterVIDut); 
		// TODO no API function to implement this yet
		//ovi->SetRelays   (masterVISlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
		g_pmu->connect_force     (InstSlot, masterVIDut);
	}
	if(useChicklet) {
		DigHRChicklet->cleanupChannelTest();
		DigHRChicklet->setupPCLKTest();
	}

	/* Now do the single PCLK */
	// TODO no API function to implement this yet
	//ovi->SetRelays   (masterVISlot, PCLKchan,	OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);	/* FORCEH_CAL & FORCEL_CAL */
	g_pmu->force(InstSlot, PCLKchan, 4.5, 5, 1e-6, 5e-6, DcvPmu::ForceCurrent);
	g_pmu->set_measure_mode_voltage(InstSlot, PCLKchan, 5.0);
	// TODO no API function to implement this yet
	//ovi->MeasureSetup(masterVISlot, PCLKchan, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
	g_pmu->connect_channel    (InstSlot, PCLKchan);
	g_pmu->close_local_ground_sense(InstSlot);           // SPR103780
	g_pmu->gate_on      (InstSlot, PCLKchan);

	dighr->SetPClock(InstSlot, DSPHR_PCLOCK_SQUARE, 1e6);
	dighr->WaitmSec(5);
	g_pmu->measure(InstSlot,PCLKchan, &result);
	passFlag &= tester->DLog(AUTONUM, "", result,  0.50, 1.35, U_V, "PCLK Square", InstSlot, 0);

	dighr->SetPClock(InstSlot, DSPHR_PCLOCK_SINE, 1e6);
	dighr->WaitmSec(5);
	g_pmu->measure(InstSlot,PCLKchan, &result);
	passFlag &= tester->DLog(AUTONUM, "", result,  0.40, 1.28, U_V, "PCLK Sine",   InstSlot, 0);

	dighr->SetPClock(InstSlot, DSPHR_PCLOCK_OFF, 1e6);
	dighr->WaitmSec(5);
	g_pmu->measure(InstSlot,PCLKchan, &result);
	passFlag &= tester->DLog(AUTONUM, "", result, -0.10, 0.12, U_V, "PCLK Off",    InstSlot, 0);

	g_pmu->gate_off     (InstSlot, PCLKchan);
	if(useChicklet)
	{
		DigHRChicklet->cleanupPCLKTest();
		DigHRChicklet->setupMarkerTest();
	}
	/* use masterVI to drive the differential inputs. Requires 200mV  */
	Vhigh = 20.0 mA;
	Vlow  = 0.0 V;
	g_pmu->gate_on      (InstSlot, masterVIp);
	// TODO no API function to implement this yet
	//ovi->SetRelays   (masterVISlot, masterVIp,	OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	g_pmu->force(InstSlot,masterVIp,6.0,6.0,Vhigh,0.05,DcvPmu::ForceCurrent);
	g_pmu->set_measure_mode_voltage(InstSlot,masterVIp,10.0);
	g_pmu->connect_channel     (InstSlot, masterVIp);

	g_pmu->gate_on      (InstSlot, masterVIn);
	// TODO no API function to implement this yet
	//ovi->SetRelays   (masterVISlot, masterVIn,	OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	g_pmu->force(InstSlot,masterVIn,Vlow,16.0,0.5,0.5,DcvPmu::ForceVoltage);
	g_pmu->set_measure_mode_current(InstSlot,masterVIn,0.5);
	g_pmu->connect_channel(InstSlot, masterVIn);

	//freq = 100 KHz;
	dighr->SelectClock(InstSlot, DIG_DUAL_CHAN, DSPHR_CLOCK_A);
	dighr->SelectClock(InstSlot, DIG_DUAL_CHAN, DSPHR_CLOCK_A);
	
	dighr->EnableMarker(InstSlot, 1, DSPHR_MARKER_BOTH);
	dighr->EnableMarker(InstSlot, 2, DSPHR_MARKER_BOTH);

	WaitmSec(4);
	dighr->Start       (InstSlot, DIG_DUAL_CHAN, NUMPOINTS, DSPHR_TRIGGER_CPU);

	WaitmSec(4);
	dighr->Stop        (InstSlot, DIG_DUAL_CHAN);

	/* read and check marker data */
	dighr->ReadMarker(InstSlot, 1, NUMPOINTS, mrk1Arry, DSPHR_MARKER_BOTH);
	sprintf(comment,"MRK1 set high");
	sprintf(tname,"Markers");
	passFlag &= tester->DLog(abs(AUTONUM*7), tname, mrk1Arry[0]&0x1, 1, 1, U_INT, comment, InstSlot, 1);
	sprintf(comment,"MRK2 set high");
	passFlag &= tester->DLog(abs(AUTONUM*7)+ 1, tname, (mrk1Arry[0]&0x2)>>1, 1, 1, U_INT, comment, InstSlot, 1);
	
	dighr->ReadMarker(InstSlot, 2, NUMPOINTS, mrk1Arry, DSPHR_MARKER_BOTH);
	sprintf(comment,"MRK1 set high");
	sprintf(tname,"Markers");
	passFlag &= tester->DLog(abs(AUTONUM*7), tname, mrk1Arry[0]&0x1, 1, 1, U_INT, comment, InstSlot, 2);
	sprintf(comment,"MRK2 set high");
	passFlag &= tester->DLog(abs(AUTONUM*7) + 1, tname, (mrk1Arry[0]&0x2)>>1, 1, 1, U_INT, comment, InstSlot, 2);
	
	/* use masterVI to drive the inputs  */
	g_pmu->force(InstSlot,masterVIp ,Vlow,16.0,0.5,0.5,DcvPmu::ForceVoltage);
	g_pmu->set_measure_mode_current(InstSlot,masterVIn,0.5);
	g_pmu->force(InstSlot,masterVIn,6.0,6.0,Vhigh,0.05,DcvPmu::ForceCurrent);
	g_pmu->set_measure_mode_voltage(InstSlot,PCLKchan,6.0);

	WaitmSec(4);
	dighr->Start       (InstSlot, DIG_DUAL_CHAN, NUMPOINTS, DSPHR_TRIGGER_CPU);
	WaitmSec(4);
	dighr->Stop        (InstSlot, DIG_DUAL_CHAN);

	/* read and check marker data */
	dighr->ReadMarker(InstSlot, 1, NUMPOINTS, mrk1Arry, DSPHR_MARKER_BOTH);
	sprintf(comment,"MRK1 set low");
	sprintf(tname,"Markers");
	passFlag &= tester->DLog(abs(AUTONUM*8), tname, mrk1Arry[0]&0x1, 0, 0, U_INT, comment, InstSlot, 1);
	sprintf(comment,"MRK2 set low");
	passFlag &= tester->DLog(abs(AUTONUM*8) + 1, tname, mrk1Arry[0]&0x2, 0, 0, U_INT, comment, InstSlot, 1);
	
	dighr->ReadMarker(InstSlot, 2, NUMPOINTS, mrk1Arry, DSPHR_MARKER_BOTH);
	sprintf(comment,"MRK1 set low");
	sprintf(tname,"Markers");
	passFlag &= tester->DLog(abs(AUTONUM*8), tname, mrk1Arry[0]&0x1, 0, 0, U_INT, comment, InstSlot, 2);
	sprintf(comment,"MRK2 set low");
	passFlag &= tester->DLog(abs(AUTONUM*8) + 1, tname, mrk1Arry[0]&0x2, 0, 0, U_INT, comment, InstSlot, 2);

	dighr->DisableMarker(InstSlot, 1, DSPHR_MARKER_BOTH);
	dighr->DisableMarker(InstSlot, 2, DSPHR_MARKER_BOTH);

	g_pmu->gate_off     (InstSlot, masterVIp);
	g_pmu->gate_off     (InstSlot, masterVIn);
	g_pmu->connect_force     (InstSlot, masterVIp);
	g_pmu->connect_force     (InstSlot, masterVIn);
	if(useChicklet)
	{
		delete DigHRChicklet;
	}
	else
	{
		LbSupportDspSlotDisable();
	}
	dighr->BoardInit(InstSlot, false);

	//SPR 167232 - Add init of cage master OVI
	ovi->BoardInit(OviSlotForCageSlot(InstSlot));

	return passFlag ? Pass_result : Fail_result;

}	/* end of UilbDigHrTest() */



void SelectFingerBoard(int InsSlot){
  using namespace LTXC::SDU::SEG1::SDU;
  // CLOSE THE SDU ABUS 1,2 TO DUT
  unsigned int data = 0, seg1=1;
  
  int masterSDU= (InsSlot < 32 ) ? 0 : 32; // this is temporary until the function to get the master SDU slot num is available.
  int ChickletSlot= (InsSlot < 32 ) ? InsSlot : (InsSlot-32);
  // On Phx connect the ANA1-2 on the SDU to the LoadBoard.
  // connect the DAC of the loaBoard to ANA3 and 4 (remote sense)
  // on Phx the ref signal will come from the loadBoard DAC (ANA3)
  // setup the loadBoard to drive 
  data =(1 << ABUS_CSR_R_BAB1_SAB1_OFFSET) | ABUS_CSR_R_BAB1_SAB1_WE;  // ANA1 to DUT
  data |=(1 << ABUS_CSR_R_BAB2_SAB2_OFFSET) | ABUS_CSR_R_BAB2_SAB2_WE;  // ANA2 to DUT
  PhxXAdapterUtils::PhxWriteReg(ABUS_CSR, masterSDU, seg1, data); 
  
  
  // connect the DAC of the loaBoard to ANA3 and 4 (remote sense)
  // on Phx the ref signal will come from the loadBoard DAC (ANA3)
  // setup the loadBoard to drive 
  
  static const unsigned int I2C_CSR_NACKBITS = I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR | I2C_CSR_NSI_ERR | I2C_CSR_RD_ERR | I2C_CSR_WR_ERR;
  static const unsigned int I2C_CSR_SETUP_USR = I2C_CSR_SDA_DLY_WE | I2C_CSR_PORT_WE | 0x10 | I2C_CSR_SPEED_WE;
  static const int32 I2C_INIT_USR = I2C_CSR_NACKBITS | I2C_CSR_SETUP_USR;  //Select user I2C bus.
  static const int32 I2C_CTL_BITS = I2C_WR_RD_RST | I2C_WR_START | I2C_WR_STOP | I2C_WR_MODE | (1 << I2C_WR_SHFT_CNT_OFFSET);

   
  PhxXAdapterUtils::PhxWriteReg(I2C_CSR, masterSDU, seg1, I2C_INIT_USR); 
  WaituSec(100); 

  //Open all ABUS relays on MainStreet
  //Base address of MainStreet GPIO for controlling ABUS relays
  signed int I2C_WR_Base = I2C_CTL_BITS | 0x4A;
  signed int wrBase = 0x1F << I2C_WR_BYTE1_OFFSET;  //Relays are active LOW so start with all 1s
  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrBase| I2C_WR_Base);
  WaitmSec(5); 

  //Reset I2C MUX on MainStreet
  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, I2C_CTL_BITS | 0xE0); //Clear bank 0
  WaituSec(100); 
  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, I2C_CTL_BITS | 0xE2); //Clear bank 1
  WaituSec(100); 
  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, I2C_CTL_BITS | 0xE4); //Clear bank 2
  WaituSec(100);

  //Create bits for selecting InsSlot
  signed int byte0 = 0xE0 | (int((ChickletSlot & 0x1F) / 8) << 1);        //Which MUX - 0xE0, 0xE2, 0xE4
  signed int byte1 = (1 << (ChickletSlot & 0x7)) << I2C_WR_BYTE1_OFFSET;  //Shift slot into byte1
  unsigned int selectBits = I2C_CTL_BITS | byte1 | byte0;
  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, selectBits); 
  WaituSec(100); 


  //WritePort(IO_BIT_LED, IO_BIT_ENABLE);  //Turn on LED
  //	WritePort(IO_BIT_HILO_CROSS, IO_BIT_ENABLE);
  //write data where
  // 0x3d000032
  //   3d       = setup for i2c
  //     00     = byte 2 unused
  //       FF   = byte 1 WR data
  //         32 = byte 0 WR address
  
  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, 0x3d00FE32); //Turn On LED (bit 0).
  WaituSec(600);
}

void setupLbDacVoltage(int InstSlot, double Vhigh){
  using namespace LTXC::SDU::SEG1::SDU;
  unsigned int seg1=1;
  int masterSDU= (InstSlot < 32 ) ? 0 : 32; // this is temporary until the function to get the master SDU slot num is available.
  
  //The reason we need to do this differently is that MISO signal
  //on the master SDU is tied to the DAC on MainStreet.
  
  //Should be 0x0F000000
  //Reset RD, set CS active, select 3 byte shift
  unsigned int SPI_WR_BASE = SPI_WR_RD_RST | SPI_WR_CS | (3 << SPI_WR_SHFT_CNT_OFFSET);
  
  //Disable diagnostic mode
  PhxXAdapterUtils::PhxWriteReg(SPI_DIAG, masterSDU, seg1, SPI_DIAG_FRC_DIAG_EN_WE);
  
  //Init SPI bus
  PhxXAdapterUtils::PhxWriteReg(SPI_CSR, masterSDU, seg1, 0x30DD5);
  
  //Set CS inactive - must be done before/after write to DAC
  PhxXAdapterUtils::PhxWriteReg(SPI_WR, masterSDU, seg1, 0);
  
  //Program DAC to the requested voltage
  
  if (Vhigh >=10.0) Vhigh = 10 - 0.000305176; // maximum is (10V - 1lsb)
  else  if (Vhigh <=-10.0) Vhigh = 0.000305176 - 10.0 ;// minimum  is (-10V + 1lsb)
  
  unsigned int wrBits =  int((Vhigh / 0.000305176)+0.5);       //0xCCC;  //int(1.0 / 0.000305176);
  
  signed int byte2 = (wrBits & 0xFF) << 16;  //Shift lower byte
  signed int byte1 = (wrBits & 0xFF00);
  signed int byte0 = 0x10;  //Select ABUS DAC on MainStreet
  
  unsigned int dacBits = SPI_WR_BASE | byte2 | byte1 | byte0;  //0x0FCC0C10
  
  PhxXAdapterUtils::PhxWriteReg(SPI_WR, masterSDU, seg1, dacBits);
  
  PhxXAdapterUtils::PhxWriteReg(SPI_WR, masterSDU, seg1, 0);  //Set CS inactive
  
  //Dummy write to shift out bits
  PhxXAdapterUtils::PhxWriteReg(SPI_WR, masterSDU, seg1, SPI_WR_BASE | 0x90);
  
  PhxXAdapterUtils::PhxWriteReg(SPI_WR, masterSDU, seg1, 0);  //Set CS inactive
  
  //This is needed due to the way that the DAC shifts out the data
  PhxXAdapterUtils::PhxWriteReg(SPI_WR, masterSDU, seg1, SPI_WR_BASE);
  
  PhxXAdapterUtils::PhxWriteReg(SPI_WR, masterSDU, seg1, 0);  //Set CS inactive
  
  PhxXAdapterUtils::PhxWriteReg(CBIT016_OUT, masterSDU, seg1,0x04000400); // CBIT26_DAC_CONNECT (connect the DAC to the ABUS)
  
  WaitmSec(2);
  
}

// connect the ref signal:
// On X use the OVI channel 2 to connect and on Phx use the loadBoard DAC to force the voltage
// On PHX use the dac on the loadboard to generate the voltage thru Abus3 and Abus4
void connectRefSignal(bool isPhx, int InstSlot, double Vhigh, UINT masterVIref){
  if (isPhx){
    setupLbDacVoltage(InstSlot, Vhigh);
  }
  else{
    g_pmu->force(InstSlot, static_cast<unsigned short>(masterVIref), Vhigh, Vhigh, 0.025, 0.025, DcvPmu::ForceVoltage);
    g_pmu->gate_on(InstSlot, static_cast<unsigned short>(masterVIref));
  }
}

void powerUpPhxLb(int masterSDU, int seg1)
{
  using namespace LTXC::SDU::SEG1::SDU;

   // Power On the LB using the SDU +5V +/-15V
 PhxXAdapterUtils::PhxWriteReg(LBPS_CSR, masterSDU, seg1, LBPS_CSR_PWR_ENA_WE | LBPS_CSR_PWR_ENA);

    unsigned int PwrUpData = LBPS_CSR_PWR_EN_15V |  LBPS_CSR_PWR_EN_15V_WE | LBPS_CSR_PWR_EN_M15V | LBPS_CSR_PWR_EN_M15V_WE | LBPS_CSR_PWR_EN_5V | LBPS_CSR_PWR_EN_5V_WE;
    PhxXAdapterUtils::PhxWriteReg(LBPS_CSR, masterSDU, seg1, PwrUpData); 
    PhxXAdapterUtils::PhxWriteReg(LB_CSR, masterSDU, seg1, (LB_CSR_PS_EN_WE | LB_CSR_PS_EN) );  // Master Pwr Enable

    WaitmSec(800); // Lb Power on settling time. Howard recommends 250mS waiting time for the power to be stable on the mainstreet board.
}

const std::string getNameField(const Cosmos::ArrayOfString &instrInfo, std::string name)
{
	int capSize = instrInfo.size();
	for (int i = 0; i < capSize; i++)
	{
		size_t pos_equal = instrInfo[i].find_first_of('=');
		std::string thisName = instrInfo[i].substr(0,pos_equal);
		if (thisName == name) {
			return instrInfo[i].substr(pos_equal+1);
		}
	}
	// std::cout << "No match in getInstrField("
	// 	<< '"' << name << '"' << ")" << std::endl;
	// printList("info: ", instrInfo);
	// std::cout << " ... returning " << '"' << '"' << std::endl;
	return std::string("");
}

bool FingerBoardVerify(int InstSlot, const char *chicklet_name)
{
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int module;
  translator.systemSlot2physicalCageSlot(InstSlot, module);
  bool	finger_ok = false;

  LTXC::Core::Instrument *mstreet = Phx_digitalUtils::getMainStreet(module);
  if (mstreet)
  {
    finger_ok=true;
    if (Phx_digitalUtils::rightFingerBoard(
        mstreet, InstSlot, chicklet_name) == false)
    {
      GenericDlog::DLogFailMessage(InstSlot, 0, 0, "chicklet does not "
        "match what the test expects", chicklet_name);
      finger_ok=false;
    }
  }
  
  return finger_ok;
}

//Dut IO Test for DigHSB instrument.  See schematic 912-1004
trumped_result UilbDighsbTest(int InstSlot)
{
	using namespace LTXC::SDU::SEG1::SDU;

	int         ILBTMSlot    = instrumentSlotToLbSlot(InstSlot);
	unsigned int seg1 = 1;
	int masterSDU = (InstSlot < 32 ) ? 0 : 32; // this is temporary until the function to get the master SDU slot num is available.
	const int   NUMPOINTS = 32;
	const int   MAX_MARKERS = NUMPOINTS * 16;
	const ULONG NUM_MRK_POINTS = 32*16*16*16;
	const int   NUM_DUT_CONNECTS = 4;
  char			tname[128];
	const char *comment;
	const char *waveform = "testwave";

	bool            passFlag = true;

	double      result=0.0;
	double      Vhigh;
	double      Vmid;
	double      Vlow;

	float	chan1Arry[NUMPOINTS],
			chan2Arry[NUMPOINTS],
			emptyArry[NUMPOINTS],
			boardRevGainFactor=1.0f;

	UINT            masterVIp;
	UINT            masterVIn;
	UINT            masterVIDut;
	UINT            masterVIref;
	UINT            PCLKchan;
	int             i;
	UINT            boardRev=1;


  ULONG 		binaryArray[MAX_MARKERS];

  //STISTATUS		status;
  USHORT                ch1markerCnt;
  USHORT                ch2markerCnt;

  const DIGHSB_CONN_TYPE CONNECTIONS[NUM_DUT_CONNECTS] = 
  {
    DIGHSB_CONN_DUT_SE_P_A,
    DIGHSB_CONN_DUT_SE_N_A,
    DIGHSB_CONN_DUT_SE_P_B,
    DIGHSB_CONN_DUT_SE_N_B
  };
  const char *CONN_DESC[NUM_DUT_CONNECTS] = 
  {
      "A POS",
      "A NEG",
      "B POS",
      "B NEG"
  };

  // using 10.0v (instead of 10.5v) because the DAC on the PHX lbrd can only go up to 10.0V.
 // ~476 mV should be present at input (0.4762 = 0.04762 * 10.0V)
  // limits would be +/- 150mv.
  const float POS_LIMIT[2] = { 0.320f, 0.620f}; 
  const float NEG_LIMIT[2] = {-0.620f,-0.320f};


  //* Set DC input for each channel to be ~480 milliVolts 
  //* CH1A_P	CH1A_N	CH1B_P	CH1B_N	CH2A_P	CH2A_N	CH2B_P	CH2B_N	MEASURE	
  //*   0        0       0       0        0		0		0		0		V	
  //* 0.48       0       0       0        0		0		0		0		V	
  //*   0      0.48      0       0        0		0		0		0		V	
  //*   0        0     0.48      0        0		0		0		0		V	
  //*   0        0       0     0.48       0		0		0		0		V	
  //*   0        0       0       0      0.48		0		0		0		V	
  //*   0        0       0       0        0		0.48		0		0		V	
  //*   0        0       0       0        0		0		0.48		0		V	
  //*   0        0       0       0        0		0		0		0.48		V	

  tester->DLogTestTitle("DigHsb DUT IO Test");

  bool useChicklet = false;
	DSPChicklet *DigHSBChicklet = NULL;

	// The LbSupport does not support Phx.
	const std::string &sysTypeName(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

	if (sysTypeName == "PHX"){
    ILBTMSlot    = InstSlot;
	if (FingerBoardVerify(InstSlot, "LTXC_PHX_FINGER_CHICKLET") == false)
	{
		return Skipped_result;
	}
    useChicklet= true;
    masterVIDut = masterVIp = masterVIn = masterVIref = PCLKchan = 1;
    powerUpPhxLb( masterSDU, seg1);
    SelectFingerBoard(InstSlot);
    WaitmSec(10); 
    }
	else{
	bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(InstSlot);
	if (!lbOK) {
		tester->DLogTestMessage(1, "  Skipping DigHsb DUT IO Test - Wrong or Missing Loadboard");
		return Skipped_result;
	}
	bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(InstSlot);
	if (!chickletOK) {
#ifndef   WIN32
		tester->DLogFailMessage(InstSlot,0,0, "Chicklet Compatibility", "Failed");
		return Fail_result;
#else  /* WIN32 */
		tester->DLogTestMessage(1,
			"  Skipping DigHsb DUT IO Test - Wrong or Missing chicklet");
		return Skipped_result;
#endif /* WIN32 */
	}
	else
	{
#ifndef   WIN32
		tester->DLogPassMessage(InstSlot,0,0, "Chicklet Compatibility", "Passed"); // SPR_164040
#endif /* WIN32 */
	}

	useChicklet = DcvLoadboardInterface::IsChickletStyle();
	DcvLoadboardInterface::SetOVIchannels(&masterVIDut, &masterVIp, &masterVIn, &masterVIref, &PCLKchan);

	if (useChicklet) {
		DigHSBChicklet = new DSPChicklet(ILBTMSlot, HISPEED);
	}
	else {
		LbSupportDspSlotEnable(InstSlot);
	}
  }
    // TODO: the function SetOVIchannels() should be changed
	////////////////////////////////////////////////
    // Rev 3, 4 DIGHS hardware uses attenuation to prevent overranging
    // typical gain is 15%
    if (boardRev > 2) {
      boardRevGainFactor = 1.15f;
	}
    dighsb->SetCalType(InstSlot, DIGHSB_CHAN_DUAL, DIGHSB_NO_CAL);

    // Setup masterVI to force voltages 
    g_pmu->init(InstSlot);
    // SPR 131179:  g_pmu now requires slot as input arg.  Any slot in the
    // crate will be mapped to the PMU (the OVI) for that crate internally by
    // the generic PMU software.
    g_pmu->gate_off(InstSlot, static_cast<unsigned short>(masterVIp));
    g_pmu->gate_off(InstSlot, static_cast<unsigned short>(masterVIn));
    // Setup to measure voltage with masterVISlot
    g_pmu->open_relay_cal_bus(InstSlot, 1);
    g_pmu->connect_channel(InstSlot, 1);

    if (useChicklet) {
      if (sysTypeName == "PHX"){
        PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, 0x3d00FC32); //Turn On ACT_CHANNEL (bit1)
        WaituSec(100); //  Wait(100e-6);
        PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, 0x3d00F832); //Turn On ACT_REF (bit2)
        WaituSec(100); //  Wait(100e-6);
      }
      else
        DigHSBChicklet->setupChannelTest();
    }

    g_pmu->open_relay_cal_bus(InstSlot, static_cast<unsigned short>(masterVIref));
    g_pmu->connect_channel(InstSlot, static_cast<unsigned short>(masterVIref));
    for (i=0;i<NUMPOINTS;i++) {
      emptyArry[i] = 0.0f;
	}
    // initialize board to do DUT connection checks
    dighsb->BoardInit  (InstSlot);
    WaitmSec(5);
    dighsb->SetClock(InstSlot,DIGHSB_CLKSEL_DDS,62.5e6);

    // resistor divider == 0.04762, 
    // ~476 mV should be present at input (0.4762 = 0.04762 * 10.0V)
    Vhigh = 10.0 V; // using 10.0 because the DAC on the PHX lbrd can only go up to 10.0V.
    for (i=0;i<NUM_DUT_CONNECTS;i++)
    {
      //* Chan 1 & 2 DUT inputs 
      /*status =*/ dighsb->LoadWaveform(InstSlot,DIGHSB_CHAN_DUAL,0,NUMPOINTS,FALSE,emptyArry,emptyArry);
      dighsb->SetOffsetReference(InstSlot,DIGHSB_CHAN_DUAL,DIGHSB_OFFSET_GND);
      dighsb->Connect(InstSlot,DIGHSB_CHAN_DUAL,CONNECTIONS[i],DIGHSB_RANGE_1_25V,DIGHSB_FILTER_BYPASS);

      g_pmu->force(InstSlot, 1, Vhigh, Vhigh, 0.025, 0.025, DcvPmu::ForceVoltage);
      if (sysTypeName == "PHX"){ // on phx we need to connect the Hi Force and sense to the Analog bus 1,2.
        g_pmu->close_relay_analog_bus_hi(InstSlot, 1, 1);
        g_pmu->close_relay_analog_bus_hi(InstSlot, 1, 2);
      }
      g_pmu->gate_on(InstSlot, 1); // restore previous setup to channel 1
      WaitmSec(4);

      dighsb->DefineWaveform(InstSlot, DIGHSB_CHAN_DUAL, waveform, 0, NUMPOINTS, 1);
      /*status =*/ dighsb->Start(InstSlot, DIGHSB_CHAN_DUAL, waveform, FALSE);
      dighsb->Wait(InstSlot, DIGHSB_CHAN_DUAL, 0.005f);
      /*status =*/ dighsb->Stop(InstSlot, DIGHSB_CHAN_DUAL);
      g_pmu->gate_off(InstSlot, 1);

      /*status =*/ dighsb->ReadWaveform(InstSlot, DIGHSB_CHAN_1, waveform, chan1Arry, chan1Arry);
      /*status =*/ dighsb->ReadWaveform(InstSlot, DIGHSB_CHAN_2, waveform, chan2Arry, chan2Arry);
      result = boardRevGainFactor * chan1Arry[0];
      sprintf(tname,"Ch 1%s",CONN_DESC[i]);
      passFlag &= tester->DLog(abs(AUTONUM*10*i), tname, result, POS_LIMIT[0], POS_LIMIT[1], U_V, NULL, InstSlot, 1);

      result = boardRevGainFactor * chan2Arry[0];
      sprintf(tname,"Ch 2%s",CONN_DESC[i]);
      passFlag &= tester->DLog(TR_NO_INT,         tname, result, POS_LIMIT[0], POS_LIMIT[1], U_V, NULL, InstSlot, 2);

      g_pmu->force(InstSlot, static_cast<unsigned short>(masterVIref), 0.0, 0.0, 0.025, 0.025, DcvPmu::ForceVoltage);

      // Connect offset reference to DUT site, bias reference input at positive voltage
      // to avoid other DSP PCLK drivers from sourcing current.
      dighsb->SetOffsetReference(InstSlot,DIGHSB_CHAN_DUAL,(i<2)?DIGHSB_OFFSET_DUT_A:DIGHSB_OFFSET_DUT_B);
      connectRefSignal( (sysTypeName == "PHX"), InstSlot, Vhigh, masterVIref);
      g_pmu->force(InstSlot, 1, 0.5-Vhigh, 0.5-Vhigh, 0.025, 0.025, DcvPmu::ForceVoltage);
      g_pmu->gate_on(InstSlot, 1);
      WaitmSec(4);

      dighsb->DefineWaveform(InstSlot, DIGHSB_CHAN_DUAL, waveform, 0, NUMPOINTS, 1);
      /*status =*/ dighsb->Start(InstSlot, DIGHSB_CHAN_DUAL, waveform, FALSE);
      dighsb->Wait(InstSlot, DIGHSB_CHAN_DUAL, 0.005f);
      /*status =*/ dighsb->Stop(InstSlot, DIGHSB_CHAN_DUAL);

      /*status =*/ dighsb->ReadWaveform(InstSlot, DIGHSB_CHAN_1, waveform, chan1Arry, chan1Arry);
      /*status =*/ dighsb->ReadWaveform(InstSlot, DIGHSB_CHAN_2, waveform, chan2Arry, chan2Arry);

      // note:  extrema will be polarity inverted for reference test
      result = boardRevGainFactor * chan1Arry[0];
      sprintf(tname,"Ch 1%s Offset Reference",CONN_DESC[i]);
      passFlag &= tester->DLog(AUTONUM,   tname, result, NEG_LIMIT[0], NEG_LIMIT[1], U_V, NULL, InstSlot, 1);

      result = boardRevGainFactor * chan2Arry[0];
      sprintf(tname,"Ch 2%s Offset Reference",CONN_DESC[i]);
      passFlag &= tester->DLog(TR_NO_INT, tname, result, NEG_LIMIT[0], NEG_LIMIT[1], U_V, NULL, InstSlot, 2);

      g_pmu->gate_off(InstSlot, 1);
      g_pmu->gate_off(InstSlot, static_cast<unsigned short>(masterVIref));
      dighsb->SetOffsetReference(InstSlot,DIGHSB_CHAN_DUAL,DIGHSB_OFFSET_GND);

      // SPR111732: Now test for the offset relay being stuck closed before going on to the next one
      g_pmu->force(InstSlot, 1, Vhigh, Vhigh, 0.025, 0.025, DcvPmu::ForceVoltage);
      g_pmu->gate_on(InstSlot, 1);
      WaitmSec(4);

      dighsb->DefineWaveform(InstSlot, DIGHSB_CHAN_DUAL, waveform, 0, NUMPOINTS, 1);
      /*status =*/ dighsb->Start(InstSlot, DIGHSB_CHAN_DUAL, waveform, FALSE);
      dighsb->Wait(InstSlot, DIGHSB_CHAN_DUAL, 0.005f);
      /*status =*/ dighsb->Stop(InstSlot, DIGHSB_CHAN_DUAL);
      g_pmu->gate_off(InstSlot, 1);

      /*status =*/ dighsb->ReadWaveform(InstSlot, DIGHSB_CHAN_1, waveform, chan1Arry, chan1Arry);
      /*status =*/ dighsb->ReadWaveform(InstSlot, DIGHSB_CHAN_2, waveform, chan2Arry, chan2Arry);
      result = boardRevGainFactor * chan1Arry[0];
      sprintf(tname,"Ch 1%s, ref relay open",CONN_DESC[i]);
      passFlag &= tester->DLog(AUTONUM,   tname, result, POS_LIMIT[0], POS_LIMIT[1], U_V, NULL, InstSlot, 1);

      result = boardRevGainFactor * chan2Arry[0];
              sprintf(tname,"Ch 2%s, ref relay open",CONN_DESC[i]);
      passFlag &= tester->DLog(TR_NO_INT, tname, result, POS_LIMIT[0], POS_LIMIT[1], U_V, NULL, InstSlot, 2);

      g_pmu->gate_off(InstSlot, 1);
      dighsb->Disconnect(InstSlot, DIGHSB_CHAN_DUAL);

      // SPR111732: Test the channel I/O relay for being stuck closed, should get the ~10.5 V being forced
      g_pmu->gate_on(InstSlot, 1);
      WaitmSec(4);
  	  g_pmu->set_measure_mode_voltage(InstSlot, 1, Vhigh);   // TODO: check second parameter
      if (sysTypeName == "PHX"){ // do a dummy read
      WaitmSec(1);
  	  g_pmu->measure(InstSlot, 1, &result);
      WaitmSec(30);
      }
      g_pmu->measure(InstSlot, 1, &result);
   
      sprintf(tname,"Ch 1%s, relay open",CONN_DESC[i]);
      passFlag &= tester->DLog(AUTONUM, tname, result, 9.5, 10.5, U_V, NULL, InstSlot, 1);             // Should get ~10.0 V
      g_pmu->gate_off(InstSlot, 1);
    }

	if (useChicklet)
	{
    if (sysTypeName == "PHX"){
      PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, 0x3d00FE32); // Turn Off ACT_CHANNEL (bit1), Turn Off ACT_REF (bit2)
      PhxXAdapterUtils::PhxWriteReg(CBIT016_OUT, masterSDU, seg1,0x04000000); // CBIT26_DAC_CONNECT (Disconnect the DAC to the ABUS)
      WaituSec(100); //  Wait(100e-6);
    }

    else
      DigHSBChicklet->cleanupChannelTest();
	}

    dighsb->BoardInit(InstSlot);
    g_pmu->gate_off(InstSlot, 1);
    g_pmu->open_relay_cal_bus(InstSlot, 1);
      
    g_pmu->connect_force(InstSlot, 1);
    if (sysTypeName != "PHX")
      g_pmu->connect_force(InstSlot, 2);
    g_pmu->init(InstSlot);

    // Now do Marker POS bits; chan 1 (1,2) chan 2 (1,2) 
    // Markers High 
    if(dighsb->ReadInterfaceFpgaRev(InstSlot) > 53)
    {
		if (useChicklet)
		{
      if (sysTypeName == "PHX"){
        PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, 0x3d00F632); //Turn On ACT_MKRPOS (bit3)
        WaituSec(100); //  Wait(100e-6);
        PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, 0x3d00E632); //Turn On ACT_MKRNEG (bit4). Disconnect Hi Speed
        WaituSec(100); //  Wait(100e-6);
    
      }
      else
        DigHSBChicklet->setupMarkerTest();
		}

        Vhigh = 6.1   V;
        Vmid  = 4.914 V;
        Vlow  = 2.53  V;

        // First, make sure the marker register isn't indicating activity, as there shouldn't be any
        // Thus each marker count should come back as 0
        dighsb->LoadWaveform(InstSlot,DIGHSB_CHAN_DUAL,0,NUMPOINTS,FALSE,emptyArry,emptyArry);
        dighsb->DefineWaveform(InstSlot, DIGHSB_CHAN_DUAL, waveform, 0, NUM_MRK_POINTS, 1);
        dighsb->Start(InstSlot, DIGHSB_CHAN_DUAL, waveform, FALSE);
        dighsb->Wait (InstSlot, DIGHSB_CHAN_DUAL, 0.005f);
        /*status =*/ dighsb->Stop(InstSlot, DIGHSB_CHAN_DUAL);

        dighsb->ReadMarkerCount(InstSlot, DIGHSB_CHAN_1, &ch1markerCnt);
        dighsb->ReadMarkerCount(InstSlot, DIGHSB_CHAN_2, &ch2markerCnt);
        passFlag &= tester->DLog(abs(AUTONUM*40),"Marker bits count",ch1markerCnt,0,0,U_INT,"no input", InstSlot, 1);
        passFlag &= tester->DLog(abs(AUTONUM*40),"Marker bits count",ch2markerCnt,0,0,U_INT,"no input", InstSlot, 2);

 
        g_pmu->force(InstSlot, static_cast<unsigned short>(masterVIp), Vlow, Vlow, 0.5, 0.5, DcvPmu::ForceVoltage);
        g_pmu->gate_on(InstSlot, static_cast<unsigned short>(masterVIp));
        if (sysTypeName != "PHX") g_pmu->open_relay_cal_bus(InstSlot, static_cast<unsigned short>(masterVIp));
        g_pmu->connect_channel(InstSlot, static_cast<unsigned short>(masterVIp));
        if (sysTypeName != "PHX"){
        g_pmu->gate_on(InstSlot, static_cast<unsigned short>(masterVIn));
        g_pmu->open_relay_cal_bus(InstSlot, static_cast<unsigned short>(masterVIn));
        g_pmu->connect_channel(InstSlot, static_cast<unsigned short>(masterVIn));
        }
        // MasterVI values to drive the differential inputs.
        // Requires 200mV at the Instrument (these OVI values are computed for 230mV)

        // First, drive VIn mid  and VIp low, (a valid differential zero)
        // so that when we drive Vip high, it produces a rising edge transition
        // to a valid differential one
        //
        //      waveform at the OVI    |  waveform at the Instrument
        //      ---------------------  |  --------------------------------
        //        6.1 V         ____   |                       ____ 3.24 V
        //                     /       |                      /
        //                    /        |                    _/_____ 3.01 V
        // Vin  4.914 V _____/______   |                   //
        //                  /          |  Neg  2.53 V ____//
        //                 /           |                  /
        // Vip   2.53 V __/            |  Pos  2.3  V ___/
        //                             |

		// Program the SSBA Sequencer to generate a rising edge
        comment = "Marker rising edge";

        tester->ClearSequencer();                // clear sequencer memory
        tester->StartSequenceRecording(comment); // begin record the sequence

        g_pmu->force(InstSlot, static_cast<unsigned short>(masterVIp), Vlow, Vlow, 0.5, 0.5, DcvPmu::ForceVoltage);
        if (sysTypeName == "PHX")
          setupLbDacVoltage( InstSlot, Vmid);
        else
          g_pmu->force(InstSlot, static_cast<unsigned short>(masterVIn), Vmid, Vmid, 0.5, 0.5, DcvPmu::ForceVoltage);
        WaitmSec(4);

        dighsb->Start(InstSlot, DIGHSB_CHAN_DUAL, waveform, FALSE);
        WaituSec(10);
        g_pmu->force(InstSlot, static_cast<unsigned short>(masterVIp), Vhigh, Vhigh, 0.5, 0.5, DcvPmu::ForceVoltage);
        tester->WaitmSec(5);
       dighsb->Stop(InstSlot, DIGHSB_CHAN_DUAL);

        tester->EndSequenceRecording(); 

		// Run the SSBA Sequencer

        tester->StartSequence(comment);
        tester->WaitForSequencer();

        dighsb->ReadMarkerCount(InstSlot, DIGHSB_CHAN_1, &ch1markerCnt);
        dighsb->ReadMarkerCount(InstSlot, DIGHSB_CHAN_2, &ch2markerCnt);
        passFlag &= tester->DLog(abs(AUTONUM*41),"Marker bits high count",ch1markerCnt,1,1,U_INT,"rising edge", InstSlot, 1);
        passFlag &= tester->DLog(abs(AUTONUM*41),"Marker bits high count",ch2markerCnt,1,1,U_INT,"rising edge", InstSlot, 2);

        if(ch1markerCnt)
        {
            // fill the destination array with data opposite to that expected
            for (i = 0; i < MAX_MARKERS; i++) {
                binaryArray[i] = 0;
            }
            /*status =*/ dighsb->ReadMarkers(InstSlot,DIGHSB_CHAN_1, binaryArray);
            for (i = 0; i < ch1markerCnt; i++)
            {
                int edge_in_ns = 16 * binaryArray[i]; // at 16ns sample rate (62.5Mhz)
                tester->DLog(abs(AUTONUM*42), comment, edge_in_ns, 0, 500000, U_INT, "ns", InstSlot, 1);
            }
        }
        if(ch2markerCnt)
        {
            for (i = 0; i < MAX_MARKERS; i++) {
                binaryArray[i] = 0;
            }
            /*status =*/ dighsb->ReadMarkers(InstSlot,DIGHSB_CHAN_2, binaryArray);
            for (i = 0; i < ch2markerCnt; i++)
            {
                int edge_in_ns = 16 * binaryArray[i];
                tester->DLog(abs(AUTONUM*42), comment, edge_in_ns, 0, 500000, U_INT, "ns", InstSlot, 2);
            }
        }

        dighsb->ClearMarker(InstSlot,DIGHSB_CHAN_DUAL,0,NUMPOINTS);
        dighsb->DisableMarker(InstSlot,DIGHSB_CHAN_DUAL);
        g_pmu->force(InstSlot, static_cast<unsigned short>(masterVIn), 0.0, 0.01, 0.5, 0.5, DcvPmu::ForceVoltage);
        g_pmu->force(InstSlot, static_cast<unsigned short>(masterVIp), 0.0, 0.01, 0.5, 0.5, DcvPmu::ForceVoltage);

        WaitmSec(4);
        tester->ClearSequencer();

    }//end dighsb marker test

    g_pmu->gate_off(InstSlot, static_cast<unsigned short>(masterVIp));
    g_pmu->gate_off(InstSlot, static_cast<unsigned short>(masterVIn));

    g_pmu->connect_force(InstSlot, 1);
    g_pmu->connect_force(InstSlot, static_cast<unsigned short>(masterVIp));
    g_pmu->connect_force(InstSlot, static_cast<unsigned short>(masterVIn));
    g_pmu->connect_force(InstSlot, static_cast<unsigned short>(masterVIref));
    
    g_pmu->disconnect_channel(InstSlot, 1);
    g_pmu->disconnect_channel(InstSlot, static_cast<unsigned short>(masterVIp));
    g_pmu->disconnect_channel(InstSlot, static_cast<unsigned short>(masterVIn));
    g_pmu->disconnect_channel(InstSlot, static_cast<unsigned short>(masterVIref));

	if (useChicklet) {
    if (sysTypeName == "PHX"){
      // DISCONNECT WritePort(0xFF);
        setupLbDacVoltage( InstSlot, 0.0);
        PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, 0x3d00FF32); // DISCONNECT (bit0-7)
        PhxXAdapterUtils::PhxWriteReg(CBIT016_OUT, masterSDU, seg1,0x04000000); // CBIT26_DAC_CONNECT (Disconnect the DAC to the ABUS)
        PhxXAdapterUtils::PhxWriteReg(ABUS_CSR, masterSDU, seg1, ABUS_CSR_R_BAB1_SAB1_WE | ABUS_CSR_R_BAB2_SAB2_WE |
                                      ABUS_CSR_R_BAB3_SAB3_WE | ABUS_CSR_R_BAB4_SAB4_WE ); // Disconnect ANA BUS from DUT


      // Power Down the LB using the SDU +5V +/-15V
      //unsigned int PwrDownData =  LBPS_CSR_PWR_EN_15V_WE  | LBPS_CSR_PWR_EN_M15V_WE | LBPS_CSR_PWR_EN_5V_WE;
      //PhxXAdapterUtils::PhxWriteReg(LBPS_CSR, masterSDU, seg1, PwrDownData); 
      
      WaituSec(100); //  Wait(100e-6);
    }
    else
      delete DigHSBChicklet;
	}
	else {
		LbSupportDspSlotDisable();
	}

	return passFlag ? Pass_result: Fail_result;

}  //end of UilbDighsbTest()



//Dut IO Test for AwgHSB instrument.  See schematic 912-1005
trumped_result UilbAwghsbTest(int InstSlot)
{
	using namespace LTXC::SDU::SEG1::SDU;
	int         ILBTMSlot    = instrumentSlotToLbSlot(InstSlot);
	unsigned int seg1 = 1;
	int masterSDU = (InstSlot < 32 ) ? 0 : 32; // this is temporary until the function to get the master SDU slot num is available.
  bool           passFlag = true;
  const UINT     NUM_DUT_CONNECTS = 4;
  double         R_LOAD_AT_1MA = 1.03;
  char           tname[128],
                 comment[128];

  double         result=0.0,
                 resultM,
                 low,
                 high,
                 iLow = 0.0,
                 iHigh = 0.0075;

	UINT            chan=1;
	UINT            masterVIp;
	UINT            masterVIn;
	UINT            masterVIDut;
	UINT            masterVIRef;
	UINT            PCLKchan;
	UINT            i;

  //STISTATUS	 status;
  const AWGHSB_CONN_TYPE   CONNECTIONS[NUM_DUT_CONNECTS] = 
                           {
                              AWGHSB_CONN_DUT_SE_P_A,
                              AWGHSB_CONN_DUT_SE_N_A,
                              AWGHSB_CONN_DUT_SE_P_B,
                              AWGHSB_CONN_DUT_SE_N_B
                           };
  const char              *CONN_DESC[NUM_DUT_CONNECTS] = 
			   {
                             "A POS",
                             "A NEG",
                             "B POS",
                             "B NEG"
			   };
  const float             EXTREMA[2][2] =
                          {
                             {0.800f,1.200f},
                             {-1.200f,-0.800f}
                          };


/* Set DC output for each channel to be 500 milliVolts */
/* CH1A_P   CH1A_N  CH1B_P  CH1B_N   CH2A_P	      CH2A_N	      CH2B_P	      CH2B_N	     MEASURE	*/
/*   0        0       0       0        0		0		0		0		V	*/
/*  0.5       0       0       0        0		0		0		0		V	*/
/*   0       0.5      0       0        0		0		0		0		V	*/
/*   0        0      0.5      0        0		0		0		0		V	*/
/*   0        0       0      0.5       0		0		0		0		V	*/
/*   0        0       0       0       0.5		0		0		0		V	*/
/*   0        0       0       0        0	       0.5		0		0		V	*/
/*   0        0       0       0        0		0	       0.5		0		V	*/
/*   0        0       0       0        0		0		0	       0.5		V	*/


	tester->DLogTestTitle("AwgHsb DUT IO Test");

	bool useChicklet = false;
	DSPChicklet *AwgHSBChicklet = NULL;

	// The LbSupport does not support Phx.
	const std::string &sysTypeName(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

	if (sysTypeName == "PHX"){
    ILBTMSlot    = InstSlot;
	if (FingerBoardVerify(InstSlot, "LTXC_PHX_FINGER_CHICKLET") == false)
	{
		return Skipped_result;
	}
    useChicklet= true;
    masterVIDut = masterVIp = masterVIn = masterVIRef = PCLKchan = 1;
    powerUpPhxLb( masterSDU, seg1);
    SelectFingerBoard(InstSlot);
    unsigned int data = 0;
    data =(1 << ABUS_CSR_R_BAB3_SAB3_OFFSET) | ABUS_CSR_R_BAB3_SAB3_WE;  // ANA3 to DUT
    data |=(1 << ABUS_CSR_R_BAB4_SAB4_OFFSET) | ABUS_CSR_R_BAB4_SAB4_WE;  // ANA4 to DUT
    PhxXAdapterUtils::PhxWriteReg(ABUS_CSR, masterSDU, seg1, data); 
    
    WaitmSec(10); 
  } //if Phx
	else{
#if 0
	bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(InstSlot);
	if (!lbOK) {
		tester->DLogTestMessage(1, "  Skipping AwgHsb Dut IO Test - Wrong or Missing Loadboard");
		return Skipped_result;
	}
#endif
	bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(InstSlot);
	if (!chickletOK) {
#ifndef   WIN32
		tester->DLogFailMessage(InstSlot,0,0, "Chicklet Compatibility", "Failed");
		return Fail_result;
#else  /* WIN32 */
		tester->DLogTestMessage(1,
			"  Skipping AwgHsb DUT IO Test - Wrong or Missing chicklet");
		return Skipped_result;
#endif /* WIN32 */
	}
	else
	{
#ifndef   WIN32
		tester->DLogPassMessage(InstSlot,0,0, "Chicklet Compatibility", "Passed"); // SPR_164040
#endif /* WIN32 */
	}

	useChicklet = DcvLoadboardInterface::IsChickletStyle();
	if (useChicklet) {
		AwgHSBChicklet = new DSPChicklet(ILBTMSlot, HISPEED);
	}
	else {
		LbSupportDspSlotEnable(InstSlot);
	}

	DcvLoadboardInterface::SetOVIchannels(&masterVIDut, &masterVIp, &masterVIn, &masterVIRef, &PCLKchan);
  }

  /* Setup to measure voltage with masterVI on the Calibration bus */
  /* use OVI_2 Ch1 on FORCEH_CAL line to measure voltage with test channel gated off */
	g_pmu->init(InstSlot);
	g_pmu->open_relay_cal_bus(InstSlot, (unsigned short)masterVIDut);
	g_pmu->force(InstSlot, (unsigned short)masterVIDut, 5.7, 5.7, .001, .005, DcvPmu::ForceCurrent); //5.7 is the clamp of the thctl. Will work for both Ovi and Thctl.
	g_pmu->set_measure_mode_voltage(InstSlot, (unsigned short)masterVIDut, 1);
	g_pmu->connect_channel(InstSlot, (unsigned short)masterVIDut);
	g_pmu->close_local_ground_sense(InstSlot);

  // initialize board to do DUT connection checks
  awghsb->BoardInit(InstSlot);
  WaitmSec(5);
  awghsb->Stop(InstSlot,AWGHSB_CHAN_DUAL);
  awghsb->SetClock(InstSlot,AWGHSB_CLKSEL_DDS,62.5e6);

	if(useChicklet) {
	if (sysTypeName == "PHX"){
      PhxXAdapterUtils::PhxWriteReg(CBIT016_OUT, masterSDU, seg1,0x04000000); // CBIT26_DAC_CONNECT (Disconnect the DAC to the ABUS)
      WaituSec(100); 
		  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, 0x3d00FC32); //Turn On ACT_CHANNEL (bit1)
		  WaituSec(100); //  Wait(100e-6);
		  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, 0x3d00F832); //Turn On ACT_REF (bit2)
		  WaituSec(100); //  Wait(100e-6);
    }
    else
		AwgHSBChicklet->setupChannelTest();
	}

  for (i=0;i<NUM_DUT_CONNECTS;i++)
  {
    for (chan=1;chan<3;chan++)
    {
      g_pmu->gate_off(InstSlot, (unsigned short)masterVIDut);
      /* Chan 1 & 2 DUT inputs */
      // connect ch 1, local offset 0.0v
      awghsb->Connect(InstSlot,chan,CONNECTIONS[i],AWGHSB_RANGE_MAX,AWGHSB_FILTER_BYPASS,false);
      awghsb->SetOffsetReference(InstSlot,chan,AWGHSB_OFFSET_GND,0.0);
      awghsb->SetDcOutput(InstSlot,chan,0.5f);
      g_pmu->gate_on(InstSlot, (unsigned short)masterVIDut);
      WaitmSec(10);

      g_pmu->measure(InstSlot, (unsigned short)masterVIDut, &result);
      g_pmu->gate_off(InstSlot, (unsigned short)masterVIDut);
      sprintf(tname,"Ch %d%s Local Reference",chan,CONN_DESC[i]);
      passFlag &= tester->DLog(abs(AUTONUM), tname, result-R_LOAD_AT_1MA, EXTREMA[0][0], EXTREMA[0][1], U_V, NULL, InstSlot, chan);
      awghsb->SetDcOutput(InstSlot,chan,0.0f);
      awghsb->Disconnect(InstSlot, chan);
      awghsb->BoardInit(InstSlot);
      WaitmSec(5);

      // Test DUT I/O offset reference channels
      if(i < 1)
      {
        g_pmu->gate_off(InstSlot, (unsigned short)masterVIRef);
      	g_pmu->open_relay_cal_bus(InstSlot, (unsigned short)masterVIRef);
    	g_pmu->force(InstSlot, (unsigned short)masterVIRef, 5.7, 5.7, .001, .005, DcvPmu::ForceCurrent);//5.7 is the clamp of the thctl. Will work for both Ovi and Thctl.
      if (sysTypeName == "PHX"){ // on phx we need to connect the Hi Force and sense to the Analog bus 3,4.
        g_pmu->close_relay_analog_bus_hi(InstSlot, 1, 3);
        g_pmu->close_relay_analog_bus_hi(InstSlot, 1, 4);
      }
    	g_pmu->set_measure_mode_voltage(InstSlot, (unsigned short)masterVIRef, 1);
    	g_pmu->connect_channel(InstSlot, (unsigned short)masterVIRef);
        awghsb->SetOffsetReference(InstSlot,chan,AWGHSB_OFFSET_DAC,0.5);
        /*status =*/ awghsb->CloseRelay(InstSlot,chan,AWGHSB_DUT_RLY,AWGHSB_DUT_RLY_REF_A);                  // Close K45 in CH1 (K125 in CH2)
        /*status =*/ awghsb->CloseRelay(InstSlot,chan,AWGHSB_SRC_OFFSET_RLY,AWGHSB_SRC_OFFSET_RLY_DUT_REF);  // Close K42 in CH1 (K66 in CH2)
        g_pmu->gate_on(InstSlot, (unsigned short)masterVIRef);
        WaitmSec(10);

        g_pmu->measure(InstSlot, (unsigned short)masterVIRef, &result);
        sprintf(tname,"Ch %d%s Remote Offset DUT A",chan,CONN_DESC[i]);
        passFlag &= tester->DLog(abs(AUTONUM), tname, result-R_LOAD_AT_1MA, EXTREMA[0][0], EXTREMA[0][1], U_V, NULL, InstSlot, chan);
        g_pmu->gate_off(InstSlot, (unsigned short)masterVIRef);
        /*status =*/ awghsb->OpenRelay(InstSlot,chan,AWGHSB_DUT_RLY,AWGHSB_DUT_RLY_REF_A);                   // Open K45 in CH1 (K125 in CH2)

        // Test K45 (125) being successfully re-opened
        g_pmu->gate_on(InstSlot, (unsigned short)masterVIRef);
        WaitmSec(10);

        g_pmu->measure(InstSlot, (unsigned short)masterVIRef, &result);
        sprintf(tname,"Ch %d%s Remote Offset DUT A, %s open",chan,CONN_DESC[i],chan==1?"K45":"K125");
        passFlag &= tester->DLog(abs(AUTONUM*2), tname, result, 5.7-0.5, 5.7+0.5, U_V, NULL, InstSlot, chan); //5.7 is the clamp of the thctl. Will work for both Ovi and Thctl.                       // OVI compliance is 5.7 V
        g_pmu->gate_off(InstSlot, (unsigned short)masterVIRef);

        /*status =*/ awghsb->CloseRelay(InstSlot,chan,AWGHSB_DUT_RLY,AWGHSB_DUT_RLY_REF_B);                  // Close K48 in CH1 (K126 in CH2)
        g_pmu->gate_on(InstSlot, (unsigned short)masterVIRef);
        WaitmSec(10);

        g_pmu->measure(InstSlot, (unsigned short)masterVIRef, &result);
        sprintf(tname,"Ch %d%s Remote Offset DUT B",chan,CONN_DESC[i]);
        passFlag &= tester->DLog(abs(AUTONUM), tname, result-R_LOAD_AT_1MA, EXTREMA[0][0], EXTREMA[0][1], U_V, NULL, InstSlot, chan);
        g_pmu->gate_off(InstSlot, (unsigned short)masterVIRef);
    	g_pmu->disconnect_force(InstSlot, (unsigned short)masterVIRef);
        /*status =*/ awghsb->OpenRelay(InstSlot,chan,AWGHSB_DUT_RLY,AWGHSB_DUT_RLY_REF_B);                   // Open K48 in CH1(K126 in CH2)

        // Test K48 (126) being successfully re-opened
        g_pmu->gate_on(InstSlot, (unsigned short)masterVIRef);
        WaitmSec(10);

        g_pmu->measure(InstSlot, (unsigned short)masterVIRef, &result);
        sprintf(tname,"Ch %d%s Remote Offset DUT B, %s open",chan,CONN_DESC[i],chan==1?"K48":"K126");
        passFlag &= tester->DLog(abs(AUTONUM*2), tname, result, 5.7-0.5, 5.7+0.5, U_V, NULL, InstSlot, chan); //5.7 is the clamp of the thctl. Will work for both Ovi and Thctl.                       // OVI compliance is 5.7 V
        g_pmu->gate_off(InstSlot, (unsigned short)masterVIRef);

        /*status =*/ awghsb->OpenRelay(InstSlot,chan,AWGHSB_SRC_OFFSET_RLY,AWGHSB_SRC_OFFSET_RLY_DUT_REF);   // Open K42 in CH1(K66 in CH2)
      }

      if (sysTypeName == "PHX"){ // on phx we need to connect the Hi Force and sense to the Analog bus 1,2.
        g_pmu->close_relay_analog_bus_hi(InstSlot, 1, 1);
        g_pmu->close_relay_analog_bus_hi(InstSlot, 1, 2);
      }
      // SPR111732: Test for the channel I/O relay being stuck closed
      g_pmu->gate_on(InstSlot, (unsigned short)masterVIDut);
      WaitmSec(10);

      g_pmu->measure(InstSlot, (unsigned short)masterVIDut, &result);
      sprintf(tname,"Ch %d%s Local Reference, relay open",chan,CONN_DESC[i]);
      passFlag &= tester->DLog(abs(AUTONUM*2), tname, result, 5.7-0.5, 5.7+0.5, U_V, NULL, InstSlot, chan); //5.7 is the clamp of the thctl. Will work for both Ovi and Thctl.                       // OVI compliance is 5.7 V
      g_pmu->gate_off(InstSlot, (unsigned short)masterVIDut);
      // Clean up for next test
      g_pmu->gate_off(InstSlot, (unsigned short)masterVIDut);
      g_pmu->gate_off(InstSlot, (unsigned short)masterVIRef);
      awghsb->SetOffsetReference(InstSlot,chan,AWGHSB_OFFSET_GND,0.0);
      awghsb->Disconnect(InstSlot, chan);
    }
  }
  g_pmu->gate_off(InstSlot, (unsigned short)1);
  g_pmu->open_relay_cal_bus(InstSlot, 1);
  g_pmu->disconnect_force(InstSlot, (unsigned short)masterVIRef);
  if(useChicklet) {
if (sysTypeName == "PHX"){
      PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, 0x3d00FE32); // Turn Off ACT_CHANNEL (bit1), Turn Off ACT_REF (bit2)

      //setupMarkerTest
        PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, 0x3d00F632); //Turn On ACT_MKRPOS (bit3)
        WaituSec(100); 
        PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, 0x3d006632); //Turn On ACT_MKRNEG (bit4). Disconnect Hi Speed
        WaituSec(100); 
    }

 else{
    AwgHSBChicklet->cleanupChannelTest();
    AwgHSBChicklet->setupMarkerTest();
 }
  }

  /* Bypass Marker Bits - 10/20/06 - no firmware support */
  /* Now do Marker POS bits; chan 1 (1,2) chan 2 (1,2) */
  /* Markers High */
  int stubbed_out = 0;  //temp var for debug -m.e-c.
  if(stubbed_out == 1)
  {
  low = -2.2;
  high = -0.2;
  iHigh = 5.0E-3; // modified do to balanced chick

  /* Now do Marker POS bits; chans 1 & 2 */
  // POS marker bits require more current because 
  // no analog switches/muxes on 974-0223 interconnect loadboard
  // are in signal path.
  g_pmu->gate_on(InstSlot, (unsigned short)masterVIp);
  g_pmu->open_relay_cal_bus(InstSlot, (unsigned short)masterVIp);
  g_pmu->force(InstSlot, (unsigned short)masterVIp, 6.0, 6.0, iHigh, .005, DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(InstSlot, (unsigned short)masterVIp, 1);
  // Apr 19, 2010 mpopov, for SPR128237 : DCV project (phase 2)
  // TODO: no API finction to implement this yet
  ///ovi->MeasureSetup(masterVISlot, masterVIp, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
  g_pmu->connect_channel(InstSlot, (unsigned short)masterVIp);
  g_pmu->close_local_ground_sense(InstSlot);

  g_pmu->gate_on(InstSlot, (unsigned short)masterVIn);
  g_pmu->open_relay_cal_bus(InstSlot, (unsigned short)masterVIn);
  g_pmu->force(InstSlot, (unsigned short)masterVIn, iLow, 16, .5, .5, DcvPmu::ForceVoltage);
  g_pmu->set_measure_mode_voltage(InstSlot, (unsigned short)masterVIn, 1);
  // Apr 19, 2010 mpopov, for SPR128237 : DCV project (phase 2)
  // TODO: no API finction to implement this yet
  ///ovi->MeasureSetup(masterVISlot, masterVIn, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
  g_pmu->connect_channel(InstSlot, (unsigned short)masterVIn);
  g_pmu->close_local_ground_sense(InstSlot);

  // bias the UCLK lines to loadboard diode
  sba->WriteDutBusRegister(0x0C,1);

  awghsb->SetClock(InstSlot,AWGHSB_CLKSEL_DDS,65.536E6);

  /* Set Marker Active High both channels */
  //awghsb->SetMarker(InstSlot,AWGHSB_CHAN_DUAL,0,1024);
  awghsb->EnableMarker(InstSlot,AWGHSB_CHAN_DUAL);		
  awghsb->Start(InstSlot,AWGHSB_CHAN_1,0,1024,1,false);
  awghsb->Start(InstSlot,AWGHSB_CHAN_2,0,1024,1,false);
  awghsb->EnableMarker(InstSlot,AWGHSB_CHAN_DUAL);
  WaitmSec(4);
  g_pmu->measure(InstSlot, (unsigned short)masterVIp, &resultM);
  sprintf(comment,"MRK set High");
  sprintf(tname,"Ch 1&2 POS Marker");
  passFlag &= tester->DLog(abs(AUTONUM*20), tname, resultM, 3.3, 6.5, U_V, comment, InstSlot, 0);
  awghsb->Stop(InstSlot,AWGHSB_CHAN_DUAL);

  // Clear CH1 marker, keep CH2 marker set, measure swing
  //awghsb->ClearMarker(InstSlot,AWGHSB_CHAN_1,0,1024);
  awghsb->Start(InstSlot,AWGHSB_CHAN_1,0,1024,1,false);
  awghsb->Start(InstSlot,AWGHSB_CHAN_2,0,1024,1,false);
  WaitmSec(4);
  g_pmu->measure(InstSlot, (unsigned short)masterVIp, &result);
  sprintf(comment,"MRK set Low");
  sprintf(tname,"Ch1 POS Marker Swing");
  passFlag &= tester->DLog(abs(AUTONUM*21), tname, result-resultM, low, high, U_V, comment, InstSlot, 1);
  awghsb->Stop(InstSlot,AWGHSB_CHAN_DUAL);

  // Clear ch2 marker, set ch1 marker, measure swing
  //awghsb->SetMarker  (InstSlot, AWGHSB_CHAN_1, 0, 1024);
  //awghsb->ClearMarker(InstSlot, AWGHSB_CHAN_2, 0, 1024);
  awghsb->Start(InstSlot,AWGHSB_CHAN_1,0,1024,1,false);
  awghsb->Start(InstSlot,AWGHSB_CHAN_2,0,1024,1,false);
  WaitmSec(4);
  g_pmu->measure(InstSlot, (unsigned short)masterVIp, &result);
  sprintf(comment,"MRK set Low");
  sprintf(tname,"Ch2 POS Marker Swing");
  passFlag &= tester->DLog(abs(AUTONUM*21), tname, result-resultM, low, high, U_V, comment, InstSlot, 2);
  awghsb->Stop(InstSlot,AWGHSB_CHAN_DUAL);

  /* Now do the NEG side */
  // lower the current requirements for NEG, as analog switches/muxes are
  // in line with this current path.
  iHigh = 5.0E-3;
  g_pmu->force(InstSlot, (unsigned short)masterVIp, iLow, 16, .5, .5, DcvPmu::ForceVoltage);
  g_pmu->force(InstSlot, (unsigned short)masterVIn, 1.0, 16.0, iHigh, .05, DcvPmu::ForceCurrent);

  // clear markers and allow current to flow
  //awghsb->ClearMarker(InstSlot,AWGHSB_CHAN_DUAL,0,1024);
  awghsb->Start(InstSlot,AWGHSB_CHAN_1,0,1024,1,false);
  awghsb->Start(InstSlot,AWGHSB_CHAN_2,0,1024,1,false);
  WaitmSec(4);
  g_pmu->measure(InstSlot, (unsigned short)masterVIn, &resultM);
  sprintf(comment,"All set Low");
  sprintf(tname,"Ch 1&2 NEG Marker");
  passFlag &= tester->DLog(abs(AUTONUM*20), tname, resultM, 3.3, 6.5, U_V, comment, InstSlot, 0);
  awghsb->Stop(InstSlot,AWGHSB_CHAN_DUAL);

  // Set CH1 marker high, keep CH2 low, measure swing
 // awghsb->SetMarker(InstSlot,AWGHSB_CHAN_1, 0, 1024);
  awghsb->Start(InstSlot,AWGHSB_CHAN_1,0,1024,1,false);
  awghsb->Start(InstSlot,AWGHSB_CHAN_2,0,1024,1,false);
  WaitmSec(4);
  g_pmu->measure(InstSlot, (unsigned short)masterVIn, &result);
  sprintf(comment,"MRK set High");
  sprintf(tname,"Ch1 NEG Marker swing");
  passFlag &= tester->DLog(abs(AUTONUM*21), tname, result-resultM, low, high, U_V, comment, InstSlot, 1);
  awghsb->Stop(InstSlot,AWGHSB_CHAN_DUAL);

  // Set CH1 marker low, CH2 high, measure swing
 // awghsb->ClearMarker(InstSlot,AWGHSB_CHAN_1, 0, 1024);
  //awghsb->SetMarker(InstSlot,AWGHSB_CHAN_2, 0, 1024);
  awghsb->Start(InstSlot,AWGHSB_CHAN_1,0,1024,1,false);
  awghsb->Start(InstSlot,AWGHSB_CHAN_2,0,1024,1,false);
  WaitmSec(1);
  g_pmu->measure(InstSlot, (unsigned short)masterVIn, &result);
  sprintf(comment,"MRK set High");
  sprintf(tname,"Ch2 NEG Marker swing");
  passFlag &= tester->DLog(abs(AUTONUM*21), tname, result-resultM, low, high, U_V, comment, InstSlot, 2);
  awghsb->Stop(InstSlot,AWGHSB_CHAN_DUAL);
  //awghsb->ClearMarker(InstSlot,AWGHSB_CHAN_DUAL, 0, 1024);
  awghsb->DisableMarker(InstSlot,AWGHSB_CHAN_DUAL);

  g_pmu->gate_off(InstSlot, (unsigned short)masterVIp);
  g_pmu->gate_off(InstSlot, (unsigned short)masterVIn);

  }	// end commented-out marker bit test
  g_pmu->force(InstSlot, (unsigned short)masterVIDut, 0.0, .01, 0.01, .02, DcvPmu::ForceVoltage);
  g_pmu->force(InstSlot, (unsigned short)masterVIp, 0.0, .01, 0.01, .02, DcvPmu::ForceVoltage);
  g_pmu->force(InstSlot, (unsigned short)masterVIn, 0.0, .01, 0.01, .02, DcvPmu::ForceVoltage);
  g_pmu->force(InstSlot, (unsigned short)masterVIRef, 0.0, .01, 0.01, .02, DcvPmu::ForceVoltage);
  g_pmu->gate_off(InstSlot, (unsigned short)masterVIp);
  g_pmu->gate_off(InstSlot, (unsigned short)masterVIn);
  g_pmu->gate_off(InstSlot, (unsigned short)masterVIRef);
  g_pmu->connect_force(InstSlot, (unsigned short)masterVIp);
  g_pmu->connect_force(InstSlot, (unsigned short)masterVIn);
  g_pmu->connect_force(InstSlot, (unsigned short)masterVIRef);

  if (useChicklet) {
 if (sysTypeName == "PHX"){
      // DISCONNECT WritePort(0xFF);
        setupLbDacVoltage( InstSlot, 0.0);
        PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, 0x3d00FF32); // DISCONNECT (bit0-7)
        PhxXAdapterUtils::PhxWriteReg(ABUS_CSR, masterSDU, seg1, ABUS_CSR_R_BAB1_SAB1_WE | ABUS_CSR_R_BAB2_SAB2_WE |
                                      ABUS_CSR_R_BAB3_SAB3_WE | ABUS_CSR_R_BAB4_SAB4_WE ); // Disconnect ANA BUS from DUT
     
      WaituSec(100); //  Wait(100e-6);
    }
 else
    delete AwgHSBChicklet;
  }
  else {
    LbSupportDspSlotDisable();
  }
  return passFlag ? Pass_result: Fail_result;

} // end UilbAwghsbTest()
