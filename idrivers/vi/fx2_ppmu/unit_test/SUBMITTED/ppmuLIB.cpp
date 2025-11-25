//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestFX1PPMULib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//This unit tests all the functionality of the FX1 PPMU IOs.
//Requires the tester channel in the .uno file matching with the
//tester configuration either in configuration file of the simulator
//or the tester hardware.
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//??? Remove the unnecessary ones
#include <Unison.h>
#include <PinSupport.h>
#include "UnisonDriver.h"
#include "UTLDriverManager.h"
#include <unit_test/LtxUtso.h>
#include "/vobs/idrivers/vi/apps/VI.h"
#include "UTLErrorHandler.hxx"
#include "FX1_tester_specific.hxx" // for register names, e.g. PERLY
#include <UTLDigitalSupport.h> // for evRead()
#include <math.h>
#include "time/MicroSecDelay.h" // for timer used in performance tests

//------------------------------- ----------------------------------------------
// DEFINITIONS/DECLARATIONS
//-----------------------------------------------------------------------------


// things which need to be resolved, either in Unison, the ppmu driver, or this test
static boolean pinConstraintsFixed = true; // use to turn off tests which are failing because pinconstraints are broken
static boolean defaultMeasureSetupClarified = false; 
static boolean connectToABUSOK = false;
static boolean additionalNegativeTests = false;
static boolean gateOffLozFixed = false;
static boolean userValueForVrange = false;
static boolean infiniteSamples = false;
static boolean hsModeCanBeDifferentThanLSMode = true;
static boolean dontUseVImodeVMforDisconnect = false;
static boolean simulatorFixedToAllowFullScaleVClampProgramming = false;
static boolean forceCurrentTenXProblemFixed = true;
static boolean readCurrentRangeGivesHWValue = false;
static boolean lastMeasureVWorking = false;
static boolean simulatorFixedForPPBUGBusyClear = false;

//                                                               _.---------- -------- Force Mode FI MI      (0: ForceV  , 1: ForceI)
//                                                              /   _.---------------- Measure Mode MI or MV (0: MeasureI, 1: MeasureV)
//                                                              | /   _.-------------- MSB - FI and MI current range
//                                                              | |  / _ .------------ 2SB - FI and MI current range
//                                                              | |  |/  _.----------- LSB - FI and MI current range
//                                                              | |  ||/   _.--------- Clamp Enable          (0: disabled, 1: enabled)
//                                                              | |  |||  /  _.------- Force Tri-State       (0: ppmu Off, 1: ppmu ON)
//                                                              | |  |||  | /     _.-- Disable Go, NoGo 
//                                                              | |  |||  | |    /
//                                                              | |  |||  | |    |
//                                                             .... ,,,, .... ,,,,               
int ppmucr_FI_MI_25mA_VclampOFF_ppmuONN_GoNogoONN = 0x4510; // 0100 0101 0001 0000
int ppmucr_FI_MV_25mA_VclampOFF_ppmuONN_GoNogoONN = 0x5510; // 0101 0101 0001 0000
int ppmucr_FV_MI_25mA_VclampOFF_ppmuONN_GoNogoONN = 0x0510; // 0000 0101 0001 0000
int ppmucr_FV_MV_25mA_VclampOFF_ppmuONN_GoNogoONN = 0x1510; // 0001 0101 0001 0000
int ppmucr_FV_MI_25mA_VclampOFF_ppmuOFF_GoNogoONN = 0x0500; // 0000 0101 0000 0000
int ppmucr_FV_MI_25mA_VclampONN_ppmuOFF_GoNogoONN = 0x0540; // 0000 0101 0100 0000
int ppmucr_FV_MI_25mA_VclampONN_ppmuONN_GoNogoONN = 0x0550; // 0000 0101 0101 0000 connect VI_MODE_LOCAL coming from initialize
int ppmucr_FV_MV_25mA_VclampONN_ppmuOFF_GoNogoONN = 0x1540; // 0001 0101 0100 0000 voltmeter mode
int ppmucr_FI_MI_02uA_VclampOFF_ppmuONN_GoNogoONN = 0x4010; // 0100 0000 0001 0000
int ppmucr_FI_MV_02uA_VclampOFF_ppmuONN_GoNogoONN = 0x5010; // 0101 0000 0001 0000
int ppmucr_FI_MV_02uA_VclampONN_ppmuONN_GoNogoONN = 0x5050; // 0101 0000 0101 0000
int ppmucr_FI_MV_20uA_VclampOFF_ppmuONN_GoNogoONN = 0x5210; // 0101 0010 0001 0000
int ppmucr_FI_MV200uA_VclampOFF_ppmuONN_GoNogoONN = 0x5310; // 0101 0011 0001 0000
int ppmucr_FI_MV_02mA_VclampOFF_ppmuONN_GoNogoONN = 0x5410; // 0101 0100 0001 0000
int ppmucr_FV_MI_02uA_VclampOFF_ppmuONN_GoNogoONN = 0x0010; // 0000 0000 0001 0000
int ppmucr_FV_MV_02uA_VclampOFF_ppmuONN_GoNogoONN = 0x1010; // 0001 0000 0001 0000
//                                         .... ,,,, .... ,,,, .... ,,,, .... ,,,,
int ppmucr_CARE_BITS       =  ~0x3000C; // 1111 1111 1111 1100 1111 1111 1111 0011
//Old!!!: All GoNogoOnn may need to be changed to GoNogoOFF

int ppmucr_reset_state = ppmucr_FV_MI_25mA_VclampONN_ppmuOFF_GoNogoONN;
//if (dontUseVImodeVMforDisconnect)
//ppmucr_reset_state = ppmucr_FV_MI_25mA_VclampOFF_ppmuONN_GoNogoONN;
//else
//ppmucr_reset_state = ppmucr_FV_MI_25mA_VclampOFF_ppmuOFF_GoNogoONN;

 

//                                                                       _.--------- Connect PPMU relay
//                                                                      /  __.------ Connect BUS (CAL) relay
//                                                                      | /   _.---- Connect measure relay
//                                                                      | |  /  _.-- Connect PE (DCL) relay 
//                                                                      | |  | /
//                                                                      | |  | |
//                                                                     .... ,,,,               
int perly_PPMUopen_BUSopen_MEASopen_PEopen       =   0x00; //          0000 0000
int perly_PPMUopen_BUSopen_MEASopen_PEclsd       =   0x01; //          0000 0001
int perly_PPMUclsd_BUSopen_MEASclsd_PEopen       =   0x44; //          0100 0100
int perly_PPMUclsd_BUSopen_MEASclsd_PEclsd       =   0x45; //          0100 0101
int perly_CARE_BITS    =  0x810000FF; // 1000 0001 0000 0000 0000 0000 1111 1111
int dcl_active =  0x01000000;
int ppmu_active = 0x00000004;

int cball_CARE_BITS = 0x1;

static double MAX_V =  13.0; // fx2 vforce max
static double MIN_V = -2.0; // fx2 vforce min
static double OVERALL_MAX_V = 13.25; // fx2 vclamp can go to 13.25
static double OVERALL_MIN_V = -2.25; // fx2 vclamp can go to -2.25
static double MAX_I = 25.0e-3;
static double MIN_I = -25.0e-3;

#define VOLTAGE_EPSILON 0.033 // uncalibrated - 
#define CURRENT_EPSILON 0.5 // uncalibrated -

#define TRACE_MODE 0

//#define	ONLY_RUN_ON_SIM
//#define	SHOW_SETTING  1 //!!!
//#define	SHOW_RESULT   1 //!!!
//#define	SHOW_DIFF     1 //!!!

namespace {

    UTL_DRIVER_MANAGER *dvrMgr;
    PinM Fx1Pin;                   // Change to PinMl
    PinML Fx1Pins2;
    PinML Fx1Pins4;
    PinML Fx1Pins8;
    PinML RefFx1Pins8;
}

//void setInstrument(const char* name) {
//  cout << name << endl;
//}
static void setInstrument() {
  ;
}

static void dumpreg(PinML pins) {
  IntM1D intReadData(pins.GetNumPins());
  FloatM1D floatReadData(pins.GetNumPins());
  
  evRead(PERLY, pins, intReadData);
  cout << hex << "  PERLY : " << intReadData << endl;
  
  evRead(PPMUCR, pins, intReadData);
  cout << hex << "  PPMUCR: " << intReadData << endl;
  
  evRead(PEPMEM, pins, intReadData);
  cout << hex << "  PEPMEM: " << intReadData << endl;
  evRead(PEPMEM, pins, floatReadData);
  cout << "PEPMEM : " << floatReadData << endl ;

  evRead(PEMINH, pins, intReadData);
  cout << hex << "  PEMINH: " << intReadData << endl;

  evRead(PPBUG, pins, intReadData);
  cout << hex << "  PPBUG : " << intReadData << endl;
  
  evRead(PPAV, pins, intReadData);
  cout << hex << "  PPAV  : " << intReadData << endl;
  
  evRead(CBALL, pins, intReadData);
  cout << hex << "  CBALL : " << intReadData << endl;

  evRead(PEPPMUFI, pins, floatReadData);
  cout << "  PEPPMUFI : " << floatReadData << endl;
  
  evRead(PEPPMUFV, pins, floatReadData);
  cout << "  PEPPMUFV : " << floatReadData << endl;

  evRead(PEPPCH, pins, floatReadData);
  cout << "  PEPPCH   : " << floatReadData << endl;

  evRead(PEPPCL, pins, floatReadData);
  cout << "  PEPPCL   : " << floatReadData << endl;

  evRead(DCLCR, pins, intReadData);
  cout << "  DCLCR: " << intReadData << endl;
}
  
bool checkreg( bool dump, PinML pins, int perly, int ppmucr, float pepmem, int peminh, int ppbug, int ppav, int cball, float peppmufv, float peppmufi, float peppch, float peppcl)
{
  bool passing = true;
  if ( dump )
	dumpreg( pins );
  
  UTL_TIME tmpTime;
  tmpTime.QueueDelay("should not need this", 0.001);
  tmpTime.Wait("should not need this");

  if (perly != 0xBADFFFFF) {
	IntM1D expect(pins.GetNumPins(), perly);
	IntM1D actual(pins.GetNumPins());
	evRead(PERLY, pins, actual);
	if ( (expect & perly_CARE_BITS) != (actual & perly_CARE_BITS) ) {
	  cout << " PERLY:" << hex << perly ;
	  passing = false;
	}
  }
  
  if (ppmucr != 0xBADFFFFF) {
	IntM1D expect(pins.GetNumPins(), ppmucr & ppmucr_CARE_BITS);
	IntM1D actual(pins.GetNumPins());
	evRead(PPMUCR, pins, actual);
	if ( (expect & ppmucr_CARE_BITS) != (actual & ppmucr_CARE_BITS) ) {
	  cout << " PPMUCR:" << hex << ppmucr ;
	  passing = false;
	}
  }
  if (pepmem < 999) {
	float tolerance = abs(pepmem) * 0.2;
	FloatM1D expectLoLim(pins.GetNumPins(), pepmem - tolerance);
	FloatM1D expectHiLim(pins.GetNumPins(), pepmem + tolerance);
	FloatM1D actual(pins.GetNumPins());
	evRead(PEPMEM, pins, actual);
	if ((actual < expectLoLim) || (actual > expectHiLim)){
	  cout << " PEPMEM:" << pepmem ;
	  passing = false;
	}
  }
  if (peminh != 0xBADFFFFF) {
	IntM1D expect(pins.GetNumPins(), peminh);
	IntM1D actual(pins.GetNumPins());
	evRead(PEMINH, pins, actual);
	if (expect != actual){
	  cout << " PEMINH:" << hex << peminh ;
	  passing = false;
	}
  }
  if (ppbug != 0xBADFFFFF) {
	IntM1D expect(pins.GetNumPins(), ppbug);
	IntM1D actual(pins.GetNumPins());
	evRead(PPBUG, pins, actual);
	if (expect != actual){
	  cout << " PPBUG:" << hex << ppbug ;
	  passing = false;
	}
  }
  if (ppav != 0xBADFFFFF) {
	IntM1D expect(pins.GetNumPins(), ppav);
	IntM1D actual(pins.GetNumPins());
	evRead(PPAV, pins, actual);
	if (expect != actual){
	  cout << " PPAV:" << hex << ppav ;
	  passing = false;
	}
  }
  if (cball != 0xBADFFFFF) {
	IntM1D expect(pins.GetNumPins(), cball);
	IntM1D actual(pins.GetNumPins());
	evRead(CBALL, pins, actual);
	if ( (expect & cball_CARE_BITS) != (actual & cball_CARE_BITS) ) {
	  cout << " CBALL:" << hex << cball ;
	  passing = false;
	}
  }
  if (peppmufv < 999){
	FloatM1D expectLoLim(pins.GetNumPins(), peppmufv - 0.01);
	FloatM1D expectHiLim(pins.GetNumPins(), peppmufv + 0.01);
	FloatM1D actual(pins.GetNumPins());
	evRead(PEPPMUFV, pins, actual);
	if ((actual < expectLoLim) || (actual > expectHiLim)){
	  cout << " PEPPMUFV:" << peppmufv  ;
	  passing = false;
	}
  }
  if (peppmufi < 999){
	FloatM1D expectLoLim(pins.GetNumPins(), peppmufi - 0.00001);
	FloatM1D expectHiLim(pins.GetNumPins(), peppmufi + 0.00001);
	FloatM1D actual(pins.GetNumPins());
	evRead(PEPPMUFI, pins, actual);
	if ((actual < expectLoLim) || (actual > expectHiLim)){
	  cout << " PEPPMUFI:" << peppmufi  ;
	  passing = false;
	}
  }
  if (peppch < 999){
	FloatM1D expectLoLim(pins.GetNumPins(), peppch - 0.01);
	FloatM1D expectHiLim(pins.GetNumPins(), peppch + 0.01);
	FloatM1D actual(pins.GetNumPins());
	evRead(PEPPCH, pins, actual);
	if ((actual < expectLoLim) || (actual > expectHiLim)){
	  cout << " PEPPCH:"<< peppch ;
	  passing = false;
	}
  }
  if (peppcl < 999){
	FloatM1D expectLoLim(pins.GetNumPins(), peppcl - 0.01);
	FloatM1D expectHiLim(pins.GetNumPins(), peppcl + 0.01);
	FloatM1D actual(pins.GetNumPins());
	evRead(PEPPCL, pins, actual);
	if ((actual < expectLoLim) || (actual > expectHiLim)){
	  cout << " PEPPCL " << peppcl  ;
	  passing = false;
	}
  }
  if ( !passing ) {
	cout << " FAILING!" << endl;
	dumpreg(pins);
  }
  return passing;
}
  
struct PPMU_SPECIFICATIONS {
  double maxV;
  double minV;
  double maxI;
  double minI;
};

static bool testingFX1 = false;
static bool testingFX2 = false;
static bool fxhvAvailable = false;
static bool dpinAvailable = false;
static bool onHardware = false;
static bool onSimulate = true;

static PPMU_SPECIFICATIONS ppmuSpecs;
//
//-----------------------------------------------------------------------------
// Support
//-----------------------------------------------------------------------------
//
bool UsingTester() {
  UTL_DRIVER *pFx1Ppmu = NULL;
  UTL_DRIVER *pFx2Ppmu = NULL;
  UTL_PROPERTY_MANAGER *pPM = NULL;
  bool isTester;
  //printf("	Entering UsingTester()\n");
  dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  if (dvrMgr != NULL) {
	isTester = ! dvrMgr->isSimulator();
	if (isTester) {
	  onHardware = true;
	  onSimulate = false;
	}
	pFx1Ppmu = dvrMgr->GetDriver("fx1_ppmu");
	pFx2Ppmu = dvrMgr->GetDriver("fx2_ppmu");
	if (pFx1Ppmu != NULL) {
	  testingFX1 = true;
	  printf("     Found fx1_ppmu property manager\n");	  
	  pPM = pFx1Ppmu->GetPropertyManager();
	  if (pPM != NULL) {
		//printf("    no tester, using sim\n");
		//isTester = !pPM->GetSimulation();
	  }
	  //else
		//printf("    found tester, using HW\n");
		
	}
	//else
	  //printf("     Could not find fx1_ppmu property manager\n");
	
	if (pFx2Ppmu != NULL) {
	  testingFX2 = true;
	  printf("     Found fx2_ppmu property manager\n");
	  pPM = pFx2Ppmu->GetPropertyManager();
	  if (pPM != NULL) {
		//printf("    no tester, using sim\n");
		//isTester = !pPM->GetSimulation();
	  }
	  //else
		//printf("    found tester, using HW\n");
	}
	//else
	  //printf("     Could not find fx2_ppmu driver\n");
  }
  //else
	//printf("     Could not find driver manager\n");
  
  return isTester;
}

//
//-----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------
//

TEST( ValidPins ) // SHN-refactor add the pins to the instrument specific struct
{
	dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager(); //
    if (UsingTester())
        printf ("\n--- Using tester ---\n");
	else
	    printf ("\n--- Simulating tester ---\n");

    Fx1Pin   = "PinFx1Ppmu1";
    Fx1Pins2 = "TwoFx1Pins";
    Fx1Pins4 = "FourFx1Pins";
    Fx1Pins8 = "EightFx1Pins";
    RefFx1Pins8 = "RefEightFx1Pins";

	/*
	utl_IPinML pins(Fx1Pins8);
	PinMLIter pi;
	PinM psr;
	int hwType;
	for (pi = Fx1Pins8.Begin(); !pi.End(); pi++) {
	  psr = *pi;
	  hwType = psr.GetHardwareType();
	  }
	*/
	// iterate through pins and find the board types for each pin
	// make Fx1pinx PinMLs
	// make Fx2pinx PinMLs
	// when testing, use pins, and assign which ever type to pins before use
	// when the assignment is done, also switch the ppmuSpecifications from Fx1 to Fx2
	
    CHECK( Fx1Pin.Valid() );
	CHECK( Fx1Pins2.Valid() );
	CHECK( Fx1Pins4.Valid() );
	CHECK( Fx1Pins8.Valid() );
	CHECK( RefFx1Pins8.Valid() );

	if ( !testingFX2 ) {
	  MAX_V = 7;
	  MIN_V = -2;
	  OVERALL_MAX_V = 7;
	  OVERALL_MIN_V = -2;
	}
	printf( "--- Using %d sites ---\n\n", ActiveSites.GetNumSites() );

}

TEST( ConstraintsGetML )
{
#ifdef	ONLY_RUN_ON_SIM
	if ( UsingTester() ) //	make this a simulator only test
	{
		return;
	}
#endif
	//if ( testingFX1 )
	//  {
	//	return; // need to convert this to run both FX1 and FX2
	//  }
	printf ("\n--- ConstraintsGetML ---\n\n");

	CHECK( Fx1Pins4.Valid() );

	FloatS1D minFloat, maxFloat;
	UnsignedS1D minUnsigned, maxUnsigned;
	UnsignedS1D minInt, maxInt;

	DEBUG.Breakpoint("Before ConstraintsCheck","Before ConstraintsCheck");
	VI.GetConstraints ( Fx1Pins4, VI_CONSTR_VFORCE, maxFloat, minFloat);
	CHECK_CLOSE ( OVERALL_MAX_V, maxFloat, 1.0e-6 );
	CHECK_CLOSE ( OVERALL_MIN_V, minFloat, 1.0e-6 );

	VI.GetConstraints ( Fx1Pins4, VI_CONSTR_IFORCE, maxFloat, minFloat);
	CHECK_CLOSE ( MAX_I, maxFloat, 1.0e-6 );
	CHECK_CLOSE ( MIN_I, minFloat, 1.0e-6 );

	VI.GetConstraints ( Fx1Pins4, VI_CONSTR_VCLAMP_MAX, maxFloat, minFloat);
	CHECK_CLOSE ( OVERALL_MAX_V, maxFloat, 1.0e-6 );
	CHECK_CLOSE ( OVERALL_MIN_V, minFloat, 1.0e-6 );

	VI.GetConstraints ( Fx1Pins4, VI_CONSTR_VCLAMP_MIN, maxFloat, minFloat);
	CHECK_CLOSE ( OVERALL_MAX_V, maxFloat, 1.0e-6 );
	CHECK_CLOSE ( OVERALL_MIN_V, minFloat, 1.0e-6 );

	VI.GetConstraints ( Fx1Pins4, VI_CONSTR_ICLAMP_MAX, maxFloat, minFloat);
	CHECK_CLOSE ( MAX_I, maxFloat, 1.0e-6 );
	CHECK_CLOSE ( MIN_I, minFloat, 1.0e-6 );

	VI.GetConstraints ( Fx1Pins4, VI_CONSTR_ICLAMP_MIN, maxFloat, minFloat);
	CHECK_CLOSE ( MAX_I, maxFloat, 1.0e-6 );
	CHECK_CLOSE ( MIN_I, minFloat, 1.0e-6 );

}

