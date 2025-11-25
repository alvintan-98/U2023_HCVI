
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

namespace {
  UTL_DRIVER_MANAGER *dvrMgr;
  PinML OneSite_TwoExp0;
  PinML OneSite_TwoExp1;
  PinML OneSite_TwoExp2;
  PinML OneSite_TwoExp3;
  PinML OneSite_TwoExp4;
  PinML OneSite_TwoExp5;
  PinML OneSite_TwoExp6;
  PinML OneSite_TwoExp7;
  PinML OneSite_TwoExp8;
  PinML OneSite_TwoExp9;
  PinML OneSite_TwoExp10;
  PinML ThirtyTwoSites_TwoExp5;
  PinML ThirtyTwoSites_TwoExp6;
  PinML ThirtyTwoSites_TwoExp7;
  PinML ThirtyTwoSites_TwoExp8;
  PinML ThirtyTwoSites_TwoExp9;
  PinML ThirtyTwoSites_TwoExp10;
}

static bool onHardware = false;
static bool onSimulate = true;
static bool testingFX1 = false;
static bool testingFX2 = false;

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

struct PERF_DATA {
  const char *statement;
  const char *task;
  int numPins;
  int numSites;
  int numChannels;
  int expectedTime;
  int actualTime;
  PERF_DATA ( const char* UTLStatement, const char* driverTask, int pins, int sites, int chans, int expectTime, int actTime)
	: statement(UTLStatement), task(driverTask), numPins(pins), numSites(sites), numChannels(chans), expectedTime(expectTime), actualTime(actTime)
  {}
};
typedef vector<PERF_DATA*> PERF_DATA_LIST;

void examinePerfData(PERF_DATA_LIST *data, int numMeasPerGroup)
{
  vector<PERF_DATA*>::iterator dataIter;
  int countInSet = 0;
  PERF_DATA* tmpDatum;
  PERF_DATA* minDatum = new PERF_DATA(data->front()->statement, data->front()->task, 0, 0, 0, 0, 999);
  
  cout << " statement task pins sites channels expect(uS) actual(us) delta(uS)" << endl;
  for (dataIter = data->begin();
	   dataIter != data->end();
	   dataIter++) {
	tmpDatum = *dataIter;
	if (countInSet == 0) {
	  minDatum->numPins = tmpDatum->numPins;
	  minDatum->numSites = tmpDatum->numSites;
	  minDatum->numChannels = tmpDatum->numChannels;
	  minDatum->expectedTime = tmpDatum->expectedTime;
	  minDatum->actualTime = tmpDatum->actualTime;
	}
	else if (tmpDatum->actualTime < minDatum->actualTime) {
	  minDatum->actualTime = tmpDatum->actualTime;
	}
	countInSet++;
	//cout  << (*dataIter)->statement << " "<< (*dataIter)->task << " "<< (*dataIter)->numPins  << " " << (*dataIter)->numSites << " " << (*dataIter)->numChannels  << " " << (*dataIter)->expectedTime << " " << (*dataIter)->actualTime  << " " << ((*dataIter)->actualTime - (*dataIter)->expectedTime) << endl;
	if (countInSet == numMeasPerGroup) {
	  cout << "min " << minDatum->statement << " "<< minDatum->task << " "<< minDatum->numPins  << " " << minDatum->numSites << " " << minDatum->numChannels  << " " << minDatum->expectedTime << " " << minDatum->actualTime  << " " << (minDatum->actualTime - minDatum->expectedTime) << endl;
	  countInSet = 0;
	  //cout  << (*dataIter)->statement << " "<< (*dataIter)->task << " "<< (*dataIter)->numPins  << " " << (*dataIter)->numSites << " " << (*dataIter)->numChannels  << " " << (*dataIter)->expectedTime << " " << (*dataIter)->actualTime  << " " << ((*dataIter)->actualTime - (*dataIter)->expectedTime) << endl;
	}
  }
  
  // generate data which can graph the delta of performance
}

