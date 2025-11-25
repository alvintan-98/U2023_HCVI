
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "FX1_tester_specific.hxx" // for register names, e.g. PERLY
#include <dev/UTLDigitalSupport.h> // for evRead()
#include <math.h>

using namespace std;


namespace {
  UTL_DRIVER_MANAGER *dvrMgr;
  PinML OneSite_1Pin;
  PinML OneSite_1Pin_Plus;
  PinML OneSite_2Pins_Plus;
  PinML OneSite_4Pins_Plus;
  PinML OneSite_8Pins_Plus;
  PinML OneSite_16Pins_Plus;
  PinML OneSite_32Pins_Plus;
  PinML OneSite_64Pins_Plus;
  PinML MaxSites_1Pin;
  PinML MaxSites_1Pin_Plus;
  PinML MaxSites_2Pins_Plus;
  PinML MaxSites_4Pins_Plus;
  PinML MaxSites_8Pins_Plus;
  PinML MaxSites_16Pins_Plus;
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
  PERF_DATA minDatum(data->front()->statement, data->front()->task, 0, 0, 0, 0, 999);
  
  cout << " statement task pins sites channels expect(uS) actual(us) delta(uS)" << endl;
  for (dataIter = data->begin();
	   dataIter != data->end();
	   dataIter++) {
	tmpDatum = *dataIter;
	if (countInSet == 0) {
	  minDatum.numPins = tmpDatum->numPins;
	  minDatum.numSites = tmpDatum->numSites;
	  minDatum.numChannels = tmpDatum->numChannels;
	  minDatum.expectedTime = tmpDatum->expectedTime;
	  minDatum.actualTime = tmpDatum->actualTime;
	}
	else if (tmpDatum->actualTime < minDatum.actualTime) {
	  minDatum.actualTime = tmpDatum->actualTime;
	}
	countInSet++;
	//cout  << (*dataIter)->statement << " "<< (*dataIter)->task << " "<< (*dataIter)->numPins  << " " << (*dataIter)->numSites << " " << (*dataIter)->numChannels  << " " << (*dataIter)->expectedTime << " " << (*dataIter)->actualTime  << " " << ((*dataIter)->actualTime - (*dataIter)->expectedTime) << endl;
	if (countInSet == numMeasPerGroup) {
	  cout << "min " << minDatum.statement << " "<< minDatum.task << " "<< minDatum.numPins  << " " << minDatum.numSites << " " << minDatum.numChannels  << " " << minDatum.expectedTime << " " << minDatum.actualTime  << " " << (minDatum.actualTime - minDatum.expectedTime) << endl;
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

    OneSite_1Pin = "PG_OneSite_1Pin";
    OneSite_1Pin_Plus = "PG_OneSite_1Pin_Plus";
    OneSite_2Pins_Plus = "PG_OneSite_2Pins_Plus";
    OneSite_4Pins_Plus = "PG_OneSite_4Pins_Plus";
    OneSite_8Pins_Plus = "PG_OneSite_8Pins_Plus";
    OneSite_16Pins_Plus = "PG_OneSite_16Pins_Plus";
    OneSite_32Pins_Plus = "PG_OneSite_32Pins_Plus";
    OneSite_64Pins_Plus = "PG_OneSite_64Pins_Plus";
    MaxSites_1Pin = "PG_MaxSites_1Pin";
    MaxSites_1Pin_Plus = "PG_MaxSites_1Pin_Plus";
    MaxSites_2Pins_Plus = "PG_MaxSites_2Pins_Plus";
    MaxSites_4Pins_Plus = "PG_MaxSites_4Pins_Plus";
    MaxSites_8Pins_Plus = "PG_MaxSites_8Pins_Plus";
    MaxSites_16Pins_Plus= "PG_MaxSites_16Pins_Plus";
	
    CHECK( OneSite_1Pin.Valid() );
    CHECK( OneSite_1Pin_Plus.Valid() );
    CHECK( OneSite_2Pins_Plus.Valid() );
    CHECK( OneSite_4Pins_Plus.Valid() );
    CHECK( OneSite_8Pins_Plus.Valid() );
    CHECK( OneSite_16Pins_Plus.Valid() );
    CHECK( OneSite_32Pins_Plus.Valid() );
    CHECK( OneSite_64Pins_Plus.Valid() );
    CHECK( MaxSites_1Pin.Valid() );
    CHECK( MaxSites_1Pin_Plus.Valid() );
    CHECK( MaxSites_2Pins_Plus.Valid() );
    CHECK( MaxSites_4Pins_Plus.Valid() );
    CHECK( MaxSites_8Pins_Plus.Valid() );
    CHECK( MaxSites_16Pins_Plus.Valid() );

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
  for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
	numSites++;
  int numChannels;
  int progDelay;
  int actualTime;
  int expectTime;

  PERF_DATA_LIST forceVPerfData;
  const int locActual = 0;
  const int locExpect = 1;
  // measure actual performance at certain points on the map
  LTXC::Cosmos::MicroSecDelay timer1;
  progDelay = (int)1e6; // one second
  const int numMeasPerGroup = 30;

  //const int numPinGroups = 8;
  //PinML pinGroups[numPinGroups] = { OneSite_1Pin, OneSite_1Pin_Plus, OneSite_2Pins_Plus, OneSite_4Pins_Plus, OneSite_8Pins_Plus, OneSite_16Pins_Plus, OneSite_32Pins_Plus, OneSite_64Pins_Plus };

  const int numPinGroups = 6;
  PinML pinGroups[numPinGroups] = { MaxSites_1Pin, MaxSites_1Pin_Plus, MaxSites_2Pins_Plus, MaxSites_4Pins_Plus, MaxSites_8Pins_Plus, MaxSites_16Pins_Plus };

  //const int numPinGroups = 14;
  //PinML pinGroups[numPinGroups] = { OneSite_1Pin, OneSite_1Pin_Plus, OneSite_2Pins_Plus, OneSite_4Pins_Plus, OneSite_8Pins_Plus, OneSite_16Pins_Plus, OneSite_32Pins_Plus, OneSite_64Pins_Plus, MaxSites_1Pin, MaxSites_1Pin_Plus, MaxSites_2Pins_Plus, MaxSites_4Pins_Plus, MaxSites_8Pins_Plus, MaxSites_16Pins_Plus };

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
	  forceVPerfData.push_back( new PERF_DATA("VI.ForceV", "UTL_VI_FORCEV_TASK", numPins, numSites, numChannels, expectTime, actualTime));
	}
  }
  examinePerfData(&forceVPerfData, numMeasPerGroup);