// Test the default values
TEST(Defaults)
{
  bool dumpRegisterValues = false;
  int perly=0, ppmucr=ppmucr_reset_state, peminh=0, ppbug=0, ppav=0, cball=0;
  float peppmufv=0, peppmufi=0, peppch=0, peppcl=0, pepmem=9999;

  if (onSimulate){ // set these register to initial values, so this test behaves the same every time it is run in sim.
	evWrite(PPBUG, Fx1Pins2, IntS(0x2));
	evWrite(PEMINH, Fx1Pins2, IntS(0x10000));
	evWrite(PERLY, Fx1Pins2, IntS(0xAA));
	evWrite(CBALL, Fx1Pins2, IntS(0xA));
	
	IntM1D actual(Fx1Pins2.GetNumPins());
	evRead(CBALL, Fx1Pins2, actual);
	cout << hex << "CBALL = " << actual << endl;
	
	evWrite(PPBUG, Fx1Pins4, IntS(0x2));
	evWrite(PEMINH, Fx1Pins4, IntS(0x10000));
	evWrite(PERLY, Fx1Pins4, IntS(0xAA));
	evWrite(CBALL, Fx1Pins4, IntS(0xA));
	
	evWrite(PPBUG, Fx1Pins8, IntS(0x2));
	evWrite(PEMINH, Fx1Pins8, IntS(0x10000));
	evWrite(PERLY, Fx1Pins8, IntS(0xAA));
	evWrite(CBALL, Fx1Pins8, IntS(0xA));
	
	evWrite(PPBUG, RefFx1Pins8, IntS(0x2));
	evWrite(PEMINH, RefFx1Pins8, IntS(0x10000));
	evWrite(PERLY, RefFx1Pins8, IntS(0xAA));
	evWrite(CBALL, RefFx1Pins8, IntS(0xA));
  }
  //if ( testingFX1 )
  //	  {
  //		return; // need to convert this to run both FX1 and FX2
  //	  }
  printf ("\n--- Defaults ---\n\n");
  
  VI.Initialize ( Fx1Pins8 );
  if ( (testingFX1 || testingFX2) && (onSimulate) ) { ppbug = 0x000000; }
  if ( (testingFX1 || testingFX2) && (onHardware) ) { ppbug = 0x542000; }
  
  if (testingFX1) { peppch = 7.5; peppcl = -2.5; }
  if (testingFX2) { peppch = 14; peppcl = -2.5; }
  if ( !simulatorFixedToAllowFullScaleVClampProgramming ) {
	if ( (testingFX2 || testingFX1) && ( onSimulate )) { peppch = 9999; peppcl = 9999; }
  }
  
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

	PinML pins = Fx1Pins2; // SHN-refactor switch to ppmuPins2

	// loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
	for (int cnt = 0; cnt < 2; ++cnt)
	{
	// Config
		CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );
		//cout << VI.GetConfigV( pins ) << endl;
		//cout << VI.GetConfigI( pins ) << endl;
		
		CHECK_CLOSE( MAX_V, VI.GetConfigV( pins ), 1e-10 );
		CHECK_CLOSE( MAX_I, VI.GetConfigI( pins ), 1e-9 ); // changed this to within 1e-9.  Not sure of the lsbs and why it fails at 1e-10

	// Connect
		CHECK_EQUAL( VI_DISCONNECTED, VI.GetConnectPath( pins ) );
		//CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectMode( pins ) );
		CHECK_EQUAL( VI_MODE_VM, VI.GetConnectMode( pins ) ); // changed the default state for x-series to VI_MODE_VM so we can use this user mode to control EVr_PPMU_ENABLE
		CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectDZMode( pins ) );
		CHECK_EQUAL( VI_SWITCH_AUTO, VI.GetSwitchMode( pins ) );
		CHECK_EQUAL( VI_GATE_ON, VI.GetGateState( pins ) );

	// Clamp / Force
		CHECK_CLOSE( MAX_I, VI.GetClampImax( pins ), 1e-9 );
		CHECK_CLOSE( MIN_I, VI.GetClampImin( pins ), 1e-9 );
		CHECK_CLOSE( OVERALL_MAX_V, VI.GetClampVmax( pins ), 1e-10 );
		CHECK_CLOSE( OVERALL_MIN_V, VI.GetClampVmin( pins ), 1e-10 );
		CHECK_EQUAL( VI_FORCE_V, VI.GetForceType( pins ) );
		CHECK_CLOSE( 0.0, VI.GetForceV( pins ), 1e-10 );
		CHECK_CLOSE( MAX_V, VI.GetForceVRange( pins ), 1e-10 );
		CHECK_CLOSE( 0.0, VI.GetForceI( pins ), 1e-10 );
		CHECK_CLOSE( MAX_I, VI.GetForceIRange( pins ), 1e-9 );

		// Measure
		
		CHECK_CLOSE( 2e33, VI.GetInvalidMeasureValue( pins ), 1e-10 );
		CHECK_CLOSE( MAX_V, VI.GetMeasureVRange( pins ), 1e-10 );
		CHECK_CLOSE( MAX_I, VI.GetMeasureIRange( pins ), 1e-9 );
		CHECK_EQUAL( 1, VI.GetMeasureSamples( pins ) );
		CHECK_CLOSE( 0.0, VI.GetMeasureDelay( pins ), 1e-10 );
		CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pins ) );
		CHECK_CLOSE( 0.0, VI.GetMeasureFilterFrequency( pins ), 1e-10 ); //??? not in SPec
		if ( defaultMeasureSetupClarified ) {
		  CHECK_EQUAL( VI_MEASURE_UNDEFINED, VI.GetMeasureType(pins) ); //??? not in spec
		  CHECK_EQUAL( MEASURE_PARALLEL, VI.GetMeasureMethod() );//??? not in spec
		}
		CHECK_EQUAL( VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins) );
		
	// Misc
	    CHECK_EQUAL( 1.0, VI.GetTimeout() );
	    CHECK_EQUAL( VI_ALARM_NONE, VI.ReadAlarms( pins ) );
	    CHECK_EQUAL( 1.0, VI.ReadDutyCycleCredit( pins ) );
	    CHECK_EQUAL( MAX_V, VI.GetRailVmax( pins ) );
	    CHECK_EQUAL( MIN_V, VI.GetRailVmin( pins ) );
	    CHECK_EQUAL( VI_ACCURACY_HIGH, VI.GetAccuracy( pins ) );


		// test again after sot
		if (testingFX1)
		  dvrMgr->GetDriver("fx1_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START); // SHN-refactor add driver name to struct
		if (testingFX2)
		  dvrMgr->GetDriver("fx2_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START); // SHN-refactor add driver name to struct
		  
	}

  // no need to test using single pin to test get default values
  // test using single pin performed when testing get apis
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  // run on simulator only
	if ( UsingTester() ) //	make this a simulator only test
	{
		return;
	}
  //if ( testingFX1 )
  //  {
  //	return; // need to convert this to run both FX1 and FX2
  //  }

	printf ("\n--- NoOp ---\n\n");
	// run both on simulator amd tester

	// test using pinlist
	PinML pins = Fx1Pins2; // SHN-refactor change to ppmuPins2

// Config
	VI.SetConfig( pins, 0.0, 0.0, VI_CONFIG_PULSED );
	CHECK_EQUAL( MAX_V, VI.GetConfigV( pins ) );  // SHN-refactor change all MAX_V to specs.maxV
	CHECK_CLOSE( MAX_I, VI.GetConfigI( pins ), 1e-9 );
	CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );

	VI.SetConfig ( pins, 3.0, 0.01, VI_CONFIG_PULSED );
	CHECK_EQUAL( MAX_V, VI.GetConfigV( pins ) );
	CHECK_CLOSE( MAX_I, VI.GetConfigI( pins ), 1e-9);
	CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );

	VI.SetConfigIndependent( pins );
	CHECK_EQUAL( MAX_V, VI.GetConfigV( pins ) );
	CHECK_CLOSE( MAX_I, VI.GetConfigI( pins ), 1e-9 );
	CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );

// Connect
	VI.ConnectDZ( pins, VI_MODE_REMOTE );
	CHECK_EQUAL( VI_DISCONNECTED, VI.GetConnectPath( pins ) );
	CHECK_EQUAL( VI_MODE_VM, VI.GetConnectMode( pins ) );
	CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectDZMode( pins ) );
	VI.Disconnect( pins);

	VI.SetSwitchMode( pins, VI_SWITCH_HOT );
	CHECK_EQUAL( VI_SWITCH_AUTO, VI.GetSwitchMode( pins ) );

	CHECK_EQUAL( VI_GATE_ON, VI.GetGateState( pins ) );
	VI.Gate( pins, VI_GATE_OFF_LOZ );
	CHECK_EQUAL( VI_GATE_ON, VI.GetGateState( pins ) );

	  // Clamps
    VI.SetClampsI( pins, 0.01 );
    CHECK_CLOSE( MAX_I, VI.GetClampImax( pins ), 1e-9 );
    CHECK_CLOSE( MIN_I, VI.GetClampImin( pins ), 1e-9 );

// Measure
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_SERIAL ) );
	CHECK_EQUAL( MEASURE_SERIAL, VI.GetMeasureMethod() );
	VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL ) );
	CHECK_EQUAL( MEASURE_PARALLEL, VI.GetMeasureMethod() );
	VI.SetMeasureDelay( pins, 1.0);
    CHECK_CLOSE( 0.0, VI.GetMeasureDelay( pins ), 1e-9 );
	VI.SetMeasureFilter( pins, VI_FILTER_LOW_PASS, 1.0);
    CHECK_CLOSE( 0.0, VI.GetMeasureDelay( pins ), 1e-9 );
	CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pins ) );
    CHECK_CLOSE( 0.0, VI.GetMeasureFilterFrequency( pins ), 1e-9 );
	VI.ClearMeasurements( pins );

// Compensation
	VI.SetDefaultBandwidth( pins );

// Miscellaneous
	VI.WaitForCharge( pins );
	VI.SetRailsV( pins, MAX_V, MIN_V );
	VI.SetRailsV( pins, MAX_V, MIN_V, VI_RAILS_POSITIVE );
	VI.SetRailsV( pins, MAX_V, MIN_V, VI_RAILS_NEGATIVE );
	VI.SetRailsV( pins, MAX_V, MIN_V, VI_RAILS_BALANCED );
	VI.SetAccuracy( pins, VI_ACCURACY_LOW );
	CHECK_EQUAL( VI_ACCURACY_HIGH, VI.GetAccuracy( pins ) );
}

/* deal with these later
TEST(NegativeTests)
{
	// run on simulator only
//	if (!isSim())
//		return;

	printf ("\n--- NegativeTests ---\n\n");

	PinML pins = Fx1Pins2;

// Config - none

// Connect
	enum { VIConnectModeSize = 2, VIGateModeSize = 3, VIMeasTrigTypeSize = 2, VITrigTypeSize = 3 };

	VI_CONNECT_MODE modes[ VIConnectModeSize ] = { 	VI_MODE_REMOTE_HIZ,
													VI_MODE_THROUGH };
	VI.Connect( pins, VI_LOOPBACK, VI_MODE_LOCAL);
	for ( int mdx = 0; mdx < VIConnectModeSize; ++mdx )
		VI.Connect( pins, VI_TO_DUT, modes[ mdx ] );
	VI.ConnectMS( pins );
	VI.GetMSState( pins );
	VI.DisconnectMS( pins );
	VI.Gate( pins, VI_GATE_OFF_HIZ );

	VI_GATE_MODE gateModes[ VIGateModeSize ] = {	VI_GATE_NO_AUTO_OFF,
													VI_GATE_AUTO_OFF,
													VI_GATE_TRIGGERED};
	for ( int gdx = 0; gdx < VIGateModeSize; ++gdx )
		VI.SetGateMode( pins, gateModes[ gdx ] );
	VI.GetGateMode( pins );
	VI.SetGateTime( pins, 1.0);
	VI.GetGateTime( pins );

	VI_TRIGGER_TYPE trigTypes[VITrigTypeSize] = {	VI_TRIGGER_START,
													VI_TRIGGER_STEP,
													VI_TRIGGER_GATE };
	for ( int tdx = 0; tdx < VIMeasTrigTypeSize; ++tdx )
	{
		VI.ConnectMeasureTrigger( pins, trigTypes[ tdx ], "syncRef1");
		VI.GetMeasureTriggerConnectState( pins, trigTypes[ tdx ] );
		VI.GetMeasureTriggerSyncRef( pins, trigTypes[ tdx ] );
	}
	for ( int tdx = 0; tdx < VITrigTypeSize; ++tdx )
	{
		VI.ConnectSourceTrigger( pins, trigTypes[ tdx ], "syncRef1");
		VI.GetSourceTriggerConnectState( pins, trigTypes[ tdx ] );
		VI.GetSourceTriggerSyncRef( pins, trigTypes[ tdx ] );
	}

// Clamps - none

// Force - none

// Measure
	FloatM1D utlVoidM1D( pins.GetNumPins());
	utlVoidM1D = UTL_VOID;
	FloatM2D utlVoidM2D( pins.GetNumPins() );
	utlVoidM2D = UTL_VOID;

	VI.MeasureVSamples( pins, utlVoidM2D, 1.0 );
	VI.MeasureVdiffAverage( pins, pins, utlVoidM1D, 1.0 );
	VI.MeasureVdiffSamples( pins, pins, utlVoidM2D, 1.0 );
	VI.MeasureISamples( pins, utlVoidM2D, 1.0 );

	enum { VIMeasTypeSize = 5 };

	VI_MEASURE_TYPE measTypes[ VIMeasTypeSize ] = { VI_MEASURE_RAIL_MAX,
													VI_MEASURE_RAIL_MIN,
													VI_MEASURE_MS_HS,
													VI_MEASURE_MS_LS,
													VI_MEASURE_VCHARGE };
	VI.StartMeasure( pins, VI_MEASURE_V, VI_MEASURE_SAMPLES );
	for ( int mdx = 0; mdx < VIMeasTypeSize; ++mdx )
		VI.StartMeasure( pins, measTypes[ mdx ], VI_MEASURE_AVERAGE );
	VI.StartMeasureDiff( pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 7.0, 4, 1.0 );
	VI.StartMeasureDiff( pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, 7.0, 4, 1.0 );
	VI.GetMeasureRefPins();
	VI.ReadMeasureSamples( pins, utlVoidM2D, 1.0 );

// Ripple
	enum { VIRipPathSize = 5, VIRipModeSize = 2 };
	VI_RIPPLE_CONNECT_PATH ripPath[ VIRipPathSize ] = { VI_RIPPLE_TO_DUT,
														VI_RIPPLE_TO_DUT_DIFF,
														VI_RIPPLE_TO_ABUS,
														VI_RIPPLE_TO_ABUS_DIFF,
														VI_RIPPLE_SOURCE };
	VI_RIPPLE_MODE ripMode[ VIRipModeSize ] = {	VI_RIPPLE_NONINVERTED, VI_RIPPLE_INVERTED };
	for( int pdx = 0; pdx < VIRipPathSize; pdx ++ )
		for( int mdx = 0; mdx < VIRipModeSize; mdx ++ )
		{
			VI.ConnectRipple( pins, ripPath[ pdx ], ripMode[ mdx ] );
			VI.GetRippleConnectPath( pins );
			VI.GetRippleMode( pins );
			VI.DisconnectRipple( pins );
		}
	VI.SetRippleGain( pins, utlVoidM1D );
	VI.GetRippleGain( pins );

// Waveform
	enum { VIForceTypeSize = 2 };
	VI_FORCE_TYPE forceType[ VIForceTypeSize ] = { VI_FORCE_V, VI_FORCE_I };
	for( int fdx = 0; fdx < VIForceTypeSize; fdx ++ )
	{
		VI.DefineWaveform( "WaveForm", pins, forceType[ fdx ] );
		VI.DefineSineWaveform( "SineWaveform", pins, 1.3 V, 1.4 V, 1 kHz, 0.15, 16, forceType[ fdx ] );
	    VI.DefineRampWaveform ( "RampWaveform", pins, 0 V, 3.4 V, 100, forceType[ fdx ] );
	    VI.DefineTriangleWaveform ( "TriangleWaveform", pins, 0 V, 3.2 V, 100, forceType[ fdx ] );
	}
    VI.GetWaveformType( "WaveForm" );
    VI.GetWaveformForceType( "WaveForm" );
    VI.GetWaveformSamples( "WaveForm" );
    VI.SetWaveformSampleRate( "WaveForm", 10000.0);
    VI.GetWaveformSampleRate( "WaveForm", pins );
    VI.SetWaveformRange( "WaveForm", 0.01 );
    VI.GetWaveformRange( "WaveForm", pins );
    VI.SetWaveformLoopCount( "WaveForm", 10 );
    VI.GetWaveformLoopCount( "WaveForm" );
    VI.GetSineWaveformAmplitude( "SineWaveform" );
    VI.GetSineWaveformOffset( "SineWaveform" );
    VI.GetSineWaveformPhase( "SineWaveform" );
    VI.GetSineWaveformFrequency( "SineWaveform" );
    VI.GetRampWaveformStartLevel( "RampWaveform" );
    VI.GetRampWaveformStopLevel( "RampWaveform" );
    VI.GetTriangleWaveformStartLevel( "TriangleWaveform" );
    VI.GetTriangleWaveformPeakLevel( "TriangleWaveform" );
    VI.LoadWaveform( "WaveForm", utlVoidM1D );
    VI.StartWaveform( "WaveForm", pins, 1, 15 );
    VI.StopWaveform( pins );
	PinM pin("pin10");
    VI.GetWaveformNames( pin );
    VI.DeleteWaveform( "WaveForm" );
    VI.DeleteAllWaveforms();

// Compensation
	enum { VICompTypeSize = 3 };
	VI_COMPENSATION_TYPE compType[ VICompTypeSize ] = { 	VI_COMP_MIN_RISE_TIME,
															VI_COMP_MIN_SETTLING_TIME,
															VI_COMP_MIN_OVERSHOOT };
	for( int cdx = 0; cdx < VICompTypeSize; cdx ++ )
	{
		VI.SetBandwidthV( pins, compType[ cdx ], 0.1 );
		VI.GetCompensationVType( pins );
	}
	VI.GetCompensationVCload( pins );
	VI.SetBandwidth( pins, utlVoidM1D );
	VI.GetBandwidth( pins );
	VI.SetAmmeterCompensation( pins, true );
	VI.SetAmmeterCompensation( pins, false );
	VI.GetAmmeterCompensationState( pins );
	VI.SetBandwidthFactors( pins, utlVoidM1D, utlVoidM1D, utlVoidM1D );
	VI.GetBandwidthFactors( pins, utlVoidM1D, utlVoidM1D, utlVoidM1D );

// Miscellaneous
	VI.EnableAutomaticRails( pins );
	VI.SetSource( pins, VI_SOURCE_VIS );
	VI.SetSource( pins, VI_SOURCE_PAS );
	VI.GetSource( pins );
}
*/