TEST( ValidPins ) // SHN-refactor add the pins to the instrument specific struct
{
	dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager(); //
    if (UsingTester())
        printf ("\n--- Using tester ---\n");
	else
	    printf ("\n--- Simulating tester ---\n");

    OneSite_TwoExp0 = "OneSite_TwoExp0";
    OneSite_TwoExp1 = "OneSite_TwoExp1";
    OneSite_TwoExp2 = "OneSite_TwoExp2";
    OneSite_TwoExp3 = "OneSite_TwoExp3";
    OneSite_TwoExp4 = "OneSite_TwoExp4";
    OneSite_TwoExp5 = "OneSite_TwoExp5";
    OneSite_TwoExp6 = "OneSite_TwoExp6";
    OneSite_TwoExp7 = "OneSite_TwoExp7";
    OneSite_TwoExp8 = "OneSite_TwoExp8";
    OneSite_TwoExp9 = "OneSite_TwoExp9";
    OneSite_TwoExp10= "OneSite_TwoExp10";
    ThirtyTwoSites_TwoExp5 = "ThirtyTwoSites_TwoExp5";
    ThirtyTwoSites_TwoExp6 = "ThirtyTwoSites_TwoExp6";
    ThirtyTwoSites_TwoExp7 = "ThirtyTwoSites_TwoExp7";
    ThirtyTwoSites_TwoExp8 = "ThirtyTwoSites_TwoExp8";
    ThirtyTwoSites_TwoExp9 = "ThirtyTwoSites_TwoExp9";
    ThirtyTwoSites_TwoExp10= "ThirtyTwoSites_TwoExp10";
	
    CHECK( OneSite_TwoExp0.Valid() );
    CHECK( OneSite_TwoExp1.Valid() );
    CHECK( OneSite_TwoExp2.Valid() );
    CHECK( OneSite_TwoExp3.Valid() );
    CHECK( OneSite_TwoExp4.Valid() );
    CHECK( OneSite_TwoExp5.Valid() );
    CHECK( OneSite_TwoExp6.Valid() );
    CHECK( OneSite_TwoExp7.Valid() );
    CHECK( OneSite_TwoExp8.Valid() );
    CHECK( OneSite_TwoExp9.Valid() );
    CHECK( OneSite_TwoExp10.Valid() );
    CHECK( ThirtyTwoSites_TwoExp5.Valid() );
    CHECK( ThirtyTwoSites_TwoExp6.Valid() );
    CHECK( ThirtyTwoSites_TwoExp7.Valid() );
    CHECK( ThirtyTwoSites_TwoExp8.Valid() );
    CHECK( ThirtyTwoSites_TwoExp9.Valid() );
    CHECK( ThirtyTwoSites_TwoExp10.Valid() );

	printf( "--- Using %d sites ---\n\n", ActiveSites.GetNumSites() );

}
TEST( ForceV_Setup_Performance )
{

  printf ("\n--- ForceV Setup Performance ---\n\n");
  // generate ideal map of what performance should be
  //   simple function of number of register writes
  //   (num pins) * (num reg writes / pin) * (exec time / reg write)
  //   units are integer microseconds
  //   two numbers, one for sim, one for HW
  int numForceVSetupWrites = 6;
  float regWriteExecTime = 2e-6;

  int numPins;
  int numSites = 0;
  SiteIter siter;
  for (siter = ActiveSites.Begin(); !siter.End(); siter++)
	numSites++;
  int numChannels;
  int progDelay;
  int actualTime;
  int expectTime;

  PERF_DATA_LIST *forceVPerfData;
  forceVPerfData = new PERF_DATA_LIST;
  
  const int locActual = 0;
  const int locExpect = 1;
  // measure actual performance at certain points on the map
  LTXC::Cosmos::MicroSecDelay timer1;
  progDelay = (int)1e6; // one second
  const int numMeasPerGroup = 30;

  //const int numPinGroups = 11;
  //PinML pinGroups[numPinGroups] = { OneSite_TwoExp0, OneSite_TwoExp1, OneSite_TwoExp2, OneSite_TwoExp3, OneSite_TwoExp4, OneSite_TwoExp5, OneSite_TwoExp6, OneSite_TwoExp7, OneSite_TwoExp8, OneSite_TwoExp9, OneSite_TwoExp10 };

  const int numPinGroups = 6;
  PinML pinGroups[numPinGroups] = { ThirtyTwoSites_TwoExp5, ThirtyTwoSites_TwoExp6, ThirtyTwoSites_TwoExp7, ThirtyTwoSites_TwoExp8, ThirtyTwoSites_TwoExp9, ThirtyTwoSites_TwoExp10 };

  //const int numPinGroups = 17;
  //PinML pinGroups[numPinGroups] = { OneSite_TwoExp0, OneSite_TwoExp1, OneSite_TwoExp2, OneSite_TwoExp3, OneSite_TwoExp4, OneSite_TwoExp5, OneSite_TwoExp6, OneSite_TwoExp7, OneSite_TwoExp8, OneSite_TwoExp9, OneSite_TwoExp10,ThirtyTwoSites_TwoExp5, ThirtyTwoSites_TwoExp6, ThirtyTwoSites_TwoExp7, ThirtyTwoSites_TwoExp8, ThirtyTwoSites_TwoExp9, ThirtyTwoSites_TwoExp10 };

  cout << dec; // switch to decimal output

  for (int i = 0; i < numPinGroups; i++) {
	for (int j = 0; j < numMeasPerGroup; j++) { // make 30 measurements so can find smallest and find std dev
	  VI.Disconnect(pinGroups[i]);

	  timer1 = progDelay;
	  VI.ForceV( pinGroups[i], 1.0 );	  
	  actualTime = progDelay - timer1.remaining();

	  numPins = pinGroups[i].GetNumPins();
	  numChannels = numPins * numSites;
	  expectTime = (int)(numChannels * numForceVSetupWrites * (regWriteExecTime * 1e6));
	  //cout << "actual=" << actualTime << "uS, expect=" << expectTime << "uS, delta=" << (actualTime - expectTime) << "uS" << endl;
	  forceVPerfData->push_back( new PERF_DATA("VI.ForceV", "UTL_VI_FORCEV_TASK", numPins, numSites, numChannels, expectTime, actualTime));
	}
  }
  examinePerfData(forceVPerfData, numMeasPerGroup);
}