  for (PERF_DATA_LIST::iterator itr=forceVPerfData.begin(); itr != forceVPerfData.end(); itr++)
	  delete *itr;
  forceVPerfData.clear();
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
  for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
	numSites++;
  int numChannels;
  int progDelay;
  int actualTime;
  int expectTime;

  PERF_DATA_LIST connectSetupPerfData;
  const int locActual = 0;
  const int locExpect = 1;
  // measure actual performance at certain points on the map
  LTXC::Cosmos::MicroSecDelay timer1;
  progDelay = (int)1e6; // one second
  const int numMeasPerGroup = 30;
  
  //const int numPinGroups = 8;
  //PinML pinGroups[numPinGroups] = { OneSite_1Pin, OneSite_1Pin_Plus, OneSite_2Pins_Plus, OneSite_4Pins_Plus, OneSite_8Pins_Plus, OneSite_16Pins_Plus, OneSite_32Pins_Plus, OneSite_64Pins_Plus };

  const int numPinGroups = 6;
  PinML pinGroups[numPinGroups] = { MaxSites_1Pin, MaxSites_1Pin_Plus, MaxSites_2Pins_Plus, MaxSites_4Pins_Plus, MaxSites_8Pins_Plus, MaxSites_16Pins_Plus };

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
	  connectSetupPerfData.push_back( new PERF_DATA("VI.Connect", "VI_TO_DUT/VI_MODE_LOCAL", numPins, numSites, numChannels, expectTime, actualTime));
	}
  }
  examinePerfData(&connectSetupPerfData, numMeasPerGroup);

  for (PERF_DATA_LIST::iterator itr=connectSetupPerfData.begin(); itr != connectSetupPerfData.end(); itr++)
	  delete *itr;
  connectSetupPerfData.clear();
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
  for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
	numSites++;
  int numChannels;
  int progDelay;
  int actualTime;
  int expectTime;

  PERF_DATA_LIST measureVPerfData;
  const int locActual = 0;
  const int locExpect = 1;
  // measure actual performance at certain points on the map
  LTXC::Cosmos::MicroSecDelay timer1;
  progDelay = (int)1e6; // one second
  const int numMeasPerGroup = 30;

  //const int numPinGroups = 8;
  //PinML pinGroups[numPinGroups] = { OneSite_1Pin, OneSite_1Pin_Plus, OneSite_2Pins_Plus, OneSite_4Pins_Plus, OneSite_8Pins_Plus, OneSite_16Pins_Plus, OneSite_32Pins_Plus, OneSite_64Pins_Plus };

  const int numPinGroups = 6;
  PinML pinGroups[numPinGroups] = { MaxSites_1Pin, MaxSites_1Pin_Plus, MaxSites_2Pins_Plus, MaxSites_4Pins_Plus, MaxSites_8Pins_Plus, MaxSites_16Pins_Plus };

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
	  measureVPerfData.push_back( new PERF_DATA("VI.MeasureVAverage", "not sure", numPins, numSites, numChannels, expectTime, actualTime));
	}
  }
  examinePerfData(&measureVPerfData, numMeasPerGroup);

  for (PERF_DATA_LIST::iterator itr=measureVPerfData.begin(); itr != measureVPerfData.end(); itr++)
	  delete *itr;
  measureVPerfData.clear();
}