TEST( MiscellaneousGetML )
{
#ifdef	ONLY_RUN_ON_SIM
	if ( UsingTester() ) //	make this a simulator only test
	{
		return;
	}
#endif

	printf ("\n--- MiscellaneousGetML ---\n\n");

	VI.Initialize ( Fx1Pin );
	VI.Initialize ( Fx1Pins2 );
	VI.Initialize ( Fx1Pins8 );
	VI.Initialize ( Fx1Pins4 );

	FloatS1D minFloat, maxFloat;
	UnsignedS1D minUnsigned, maxUnsigned;
	UnsignedS1D minInt, maxInt;

	VI.SetDefaultBandwidth ( Fx1Pins8 );

	VI.SetTimeout ( 0.005 );
	FloatS timeOut = VI.GetTimeout();
	CHECK_CLOSE( 0.005, timeOut, 1.0e-6 );

	VI.SetTimeout ( 1.5 );
	timeOut = VI.GetTimeout();
	CHECK_CLOSE( 1.5, timeOut, 1.0e-6 );

	VI.Wait ( Fx1Pins8 );
	VI.WaitForCharge ( Fx1Pins8 );

	IntM1D alarms = VI.ReadAlarms ( Fx1Pins8 );
	CHECK_EQUAL( VI_ALARM_NONE, alarms );

	FloatM1D dutyCycle = VI.ReadDutyCycleCredit ( Fx1Pins8 );

	VI.SetRailsV ( Fx1Pins8, 1.0, -1.0 );
	VI.SetRailsV ( Fx1Pins8, 1.0, -1.0, VI_RAILS_POSITIVE );
	VI.SetRailsV ( Fx1Pins8, 1.0, -1.0, VI_RAILS_NEGATIVE );
	VI.SetRailsV ( Fx1Pins8, 1.0, -1.0, VI_RAILS_BALANCED );
	FloatM1D maxRails = VI.GetRailVmax ( Fx1Pins8 );
	FloatM1D minRails = VI.GetRailVmin ( Fx1Pins8 );

	VI.SetAccuracy ( Fx1Pins8, VI_ACCURACY_HIGH );
	VI.SetAccuracy ( Fx1Pins8, VI_ACCURACY_LOW );
	VIAccuracyM1D accuracy = VI.GetAccuracy( Fx1Pins8 );
	CHECK_EQUAL ( VI_ACCURACY_HIGH, accuracy );

	FloatS1D maxFConstraint;
	FloatS1D minFConstraint;
	IntS1D maxIConstraint;
	IntS1D minIConstraint;

	VI.GetConstraints( Fx1Pins8, VI_CONSTR_VFORCE, maxFConstraint, minFConstraint );
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_IFORCE, maxFConstraint, minFConstraint );

	VI.GetConstraints( Fx1Pins8, VI_CONSTR_VCLAMP_MAX, maxFConstraint, minFConstraint );
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_VCLAMP_MIN, maxFConstraint, minFConstraint );
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_ICLAMP_MAX, maxFConstraint, minFConstraint );
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_ICLAMP_MIN, maxFConstraint, minFConstraint );

	VI.GetConstraints( Fx1Pins8, VI_CONSTR_VMEASURE, maxFConstraint, minFConstraint );
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_IMEASURE, maxFConstraint, minFConstraint );
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_MEASURE_SAMPLES, maxIConstraint, minIConstraint );
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_MEASURE_DELAY, maxFConstraint, minFConstraint );

	VI.GetConstraints( Fx1Pins8, VI_CONSTR_RLOAD, maxFConstraint, minFConstraint );
#if 0
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_GATE_TIME, maxFConstraint, minFConstraint );
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_RIPPLE_GAIN, maxFConstraint, minFConstraint );
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_CLOAD, maxFConstraint, minFConstraint );
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_COMP_T1, maxFConstraint, minFConstraint );
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_COMP_T2, maxFConstraint, minFConstraint );
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_COMP_GAIN, maxFConstraint, minFConstraint );

	VI.GetConstraints( Fx1Pins8, VI_CONSTR_WAVEFORM_SAMPLE_RATE, maxFConstraint, minFConstraint );
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_WAVEFORM_LOOP_COUNT, maxIConstraint, minIConstraint );
	VI.GetConstraints( Fx1Pins8, VI_CONSTR_WAVEFORM_SAMPLES, maxIConstraint, minIConstraint );
#endif

}


TEST( ConfigurationSetGetML )
{
#ifdef	ONLY_RUN_ON_SIM
	if ( UsingTester() ) //	make this a simulator only test
	{
		return;
	}
#endif
	if ( testingFX1 )
	  {
		return; // need to convert this to run both FX1 and FX2
	  }

	printf ("\n--- ConfigurationSetGetML ---\n\n");

	FloatM1D volts;
	FloatM1D amps;
	VIConfigModeM1D configMode;
	VIConfigModeM newConfig(VI_CONFIG_CONTINUOUS);

	// Default
	VI.SetConfigIndependent( Fx1Pins2 );

	VI.SetConfig( Fx1Pins2, 5.0, 0.021, VI_CONFIG_CONTINUOUS ); //	PASSES
	volts = VI.GetConfigV ( Fx1Pins2 );
	amps = VI.GetConfigI ( Fx1Pins2 );
	configMode = VI.GetConfigMode( Fx1Pins2 );
	//CHECK_CLOSE( 5.0, volts, 1.0e-6 ); //SHN - docs say this should be ignored by ppmu
	//CHECK_CLOSE( 0.021, amps, 1.0e-6 );
	CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
	CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
	CHECK( configMode == VI_CONFIG_CONTINUOUS );

	VI.SetConfig( Fx1Pins2, FloatM(5.5), FloatM(0.023), newConfig ); //	PASSES
	volts = VI.GetConfigV ( Fx1Pins2 );
	amps = VI.GetConfigI ( Fx1Pins2 );
	configMode = VI.GetConfigMode( Fx1Pins2 );
	//CHECK_CLOSE( 5.5, volts, 1.0e-6 );
	//CHECK_CLOSE( 0.023, amps, 1.0e-6 );
	CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
	CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
	CHECK( configMode == VI_CONFIG_CONTINUOUS );

	VI.SetConfig( Fx1Pins4, 5.0, 0.021 ); //	PASSES
	volts = VI.GetConfigV ( Fx1Pins4 );
	amps = VI.GetConfigI ( Fx1Pins4 );
	configMode = VI.GetConfigMode( Fx1Pins4 );
	//CHECK_CLOSE( 5.0, volts, 1.0e-6 );
	//CHECK_CLOSE( 0.021, amps, 1.0e-6 );
	CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
	CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
	CHECK( configMode == VI_CONFIG_CONTINUOUS );

	VI.SetConfig( Fx1Pins2, 8.0, 0.019, VI_CONFIG_CONTINUOUS ); //	FAILS
	volts = VI.GetConfigV( Fx1Pins2 );
	amps = VI.GetConfigI( Fx1Pins2 );
	configMode = VI.GetConfigMode( Fx1Pins2 );
	//CHECK_CLOSE( 5.5, volts, 1.0e-6 );
	//CHECK_CLOSE( 0.023, amps, 1.0e-6 );
	CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
	CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
	CHECK( configMode == VI_CONFIG_CONTINUOUS );

	if (additionalNegativeTests) {
	  VI.SetConfig( Fx1Pins2, 6.0, 0.026 ); //	FAILS
	  volts = VI.GetConfigV( Fx1Pins2 );
	  amps = VI.GetConfigI( Fx1Pins2 );
	  configMode = VI.GetConfigMode( Fx1Pins2 );
	  //CHECK_CLOSE( 5.5, volts, 1.0e-6 );
	  //CHECK_CLOSE( 0.023, amps, 1.0e-6 );
	  CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
	  CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
	  CHECK( configMode == VI_CONFIG_CONTINUOUS );
	}
	VI.SetConfig( Fx1Pins2, MAX_V, MAX_I, VI_CONFIG_PULSED ); //	PASSES but fails to change mode
	volts = VI.GetConfigV( Fx1Pins2 );
	amps = VI.GetConfigI( Fx1Pins2 );
	configMode = VI.GetConfigMode( Fx1Pins2 );
	CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
	CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
	CHECK( configMode == VI_CONFIG_CONTINUOUS );

	VI.SetConfig( Fx1Pins4, 6.25, 0.024 ); //	PASSES
	volts = VI.GetConfigV( Fx1Pins4 );
	amps = VI.GetConfigI( Fx1Pins4 );
	configMode = VI.GetConfigMode( Fx1Pins4 );
	//CHECK_CLOSE( 6.25, volts, 1.0e-6 );
	//CHECK_CLOSE( 0.024, amps, 1.0e-6 );
	CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
	CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
	CHECK( configMode == VI_CONFIG_CONTINUOUS );

	VI.SetConfig( Fx1Pins2, 6.23, 0.02444 ); //	PASSES
	volts = VI.GetConfigV( Fx1Pins2 );
	amps = VI.GetConfigI( Fx1Pins2 );
	configMode = VI.GetConfigMode( Fx1Pins2 );
	//CHECK_CLOSE( 6.23, volts, 1.0e-6 );
	//CHECK_CLOSE( 0.02444, amps, 1.0e-6 );
	CHECK( configMode == VI_CONFIG_CONTINUOUS );

	VI.SetConfig( Fx1Pins2, 5.23, 0.01444 ); //	PASSES
	volts = VI.GetConfigV( Fx1Pins2 );
	amps = VI.GetConfigI( Fx1Pins2 );
	configMode = VI.GetConfigMode( Fx1Pins2 );
	//CHECK_CLOSE( 5.23, volts, 1.0e-6 );
	//CHECK_CLOSE( 0.01444, amps, 1.0e-6 );
	CHECK( configMode == VI_CONFIG_CONTINUOUS );

	VI.SetConfig( Fx1Pins2, MAX_V, MAX_I ); //	PASSES
	volts = VI.GetConfigV( Fx1Pins2 );
	amps = VI.GetConfigI( Fx1Pins2 );
	configMode = VI.GetConfigMode( Fx1Pins2 );
	CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
	CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
	CHECK( configMode == VI_CONFIG_CONTINUOUS );

}


TEST( ConnectDisconnectSetGetM )
{
#ifdef	ONLY_RUN_ON_SIM
	if ( UsingTester() ) //	make this a simulator only test
	{
		return;
	}
#endif

	printf ("\n--- ConnectDisconnectSetGetM ---\n\n");

	// Connect Execute
	VI.Connect ( Fx1Pin, VI_TO_DUT, VI_MODE_LOCAL );

	// Connect Get
	VIConnectPathM path = VI.GetConnectPath ( Fx1Pin );
	VIConnectModeM hsMode = VI.GetConnectMode ( Fx1Pin );
	VIConnectModeM lsMode = VI.GetConnectDZMode ( Fx1Pin );
	CHECK(path == VI_TO_DUT);
	CHECK(hsMode == VI_MODE_LOCAL);
	CHECK(lsMode == VI_MODE_LOCAL);

	// Connect Execute
	VI.Connect ( Fx1Pins8, VI_TO_DUT, VI_MODE_REMOTE );

	// Connect Get
	path = VI.GetConnectPath ( Fx1Pin );
	hsMode = VI.GetConnectMode ( Fx1Pin );
	lsMode = VI.GetConnectDZMode ( Fx1Pin );
	CHECK(path == VI_TO_DUT);
	CHECK(hsMode != VI_MODE_REMOTE);
	CHECK(lsMode != VI_MODE_REMOTE);

	// Connect Execute
	VI.Connect ( Fx1Pin, VI_TO_DUT, VI_MODE_LOCAL );

	// Connect Get
	path = VI.GetConnectPath ( Fx1Pin );
	hsMode = VI.GetConnectMode ( Fx1Pin );
	lsMode = VI.GetConnectDZMode ( Fx1Pin );
	CHECK(path == VI_TO_DUT);
	CHECK(hsMode == VI_MODE_LOCAL);
	CHECK(lsMode == VI_MODE_LOCAL);

	if (additionalNegativeTests) {
	  // Connect Execute
	  VI.Connect ( Fx1Pin, VI_TO_DUT, VI_MODE_REMOTE_HIZ );
	  VI.ConnectDZ ( Fx1Pin, VI_MODE_REMOTE );

	  // Connect Get
	  path = VI.GetConnectPath ( Fx1Pin );
	  hsMode = VI.GetConnectMode ( Fx1Pin );
	  lsMode = VI.GetConnectDZMode ( Fx1Pin );
	  CHECK(path == VI_TO_DUT);
	  CHECK(hsMode == VI_MODE_LOCAL);
	  CHECK(lsMode == VI_MODE_LOCAL);
	}
	// Connect Execute
	VI.Connect ( Fx1Pin, VI_TO_DUT, VI_MODE_LOCAL );
	VI.ConnectDZ ( Fx1Pin, VI_MODE_REMOTE );

	// Connect Get
	path = VI.GetConnectPath ( Fx1Pin );
	hsMode = VI.GetConnectMode ( Fx1Pin );
	lsMode = VI.GetConnectDZMode ( Fx1Pin );
	CHECK(path == VI_TO_DUT);
	CHECK(hsMode == VI_MODE_LOCAL);
	CHECK(lsMode != VI_MODE_REMOTE);

	// Connect Execute
	VI.Connect ( Fx1Pin, VI_TO_DUT, VI_MODE_REMOTE );
	VI.ConnectDZ ( Fx1Pin, VI_MODE_LOCAL );

	// Connect Get
	path = VI.GetConnectPath ( Fx1Pin );
	hsMode = VI.GetConnectMode ( Fx1Pin );
	lsMode = VI.GetConnectDZMode ( Fx1Pin );
	CHECK(path == VI_TO_DUT);
	CHECK(hsMode != VI_MODE_REMOTE);
	CHECK(lsMode == VI_MODE_LOCAL);

	// Connect Execute
	VI.Connect ( Fx1Pin, VI_TO_DUT, VI_MODE_VM );
	
	if (additionalNegativeTests) {
	  VI.ConnectDZ ( Fx1Pin, VI_MODE_THROUGH );
	}
	// Connect Get
	path = VI.GetConnectPath ( Fx1Pin );
	hsMode = VI.GetConnectMode ( Fx1Pin );
	lsMode = VI.GetConnectDZMode ( Fx1Pin );
	CHECK(path == VI_TO_DUT);
	CHECK(hsMode == VI_MODE_VM);
	if (hsModeCanBeDifferentThanLSMode) {
	  CHECK(lsMode == VI_MODE_LOCAL);
	}
	if (additionalNegativeTests) {
	  // Connect Execute
	  VI.Connect ( Fx1Pin, VI_TO_DUT, VI_MODE_THROUGH );
	  VI.ConnectDZ ( Fx1Pin, VI_MODE_THROUGH );
	  
	  // Connect Get
	  path = VI.GetConnectPath ( Fx1Pin );
	  hsMode = VI.GetConnectMode ( Fx1Pin );
	  lsMode = VI.GetConnectDZMode ( Fx1Pin );
	  CHECK(path == VI_TO_DUT);
	  CHECK(hsMode == VI_MODE_VM);
	  if (hsModeCanBeDifferentThanLSMode) {
		CHECK(lsMode == VI_MODE_LOCAL);
	  }
	}
	if (connectToABUSOK) {
	  // Connect Execute
	  VI.Connect ( Fx1Pin, VI_TO_ABUS, VI_MODE_LOCAL );
	  
	  // Connect Get
	  path = VI.GetConnectPath ( Fx1Pin );
	  hsMode = VI.GetConnectMode ( Fx1Pin );
	  lsMode = VI.GetConnectDZMode ( Fx1Pin );
	  CHECK_EQUAL( VI_TO_ABUS, path ); //	last valid connect statement
	  CHECK(hsMode == VI_MODE_LOCAL);
	  CHECK(lsMode == VI_MODE_LOCAL);
	}
	
	// Connect Execute
	VI.Connect ( Fx1Pin, VI_TO_DUT, VI_MODE_REMOTE );

	// Connect Get
	path = VI.GetConnectPath ( Fx1Pin );
	hsMode = VI.GetConnectMode ( Fx1Pin );
	lsMode = VI.GetConnectDZMode ( Fx1Pin );
	CHECK(path == VI_TO_DUT); //	last valid connect statement
	CHECK(hsMode != VI_MODE_REMOTE);
	CHECK(lsMode != VI_MODE_REMOTE);

	if (additionalNegativeTests) {
	  // Connect Execute
	  VI.Connect ( Fx1Pin, VI_TO_DUT, UTL_VOID );
	
	  // Connect Get
	  path = VI.GetConnectPath ( Fx1Pin );
	  hsMode = VI.GetConnectMode ( Fx1Pin );
	  lsMode = VI.GetConnectDZMode ( Fx1Pin );
	  CHECK(path == VI_TO_DUT);
	  CHECK(hsMode == VI_MODE_LOCAL);
	  CHECK(lsMode == VI_MODE_LOCAL);

	  // Connect Execute
	  VI.Connect ( Fx1Pin, VI_TO_DUT, VI_MODE_REMOTE_HIZ );

	  // Connect Get
	  path = VI.GetConnectPath ( Fx1Pin );
	  hsMode = VI.GetConnectMode ( Fx1Pin );
	  lsMode = VI.GetConnectDZMode ( Fx1Pin );
	  CHECK(path == VI_TO_DUT); //	last valid connect statement
	  CHECK(hsMode != VI_MODE_REMOTE_HIZ);
	  CHECK(lsMode != VI_MODE_REMOTE_HIZ);
	}
	// Connect Execute
	VI.Connect ( Fx1Pin, VI_TO_DUT, VI_MODE_VM );

	// Connect Get
	path = VI.GetConnectPath ( Fx1Pin );
	hsMode = VI.GetConnectMode ( Fx1Pin );
	lsMode = VI.GetConnectDZMode ( Fx1Pin );
	CHECK(path == VI_TO_DUT); //	last valid connect statement
	CHECK(hsMode == VI_MODE_VM);
	if (hsModeCanBeDifferentThanLSMode) {
	  CHECK(lsMode != VI_MODE_VM);
	}
	else {
	  CHECK(lsMode == VI_MODE_VM);
	}

	if (additionalNegativeTests) {
	  // Connect Execute
	  VI.Connect ( Fx1Pin, VI_TO_DUT, VI_MODE_THROUGH );
	  
	  // Connect Get
	  path = VI.GetConnectPath ( Fx1Pin );
	  hsMode = VI.GetConnectMode ( Fx1Pin );
	  lsMode = VI.GetConnectDZMode ( Fx1Pin );
	  CHECK(path == VI_TO_DUT); //	last valid connect statement
	  CHECK(hsMode != VI_MODE_THROUGH);
	  CHECK(lsMode != VI_MODE_THROUGH);
	}
	// Disconnect
	VI.Disconnect ( Fx1Pin );
	path = VI.GetConnectPath ( Fx1Pin );
	hsMode = VI.GetConnectMode ( Fx1Pin );
	lsMode = VI.GetConnectDZMode ( Fx1Pin );
	CHECK(path == VI_DISCONNECTED);
	if (dontUseVImodeVMforDisconnect) {
	  CHECK(hsMode == VI_MODE_LOCAL);
	  CHECK(lsMode == VI_MODE_LOCAL);
	}
	else {
	  CHECK(hsMode == VI_MODE_VM);
	  CHECK(lsMode == VI_MODE_LOCAL);
	}
}