TEST( Connect_Setup_Performance )
{
  printf ("\n--- Connect Setup Performance ---\n\n");
  // generate ideal map of what performance should be
  //   simple function of number of register writes
  //   (num pins) * (num reg writes / pin) * (exec time / reg write)
  //   units are integer microseconds
  //   two numbers, one for sim, one for HW
  int numConnectSetupWrites = 2;
  float regWriteExecTime = 2e-6;

  int numPins;
  int numSites = 0;
  SiteIter siter;
  for (siter = ActiveSites.Begin(); !siter.End(); siter++)
	numSites++;
  int numChannels;
  int progDelay;
  int actualTime;
  int expectTime;

  PERF_DATA_LIST *connectSetupPerfData;
  connectSetupPerfData = new PERF_DATA_LIST;
  
  const int locActual = 0;
  const int locExpect = 1;
  // measure actual performance at certain points on the map
  LTXC::Cosmos::MicroSecDelay timer1;
  progDelay = (int)1e6; // one second
  const int numMeasPerGroup = 30;
  
  //const int numPinGroups = 11;
  //PinML pinGroups[numPinGroups] = { OneSite_TwoExp0, OneSite_TwoExp1, OneSite_TwoExp2, OneSite_TwoExp3, OneSite_TwoExp4, OneSite_TwoExp5, OneSite_TwoExp6, OneSite_TwoExp7, OneSite_TwoExp8, OneSite_TwoExp9, OneSite_TwoExp10 };

  const int numPinGroups = 6;
  PinML pinGroups[numPinGroups] = { ThirtyTwoSites_TwoExp5, ThirtyTwoSites_TwoExp6, ThirtyTwoSites_TwoExp7, ThirtyTwoSites_TwoExp8, ThirtyTwoSites_TwoExp9, ThirtyTwoSites_TwoExp10 };

  cout << dec; // switch to decimal output

  for (int i = 0; i < numPinGroups; i++) {
	for (int j = 0; j < numMeasPerGroup; j++) { // make 30 measurements so can find smallest and find std dev

	  timer1 = progDelay;
	  VI.Connect( pinGroups[i], VI_TO_DUT, VI_MODE_LOCAL );
	  actualTime = progDelay - timer1.remaining();
	  
	  numPins = pinGroups[i].GetNumPins();
	  numChannels = numPins * numSites;
	  expectTime = (int)(numChannels * numConnectSetupWrites * (regWriteExecTime * 1e6));
	  //cout << "actual=" << actualTime << "uS, expect=" << expectTime << "uS, delta=" << (actualTime - expectTime) << "uS" << endl;
	  connectSetupPerfData->push_back( new PERF_DATA("VI.Connect", "VI_TO_DUT/VI_MODE_LOCAL", numPins, numSites, numChannels, expectTime, actualTime));
	}
  }
  examinePerfData(connectSetupPerfData, numMeasPerGroup);
}