TEST( ConnectDisconnectSetGetML )
{
#ifdef	ONLY_RUN_ON_SIM
	if ( UsingTester() ) //	make this a simulator only test
	{
		return;
	}
#endif

	// Legal and illegal analog bus connections, et al.
	printf ("\n--- ConnectDisconnectSetGetML ---\n\n");

	// Connect Execute
	VI.Connect ( Fx1Pins8, VI_TO_DUT, VI_MODE_LOCAL );

	// Connect Get
	VIConnectPathM1D path = VI.GetConnectPath ( Fx1Pins8 );
	VIConnectModeM1D hsMode = VI.GetConnectMode ( Fx1Pins8 );
	VIConnectModeM1D lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	CHECK_EQUAL( VI_TO_DUT, path );
	CHECK(hsMode == VI_MODE_LOCAL);
	CHECK(lsMode == VI_MODE_LOCAL);

	// Connect Execute
	VI.Connect ( Fx1Pins8, VI_TO_DUT, VI_MODE_REMOTE );

	// Connect Get
	path = VI.GetConnectPath ( Fx1Pins8 );
	hsMode = VI.GetConnectMode ( Fx1Pins8 );
	lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	CHECK_EQUAL( VI_TO_DUT, path );
	CHECK(hsMode != VI_MODE_REMOTE);
	CHECK(lsMode != VI_MODE_REMOTE);

	if (connectToABUSOK) {
	  // Connect Execute
	  VI.Connect ( Fx1Pins8, VI_TO_ABUS, VI_MODE_LOCAL );
	  
	  // Connect Get
	  path = VI.GetConnectPath ( Fx1Pins8 );
	  hsMode = VI.GetConnectMode ( Fx1Pins8 );
	  lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	  CHECK_EQUAL( VI_TO_DUT, path );
	  CHECK(hsMode == VI_MODE_LOCAL);
	  CHECK(lsMode == VI_MODE_LOCAL);
	}
	// Connect Execute
	VI.Connect ( Fx1Pins8, VI_TO_DUT, VI_MODE_REMOTE );
	VI.ConnectDZ ( Fx1Pins8, VI_MODE_REMOTE );

	// Connect Get
	path = VI.GetConnectPath ( Fx1Pins8 );
	hsMode = VI.GetConnectMode ( Fx1Pins8 );
	lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	CHECK_EQUAL( VI_TO_DUT, path );
	CHECK(hsMode != VI_MODE_REMOTE);
	CHECK(lsMode != VI_MODE_REMOTE);

	// Connect Execute
	VI.Connect ( Fx1Pins8, VI_TO_DUT, VI_MODE_REMOTE );
	VI.ConnectDZ ( Fx1Pins8, VI_MODE_LOCAL );

	// Connect Get
	path = VI.GetConnectPath ( Fx1Pins8 );
	hsMode = VI.GetConnectMode ( Fx1Pins8 );
	lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	CHECK(path == VI_TO_DUT);
	CHECK(hsMode != VI_MODE_REMOTE);
	CHECK(lsMode == VI_MODE_LOCAL);

	// Connect Execute
	VI.Connect ( Fx1Pins8, VI_TO_DUT, VI_MODE_LOCAL );
	VI.ConnectDZ ( Fx1Pins8, VI_MODE_REMOTE );

	// Connect Get
	path = VI.GetConnectPath ( Fx1Pins8 );
	hsMode = VI.GetConnectMode ( Fx1Pins8 );
	lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	CHECK(path == VI_TO_DUT);
	CHECK(hsMode == VI_MODE_LOCAL);
	CHECK(lsMode != VI_MODE_REMOTE);
	if (connectToABUSOK) {
	  // Connect Execute
	  VI.Connect ( Fx1Pins8, VI_TO_ABUS, VI_MODE_REMOTE );
	  
	  // Connect Get
	  path = VI.GetConnectPath ( Fx1Pins8 );
	  hsMode = VI.GetConnectMode ( Fx1Pins8 );
	  lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	  CHECK_EQUAL( VI_TO_DUT, path );
	  CHECK(hsMode == VI_MODE_LOCAL);
	  CHECK(lsMode == VI_MODE_LOCAL);
	}
	// Connect Execute
	VI.Connect ( Fx1Pins8, VI_TO_DUT, VI_MODE_REMOTE );

	// Connect Get
	path = VI.GetConnectPath ( Fx1Pins8 );
	hsMode = VI.GetConnectMode ( Fx1Pins8 );
	lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	CHECK(path == VI_TO_DUT); //	last valid connect statement
	CHECK(hsMode != VI_MODE_REMOTE);
	CHECK(lsMode != VI_MODE_REMOTE);

	// Connect Execute
	VI.Connect ( Fx1Pins8, VI_TO_DUT, VI_MODE_LOCAL );

	// Connect Get
	path = VI.GetConnectPath ( Fx1Pins8 );
	hsMode = VI.GetConnectMode ( Fx1Pins8 );
	lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	CHECK(path == VI_TO_DUT);
	CHECK(hsMode == VI_MODE_LOCAL);
	CHECK(lsMode == VI_MODE_LOCAL);

	if (connectToABUSOK) {
	  // Connect Execute
	  VI.Connect ( Fx1Pins8, VI_TO_ABUS, VI_MODE_LOCAL );
	  
	  // Connect Get
	  path = VI.GetConnectPath ( Fx1Pins8 );
	  hsMode = VI.GetConnectMode ( Fx1Pins8 );
	  lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	  CHECK_EQUAL( VI_TO_DUT, path );
	  CHECK(hsMode == VI_MODE_LOCAL);
	  CHECK(lsMode == VI_MODE_LOCAL);
	
	  // Connect Execute
	  VI.Connect ( Fx1Pins8, VI_TO_ABUS, UTL_VOID );
	  
	  // Connect Get
	  path = VI.GetConnectPath ( Fx1Pins8 );
	  hsMode = VI.GetConnectMode ( Fx1Pins8 );
	  lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	  CHECK_EQUAL( VI_TO_DUT, path );
	  CHECK(hsMode == VI_MODE_LOCAL);
	  CHECK(lsMode == VI_MODE_LOCAL);
	}
	if (additionalNegativeTests) { // this should be in the negative tests
	  // Connect Execute
	  VI.Connect ( Fx1Pins8, VI_TO_DUT, VI_MODE_REMOTE_HIZ );

	  // Connect Get
	  path = VI.GetConnectPath ( Fx1Pins8 );
	  hsMode = VI.GetConnectMode ( Fx1Pins8 );
	  lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	  CHECK_EQUAL( VI_TO_DUT, path ); //	last valid connect statement
	  CHECK(hsMode != VI_MODE_REMOTE_HIZ);
	  CHECK(lsMode != VI_MODE_REMOTE_HIZ);
	}
	
	VI.Disconnect ( Fx1Pins8 );
	path = VI.GetConnectPath ( Fx1Pins8 );
	hsMode = VI.GetConnectMode ( Fx1Pins8 );
	lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	CHECK(path == VI_DISCONNECTED);
	if (dontUseVImodeVMforDisconnect) {
	  CHECK(hsMode == VI_MODE_LOCAL);
	  CHECK(lsMode == VI_MODE_LOCAL);
	}
	VI.Disconnect ( Fx1Pins8 );
	path = VI.GetConnectPath ( Fx1Pins8 );
	hsMode = VI.GetConnectMode ( Fx1Pins8 );
	lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	CHECK(path == VI_DISCONNECTED);
	if (dontUseVImodeVMforDisconnect) {
	  CHECK(hsMode == VI_MODE_LOCAL);
	  CHECK(lsMode == VI_MODE_LOCAL);
	}
	// Disconnect Execute
	VI.Disconnect ( Fx1Pins8 );
	path = VI.GetConnectPath ( Fx1Pins8 );
	hsMode = VI.GetConnectMode ( Fx1Pins8 );
	lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	CHECK(path == VI_DISCONNECTED);
	if (dontUseVImodeVMforDisconnect) {
	  CHECK(hsMode == VI_MODE_LOCAL);
	  CHECK(lsMode == VI_MODE_LOCAL);
	}
	// Disconnect Execute
	VI.Disconnect ( Fx1Pins8 );
	path = VI.GetConnectPath ( Fx1Pins8 );
	hsMode = VI.GetConnectMode ( Fx1Pins8 );
	lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
	CHECK(path == VI_DISCONNECTED);
	if (dontUseVImodeVMforDisconnect) {
	  CHECK(hsMode == VI_MODE_LOCAL);
	  CHECK(lsMode == VI_MODE_LOCAL);
	}
	ConnectStateM1D state;
	
	if (additionalNegativeTests) { // this should be in the negative tests
	  // Miscellaneous illegal Connect commands for FX1 PPMU
	  VI.ConnectMS ( Fx1Pins8 );
	  VI.DisconnectMS ( Fx1Pins8 );
	  state = VI.GetMSState( Fx1Pins8 );
	}

	VISwitchModeM1D mode;

	VI.SetSwitchMode( Fx1Pins8, VI_SWITCH_AUTO );
	mode = VI.GetSwitchMode( Fx1Pins8 );
	CHECK(mode == VI_SWITCH_AUTO);

	VI.SetSwitchMode( Fx1Pins8, VI_SWITCH_HOT );
	mode = VI.GetSwitchMode( Fx1Pins8 );
	CHECK(mode == VI_SWITCH_AUTO);

	VIGateStateM1D gate;

	VI.Gate( Fx1Pins8, VI_GATE_ON );
	gate = VI.GetGateState( Fx1Pins8 );
	CHECK(gate == VI_GATE_ON);
	if (gateOffLozFixed) {
	  VI.Gate( Fx1Pins8, VI_GATE_OFF_LOZ );
	  gate = VI.GetGateState( Fx1Pins8 );
	  CHECK(gate == VI_GATE_OFF_LOZ);
	}
	VI.Gate( Fx1Pins8, VI_GATE_ON );
	gate = VI.GetGateState( Fx1Pins8 );
	CHECK(gate == VI_GATE_ON);

	if (additionalNegativeTests) {
	  VI.Gate( Fx1Pins8, VI_GATE_OFF_HIZ );
	  gate = VI.GetGateState( Fx1Pins8 );
	  CHECK(gate == VI_GATE_ON);
	}
	if (additionalNegativeTests) { // this should be in the negative tests
	  VI.SetGateMode( Fx1Pins8, VI_GATE_NO_AUTO_OFF );
	  VIGateModeM1D gmode = VI.GetGateMode( Fx1Pins8 );
	  
	  VI.SetGateTime( Fx1Pins8, 10e-6 );
	  FloatM1D gtime = VI.GetGateTime( Fx1Pins8 );
	  //	CHECK_EQUAL( 10e-6, gtime );
	  
	  VI.ConnectMeasureTrigger( Fx1Pins8, VI_TRIGGER_START, "VXTRIG" );
	  state = VI.GetMeasureTriggerConnectState( Fx1Pins8, VI_TRIGGER_START );
	  StringS1D syncRef = VI.GetMeasureTriggerSyncRef( Fx1Pins8, VI_TRIGGER_STEP );
	  
	  VI.DisconnectMeasureTrigger( Fx1Pins8, VI_TRIGGER_STEP );
	  state = VI.GetMeasureTriggerConnectState( Fx1Pins8, VI_TRIGGER_STEP );
	  
	  VI.ConnectSourceTrigger( Fx1Pins8, VI_TRIGGER_START, "VXTRIG" );
	  state = VI.GetSourceTriggerConnectState( Fx1Pins8, VI_TRIGGER_START );
	  syncRef = VI.GetSourceTriggerSyncRef( Fx1Pins8, VI_TRIGGER_STEP );
	  
	  VI.DisconnectSourceTrigger( Fx1Pins8, VI_TRIGGER_STEP );
	  state = VI.GetSourceTriggerConnectState( Fx1Pins8, VI_TRIGGER_STEP );
	}
}

TEST( ClampsSetGetML )
{
  bool dumpRegisterValues = false;
  int perly=0, ppmucr=0, peminh=0xBADFFFFF, ppbug=0, ppav=0, cball=0;
  float peppmufv=0, peppmufi=0, peppch=0, peppcl=0, pepmem=9999;

  // Initialize all the pin groups this test will use, so checkreg will be predictable
  VI.Initialize ( Fx1Pin );
  VI.Initialize ( Fx1Pins2 );
  VI.Initialize ( Fx1Pins8 );
  VI.Initialize ( Fx1Pins4 );

#ifdef	ONLY_RUN_ON_SIM
  if ( UsingTester() ) //	make this a simulator only test
	{
	  return;
	}
#endif
  
  printf ("\n--- ClampsSetGetML ---\n\n");
  
  FloatM1D maxVal;
  FloatM1D minVal;
  
  BoolM1D result2( 2 );
  BoolM1D result4( 4 );
  BoolM1D result8( 8 );
  
  int nsites = ActiveSites.GetNumSites();
  
  // SetClampsV Execute
  //
  result2 = VI.SetClampsV ( Fx1Pins2, 5.5, -1.1 ); //	PASSED

  if ( (testingFX2 || testingFX1) && ( onHardware )) { ppmucr = ppmucr_reset_state; ppbug = 0x542000; peppch = 5.5; peppcl = -1.1; }
  if ( (testingFX2 || testingFX1) && ( onSimulate )) { ppmucr = ppmucr_reset_state; ppbug = 0x000000; peppch = 5.5; peppcl = -1.1; }
  CHECK( checkreg( dumpRegisterValues, Fx1Pins2, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  maxVal = VI.GetClampVmax ( Fx1Pins2 );
  minVal = VI.GetClampVmin ( Fx1Pins2 );
  CHECK( result2 == true );
  CHECK_CLOSE( 5.5, maxVal, 1.0e-6 );
  CHECK_CLOSE( -1.1, minVal, 1.0e-6 );
  
  // SetClampsV Execute
  //
  result4 = VI.SetClampsV ( Fx1Pins4, 5.7, -1.5 ); //	PASSED

  if ( (testingFX2 || testingFX1) && ( onHardware)) { peppch = 5.7; peppcl = -1.5; }
  if ( simulatorFixedToAllowFullScaleVClampProgramming ) {
	if ( (testingFX2 || testingFX1) && ( onSimulate )) { peppch = 5.7; peppcl = -1.5; }
  }
  else {
	if ( (testingFX2 || testingFX1) && ( onSimulate )) { peppch = 9999; peppcl = 9999; }
  }
  CHECK( checkreg( dumpRegisterValues, Fx1Pins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  maxVal = VI.GetClampVmax ( Fx1Pins4 );
  minVal = VI.GetClampVmin ( Fx1Pins4 );
  CHECK( result4 == true );
  CHECK_CLOSE( 5.7, maxVal, 1.0e-6 );
  CHECK_CLOSE( -1.5, minVal, 1.0e-6 );
  
  // SetClampsV Execute
  //
  result2 = VI.SetClampsV ( Fx1Pins2, 6.0, -1.0 ); //	PASSED
  if ( (testingFX2 || testingFX1) && ( onSimulate || onHardware)) { peppch = 6.0; peppcl = -1.0; }
  CHECK( checkreg( dumpRegisterValues, Fx1Pins2, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  maxVal = VI.GetClampVmax ( Fx1Pins2 );
  minVal = VI.GetClampVmin ( Fx1Pins2 );
  CHECK( result2 == true );
  CHECK_CLOSE( 6.0, maxVal, 1.0e-6 );
  CHECK_CLOSE( -1.0, minVal, 1.0e-6 );
  
  // SetClampsI Execute
  //
  result8 = VI.SetClampsI ( Fx1Pins8, 0.02, -0.02 ); //	PASSED
  // nothing should change, but looking at different pins so don't do the checkreg
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  maxVal = VI.GetClampImax ( Fx1Pins8 );
  minVal = VI.GetClampImin ( Fx1Pins8 );
  CHECK( result8 == true );
  CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
  CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );
  
  // SetClampsI Execute
  //
  result4 = VI.SetClampsI ( Fx1Pins4, 0.021, -0.023 ); //	PASSED
  // nothing should change, but looking at different pins so don't do the checkreg
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  maxVal = VI.GetClampImax ( Fx1Pins4 );
  minVal = VI.GetClampImin ( Fx1Pins4 );
  CHECK( result4 == true );
  CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
  CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );
  
  // SetClampsV Execute
  //
  result2 = VI.SetClampsV ( Fx1Pins2, 6.0, -1.5 ); //	PASSED
  if ( (testingFX2 || testingFX1) && ( onSimulate || onHardware)) { peppch = 6.0; peppcl = -1.5; }
  CHECK( checkreg( dumpRegisterValues, Fx1Pins2, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  maxVal = VI.GetClampVmax ( Fx1Pins2 );
  minVal = VI.GetClampVmin ( Fx1Pins2 );
  CHECK( result2 == true );
  CHECK_CLOSE( 6.0, maxVal, 1.0e-6 );
  CHECK_CLOSE( -1.5, minVal, 1.0e-6 );
  
  // SetClampsV Execute
  //
  result4 = VI.SetClampsV ( Fx1Pins4, 6.2, -1.0 ); //	PASSED
  if ( (testingFX2 || testingFX1) && ( onSimulate || onHardware)) { peppch = 6.2; peppcl = -1.0; }
  CHECK( checkreg( dumpRegisterValues, Fx1Pins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  maxVal = VI.GetClampVmax ( Fx1Pins4 );
  minVal = VI.GetClampVmin ( Fx1Pins4 );
  CHECK( result4 == true );
  CHECK_CLOSE( 6.2, maxVal, 1.0e-6 );
  CHECK_CLOSE( -1.0, minVal, 1.0e-6 );
  
  // SetClampsV Execute
  //
  if (testingFX2)
	result2 = VI.SetClampsV ( Fx1Pins2, 5.0, -2.1 ); 
  if ( (testingFX2 || testingFX1) && ( onHardware )) { peppch = 5.0; peppcl = -2.1; }
  if (simulatorFixedToAllowFullScaleVClampProgramming) {
	if ( (testingFX2 || testingFX1) && ( onSimulate )) { peppch = 5.0; peppcl = -2.1; }
  }
  else {
	if ( (testingFX2 || testingFX1) && ( onSimulate )) { peppch = 5.0; peppcl = 999; }
  }
  if (testingFX2)
	CHECK( checkreg( dumpRegisterValues, Fx1Pins2, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  maxVal = VI.GetClampVmax ( Fx1Pins2 );
  minVal = VI.GetClampVmin ( Fx1Pins2 );
  CHECK( result2 == true );
  if ( testingFX2 ) {
	CHECK_CLOSE( 5.0, maxVal, 1.0e-6 );
	CHECK_CLOSE( -2.1, minVal, 1.0e-6 );
  }
  // SetClampsI Execute
  //
  result4 = VI.SetClampsI ( Fx1Pins4, 0.013, -0.018 ); //	PASSED
  // nothing should change but using different pins
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  maxVal = VI.GetClampImax ( Fx1Pins4 );
  minVal = VI.GetClampImin ( Fx1Pins4 );
  CHECK( result4 == true );
	CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
	CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );

	// SetClampsV Execute
	//
	result4 = VI.SetClampsV ( Fx1Pins4, 5.0, -0.1 ); //	PASSED
	if ( (testingFX2 || testingFX1) && ( onSimulate || onHardware)) { peppch = 5.0; peppcl = -0.1; }
	CHECK( checkreg( dumpRegisterValues, Fx1Pins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

	maxVal = VI.GetClampVmax ( Fx1Pins4 );
	minVal = VI.GetClampVmin ( Fx1Pins4 );
	CHECK( result4 == true );
	CHECK_CLOSE( 5.0, maxVal, 1.0e-6 );
	CHECK_CLOSE( -0.1, minVal, 1.0e-6 );

	if (additionalNegativeTests) {
	  // SetClampsI Execute
	  //
	  result4 = VI.SetClampsI ( Fx1Pins4, 0.026, -0.026 ); //	FAILS
	  // nothing should change
	  CHECK( checkreg( dumpRegisterValues, Fx1Pins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
	  
	  maxVal = VI.GetClampImax ( Fx1Pins4 );
	  minVal = VI.GetClampImin ( Fx1Pins4 );
	  CHECK( result4 == true );
	  CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
	  CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );
	// SetClampsV Execute
	//
	  result4 = VI.SetClampsV ( Fx1Pins4, MAX_V+0.26, -1.0 ); //	FAILS: must add 0.26 since the max clamp is 13.25V = MAX_V + 0.25
	  // nothing should change
	  CHECK( checkreg( dumpRegisterValues, Fx1Pins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
	  
	  maxVal = VI.GetClampVmax ( Fx1Pins4 );
	  minVal = VI.GetClampVmin ( Fx1Pins4 );
	  CHECK( result4 == true );
	  CHECK_CLOSE( 5.0, maxVal, 1.0e-6 );
	  CHECK_CLOSE( -0.1, minVal, 1.0e-6 );
	}
	// SetClampsI Execute
	//
	result2 = VI.SetClampsI ( Fx1Pins2, 0.015, -0.02 ); //	PASSED
	// nothing should change but different pins
	//CHECK( checkreg( dumpRegisterValues, Fx1Pins2, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

	maxVal = VI.GetClampImax ( Fx1Pins2 );
	minVal = VI.GetClampImin ( Fx1Pins2 );
	CHECK( result2 == true );
	CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
	CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );

	if (additionalNegativeTests) {
	  // SetClampsI Execute
	  //
	  result2 = VI.SetClampsI ( Fx1Pins2, 0.03, -0.02 ); //	FAILS
	  // nothing should change
	  CHECK( checkreg( dumpRegisterValues, Fx1Pins2, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
	  
	  maxVal = VI.GetClampImax ( Fx1Pins2 );
	  minVal = VI.GetClampImin ( Fx1Pins2 );
	  CHECK( result2 == true );
	  CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
	  CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );

	  // SetClampsV Execute
	  //
	  result4 = VI.SetClampsV ( Fx1Pins4, MAX_V + 0.26, MIN_V - 0.26 ); //	FAILS
	  // nothing should change
	  CHECK( checkreg( dumpRegisterValues, Fx1Pins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

	  maxVal = VI.GetClampVmax ( Fx1Pins4 );
	  minVal = VI.GetClampVmin ( Fx1Pins4 );
	  CHECK( result4 == true );
	  CHECK_CLOSE( 5.0, maxVal, 1.0e-6 );
	  CHECK_CLOSE( -0.1, minVal, 1.0e-6 );

	  // SetClampsI Execute
	  //
	  result4 = VI.SetClampsI ( Fx1Pins4, 0.01, -0.029 ); //	FAILS
	  // nothing should change
	  CHECK( checkreg( dumpRegisterValues, Fx1Pins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
	  
	  maxVal = VI.GetClampImax ( Fx1Pins4 );
	  minVal = VI.GetClampImin ( Fx1Pins4 );
	  CHECK( result4 == true );
	  CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
	  CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );

	  // SetClampsV Execute
	  //
	  result4 = VI.SetClampsV ( Fx1Pins4, 2.5, MIN_V - 0.26 ); //	FAILS
	  // nothing should change
	  CHECK( checkreg( dumpRegisterValues, Fx1Pins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
	  
	  maxVal = VI.GetClampVmax ( Fx1Pins4 );
	  minVal = VI.GetClampVmin ( Fx1Pins4 );
	  CHECK( result4 == true );
	  CHECK_CLOSE( 5.0, maxVal, 1.0e-6 );
	  CHECK_CLOSE( -0.1, minVal, 1.0e-6 );
	}
	// SetClampsI Execute
	//
	result4 = VI.SetClampsI ( Fx1Pins8, 0.017, -0.019 ); //	PASSED
	// nothing should change
	CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

	CHECK( result4 == true );

	maxVal = VI.GetClampImax ( Fx1Pins8 );
	minVal = VI.GetClampImin ( Fx1Pins8 );
	CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
	CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );

	// SetClampsI Execute
	//
	result4 = VI.SetClampsI ( Fx1Pins8, 0.0125 ); //	PASSED
	// nothing should change
	CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

	CHECK( result4 == true );

	maxVal = VI.GetClampImax ( Fx1Pins8 );
	minVal = VI.GetClampImin ( Fx1Pins8 );
	CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
	CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );

}


TEST( ForceVForceIML )
{
  bool dumpRegisterValues = false;
  int perly=0, ppmucr=0, peminh=0, ppbug=0, ppav=0, cball=0;
  float peppmufv=0, peppmufi=0, peppch=0, peppcl=0, pepmem=9999;
  
#ifdef	ONLY_RUN_ON_SIM
  if ( UsingTester() ) //	make this a simulator only test
	{
	  return;
	}
#endif
  
  printf ("\n--- ForceVForceIML ---\n\n");
  
  FloatM1D setVal;
  FloatM1D rngVal;
  
  FloatM1D maxVal;
  FloatM1D minVal;
  
  BoolM1D result2( 2 );
  BoolM1D result4( 4 );
  BoolM1D result8( 8 );
  
  int nsites = ActiveSites.GetNumSites();
  
  VIForceTypeM1D forceType;
  VI.Initialize( Fx1Pins8 );
  if ( testingFX1 || testingFX2 ) {ppmucr = ppmucr_reset_state;}
  
  if ( simulatorFixedToAllowFullScaleVClampProgramming ) {
	if ( (testingFX2 || testingFX1) && ( onSimulate )) { ppbug = 0x000000; peppch = 14; peppcl = -2.5; }
  }
  else {
	if ( (testingFX2 || testingFX1) && ( onSimulate )) { ppbug = 0x000000; peppch = 999; peppcl = 999; }
  }
  if ( ( testingFX1 ) && ( onHardware )) { ppbug = 0x542000; peppch = 7.5; peppcl = -2.5; }
  if ( ( testingFX2 ) && ( onHardware )) { ppbug = 0x542000; peppch = 14; peppcl = -2.5; }
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  // Force Execute
  //
  result8 = VI.Force ( Fx1Pins8, VI_FORCE_V, 0.0, MAX_V, MAX_I, MIN_I ); //	nominal initial values
  if ( (testingFX2 || testingFX1) && ( onSimulate || onHardware)) { ppmucr =  ppmucr_FV_MI_25mA_VclampOFF_ppmuONN_GoNogoONN; peppmufv = 0.0; }
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
	forceType = VI.GetForceType( Fx1Pins8 );
	setVal = VI.GetForceV( Fx1Pins8 );
	rngVal = VI.GetForceVRange( Fx1Pins8 );
	CHECK( result8 == true );
	CHECK( forceType == VI_FORCE_V );
	CHECK_CLOSE( 0.0, setVal, 1.0e-6 );
	CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 );

	maxVal = VI.GetClampImax ( Fx1Pins8 );
	minVal = VI.GetClampImin ( Fx1Pins8 );
	CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
	CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );

	// Force Execute
	//
	result2 = VI.Force ( Fx1Pins2, VI_FORCE_V, 0.0, MAX_V, 0.015 ); //	PASSES
	forceType = VI.GetForceType( Fx1Pins2 );
	setVal = VI.GetForceV( Fx1Pins2 );
	rngVal = VI.GetForceVRange( Fx1Pins2 );
	maxVal = VI.GetClampImax ( Fx1Pins2 );
	minVal = VI.GetClampImin ( Fx1Pins2 );
	CHECK( result2 == true );
	CHECK( forceType == VI_FORCE_V );
	CHECK_CLOSE( 0.0, setVal, 1.0e-6 );
	CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 );
	CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
	CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );

	// ForceI Execute
	//
	result2 = VI.Force ( Fx1Pins2, VI_FORCE_I, -0.003, MAX_I, 2.0 ); //	PASSES
	forceType = VI.GetForceType( Fx1Pins2 );
	setVal = VI.GetForceI( Fx1Pins2 );
	rngVal = VI.GetForceIRange( Fx1Pins2 );
	maxVal = VI.GetClampVmax ( Fx1Pins2 );
	minVal = VI.GetClampVmin ( Fx1Pins2 );
	CHECK( result2 == true );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( -0.003, setVal, 1.0e-6 );
	CHECK_CLOSE( MAX_I, rngVal, 1.0e-6 );
	CHECK_CLOSE( 2.0, maxVal, 1.0e-6 );
	CHECK_CLOSE( MIN_V, minVal, 1.0e-6 );

	// ForceI Execute
	//
	result4 = VI.Force ( Fx1Pins4, VI_FORCE_I, 0.0, MAX_I, MAX_V, MIN_V ); //	nominal initial values
	forceType = VI.GetForceType( Fx1Pins4 );
	setVal = VI.GetForceI( Fx1Pins4 );
	rngVal = VI.GetForceIRange( Fx1Pins4 );
	maxVal = VI.GetClampVmax ( Fx1Pins4 );
	minVal = VI.GetClampVmin ( Fx1Pins4 );
	CHECK( result4 == true );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( 0.000, setVal, 1.0e-6 );
	CHECK_CLOSE( MAX_I, rngVal, 1.0e-6 );
	CHECK_CLOSE( MAX_V, maxVal, 1.0e-6 );
	CHECK_CLOSE( MIN_V, minVal, 1.0e-6 );

	// ForceV Execute
	//
	VI.ForceV ( Fx1Pins4, 2.0 ); //	PASSES
	forceType = VI.GetForceType( Fx1Pins4 );
	setVal = VI.GetForceV( Fx1Pins4 );
	rngVal = VI.GetForceVRange( Fx1Pins4 );
	CHECK( forceType == VI_FORCE_V );
	CHECK_CLOSE( 2.0, setVal, 1.0e-6 );
	CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 );

	// ForceV Execute
	//
	if (testingFX2) {
	  VI.ForceV ( Fx1Pins4, 2.0, 8.0 ); //	FAILS
	  forceType = VI.GetForceType( Fx1Pins4 );
	  setVal = VI.GetForceV( Fx1Pins4 );
	  rngVal = VI.GetForceVRange( Fx1Pins4 );
	  CHECK( forceType == VI_FORCE_V );
	  CHECK_CLOSE( 2.0, setVal, 1.0e-6 );
	  CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 );
	}
	// ForceV Execute
	//
	VI.ForceV ( Fx1Pins4, 2.0, 4.5 ); //	PASSES
	forceType = VI.GetForceType( Fx1Pins4 );
	setVal = VI.GetForceV( Fx1Pins4 );
	rngVal = VI.GetForceVRange( Fx1Pins4 );
	CHECK( forceType == VI_FORCE_V );
	CHECK_CLOSE( 2.0, setVal, 1.0e-6 );
	CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 );

	// ForceI Execute
	//
	VI.ForceI ( Fx1Pins4, 0.02 ); //	PASSES
	forceType = VI.GetForceType( Fx1Pins4 );
	setVal = VI.GetForceI( Fx1Pins4 );
	rngVal = VI.GetForceIRange( Fx1Pins4 );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( 0.020, setVal, 1.0e-6 );
	CHECK_CLOSE( MAX_I, rngVal, 1.0e-6 );

	// ForceI Execute
	float irange = 0.021; float ival = -0.002;
	VI.ForceI ( Fx1Pins2, ival, irange ); //	PASSES
	forceType = VI.GetForceType( Fx1Pins2 );
	setVal = VI.GetForceI( Fx1Pins2 );
	rngVal = VI.GetForceIRange( Fx1Pins2 );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( ival, setVal, 1.0e-6 );
	CHECK_CLOSE( irange, rngVal, 1.0e-6 );

	// ForceI Execute
	ival = -0.01; irange = 0.02499;
	VI.ForceI ( Fx1Pins2, ival, irange ); //	PASSES
	forceType = VI.GetForceType( Fx1Pins2 );
	setVal = VI.GetForceI( Fx1Pins2 );
	rngVal = VI.GetForceIRange( Fx1Pins2 );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( ival, setVal, 1.0e-6 );
	CHECK_CLOSE( irange, rngVal, 1.0e-6 );

	// ForceI Execute
	ival = -0.02; irange = 0.023;
	VI.ForceI ( Fx1Pins4, ival, irange ); //	PASSES
	forceType = VI.GetForceType( Fx1Pins4 );
	setVal = VI.GetForceI( Fx1Pins4 );
	rngVal = VI.GetForceIRange( Fx1Pins4 );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( ival, setVal, 1.0e-6 );
	CHECK_CLOSE( irange, rngVal, 1.0e-6 );

	// ForceI Execute
	ival = 0.015; irange = 0.021;
	VI.ForceI ( Fx1Pins8, ival, irange ); //	PASSES
	forceType = VI.GetForceType( Fx1Pins8 );
	setVal = VI.GetForceI( Fx1Pins8 );
	rngVal = VI.GetForceIRange( Fx1Pins8 );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( ival, setVal, 1.0e-6 );
	CHECK_CLOSE( irange, rngVal, 1.0e-6 );

	// ForceI Execute
	//
	ival = 0.000001; irange = ival; //1uA
	VI.ForceI ( Fx1Pins8, ival, irange ); //	1uA in 1uA range
	forceType = VI.GetForceType( Fx1Pins8 );
	setVal = VI.GetForceI( Fx1Pins8 );
	rngVal = VI.GetForceIRange( Fx1Pins8 );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( ival, setVal, 1.0e-6 );
	CHECK_CLOSE( irange, rngVal, 1.0e-6 );
	ppmucr = ppmucr_FI_MV_02uA_VclampOFF_ppmuONN_GoNogoONN;
	peppmufi = ival;
	CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

	// ForceI Execute
	//
	ival = 0.000003; irange = ival; //1uA
	VI.ForceI ( Fx1Pins8, ival, irange ); //	1uA in 1uA range
	forceType = VI.GetForceType( Fx1Pins8 );
	setVal = VI.GetForceI( Fx1Pins8 );
	rngVal = VI.GetForceIRange( Fx1Pins8 );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( ival, setVal, 1.0e-6 );
	CHECK_CLOSE( irange, rngVal, 1.0e-6 );
	ppmucr = ppmucr_FI_MV_20uA_VclampOFF_ppmuONN_GoNogoONN;
	peppmufi = ival;
	CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

	// ForceI Execute
	//
	ival = 0.000101; irange = ival; //1uA
	VI.ForceI ( Fx1Pins8, ival, irange ); //	1uA in 1uA range
	forceType = VI.GetForceType( Fx1Pins8 );
	setVal = VI.GetForceI( Fx1Pins8 );
	rngVal = VI.GetForceIRange( Fx1Pins8 );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( ival, setVal, 1.0e-6 );
	CHECK_CLOSE( irange, rngVal, 1.0e-6 );
	ppmucr = ppmucr_FI_MV200uA_VclampOFF_ppmuONN_GoNogoONN;
	peppmufi = ival;
	CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

	// ForceI Execute
	//
	ival = 0.001901; irange = ival; //1uA
	VI.ForceI ( Fx1Pins8, ival, irange ); //	1uA in 1uA range
	forceType = VI.GetForceType( Fx1Pins8 );
	setVal = VI.GetForceI( Fx1Pins8 );
	rngVal = VI.GetForceIRange( Fx1Pins8 );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( ival, setVal, 1.0e-6 );
	CHECK_CLOSE( irange, rngVal, 1.0e-6 );
	ppmucr = ppmucr_FI_MV_02mA_VclampOFF_ppmuONN_GoNogoONN;
	peppmufi = ival;
	CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

	// ForceI Execute
	//
	VI.ForceI ( Fx1Pins8, 0.02, MAX_I ); //	PASSES
	forceType = VI.GetForceType( Fx1Pins8 );
	setVal = VI.GetForceI( Fx1Pins8 );
	rngVal = VI.GetForceIRange( Fx1Pins8 );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( 0.02, setVal, 1.0e-6 );
	CHECK_CLOSE( MAX_I, rngVal, 1.0e-6 );

	// Force Execute
	//
	result4 = VI.Force ( Fx1Pins4, VI_FORCE_V, 1.5, MAX_V, 0.02 ); //	PASSES
	peppmufv = 1.5;
	forceType = VI.GetForceType( Fx1Pins4 );
	setVal = VI.GetForceV( Fx1Pins4 );
	rngVal = VI.GetForceVRange( Fx1Pins4 );
	maxVal = VI.GetClampImax ( Fx1Pins4 );
	minVal = VI.GetClampImin ( Fx1Pins4 );
	CHECK( result4 == true );
	CHECK( forceType == VI_FORCE_V );
	CHECK_CLOSE( 1.5, setVal, 1.0e-6 );
	CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 );
	CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
	CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );

	// ForceI Execute
	//
	ival = 0.01; irange = 0.023;
	result4 = VI.Force ( Fx1Pins4, VI_FORCE_I, ival, irange, 2.0 ); //	PASSES
	forceType = VI.GetForceType( Fx1Pins4 );
	setVal = VI.GetForceI( Fx1Pins4 );
	rngVal = VI.GetForceIRange( Fx1Pins4 );
	maxVal = VI.GetClampVmax ( Fx1Pins4 );
	minVal = VI.GetClampVmin ( Fx1Pins4 );
	CHECK( result4 == true );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( ival, setVal, 1.0e-6 );
	CHECK_CLOSE( irange, rngVal, 1.0e-6 );
	CHECK_CLOSE( 2.0, maxVal, 1.0e-6 );
	CHECK_CLOSE( MIN_V, minVal, 1.0e-6 );

	// ForceI Execute
	//
	ival = 0.0; irange = 0.000001;
	float hiClamp = 3.9;
	float loClamp = 0.0;
	float measRange = 3.9;
	// conditions from SPR 136714
	VI.Connect(Fx1Pins4, VI_TO_DUT, VI_MODE_LOCAL);
	result4 = VI.Force ( Fx1Pins4, VI_FORCE_I, ival, irange, measRange, hiClamp, loClamp, VI_FORCE_APPLY ); //	PASSES

	forceType = VI.GetForceType( Fx1Pins4 );
	setVal = VI.GetForceI( Fx1Pins4 );
	rngVal = VI.GetForceIRange( Fx1Pins4 );
	maxVal = VI.GetClampVmax ( Fx1Pins4 );
	minVal = VI.GetClampVmin ( Fx1Pins4 );
	CHECK( result4 == true );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( ival, setVal, 1.0e-6 );
	CHECK_CLOSE( irange, rngVal, 1.0e-6 );
	CHECK_CLOSE( hiClamp, maxVal, 1.0e-6 );
	CHECK_CLOSE( loClamp, minVal, 1.0e-6 );
	if (testingFX2) { perly = perly_PPMUclsd_BUSopen_MEASclsd_PEclsd; }
	if (testingFX1) { perly = perly_PPMUclsd_BUSopen_MEASclsd_PEopen; }
	ppmucr = ppmucr_FI_MV_02uA_VclampONN_ppmuONN_GoNogoONN;
	peppmufi = ival;
	peppch = hiClamp;
	peppcl = loClamp;
	CHECK( checkreg( dumpRegisterValues, Fx1Pins4, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

	VI.Disconnect(Fx1Pins4);
	
	// Force Execute
	//
	result2 = VI.Force ( Fx1Pins2, VI_FORCE_V, -1.5, 5.0, MAX_I, -0.015 ); //	PASSES
	forceType = VI.GetForceType( Fx1Pins2 );
	setVal = VI.GetForceV( Fx1Pins2 );
	rngVal = VI.GetForceVRange( Fx1Pins2 );
	maxVal = VI.GetClampImax ( Fx1Pins2 );
	minVal = VI.GetClampImin ( Fx1Pins2 );
	CHECK( result2 == true );
	CHECK( forceType == VI_FORCE_V );
	CHECK_CLOSE( -1.5, setVal, 1.0e-6 );
	CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 );
	CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
	CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );

	// ForceI Execute
	ival = -0.005; irange = 0,015;
	result2 = VI.Force ( Fx1Pins2, VI_FORCE_I, ival, irange, 5.5, -1.5 ); //	PASSES
	forceType = VI.GetForceType( Fx1Pins2 );
	setVal = VI.GetForceI( Fx1Pins2 );
	rngVal = VI.GetForceIRange( Fx1Pins2 );
	maxVal = VI.GetClampVmax ( Fx1Pins2 );
	minVal = VI.GetClampVmin ( Fx1Pins2 );
	CHECK( result2 == true );
	CHECK( forceType == VI_FORCE_I );
	CHECK_CLOSE( ival, setVal, 1.0e-6 );
	CHECK_CLOSE( irange, rngVal, 1.0e-6 );
	CHECK_CLOSE( 5.5, maxVal, 1.0e-6 );
	CHECK_CLOSE( -1.5, minVal, 1.0e-6 );

	VI.Connect ( Fx1Pins8, VI_TO_DUT, VI_MODE_LOCAL );
}



TEST( MeasureML )
{
#ifdef	ONLY_RUN_ON_SIM
	if ( UsingTester() ) //	make this a simulator only test - Hardware_Test will deal with a tester
	{
		return;
	}
#endif

	printf ("\n--- MeasureML ---\n\n");

	FloatM1D value;
	FloatM1D volts;
	FloatM1D amps;
	FloatM1D delay;
	UnsignedM1D samples;
	MeasureMethodS measMethod;

	VIFilterTypeM1D filterType;
	FloatM1D filterFreq;

	int nsites = ActiveSites.GetNumSites();

	VI.InitializeMeasure( Fx1Pins8 );
	VI.ClearMeasurements( Fx1Pins8 );

	VI.SetInvalidMeasureValue( Fx1Pins8, -99999.99 );
	value = VI.GetInvalidMeasureValue( Fx1Pins8 );
	CHECK_CLOSE( -99999.99, value, 1.0e-6 );

	VI.SetInvalidMeasureValue( Fx1Pins8, 99999.99 );
	value = VI.GetInvalidMeasureValue( Fx1Pins8 );
	CHECK_CLOSE( 99999.99, value, 1.0e-6 );

	VI.SetInvalidMeasureValue( Fx1Pins8, -19999999.99 );
	value = VI.GetInvalidMeasureValue( Fx1Pins8 );
	CHECK_CLOSE( -19999999.99, value, 1.0e-6 );

	VI.SetMeasureFilter( Fx1Pins8, VI_FILTER_BYPASS, 0.0 );
	filterType = VI.GetMeasureFilterType( Fx1Pins8 );
	filterFreq = VI.GetMeasureFilterFrequency( Fx1Pins8 );
	CHECK( filterType == VI_FILTER_BYPASS );
	CHECK_CLOSE( 0.0, filterFreq, 1.0e-6 );

	VI.SetMeasureFilter( Fx1Pins8, VI_FILTER_LOW_PASS, 10.0 );
	filterType = VI.GetMeasureFilterType( Fx1Pins8 );
	filterFreq = VI.GetMeasureFilterFrequency( Fx1Pins8 );
	CHECK( filterType == VI_FILTER_BYPASS );
	CHECK_CLOSE( 0.0, filterFreq, 1.0e-6 );

	VI.SetMeasureMethod( MEASURE_PARALLEL );
	measMethod = VI.GetMeasureMethod();
	CHECK( measMethod == MEASURE_PARALLEL );

	VI.SetMeasureMethod( MEASURE_SERIAL );
	measMethod = VI.GetMeasureMethod();
	CHECK( measMethod == MEASURE_SERIAL );

	VI.SetMeasureVRange( Fx1Pins8, MAX_V );
	volts = VI.GetMeasureVRange( Fx1Pins8 );
	CHECK_CLOSE( MAX_V, volts, 1.0e-6 );

	VI.SetMeasureIRange( Fx1Pins8, MAX_I );
	amps = VI.GetMeasureIRange( Fx1Pins8 );
	CHECK_CLOSE( MAX_I, amps, 1.0e-6 );

	volts = VI.GetMeasureVRange( Fx1Pins8 );
	if (userValueForVrange) {
	  CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
	}
	amps = VI.GetMeasureIRange( Fx1Pins8 );
	CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
	
	VI.SetMeasureVRange( Fx1Pins8, 6.0 );
	volts = VI.GetMeasureVRange( Fx1Pins8 );
	if (userValueForVrange) {
	  CHECK_CLOSE( 6.0, volts, 1.0e-6 );
	}
	amps = VI.GetMeasureIRange( Fx1Pins8 );
	CHECK_CLOSE( MAX_I, amps, 1.0e-6 );

	VI.SetMeasureIRange( Fx1Pins8, MAX_I );
	amps = VI.GetMeasureIRange( Fx1Pins8 );
	CHECK_CLOSE( MAX_I, amps, 1.0e-6 );

	volts = VI.GetMeasureVRange( Fx1Pins8 );
	if (userValueForVrange) {
	  CHECK_CLOSE( 6.0, volts, 1.0e-6 );
	}
	if (infiniteSamples) {
	  VI.SetMeasureSamples( Fx1Pins8, 1024 );
	  samples = VI.GetMeasureSamples( Fx1Pins8 );
	  CHECK_EQUAL( 1024, samples );
	  
	  VI.SetMeasureSamples( Fx1Pins8, 256000 );
	  samples = VI.GetMeasureSamples( Fx1Pins8 );
	  CHECK_EQUAL( 256000, samples );
	  
	  VI.SetMeasureSamples( Fx1Pins8, 1024000 );
	  samples = VI.GetMeasureSamples( Fx1Pins8 );
	  CHECK_EQUAL( 1024000, samples );
	}
	VI.SetMeasureSamples( Fx1Pins8, 1 );
	samples = VI.GetMeasureSamples( Fx1Pins8 );
	CHECK_EQUAL( 1, samples );
	
	// this is not supposed to do anything for x-series ppmus
	//VI.SetMeasureDelay( Fx1Pins8, 1.0e-5 );
	//delay = VI.GetMeasureDelay( Fx1Pins8 );
	//CHECK_CLOSE( 1.0e-5, delay, 1.0e-9 );

	//VI.SetMeasureDelay( Fx1Pins8, 2.5e-3 );
	//delay = VI.GetMeasureDelay( Fx1Pins8 );
	//CHECK_CLOSE( 2.5e-3, delay, 1.0e-9 );
	
	  
	if ( UsingTester() ) //	make this a simulator only test after this point
	{
		return;
	}

	FloatM1D mySet( 8, 3.33333 );
	FloatM2D vdiff;
	FloatM2D cdiff;

	VI.MeasureVAverage( Fx1Pins8, volts, mySet );
	CHECK_CLOSE( 3.33333, volts, 1.0e-6 );

	mySet = -0.0023;

	VI.MeasureIAverage( Fx1Pins8, amps, mySet );
	CHECK_CLOSE( -0.0023, amps, 1.0e-6 );

#if 0
	VI.MeasureVdiffAverage( Fx1Pins8, Fx1Pins8, vdiff, 2.6 );
	CHECK_CLOSE( 2.6, vdiff, 1.0e-6 );

	VI.MeasureVSamples( Fx1Pins8, vdiff, 2.4 );
	CHECK_CLOSE( 2.4, vdiff, 1.0e-6 );

	VI.MeasureVdiffSamples( Fx1Pins8, Fx1Pins8, vdiff, 2.5 );
	CHECK_CLOSE( 2.5, vdiff, 1.0e-6 );

	VI.MeasureISamples( Fx1Pins8, cdiff, UTL_VOID );
	CHECK_CLOSE( -0.0023, cdiff, 1.0e-6 );
#endif

	VI.StartMeasure( Fx1Pins8, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5.5, 128, 0.0 );
	VIMeasureTypeM1D measType = VI.GetMeasureType( Fx1Pins8 );
	VIMeasureModeM1D measMode = VI.GetMeasureMode( Fx1Pins8 );
	volts = VI.GetMeasureVRange( Fx1Pins8 );
	amps = VI.GetMeasureIRange( Fx1Pins8 );
	samples = VI.GetMeasureSamples( Fx1Pins8 );
	delay = VI.GetMeasureDelay( Fx1Pins8 );
	CHECK_EQUAL( VI_MEASURE_V, measType );
	CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );
	CHECK_CLOSE( 5.5, volts, 1.0e-6 );
	CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
	CHECK_EQUAL( 128, samples );
	//CHECK_CLOSE( 1.0, delay, 1.0e-9 );

	VI.StartMeasure( Fx1Pins8, VI_MEASURE_V, VI_MEASURE_SAMPLES );
	measType = VI.GetMeasureType( Fx1Pins8 );
	measMode = VI.GetMeasureMode( Fx1Pins8 );
	volts = VI.GetMeasureVRange( Fx1Pins8 );
	amps = VI.GetMeasureIRange( Fx1Pins8 );
	samples = VI.GetMeasureSamples( Fx1Pins8 );
	delay = VI.GetMeasureDelay( Fx1Pins8 );
	CHECK_EQUAL( VI_MEASURE_V, measType );
	CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );
	CHECK_CLOSE( 5.5, volts, 1.0e-6 );
	CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
	CHECK_EQUAL( 128, samples );
	//CHECK_CLOSE( 0.0, delay, 1.0e-9 );

	VI.StartMeasure( Fx1Pins8, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.020, 64, 0.25 );
	measType = VI.GetMeasureType( Fx1Pins8 );
	measMode = VI.GetMeasureMode( Fx1Pins8 );
	
	//cout << measMode << endl;
	volts = VI.GetMeasureVRange( Fx1Pins8 );
	amps = VI.GetMeasureIRange( Fx1Pins8 );
	samples = VI.GetMeasureSamples( Fx1Pins8 );
	delay = VI.GetMeasureDelay( Fx1Pins8 );
	CHECK_EQUAL( VI_MEASURE_I, measType );
	CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );
	CHECK_CLOSE( 5.5, volts, 1.0e-6 );
	CHECK_CLOSE( 0.020, amps, 1.0e-6 );
	CHECK_EQUAL( 64, samples );
	//CHECK_CLOSE( 0.25, delay, 1.0e-9 );

   	if (additionalNegativeTests) {
	  VI.StartMeasure( Fx1Pins8, VI_MEASURE_VCHARGE, VI_MEASURE_AVERAGE ); //	FAILS
	  measType = VI.GetMeasureType( Fx1Pins8 );
	  measMode = VI.GetMeasureMode( Fx1Pins8 );
	  //cout << measMode << endl;
	  volts = VI.GetMeasureVRange( Fx1Pins8 );
	  amps = VI.GetMeasureIRange( Fx1Pins8 );
	  samples = VI.GetMeasureSamples( Fx1Pins8 );
	  delay = VI.GetMeasureDelay( Fx1Pins8 );
	  CHECK_EQUAL( VI_MEASURE_I, measType );
	  CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );
	  CHECK_CLOSE( 5.5, volts, 1.0e-6 );
	  CHECK_CLOSE( 0.020, amps, 1.0e-6 );
	  CHECK_EQUAL( 64, samples );
	  //CHECK_CLOSE( 0.25, delay, 1.0e-9 );
	}
	
	VI.StartMeasure( Fx1Pins8, VI_MEASURE_V, VI_MEASURE_AVERAGE );
	measType = VI.GetMeasureType( Fx1Pins8 );
	measMode = VI.GetMeasureMode( Fx1Pins8 );
	volts = VI.GetMeasureVRange( Fx1Pins8 );
	amps = VI.GetMeasureIRange( Fx1Pins8 );
	samples = VI.GetMeasureSamples( Fx1Pins8 );
	delay = VI.GetMeasureDelay( Fx1Pins8 );
	CHECK_EQUAL( VI_MEASURE_V, measType );
	CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );
	CHECK_CLOSE( 5.5, volts, 1.0e-6 );
	CHECK_CLOSE( 0.020, amps, 1.0e-6 );
	CHECK_EQUAL( 64, samples );
	//CHECK_CLOSE( 0.25, delay, 1.0e-9 );

	FloatM1D mySet8( 8, 3.33333 );

	VI.StartMeasure( Fx1Pins8, VI_MEASURE_V, VI_MEASURE_AVERAGE );
	measType = VI.GetMeasureType( Fx1Pins8 );
	measMode = VI.GetMeasureMode( Fx1Pins8 );
	CHECK_EQUAL( VI_MEASURE_V, measType );
	CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );

	VI.InitializeMeasure( Fx1Pins8 );
	measType = VI.GetMeasureType( Fx1Pins8 );
	measMode = VI.GetMeasureMode( Fx1Pins8 );
	CHECK_EQUAL( VI_MEASURE_UNDEFINED, measType );
	CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );

	VI.ClearMeasurements( Fx1Pins8 );

	VI.StartMeasure( Fx1Pins8, VI_MEASURE_V, VI_MEASURE_AVERAGE );
	measType = VI.GetMeasureType( Fx1Pins8 );
	measMode = VI.GetMeasureMode( Fx1Pins8 );
	CHECK_EQUAL( VI_MEASURE_V, measType );
	CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );

	VI.ReadMeasureAverage( Fx1Pins8, volts, 2.3456 );
	CHECK_CLOSE( 2.3456, volts, 1.0e-6 );

	VI.StartMeasure( Fx1Pins8, VI_MEASURE_I, VI_MEASURE_AVERAGE );
	measType = VI.GetMeasureType( Fx1Pins8 );
	measMode = VI.GetMeasureMode( Fx1Pins8 );
	CHECK_EQUAL( VI_MEASURE_I, measType );
	CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );

	VI.ReadMeasureAverage( Fx1Pins8, amps, -0.01357 );
	CHECK_CLOSE( -0.01357, amps, 1.0e-6 );

	FloatM myGangVal( 1.2345 );
	FloatM GangVal;
	VI.ReadMeasureGanged( Fx1Pins8, GangVal, myGangVal );
	CHECK_CLOSE( 1.2345, GangVal, 1.0e-6 );

	IntM1D myCounts( 8, 1234 );
	UnsignedM1D measCount;
	VI.ReadMeasureCount( Fx1Pins8, measCount, myCounts );
	CHECK_EQUAL( 1234, measCount );

	VI.SetMeasureSamples( Fx1Pins8, 128 );
	samples = VI.GetMeasureSamples( Fx1Pins8 );
	CHECK_EQUAL( 128, samples );

	VI.SetMeasureDelay( Fx1Pins8, 1.0e-5 );
	delay = VI.GetMeasureDelay( Fx1Pins8 );
	//CHECK_CLOSE( 1.0e-5, delay, 1.0e-9 );

	VI.ReadMeasureCount( Fx1Pins8, measCount, (UnsignedM1D)UTL_VOID );
	CHECK_EQUAL( 128, measCount );

}