// check measurement performance
TEST( Measure_Average_Performance )
{
  printf ("\n--- Measure Average Performance ---\n\n");
  // generate ideal map of what performance should be
  //   simple function of number of register writes
  //   (num pins) * (num reg writes / pin) * (exec time / reg write)
  //   units are integer microseconds
  //   two numbers, one for sim, one for HW
  int numForceVSetupWrites = 6;
  float regWriteExecTime = 2e-6;

  int numPins;
  int numSites = 0;
  SiteIter siter;
  for (siter = ActiveSites.Begin(); !siter.End(); siter++)
	numSites++;
  int numChannels;
  int progDelay;
  int actualTime;
  int expectTime;

  PERF_DATA_LIST *measureVPerfData;
  measureVPerfData = new PERF_DATA_LIST;
  
  const int locActual = 0;
  const int locExpect = 1;
  // measure actual performance at certain points on the map
  LTXC::Cosmos::MicroSecDelay timer1;
  progDelay = (int)1e6; // one second
  const int numMeasPerGroup = 30;

  //const int numPinGroups = 11;
  //PinML pinGroups[numPinGroups] = { OneSite_TwoExp0, OneSite_TwoExp1, OneSite_TwoExp2, OneSite_TwoExp3, OneSite_TwoExp4, OneSite_TwoExp5, OneSite_TwoExp6, OneSite_TwoExp7, OneSite_TwoExp8, OneSite_TwoExp9, OneSite_TwoExp10 };

  const int numPinGroups = 6;
  PinML pinGroups[numPinGroups] = { ThirtyTwoSites_TwoExp5, ThirtyTwoSites_TwoExp6, ThirtyTwoSites_TwoExp7, ThirtyTwoSites_TwoExp8, ThirtyTwoSites_TwoExp9, ThirtyTwoSites_TwoExp10 };

  FloatM1D measuredValue;
  FloatM measureRange;
  void (*ptr2UTLStatement) (const PinML&, FloatM1D&, const FloatM&);
  ptr2UTLStatement = VI.MeasureVAverage;

  
  for (int i = 0; i < numPinGroups; i++) {
	measuredValue = FloatM1D(pinGroups[i].GetNumPins());
	measureRange = FloatM(UTL_VOID); // will execute ReadMeasure in sim if pass UTL_VOID
	numPins = pinGroups[i].GetNumPins();
	numChannels = numPins * numSites;
	expectTime = (int)(numChannels * numForceVSetupWrites * (regWriteExecTime * 1e6));
	
	for (int j = 0; j < numMeasPerGroup; j++) { // make 30 measurements so can find smallest and find std dev
	  timer1 = progDelay;
	  //VI.MeasureVAverage( pinGroups[i], measuredValue, measureRange );
	  (ptr2UTLStatement) ( pinGroups[i], measuredValue, measureRange);
	  actualTime = progDelay - timer1.remaining();
	  measureVPerfData->push_back( new PERF_DATA("VI.MeasureVAverage", "not sure", numPins, numSites, numChannels, expectTime, actualTime));
	}
  }
  examinePerfData(measureVPerfData, numMeasPerGroup);

  
}