//	#define SHOW_SETTING
//	#define SHOW_RESULT
//	#define SHOW_DIFF


TEST( Hardware_Test )
{
  MAX_V = 13.0; // temporary until constraint problem is resolved
  MAX_I = 0.025; // temporary until constraint problem is resolved
  MIN_I = -0.025; // temporary until constraint problem is resolved
  bool dumpRegisterValues = false;
  int perly=0, ppmucr=0, peminh=0, ppbug=0, ppav=0, cball=0;
  float peppmufv=0, peppmufi=0, peppch=0, peppcl=0, pepmem=0;
  if (onSimulate) // peminh is a format 16 register which doesn't seem to read back correctly in simulate mode
	peminh = 0xBADFFFFF;
  //if ( ! UsingTester() ) //	make this a hardware only test
  //{
  //return;
  //}
  //bool onHardware = true;
  //
  //	checking results loosely as this is not a checker
  //

  
  printf ("\n--- Hardware_Test ---\n\n");

  if (!testingFX2)
	return; // not debugged for FX1 yet.
  
  VIForceTypeM1D forceType;
  VIFilterTypeM1D filterType;
  FloatM1D filterFreq;
  MeasureMethodS measMethod;
  UnsignedM1D samples;
  FloatM1D setVal;
  FloatM1D rngVal;
  
  float setvalue;
  int numPins = Fx1Pins8.GetNumPins();
  
  FloatM1D value ( numPins, 0.0 );
  FloatM1D volts ( numPins, 0.0 );
  FloatM1D amps ( numPins, 0.0 );
  FloatM1D voltOffset ( numPins, 0.0 );
  FloatM1D currOffset ( numPins, 0.0 );
  FloatM1D maxVal ( numPins, 0.0 );
  FloatM1D minVal ( numPins, 0.0 );
  FloatM1D delay ( numPins, 0.0 );
  BoolM1D result1 ( numPins, false );
	 
  FloatM1D simVolts( numPins, -0.33333 );
  FloatM1D simAmps ( numPins, 0.00123 );
			
  FloatM1D myDiff( numPins, 0.0 );
  FloatM1D setPt ( numPins, 0.0 );

  int nsites = ActiveSites.GetNumSites();
	
  DEBUG.Breakpoint("Before Initialize in Hardware_Test","Before Initialize in Hardware_Test");

  VI.Initialize ( Fx1Pins8 );
  
  pepmem = 9999; //don't clear the last value in pepmem, so don't know or care what it is
  if ( testingFX2 && onHardware ) { ppmucr = ppmucr_reset_state; ppbug = 0x542000, peppch = 14.0; peppcl = -2.5; }
  if (simulatorFixedToAllowFullScaleVClampProgramming) {
	if ( testingFX2 && onSimulate ) { ppmucr = ppmucr_reset_state; ppbug = 0x1, peppch = 14.0; peppcl = -2.5; }
  }
  else {
	if ( testingFX2 && onSimulate ) { ppmucr = ppmucr_reset_state; ppbug = 0x1, peppch = 9999; peppcl = 9999; }
  }
  
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  VI.InitializeMeasure( Fx1Pins8 );
  
  //nothing should change
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  VI.ClearMeasurements( Fx1Pins8 );

  VI.SetInvalidMeasureValue( Fx1Pins8, -99000.0 );
  value = VI.GetInvalidMeasureValue( Fx1Pins8 );
  CHECK_CLOSE( -99000.0, value, 1.0e-6 );

  VI.SetMeasureVRange( Fx1Pins8, MAX_V ); // there is only one vrange, so this should never change
  value = VI.GetMeasureVRange( Fx1Pins8 );
  CHECK_CLOSE( MAX_V, value, 1.0e-6 );
#ifdef SHOW_SETTING
  cout << "  VRange = " << value << "\n";
#endif

  VI.SetMeasureIRange( Fx1Pins8, MAX_I );

  value = VI.GetMeasureIRange( Fx1Pins8 );
  CHECK_CLOSE( MAX_I, value, 1.0e-6 );
#ifdef SHOW_SETTING
  cout << "  IRange = " << value << "\n";
#endif

  int nsamples = 100;
  VI.SetMeasureSamples( Fx1Pins8, nsamples );
  if ( onHardware ) { ppav = 0x38000000; } // largest number of samples which is 128
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  samples = VI.GetMeasureSamples( Fx1Pins8 );
  CHECK_EQUAL( nsamples, samples );
#ifdef SHOW_SETTING
  cout << "  Samples = " << samples << "\n\n";
#endif

  float measDelay = 10.0e-6;
  VI.SetMeasureDelay( Fx1Pins8, measDelay );
  delay = VI.GetMeasureDelay( Fx1Pins8 ); // this is not supposed to do anything, and not issue a fault
  FloatM1D zeroDelay ( numPins, 0.0 );
  CHECK_EQUAL( delay, zeroDelay );
#ifdef SHOW_SETTING
  cout << "  Delay = " << delay << "\n\n";
#endif

  // Connect Execute
  VI.Connect ( Fx1Pins8, VI_TO_DUT, VI_MODE_LOCAL );
  ppmucr = ppmucr_FV_MI_25mA_VclampONN_ppmuONN_GoNogoONN; 
  if ( (testingFX1) ) { perly = perly_PPMUclsd_BUSopen_MEASclsd_PEopen; } // 0x45
  if ( (testingFX2) ) { perly = perly_PPMUclsd_BUSopen_MEASclsd_PEclsd; } // 0x45
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

  DEBUG.Breakpoint ("ConnectBKT","Connect Breakpt");

  // Connect Get
  VIConnectPathM1D path = VI.GetConnectPath ( Fx1Pins8 );
  VIConnectModeM1D hsMode = VI.GetConnectMode ( Fx1Pins8 );
  VIConnectModeM1D lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
  CHECK(path == VI_TO_DUT);
  CHECK(hsMode == VI_MODE_LOCAL);
  CHECK(lsMode == VI_MODE_LOCAL);

  // Disconnect
  VI.Disconnect ( Fx1Pins8 );
  if ( testingFX2 | testingFX1 ) { perly = 0x0; ppmucr = ppmucr_FV_MI_25mA_VclampONN_ppmuOFF_GoNogoONN;}
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
	
  path = VI.GetConnectPath ( Fx1Pins8 );
  hsMode = VI.GetConnectMode ( Fx1Pins8 );
  lsMode = VI.GetConnectDZMode ( Fx1Pins8 );
  CHECK(path == VI_DISCONNECTED);
  if (dontUseVImodeVMforDisconnect) {
	CHECK(hsMode == VI_MODE_LOCAL);
	CHECK(lsMode == VI_MODE_LOCAL);
  }
  else {
	CHECK(hsMode == VI_MODE_VM);
	CHECK(lsMode == VI_MODE_LOCAL);
  }

  DIGITAL.Connect ( Fx1Pins8, DIGITAL_DCL_TO_DUT );
  perly = perly_PPMUopen_BUSopen_MEASopen_PEclsd;
  if ( testingFX2) { perly = perly | dcl_active; }
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

  VI.Connect ( Fx1Pins8, VI_TO_DUT, VI_MODE_LOCAL );
  ppmucr = ppmucr_FV_MI_25mA_VclampONN_ppmuONN_GoNogoONN;
  perly = perly_PPMUclsd_BUSopen_MEASclsd_PEclsd; 
  if ( testingFX2 ) { perly = perly | dcl_active; }
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

  DIGITAL.Connect ( Fx1Pins8, DIGITAL_DCL_TO_DUT );
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

  // ForceV Execute
  //
  setvalue = 0.0; 
#ifdef SHOW_SETTING
  cout << "  Set V = " << setvalue << "\n";
#endif
  VI.ForceV ( Fx1Pins8, setvalue );
  if ( testingFX2 || testingFX1 ) {peppmufv = 0.0; ppmucr = ppmucr_FV_MI_25mA_VclampOFF_ppmuONN_GoNogoONN; }
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  forceType = VI.GetForceType( Fx1Pins8 );
  setVal = VI.GetForceV( Fx1Pins8 );
  rngVal = VI.GetForceVRange( Fx1Pins8 );
  CHECK( forceType == VI_FORCE_V );
  CHECK_CLOSE( setvalue, setVal, 1.0e-6 );
  CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 ); //	default range used

  FloatM noValue (UTL_VOID);
  if (onSimulate) {
	VI.MeasureVAverage( Fx1Pins8, volts, noValue ); // causes Read property to be called in sim.  Without the UTL_VOID, it will not be called.
  }
  if (onHardware) {
	VI.MeasureVAverage( Fx1Pins8, volts, simVolts ); 
  }

  if ( testingFX1 || testingFX2) { ppmucr = ppmucr_FV_MV_25mA_VclampOFF_ppmuONN_GoNogoONN; pepmem = 9999; } // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkreg, cannot test 0V or 0A
  // check reg could get fancier, to know what current range it was in, and add an offset tolerance based on that.
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  //voltOffset = volts; // create an offset in case the calibration is way off.
  if (onHardware)
	CHECK_CLOSE( setvalue, volts, 0.1 );
#ifdef SHOW_RESULT
  cout << "  Measure V = " << volts << "\n";
#endif
#ifdef	SHOW_DIFF
  setPt = setvalue;
  myDiff = setPt - volts;
  cout << "  Diff = " << myDiff << "\n";
#endif

  VI.MeasureIAverage( Fx1Pins8, amps, simAmps );
  if ( testingFX1 || testingFX2) { ppmucr = ppmucr_FV_MI_25mA_VclampOFF_ppmuONN_GoNogoONN; pepmem = 9999; } // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkreg, cannot test 0V or 0A
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
#ifdef SHOW_RESULT
  cout << "  Measure I = " << amps << "\n\n";
#endif
	
  // ForceI Execute
  //
  setvalue = 0.0;
#ifdef SHOW_SETTING
  cout << "  Set I = " << setvalue << "\n";
#endif
  VI.ForceI ( Fx1Pins8, setvalue );
  if ( testingFX1 || testingFX2) { ppmucr = ppmucr_FI_MV_02uA_VclampOFF_ppmuONN_GoNogoONN; pepmem = 9999; } // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkreg, cannot test 0V or 0A
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

  forceType = VI.GetForceType( Fx1Pins8 );
  setVal = VI.GetForceV( Fx1Pins8 );
  rngVal = VI.GetForceVRange( Fx1Pins8 );
  CHECK( forceType == VI_FORCE_I );
  CHECK_CLOSE( setvalue, setVal, 1.0e-6 );
  CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 ); //	default range used

  VI.MeasureVAverage( Fx1Pins8, volts, simVolts );
#ifdef SHOW_RESULT
  cout << "  Measure V = " << volts << "\n";
#endif
  // check reg could get fancier, to know what current range it was in, and add an offset tolerance based on that.
  if ( (testingFX2 || testingFX1) ) { ppmucr = ppmucr_FI_MV_02uA_VclampOFF_ppmuONN_GoNogoONN; pepmem = 9999; }// 0x1000 bit changes to measure voltage mode, can't compare 0V since there is only a 20% margin and no offset
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  // SHOULDN'T THIS BE AN ERROR?  SINCE THERE IS A SHARED CURRENT RANGE BETWEEN IMEAS AND IFORCE, YOU SHOULD NOT BE ABLE TO FI / MI SINCE YOU MIGHT CHANGE THE CURRENT RANGE, THUS CHANGE YOUR FORCED CURRENT BY A FACTOR OF 10 OR MORE
  // THE DRIVER COULD POTENTIALLY PROTECT FOR THIS BY CHECKING IF IN FI MODE, THEN NOT DOING A CURRENT RANGE CHANGE IF MI IS DONE
  VI.MeasureIAverage( Fx1Pins8, amps, simAmps );
  if ( testingFX1 || testingFX2) { ppmucr = ppmucr_FI_MI_02uA_VclampOFF_ppmuONN_GoNogoONN; pepmem = 9999; } // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkreg, cannot test 0V or 0A
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

  //currOffset = amps;
  if (onHardware)
	CHECK_CLOSE( 0.0, amps, 1.0e-3 );
#ifdef SHOW_RESULT
  cout << "  Measure I   = " << amps << "\n\n";
  cout << "  Volt Offset = " << voltOffset << "\n";
  cout << "  Curr Offset = " << currOffset << "\n\n";
#endif

  // Force Execute
  //
  setvalue = 3.3;
#ifdef SHOW_SETTING
  cout << "  Set V = " << setvalue << "\n";
#endif
  result1 = VI.Force ( Fx1Pins8, VI_FORCE_V, setvalue, MAX_V, MAX_I, MIN_I ); //	nominal initial values
  if ( testingFX1 || testingFX2) { ppmucr = ppmucr_FV_MI_02uA_VclampOFF_ppmuONN_GoNogoONN; pepmem = 9999; peppmufv = setvalue; } // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkreg, cannot test 0V or 0A
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  forceType = VI.GetForceType( Fx1Pins8 );
  setVal = VI.GetForceV( Fx1Pins8 );
  rngVal = VI.GetForceVRange( Fx1Pins8 );
  maxVal = VI.GetClampImax ( Fx1Pins8 );
  minVal = VI.GetClampImin ( Fx1Pins8 );
  CHECK( result1 == true );
  CHECK( forceType == VI_FORCE_V );
  CHECK_CLOSE( setvalue, setVal, 1.0e-6 );
  CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 );
  CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
  CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );

  VI.MeasureVAverage( Fx1Pins8, volts, simVolts );
  if ( (testingFX2 || testingFX1) && ( onHardware || onSimulate ) ) {ppmucr = ppmucr_FV_MV_02uA_VclampOFF_ppmuONN_GoNogoONN; pepmem = setvalue;}
  if ( onSimulate ) { pepmem = 9999; } // simulator won't measure the value
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  if ( onHardware )
	CHECK_CLOSE( setvalue, volts - voltOffset, fabs( setvalue ) * 0.05 );
#ifdef SHOW_RESULT
  cout << "  Measure V = " << volts - voltOffset << "\n";
#endif
#ifdef	SHOW_DIFF
  setPt = setvalue;
  myDiff = setPt - ( volts - voltOffset );
  cout << "  Diff = " << myDiff << "\n";
#endif

  VI.MeasureIAverage( Fx1Pins8, amps, simAmps );
  if ( testingFX1 || testingFX2) { ppmucr = ppmucr_FV_MI_02uA_VclampOFF_ppmuONN_GoNogoONN; pepmem = 9999; } // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkreg, cannot test 0V or 0A
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
#ifdef SHOW_RESULT
  cout << "  Measure I = " << amps - currOffset << "\n\n";
#endif

  // Force Execute
  //
  setvalue = 1.255;
#ifdef SHOW_SETTING
  cout << "  Set V = " << setvalue << "\n";
#endif
  result1 = VI.Force ( Fx1Pins8, VI_FORCE_V, setvalue, MAX_V, MAX_I, MIN_I ); //	nominal initial values
  
  if ( testingFX1 || testingFX2) { ppmucr = ppmucr_FV_MI_02uA_VclampOFF_ppmuONN_GoNogoONN; pepmem = 9999; peppmufv = setvalue;} // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkreg, cannot test 0V or 0A
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  forceType = VI.GetForceType( Fx1Pins8 );
  setVal = VI.GetForceV( Fx1Pins8 );
  rngVal = VI.GetForceVRange( Fx1Pins8 );
  maxVal = VI.GetClampImax ( Fx1Pins8 );
  minVal = VI.GetClampImin ( Fx1Pins8 );
  CHECK( result1 == true );
  CHECK( forceType == VI_FORCE_V );
  CHECK_CLOSE( setvalue, setVal, 1.0e-6 );
  CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 );
  CHECK_CLOSE( MAX_I, maxVal, 1.0e-6 );
  CHECK_CLOSE( MIN_I, minVal, 1.0e-6 );

  VI.MeasureVAverage( Fx1Pins8, volts, simVolts );
  if ( testingFX1 || testingFX2) { ppmucr = ppmucr_FV_MV_02uA_VclampOFF_ppmuONN_GoNogoONN; pepmem = 9999; pepmem = setvalue;} // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkreg, cannot test 0V or 0A
  if ( onSimulate ) { pepmem = 9999;}
  CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  if ( onHardware )
	CHECK_CLOSE( setvalue, volts - voltOffset, fabs( setvalue ) * 0.05 );
#ifdef SHOW_RESULT
  cout << "  Measure V = " << volts - voltOffset << "\n";
#endif
#ifdef	SHOW_DIFF
  setPt = setvalue;
  myDiff = setPt - ( volts - voltOffset );
  cout << "  Diff = " << myDiff << "\n";
#endif

  VI.MeasureIAverage( Fx1Pins8, amps, simAmps );
  pepmem = 9999;
  ppmucr = 0x0554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
#ifdef SHOW_RESULT
  cout << "  Measure I = " << amps - currOffset << "\n\n";
#endif

  // ForceV Execute
  //
  setvalue = -1.5;
#ifdef SHOW_SETTING
  cout << "  Set V = " << setvalue << "\n";
#endif
  VI.ForceV ( Fx1Pins8, setvalue );
  peppmufv = setvalue;
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  forceType = VI.GetForceType( Fx1Pins8 );
  setVal = VI.GetForceV( Fx1Pins8 );
  rngVal = VI.GetForceVRange( Fx1Pins8 );
  CHECK( forceType == VI_FORCE_V );
  CHECK_CLOSE( setvalue, setVal, 1.0e-5 );
  CHECK_CLOSE( MAX_V, rngVal, 1.0e-5 ); //	default range used

  VI.MeasureVAverage( Fx1Pins8, volts, simVolts );
  pepmem = setvalue;
  ppmucr = 0x1554; // 0x1000 bit changes to measure voltage mode  
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  if ( onHardware )
	CHECK_CLOSE( setvalue, volts - voltOffset, fabs(setvalue) * 0.05 );
#ifdef SHOW_RESULT
  cout << "  Measure V = " << volts - voltOffset << "\n";
#endif
#ifdef	SHOW_DIFF
  setPt = setvalue;
  myDiff = setPt - ( volts - voltOffset );
  cout << "  Diff = " << myDiff << "\n";
#endif

  VI.MeasureIAverage( Fx1Pins8, amps, simAmps );
  pepmem = 9999;
  ppmucr = 0x0554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
#ifdef SHOW_RESULT
  cout << "  Measure I = " << amps - currOffset << "\n\n";
#endif

  // ForceV Execute
  //
  setvalue = -0.25;
#ifdef SHOW_SETTING
  cout << "  Set V = " << setvalue << "\n";
#endif
  VI.ForceV ( Fx1Pins8, setvalue );
  peppmufv = setvalue;
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  forceType = VI.GetForceType( Fx1Pins8 );
  setVal = VI.GetForceV( Fx1Pins8 );
  rngVal = VI.GetForceVRange( Fx1Pins8 );
  CHECK( forceType == VI_FORCE_V );
  CHECK_CLOSE( setvalue, setVal, 1.0e-5 );
  CHECK_CLOSE( MAX_V, rngVal, 1.0e-5 ); //	default range used

  VI.MeasureVAverage( Fx1Pins8, volts, simVolts );
  pepmem = setvalue;
  ppmucr = 0x1554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  if (onHardware)
	CHECK_CLOSE( setvalue, volts - voltOffset, fabs( setvalue ) * 0.10 );
#ifdef SHOW_RESULT
  cout << "  Measure V = " << volts - voltOffset << "\n";
#endif
#ifdef	SHOW_DIFF
  setPt = setvalue;
  myDiff = setPt - ( volts - voltOffset );
  cout << "  Diff = " << myDiff << "\n";
#endif

  VI.MeasureIAverage( Fx1Pins8, amps, simAmps );
  pepmem = 9999;
  ppmucr = 0x0554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
#ifdef SHOW_RESULT
  cout << "  Measure I = " << amps - currOffset << "\n\n";
#endif

  nsamples = 1024;
  if (infiniteSamples) {
	VI.SetMeasureSamples( Fx1Pins8, nsamples );
	samples = VI.GetMeasureSamples( Fx1Pins8 );
	CHECK_EQUAL( nsamples, samples );
#ifdef SHOW_SETTING
	cout << "  Samples = " << samples << "\n\n";
#endif
  }
  
  if ( onSimulate )
	return; // have exercised almost everything, leave the rest for the hardware
  
  // ForceV Execute
  //
  setvalue = -0.0;
#ifdef SHOW_SETTING
  cout << "  Set V = " << setvalue << "\n";
#endif
  VI.ForceV ( Fx1Pins8, setvalue );
  peppmufv = setvalue;
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  forceType = VI.GetForceType( Fx1Pins8 );
  setVal = VI.GetForceV( Fx1Pins8 );
  rngVal = VI.GetForceVRange( Fx1Pins8 );
  CHECK( forceType == VI_FORCE_V );
  CHECK_CLOSE( setvalue, setVal, 1.0e-5 );
  CHECK_CLOSE( MAX_V, rngVal, 1.0e-5 ); //	default range used

  VI.MeasureVAverage( Fx1Pins8, volts, simVolts );
  pepmem = 9999; // can't check zero yet
  ppmucr = 0x1554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  CHECK_CLOSE( setvalue, volts - voltOffset, 20.0e-3 );
#ifdef SHOW_RESULT
  cout << "  Measure V = " << volts - voltOffset << "\n";
#endif
#ifdef	SHOW_DIFF
  setPt = setvalue;
  myDiff = setPt - ( volts - voltOffset );
  cout << "  Diff = " << myDiff << "\n";
#endif

  VI.MeasureIAverage( Fx1Pins8, amps, simAmps );
  pepmem = 9999;
  ppmucr = 0x0554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
#ifdef SHOW_RESULT
  cout << "  Measure I = " << amps - currOffset << "\n\n";
#endif

  // ForceI Execute
  //
  setvalue = -0.0025;
#ifdef SHOW_SETTING
  cout << "  Set I = " << setvalue << "\n";
#endif
  VI.ForceI ( Fx1Pins8, setvalue );
  if ( testingFX1 || testingFX2) { ppmucr = ppmucr_FI_MV_25mA_VclampOFF_ppmuONN_GoNogoONN; pepmem = 9999; peppmufi = setvalue;} // since we are forcing 0, and there is only a 20% tolerance on the measure value in checkreg, cannot test 0V or 0A
  if ( onSimulate ) { pepmem = 9999;}
  if (forceCurrentTenXProblemFixed)
	CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

  forceType = VI.GetForceType( Fx1Pins8 );
  setVal = VI.GetForceI( Fx1Pins8 );
  rngVal = VI.GetForceIRange( Fx1Pins8 );
  CHECK( forceType == VI_FORCE_I );
  CHECK_CLOSE( setvalue, setVal, 1.0e-5 );
  CHECK_CLOSE( MAX_I, rngVal, 1.0e-5 ); //	default range used

  VI.MeasureVAverage( Fx1Pins8, volts, simVolts );
  pepmem = 9999;
  ppmucr = 0x1554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
#ifdef SHOW_RESULT
  cout << "  Measure V = " << volts - voltOffset << "\n";
#endif

  VI.MeasureIAverage( Fx1Pins8, amps, simAmps );
  ppmucr = 0x0554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  //CHECK_CLOSE( setvalue, amps - currOffset, fabs( setvalue ) * 0.05 );
#ifdef SHOW_RESULT
  cout << "  Measure I = " << amps - currOffset << "\n\n";
#endif
#ifdef	SHOW_DIFF
  setPt = setvalue;
  myDiff = setPt - ( amps - currOffset );
  cout << "  Diff = " << myDiff << "\n";
#endif

  // ForceI Execute
  //
  setvalue = 0.01745;
#ifdef SHOW_SETTING
  cout << "  Set I = " << setvalue << "\n";
#endif
  VI.ForceI ( Fx1Pins8, setvalue );
  peppmufi = setvalue;
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  forceType = VI.GetForceType( Fx1Pins8 );
  setVal = VI.GetForceI( Fx1Pins8 );
  rngVal = VI.GetForceIRange( Fx1Pins8 );
  CHECK( forceType == VI_FORCE_I );
  CHECK_CLOSE( setvalue, setVal, 1.0e-5 );
  CHECK_CLOSE( MAX_I, rngVal, 1.0e-5 ); //	default range used

  VI.MeasureVAverage( Fx1Pins8, volts, simVolts );
  ppmucr = 0x1554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
#ifdef SHOW_RESULT
  cout << "  Measure V = " << volts - voltOffset << "\n";
#endif

  VI.MeasureIAverage( Fx1Pins8, amps, simAmps );
  ppmucr = 0x0554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  //CHECK_CLOSE( setvalue, amps - currOffset, fabs( setvalue ) * 0.05 );
#ifdef SHOW_RESULT
  cout << "  Measure I = " << amps - currOffset << "\n\n";
#endif
#ifdef	SHOW_DIFF
  setPt = setvalue;
  myDiff = setPt - ( amps - currOffset );
  cout << "  Diff = " << myDiff << "\n";
#endif

  // ForceI Execute
  //
  setvalue = -0.02134;
#ifdef SHOW_SETTING
  cout << "  Set I = " << setvalue << "\n";
#endif
  VI.ForceI ( Fx1Pins8, setvalue );
  peppmufi = setvalue;
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  forceType = VI.GetForceType( Fx1Pins8 );
  setVal = VI.GetForceI( Fx1Pins8 );
  rngVal = VI.GetForceIRange( Fx1Pins8 );
  CHECK( forceType == VI_FORCE_I );
  CHECK_CLOSE( setvalue, setVal, 1.0e-5 );
  CHECK_CLOSE( MAX_I, rngVal, 1.0e-5 ); //	default range used

  VI.MeasureVAverage( Fx1Pins8, volts, simVolts );
  ppmucr = 0x1554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
#ifdef SHOW_RESULT
  cout << "  Measure V = " << volts - voltOffset << "\n";
#endif

  VI.MeasureIAverage( Fx1Pins8, amps, simAmps );
  ppmucr = 0x0554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  //CHECK_CLOSE( setvalue, amps - currOffset, fabs( setvalue ) * 0.05 );
#ifdef SHOW_RESULT
  cout << "  Measure I = " << amps - currOffset << "\n\n";
#endif
#ifdef	SHOW_DIFF
  setPt = setvalue;
  myDiff = setPt - ( amps - currOffset );
  cout << "  Diff = " << myDiff << "\n";
#endif

  // ForceI Execute
  //
  setvalue = 0.0;
#ifdef SHOW_SETTING
  cout << "  Set I = " << setvalue << "\n";
#endif
  VI.ForceI ( Fx1Pins8, setvalue );
  forceType = VI.GetForceType( Fx1Pins8 );
  setVal = VI.GetForceI( Fx1Pins8 );
  rngVal = VI.GetForceIRange( Fx1Pins8 );
  CHECK( forceType == VI_FORCE_I );
  CHECK_CLOSE( setvalue, setVal, 1.0e-5 );
  CHECK_CLOSE( MAX_I, rngVal, 1.0e-5 ); //	default range used

  VI.MeasureVAverage( Fx1Pins8, volts , simVolts );
  ppmucr = 0x1554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

#ifdef SHOW_RESULT
  cout << "  Measure V = " << volts - voltOffset << "\n";
#endif

  VI.MeasureIAverage( Fx1Pins8, amps, simAmps );
  ppmucr = 0x0554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  CHECK_CLOSE( setvalue, amps - currOffset, 1.0e-3 );
#ifdef SHOW_RESULT
  cout << "  Measure I = " << amps - currOffset << "\n\n";
#endif
#ifdef	SHOW_DIFF
  setPt = setvalue;
  myDiff = setPt - ( amps - currOffset );
  cout << "  Diff = " << myDiff << "\n";
#endif

  ///////////////////////////////////////
  //
  DIGITAL.SetVihVil ( Fx1Pins8, 3.3 V, -0.25 V );
  FloatM1D vih = DIGITAL.GetVih( Fx1Pins8 );
  FloatM1D vil = DIGITAL.GetVil( Fx1Pins8 );
#ifdef SHOW_SETTING
  cout << "  Vih = " << vih << "\n";
  cout << "  Vil = " << vil << "\n\n";
#endif

  //	DIGITAL.Disconnect	( Fx1Pins8, DIGITAL_ALL_PATHS );
  DIGITAL.Connect ( Fx1Pins8, DIGITAL_DCL_TO_DUT );

  //	VI.Disconnect		( Fx1Pins8 );
  VI.Connect ( Fx1Pins8, VI_TO_DUT, VI_MODE_LOCAL );

  DIGITAL.SetDriveMode( Fx1Pins8, DIGITAL_DRV_MODE_HIGH );
  DigitalDrvModeM1D mode = DIGITAL.GetDriveMode( Fx1Pins8 );
#ifdef SHOW_SETTING
  cout << "  DrvMode = " << mode << "\n";
#endif

  VI.MeasureVAverage( Fx1Pins8, volts, simVolts );
  ppmucr = 0x1554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  //CHECK_CLOSE( vih, volts - voltOffset, 200.0e-3 );
#ifdef SHOW_RESULT
  cout << "  Measure V = " << volts - voltOffset << "\n";
#endif

  VI.MeasureIAverage( Fx1Pins8, amps, simAmps );
  ppmucr = 0x0554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  //	CHECK_CLOSE( -2.33333, amps, 1.0e-5 );
#ifdef SHOW_RESULT
  cout << "  Measure I = " << amps - currOffset << "\n\n";
#endif

  DIGITAL.SetDriveMode( Fx1Pins8, DIGITAL_DRV_MODE_LOW );
  mode = DIGITAL.GetDriveMode( Fx1Pins8 );
#ifdef SHOW_SETTING
  cout << "  DrvMode = " << mode << "\n";
#endif

  VI.MeasureVAverage( Fx1Pins8, volts, simVolts );
  ppmucr = 0x1554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  //CHECK_CLOSE( vil, volts - voltOffset, 20.0e-3 );
#ifdef SHOW_RESULT
  cout << "  Measure V = " << volts - voltOffset << "\n";
#endif

  VI.MeasureIAverage( Fx1Pins8, amps, simAmps );
  ppmucr = 0x0554; // 0x1000 bit changes to measure voltage mode
  //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
  
  //	CHECK_CLOSE( -2.33333, amps, 1.0e-5 );
#ifdef SHOW_RESULT
  cout << "  Measure I = " << amps - currOffset << "\n\n";
#endif

  DIGITAL.Disconnect ( Fx1Pins8, DIGITAL_ALL_PATHS );
  VI.Disconnect ( Fx1Pins8 );

#ifdef SHOW_SETTING
  cout << "\n\n";
#endif
	
  DIGITAL.SetDriveMode( Fx1Pins8, DIGITAL_DRV_MODE_OFF );
  CHECK_CLOSE(0.0, amps,  4.0e-6);  // FX1 driver off leakage current is +- 3uA. 50ohm resister is +- 5%
}

//  Without FVLB2 board, this test will return with a missing FVLB2 message.
//  The measured pin is shorted to 50ohm driver of the other pin. This is to check
//  25mA, 2mA, 200uA, 20uA, 2uA. For 20uA range or under, the logics will open
//  the shorted driver relay to get some small leakage current measurement.

TEST( Hardware_Test_Requires_FVLB2 )
{
    int perly=0, ppmucr=0, peminh=0, ppbug=0, ppav=0, cball=0;
    float peppmufv=0, peppmufi=0, peppch=0, peppcl=0, pepmem;
  if (onSimulate) // peminh is a format 16 register which doesn't seem to read back correctly in simulate mode
	peminh = 0xBADFFFFF;

    bool dumpRegisterValues = false;
    const int  numPins = Fx1Pins8.GetNumPins();
    FloatM1D measuredValue( numPins, 0);

    
     if ( ! UsingTester() ) //	make this a hardware only test
     {
        return;
     }
     
     //
     //	checking results loosely as this is not a checker
     //

     printf ("\n--- Hardware_Test_Require_FVLB2 ---\n\n");
	 
     DEBUG.Breakpoint("Enter HardwareTestRequireFVLB2","EnterHWTestRequireFVLB2");

	 int rpPerly=0x1, rpPpmucr=0, rpPeminh=0, rpPpbug=0xBADFFFFF, rpPpav=0xBADFFFFF, rpCball=0;
	 float rpPeppmufv=0, rpPeppmufi=0, rpPeppch=13.25, rpPeppcl=-2.25, rpPepmem=0;
     //
     //  Shorted to ref pins with 0.5V Drive
     //
     VI.Disconnect ( RefFx1Pins8);
     DIGITAL.SetVih( RefFx1Pins8, 0.5 );
     DIGITAL.SetVil( RefFx1Pins8, 0);
     DIGITAL.SetLoadMode( RefFx1Pins8, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetDriveState( RefFx1Pins8, DIGITAL_DRV_STATE_HIGH);
     DIGITAL.Connect( RefFx1Pins8, DIGITAL_DCL_TO_DUT);
/***
	 DIGITAL.SetVil(Fx1Pins8,1.0);
	 DIGITAL.SetVih(Fx1Pins8,1.5);
     DIGITAL.SetLoadMode( Fx1Pins8, DIGITAL_LD_MODE_PGL);
	 DIGITAL.SetIohIol( Fx1Pins8, -50 uA, 50 uA, 0.25 V);
     DIGITAL.Connect( Fx1Pins8, DIGITAL_DCL_TO_DUT);
     DIGITAL.SetDriveMode( Fx1Pins8, DIGITAL_DRV_MODE_OFF );
***/
/****
     //?????????????? ADD FIMV for debug
     //
     //     FI  =  0.00001A
     //     MV  =  0.25V = 0.5 +  0.005*50
     //
     //
	 VI.InitializeMeasure( Fx1Pins8 );
     //dumpreg( Fx1Pins8);

     CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
     VI.ClearMeasurements( Fx1Pins8 );

     //VI.Connect( Fx1Pins8, VI_TO_DUT, VI_MODE_REMOTE);
     VI.Connect( Fx1Pins8, VI_TO_DUT, VI_MODE_LOCAL);
     VI.ForceI ( Fx1Pins8, 0.00001);
	 double vexpect1 = 0.5;
	 VI.MeasureVAverage( Fx1Pins8, measuredValue, vexpect1);
     CHECK_CLOSE( vexpect1, measuredValue, VOLTAGE_EPSILON);
	 printf ("vexpect1 = %f\n", vexpect1);
	 measuredValue.Print();
     dumpreg(Fx1Pins8);
     printf ("End of FNMV\n");
***/

     //?????????????? End of Add FIMV

     VI.Initialize ( Fx1Pins8 );
	 pepmem = 9999; //don't clear the last value in pepmem, so don't know or care what it is
	 if ( testingFX2 && onHardware ) { ppmucr = ppmucr_reset_state; ppbug = 0x542000, peppch = 14.0; peppcl = -2.5; }
	 if (simulatorFixedToAllowFullScaleVClampProgramming) {
	   if ( testingFX2 && onSimulate ) { ppmucr = ppmucr_reset_state; ppbug = 0x1, peppch = 14.0; peppcl = -2.5; }
	 }
	 else {
	   if ( testingFX2 && onSimulate ) { ppmucr = ppmucr_reset_state; ppbug = 0x1, peppch = 9999; peppcl = 9999; }
	 }
     //dumpreg( Fx1Pins8);
     //ppmucr = 0x10554;
     //peppch = 7.0;
     //peppcl = -2.0;
	 
     VI.InitializeMeasure( Fx1Pins8 );
     CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
     //dumpreg( Fx1Pins8);

     //CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
     VI.ClearMeasurements( Fx1Pins8 );

     VI.SetInvalidMeasureValue( Fx1Pins8, -99e3 );
     CHECK_CLOSE( -99e3, VI.GetInvalidMeasureValue( Fx1Pins8 ), 1.0e-6 );


     // Measure Voltage to see if it is shorted
	 
     DEBUG.Breakpoint("Before Connect VI_MODE_VM"," HWTest with FVLB2");
     VI.Connect( Fx1Pins8, VI_TO_DUT, VI_MODE_VM);
     VI.SetMeasureSamples( Fx1Pins8, 10);
     VI.MeasureVAverage( Fx1Pins8, measuredValue, 0.5);
     DEBUG.Breakpoint("After Connect VI_MODE_VM"," HWTest with FVLB2");

     if ( ( measuredValue < FloatM1D( numPins,0.3)) || ( measuredValue > FloatM1D( numPins,0.7)))
     {
        printf (" measuredValue should be close to 0.5V.\n");
        measuredValue.Print();

		perly = perly_PPMUclsd_BUSopen_MEASclsd_PEclsd;
		ppmucr = ppmucr_FV_MV_25mA_VclampONN_ppmuOFF_GoNogoONN;
		ppav = 0x20000000; // 10 averages gets programmed to 16 or 2^4
		//pepmem = 0.5; if the fvlb2 is not installed, this should not generate a test error
        CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );

        printf ("\nFVLB2 board is missing or there is contact problem. Skip this test. \n");
    	return;
     }

     //
     //     FV  =  -0.3              1.0                  0.5              0.5
     //     MI  = (-0.3 - 0.5)/50   (1.0 - 0.5)/50       (0.5 - 0.5)/50    Open Short Relay 
     //            -16mA             10mA                 under 100uA       
     // MIRange:    25mA              2mA                 200uA            20uA      2uA

     int const rangeLen = 6;
     double vforces[rangeLen]     = {    -0.3,    1.0,    0.5,     0.5 ,     0.5,     0  };
     double iranges[rangeLen]     = {  -16e-3,  10e-3,   1e-3,    50e-6,   10e-6,     0  }; // driver should translate into closest spec range
     double ispecranges[rangeLen] = {   25e-3,  25e-3,   2e-3,   200e-6,   20e-6,  2e-6  }; 
     double iexpects[rangeLen]    = {  -16e-3,  10e-3,  50e-6,    30e-6,    5e-6,  1e-6  };
     int    irangebits[rangeLen]  = {   0x500,  0x500,  0x400,    0x300,   0x200, 0x000  };

     VI.Connect( Fx1Pins8, VI_TO_DUT, VI_MODE_LOCAL);

     perly = perly_PPMUclsd_BUSopen_MEASclsd_PEclsd;
     ppav = 0x20000000;

     for (int rdx = 0; rdx < rangeLen; ++rdx)
     {
    	cout << "------ range idx: " << rdx << endl;

        VI.ForceV( Fx1Pins8, vforces[rdx]);
        VI.SetMeasureIRange( Fx1Pins8, iranges[rdx] );
        FloatM1D getforcevs = VI.GetForceV( Fx1Pins8 );
        FloatM1D getiranges = VI.GetMeasureIRange( Fx1Pins8 );
        CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectMode( Fx1Pins8 ) );

        if ( readCurrentRangeGivesHWValue )
        {
             CHECK(getforcevs == vforces[rdx] && getiranges == ispecranges[rdx]);
        }
        //printf ( "getforcevs = ");          getforcevs.Print();
        //printf ( "vforces[rdx] = %f\n",     vforces[rdx]);
        //printf ( "getiranges = ");          getiranges.Print();
        //printf ( "ispecranges[rdx] = %f\n", ispecranges[rdx]);

        if (( -20e-6 < iexpects[rdx] ) && (iexpects[rdx] < 20e-6))  // Get into the small current range, open driver relay of the shorted pin to get leakage
        {                                  // No need to close it again due to current is in decending order
            DIGITAL.Disconnect( RefFx1Pins8, DIGITAL_DCL_TO_DUT);
        }
        else
        { // since the ref pins relays are open, there is nothing driving any longer, so the voltage is indeterminate
            VI.MeasureVAverage( Fx1Pins8, measuredValue, vforces[rdx]);
            CHECK_CLOSE( vforces[rdx], measuredValue, VOLTAGE_EPSILON);
        }
        //printf ("vforces[rdx] = %f\n",      vforces[rdx]);
        //measuredValue.Print();

        VI.MeasureIAverage( Fx1Pins8, measuredValue, iexpects[rdx]);
        peppmufv = vforces[rdx];
        ppmucr = ppmucr_FV_MI_02uA_VclampOFF_ppmuONN_GoNogoONN | irangebits[rdx];
        CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
		//CHECK( checkreg( dumpRegisterValues, RefFx1Pins8, rpPerly, rpPpmucr, rpPepmem, rpPeminh, rpPpbug, rpPpav, rpCball, rpPeppmufv, rpPeppmufi, rpPeppch, rpPeppcl) );
        CHECK_CLOSE( iexpects[rdx], measuredValue, CURRENT_EPSILON);
        //printf ("iexpects[rdx] = %f\n", iexpects[rdx]);
        //measuredValue.Print();
        //printf ("\n\n");
	 }
     //
     //     FI  =  0.005A         
     //     MV  =  0.25V = 0.5 +  0.005*50  
     // 
     //
 	 VI.InitializeMeasure( Fx1Pins8 );
	 ppav = 0x0; // initialize clears out the averages which were programmed above
     //dumpreg( Fx1Pins8);

     VI.ClearMeasurements( Fx1Pins8 );

     VI.Disconnect ( RefFx1Pins8);
     DIGITAL.SetVih( RefFx1Pins8, 0.5 );
     DIGITAL.SetVil( RefFx1Pins8, 0);
     DIGITAL.SetLoadMode( RefFx1Pins8, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetDriveState( RefFx1Pins8, DIGITAL_DRV_STATE_HIGH);
     DIGITAL.Connect( RefFx1Pins8, DIGITAL_DCL_TO_DUT);
	 
     VI.Connect( Fx1Pins8, VI_TO_DUT, VI_MODE_LOCAL);
     VI.ForceI ( Fx1Pins8, 0.005);
     peppmufi = 0.005;
     ppmucr = ppmucr_FI_MV_25mA_VclampOFF_ppmuONN_GoNogoONN;
	 double vexpect = 0.75;
	 VI.MeasureVAverage( Fx1Pins8, measuredValue, vexpect);
	 pepmem = vexpect;
	 if (lastMeasureVWorking) {
	   CHECK( checkreg( dumpRegisterValues, Fx1Pins8, perly, ppmucr, pepmem, peminh, ppbug, ppav, cball, peppmufv, peppmufi, peppch, peppcl) );
	   //CHECK( checkreg( dumpRegisterValues, RefFx1Pins8, rpPerly, rpPpmucr, rpPepmem, rpPeminh, rpPpbug, rpPpav, rpCball, rpPeppmufv, rpPeppmufi, rpPeppch, rpPeppcl) );
	   CHECK_CLOSE( vexpect, measuredValue, VOLTAGE_EPSILON);
	 }
}
/*
TEST ( ForceCurrent_from_one_pin_to_measure_current_of_another )
{
  VI.Disconnect ( Fx1Pins8 );
  VI.Disconnect ( RefFx1Pins8 );
  DIGITAL.Disconnect( RefFx1Pins8, DIGITAL_DCL_TO_DUT);// simulate end of test reset because the HUT is run twice with no end of test reset in between.
  DIGITAL.Disconnect( Fx1Pins8, DIGITAL_DCL_TO_DUT);// simulate end of test reset because the HUT is run twice with no end of test reset in between.
  const int rangeLen = 6;
  double iranges[rangeLen]     = {  -16e-3,  10e-3,   1e-3,    50e-6,   10e-6,     0  }; // driver should translate into closest spec range
  double ispecranges[rangeLen] = {   25e-3,  25e-3,   2e-3,   200e-6,   20e-6,  2e-6  }; 
  double iexpects[rangeLen]    = {  -16e-3,  10e-3,  50e-6,    30e-6,    5e-6,  1e-6  };
  FloatM1D measuredValue( Fx1Pins8.GetNumPins(), 0);
  VI.SetMeasureSamples( Fx1Pins8, 10);
  VI.Connect(RefFx1Pins8, VI_TO_DUT, VI_MODE_LOCAL);
  //VI.Force ( RefFx1Pins8, VI_FORCE_I, iexpects[rangeLen-1], iranges[rangeLen-1], 5.0, 5.0, -2.0, VI_FORCE_APPLY );
  VI.ForceV( RefFx1Pins8, 3.0);
  VI.Connect(Fx1Pins8, VI_TO_DUT, VI_MODE_VM);
  //VI.Force ( Fx1Pins8, VI_FORCE_V, 1.0, 5.0, 0.025, 0.025, -0.025, VI_FORCE_APPLY );
  cout << "FI from Ref pins to MI on pins " << endl;
  DEBUG.Breakpoint("FI from RefFx1Pins8 to MI on Fx1Pins8"," HWTest with FVLB2");

  for (int i = 0; i < rangeLen; i++) {
	//VI.ForceI ( RefFx1Pins8, iexpects[i], iranges[i] );
	//VI.SetMeasureIRange(Fx1Pins8, iranges[i]);
	DEBUG.Breakpoint("Before Meas: FI from RefFx1Pins8 to MI on Fx1Pins8"," HWTest with FVLB2");
	VI.MeasureVAverage( Fx1Pins8, measuredValue, iexpects[i]);
	cout << "expect " << iexpects[i] << ", actual " << measuredValue << endl;
	DEBUG.Breakpoint("After Meas: FI from RefFx1Pins8 to MI on Fx1Pins8"," HWTest with FVLB2");
  }
  
  }
  */
TEST ( faux_end_of_test_reset )
{
  printf ("\n--- Faux End Of Test Reset ---\n\n");
  DIGITAL.Disconnect( RefFx1Pins8, DIGITAL_DCL_TO_DUT);// simulate end of test reset because the HUT is run twice with no end of test reset in between.
  DIGITAL.Disconnect( Fx1Pins8, DIGITAL_DCL_TO_DUT);// simulate end of test reset because the HUT is run twice with no end of test reset in between.
  VI.Disconnect ( Fx1Pins8 );
  VI.Disconnect ( RefFx1Pins8 );

}

