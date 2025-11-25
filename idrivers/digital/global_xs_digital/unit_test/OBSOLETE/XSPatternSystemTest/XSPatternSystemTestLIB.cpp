
//
// Copyright (C) LTX Corporation  2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Stuart Nelson
// Module:      XSTestPatternSystemLIB.cpp
// Created:     June 12, 2011
//
// Description:
//
////////////////////////////////////////////////////////////////////////////////
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#define SHOW_PATTERN_DETAILS 0

#include <TestProg.hxx>
// #include <hwp.h>
#include <PatSetup.hxx>
#include <evIterator.hxx>
#include <FX1_stage_dependencies.h>
#include <register_names.h>
#include <reg_arrays.h>
#include <rtts_stubs.h>
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <dev/UTLBurstSupport.h>
#include "XS_WFCompiler.h"

#include <unit_test/LtxUtso.h>

#include "PatTestUtil.h"
#include "target_name.h"

#include <cosmlib/time/MicroSecDelay.h>
#include "TIPattern.hxx"
#include "UTL_OA_Pattern.h"
using namespace std;

// *****************************************************************************
// put these class methods here until a better place can be found
DigitalPatternTestSupport::DigitalPatternTestSupport( const char *pattern_name )
{
  printFailingPattern = true;
  PatName = pattern_name;
  connectedToTester = evc_RunTime::ConnectedToTester();
  //Pattern tmpPat(PatName);
  Pat = *(new Pattern(PatName));
  myPins = Pat.GetPatternPins();
  int i;
  for (i = 0; i < 16; i++) // setup drive to compare mapping.  This assumes FVLB2.  A loadboard could be added to the constructor arguments if necessary.
	D2C[i] = i + 16;
  for (i = 0; i < 1024; i++)
	perChanFails[i] = *(new UnsignedM(0));
  // setup the mapping from pattern character to opposite pattern character, e.g. 'H' to 'L'
  for (i = 0; i < sizeof(MSDIExpect)/sizeof(MSDIExpect[0]); i++) {
	changeMap[MSDIExpect[i].Drive] = MSDIExpect[i].DriveChange;
	changeMap[MSDIExpect[i].Compare] = MSDIExpect[i].CompareChange;
  } // keep this simple to start with. The map changeMap can be made more complex if necessar
  patChanges = new PatternChangeSet( PatName, BUILD_ID );
  NumFails = getExpectedFailCount();
#if SHOW_PATTERN_DETAILS
  if (NumFails > 0) {
	cout << "pattern " << pattern_name << " started with " << NumFails << " fails" << endl;
	Print();
  }
#endif
  burst();
  srand(time(0)); // seed the random number generator so it doesn't run the same pseudo random numbers each time.
  expectedCycleCount = -1;
}

void DigitalPatternTestSupport::burst()
{
  DIGITAL.TestPattern(PatName);
}

void DigitalPatternTestSupport::validate( const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
  printFailingPattern = true;
  validateTestResult(m_details, testResults_);
  if (connectedToTester) {
	validateCycleCount(m_details, testResults_);
  }
  validateFailCount(m_details, testResults_);
}

void DigitalPatternTestSupport::validateTestResult( const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_){
  if (!connectedToTester) {
	expectedTestResult = TM_PASS;
  }
  TMResultM actualTestResult = DIGITAL.TestPattern(PatName);
  CHECK(actualTestResult == expectedTestResult);
  if (actualTestResult != expectedTestResult) {
	cout << "    Pass/Fail status = " << actualTestResult << ", Expected = " << expectedTestResult << endl;
	if (printFailingPattern) {
	  Print();
	  printFailingPattern = false;
	}
  }
}

void DigitalPatternTestSupport::validateCycleCount( const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_){
  int32 reg_err_flag = 0;
  int32 cycleCount = tr_read_int(0, TSTCA, ~0, &reg_err_flag);
  CHECK(cycleCount == expectedCycleCount);
  if (cycleCount != expectedCycleCount) {
	cout << "    executed cycle count = " << cycleCount << ", Expected = " << expectedCycleCount << endl;
	if (printFailingPattern) {
	  Print();
	  printFailingPattern = false;
	}
  }
}
void DigitalPatternTestSupport::validateFailCount( const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_){
  UnsignedM1D failCounts(0);
  UnsignedM failCount(0);
  UnsignedM expectFailsCount(0);
  DigitalCounterS counterType;
  counterType = DIGITAL_FAIL_COUNTER;
  UnsignedM simulatedFailsCount(7793);
  UnsignedM simulatedFailCount(0);
  
  DIGITAL.ReadCounter(myPins, counterType, failCounts, simulatedFailsCount);

  PinMLIter iter;
  PinM tmpPin;
  int pinIndex = 0;
  for (iter = myPins.Begin(); !iter.End(); ++iter) {
	tmpPin = *iter;
	if (!connectedToTester) {
	  simulatedFailCount = perChanFails[pinIndex];
	}
	DIGITAL.ReadCounter(tmpPin, counterType, failCount, simulatedFailCount);
	expectFailsCount = perChanFails[pinIndex];
	CHECK ( failCount == expectFailsCount );
	if (failCount != expectFailsCount) {
	  cout << "      actual fail count " << failCount << ", Expected = " << expectFailsCount << " for pin index " << pinIndex << " from UnsignedM " << endl;
	  if (printFailingPattern) {
		Print();
		printFailingPattern = false;
	  }
	}

	if (connectedToTester) {
	  CHECK ( failCounts[pinIndex] == expectFailsCount );
	  if (failCounts[pinIndex] != expectFailsCount) {
		cout << "      actual fail count " << failCounts[pinIndex] << ", Expected = " << expectFailsCount << " for pin index " << pinIndex << " from UnsignedM1d " << endl;
		if (printFailingPattern) {
		  Print();
		  printFailingPattern = false;
		}
	  }
	}
	else {
	  CHECK ( failCounts[pinIndex] == simulatedFailsCount );
	  if (failCounts[pinIndex] != simulatedFailsCount) {
		cout << "      actual fail count " << failCounts[pinIndex] << ", Expected = " << simulatedFailsCount << " for pin index " << pinIndex << " from UnsignedM1d " << endl;
		if (printFailingPattern) {
		  Print();
		  printFailingPattern = false;
		}
	  }
	}
  	pinIndex++;
  }
}

bool DigitalPatternTestSupport::GetStat(char dr, char cp, char &dlchar)
{
  for (int ii = 0; ii < sizeof(MSDIExpect)/sizeof(MSDIExpect[0]); ii++) {
	if ((MSDIExpect[ii].Drive == dr) && (MSDIExpect[ii].Compare == cp)) {
	  dlchar = (MSDIExpect[ii].Pass) ? MSDIExpect[ii].PChar : MSDIExpect[ii].FChar;
	  return MSDIExpect[ii].Pass;
	}
  }
  dlchar = '.';
  return true;
}
void DigitalPatternTestSupport::Print( ){
  Print(patChanges);
}
void DigitalPatternTestSupport::Print( PatternChangeSet *pattern_changes )
{
  PatChange *tmpChange;
  PatFail *tmpFail;
  cout << "pattern name: " << pattern_changes->patName  << endl << "build: " << pattern_changes->buildName << endl;
  cout << "Pattern changes are in format: (vector, pin, before, after)" << endl;
  for (int i = 0; i < pattern_changes->changeList->size(); i++) {
	tmpChange = pattern_changes->changeList->at(i);
	cout << "(" << tmpChange->vec << "," << tmpChange->pin << "," << tmpChange->before << "," << tmpChange->after << "), ";
  }
  cout << endl << "Pattern fails are in format: (vector, cycle, expect, actual, fail mask)" << endl;
  for (int i = 0; i < pattern_changes->failList->size(); i++) {
	tmpFail = pattern_changes->failList->at(i);
	cout << "(" << tmpFail->vec << ", " << tmpFail->cycle << ", \"" << tmpFail->expect << "\", \"" <<tmpFail->actual << "\", " << hex << tmpFail->pinMask << dec << ")" << endl;
  }
  cout << endl << "pin Index: per chan fail count (multiple sites)" << endl;
  for (int i = 0; i < myPins.GetNumPins(); i++) {
	cout << i << ": " << perChanFails[i] << endl;
  }
  cout << endl;
}

void DigitalPatternTestSupport::insertRandomChanges( int number_of_changes, DPTS_CHANGE_TYPES changeType )
{
  int nvecs = Pat.GetNumberOfVectors();
  int randomVecNum = -1;
  int randomVecCharNum;
  StringS vecStr;
  char randomVecChar;

  // first clear out the previous list of changes.  If the previous set failed, they will have been written out so it the change set can be duplicated
  patChanges->changeList->clear();
#if SHOW_PATTERN_DETAILS
  for (int i = 0; i < nvecs; i++) {
	cout << i << " " <<  Pat.GetAliasData(i) << endl;
  }
  cout << "changed vectors" << endl;
#endif
  for (int i = 0; i < number_of_changes; i++) {
	randomVecNum = rand() % nvecs;
	vecStr = Pat.GetAliasData(randomVecNum);
	randomVecCharNum = rand() % vecStr.Length();
	randomVecChar = vecStr[randomVecCharNum];
	patChanges->changeList->push_back(new PatChange(randomVecNum, randomVecCharNum, randomVecChar, changeMap[randomVecChar]));
	//cout << "(" << randomVecNum << "," << randomVecCharNum << "," << randomVecChar<< "," << changeMap[randomVecChar] << "), ";
	vecStr[randomVecCharNum] = changeMap[randomVecChar];
#if SHOW_PATTERN_DETAILS
	cout << randomVecNum << " " << vecStr << endl;
	cout << randomVecNum << " ";
	for (int j = 0; j < randomVecCharNum; j++) {
	  cout << " ";
	}
	cout << "^" << endl;
#endif
	const char *tmpStr = (const char *)vecStr; // hack to workaround problem of first time SetAliasData is called, the vector isn't actually changed.
	Pat.SetAliasData(randomVecNum, tmpStr);
  }
  expectedFailCount = getExpectedFailCount();
  
#if SHOW_PATTERN_DETAILS
  Print(patChanges);
  for (int i = 0; i < nvecs; i++) {
	cout << i << " " <<Pat.GetAliasData(i) << endl;
  }
  cout << "Expect " << expectedFailCount << " Fails " << endl;
#endif
}

int DigitalPatternTestSupport::getExpectedFailCount()
{
  FailCycles.clear();
  FailVec.clear();
  FailPinMask.clear();
  FailDLStr.clear();
  patChanges->failList->clear();
  for (int i = 0; i < 1024; i++) { // set all the fails to zero since we are going to go through the entire pattern
	perChanFails[i] = 0;
  }
  //if (PatName != NULL) {
  //Pattern Pat(PatName);
  if (Pat.Valid()) {
	int npins = 0;
	for (std::map<int, int>::const_iterator it = D2C.begin(); it != D2C.end(); ++it) {
	  if (it -> first >= npins)
		npins = it -> first + 1;
	  if (it -> second >= npins)
		npins = it -> second + 1;
	}
	int nvecs = Pat.GetNumberOfVectors();
	int nfails = 0;
	int cycle = 1;
	for (int vec = 0; vec < nvecs; vec++) {
	  int rpt_val = 1;
	  StringS UInst = Pat.GetMicroInstruction(vec);
	  char ubuff[1024];
	  strcpy(ubuff, (const char *)UInst);
	  char *repeat = strstr(ubuff, "RPT");
	  if (repeat != NULL) {
		rpt_val = atoi(repeat + 4);
	  }
	  StringS VecStr = Pat.GetAliasData(vec);
	  bool has_fail = false;
	  unsigned int mask = 0;
	  std::string dlstr = *(new std::string(npins, '.'));
	  std::string actualStr = *(new std::string(npins, ' '));
	  int bit = 0;
	  for (std::map<int, int>::const_iterator it1 = D2C.begin(); it1 != D2C.end(); ++it1) {
		int dr_index = it1 -> first;
		int cp_index = it1 -> second;
		if ((dr_index < VecStr.Length()) && (cp_index < VecStr.Length())) {
		  char dlchar = '.';
		  bool pass = GetStat(VecStr[dr_index], VecStr[cp_index], dlchar);
		  dlstr[cp_index] = dlchar;
		  if (pass == false) {
			perChanFails[cp_index] += rpt_val; 
			has_fail = true;
			mask |= (1 << bit);
		  }
		  bit++;
		}
	  }
	  for (int zz = 0; zz < rpt_val; zz++) {
		if (has_fail) {
		  patChanges->failList->push_back(new PatFail(vec, cycle, mask, dlstr, actualStr)); // the actual will need to get filled in after the pattern is run, and the contents of the fail log memory are decoded.
		  FailCycles.push_back(cycle);
		  FailVec.push_back(vec);
		  FailPinMask.push_back(mask);
		  FailDLStr.push_back(dlstr);
		}
		cycle++;
	  }
	}
	/*
	AdapterPinInfo lbPinInfo;
	Adapterboard lb = Adapterboard("FVLB2_24sites_20");
	IntM chans;
	SITE site;
	PinMLIter pinIter;
	SiteIter site_iter;
	for ( pinIter = myPins.Begin(); !pinIter.End(); pinIter++ ) { // should be in the same order as the string returned from the pattern object
	  lbPinInfo = lb.GetPinInfo(*pinIter);
	  chans = lbPinInfo.Channels;
	  for (site_iter = ActiveSites.Begin(); !site_iter.End(); site_iter++) {
		site = site_iter.GetValue();
		cout << chans[site] << ", ";
	  }
	  cout << endl;
	}
	*/
	cycle--; // take off the last one since last increment doesn't count.
	expectedCycleCount = cycle;
	expectedFailCount = FailCycles.size();
	if (expectedFailCount > 0) {
	  expectedTestResult = TM_FAIL;
	}
	else {
	  expectedTestResult = TM_PASS;
	}
	//simulatedFailCount = expectedFailCount;
	return expectedFailCount;
  }
  return 0;
}
// End of DigitalPatternTestSupport class methods


//************************************************************************************************88
bool NearEQ(double v1, double v2, double GB = 62.5 psec)
{
    return ((v1 >= (v2 - GB)) && (v1 <= (v2 + GB))) ? true : false;
}

int CountNumEqual(const PinML &pins, const FloatM1D &vals, const FloatM1D &valT, double GB = 62.5 psec)
{
    int NEq = 0;
    int npins = pins.GetNumPins();
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
    for (int ii = 0; ii < npins; ii++)
        if (NearEQ(vals[*siteIter][ii], valT[*siteIter][ii], GB))
        NEq++;
    }
    return NEq;
}

int CountNumEqual(const PinML &pins, const FloatM1D &vals, double val, double GB = 62.5 psec)
{
    int NEq = 0;
    int npins = pins.GetNumPins();
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
    for (int ii = 0; ii < npins; ii++)
        if (NearEQ(vals[*siteIter][ii], val, GB))
        NEq++;
    }
    return NEq;
}

template <class EN>
int CountNumEqual(const PinML &pins, const EnumM1D<EN> &vals, EN val)
{
    int NEq = 0;
    int npins = pins.GetNumPins();
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
    for (int ii = 0; ii < npins; ii++)
        if (vals[*siteIter][ii] == val)
        NEq++;
    }
    return NEq;
}

int NumValsExpected(const PinML &pins)
{
    int nsites = 0;
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    nsites++;
    return nsites * pins.GetNumPins();
}

static void dumpPatternInfo(const DigitalPatternInfoStruct& patternInfo)
{
    cout << "    PatternInfo:" << endl;
    cout << "        PatternBurst = " << patternInfo.Burst.GetName() << endl;
    cout << "        PatternSetup = " << patternInfo.Setup.GetName() << endl;
    cout << "        CollectMode = " << patternInfo.Mode << endl;
    cout << "        Result = " << patternInfo.Result << endl;
    cout << "        NumRecords = " << patternInfo.NumRecords << endl;
    cout << "        Count = " << patternInfo.Count << endl;
    cout << "        PatternObject = " << patternInfo.PatternObject << endl;
    cout << "        VecOffset = " << patternInfo.VecOffset << endl;
    cout << "        SourceFile = " << patternInfo.SourceFile << endl;
    cout << "        SourceLine = " << patternInfo.SourceLine << endl;
    cout << "        ScanRegister = " << patternInfo.ScanRegister << endl;
    cout << "        ScanBit = " << patternInfo.ScanBit << endl;
}

static void dumpPatternPinInfo(const DigitalPatternPinStruct& pinInfo)
{
    cout << "    PatternPinInfo:" << endl;
    cout << "        Pins = " << pinInfo.Pins << endl;
    cout << "        NumRecords = " << pinInfo.NumRecords << endl;
    cout << "        FailingPinsCount = " << pinInfo.FailingPinsCount << endl;
    cout << "        PinStatus = " << pinInfo.PinStatus << endl;
    cout << "        DatalogChar = " << pinInfo.DatalogChar << endl;
}

// ***************************************************************************** 

// copied from /vobs/idrivers/digital/apps/digital.cpp to duplicate behavior for unit testing
static const DigitalCollectModeS utl_GetDlogMode(bool enable_dlog, const DigitalCollectModeS &user_mode)
{
    if (enable_dlog) {
        DatalogFilterS Ena = TestProg.GetDatalogEnable();
        DigitalCollectModeS dlog_mode = UTL_VOID;
        if (Ena != DATALOG_FILTER_OFF)
                dlog_mode = (Ena == DATALOG_FILTER_FAIL) ? DIGITAL_COLLECT_PIN_FAILS : DIGITAL_COLLECT_ALL_PINS;
        if (dlog_mode.Valid())  {
            if (user_mode.Valid())                              // take greater of two
                return ((int)dlog_mode > (int)user_mode) ? dlog_mode : user_mode;
            return dlog_mode;
        }
    }
    return user_mode;
}

// copied from /vobs/idrivers/digital/apps/digital.cpp to duplicate behavior for unit testing
static const IntS utl_GetDlogSize(bool enable_dlog, const IntS &user_size)
{
    if ((enable_dlog) && (TestProg.GetDatalogEnable() != DATALOG_FILTER_OFF)) {
        IntS dlog_size = TestProg.GetNumberOfFunctionalFails();
        if (dlog_size.Valid())  {
            if (user_size.Valid())                              // take greater of two
                return ((int)dlog_size > (int)user_size) ? dlog_size : user_size;
            return dlog_size;
        }
    }
    return user_size;
}

// ***************************************************************************** 

// this data applies only to MSDIAllFormatFail.uno
static const char* failData[3] = { "....*.........*...........-.....",
                                   "..........-.....................",
                                   "........................*......." };

// this data applies only to MSDIAllFormatFail.uno
static const char* pinData[3] =  { "0110*110011001*00110011001-00110",
                                   "0010001000-000100010001000100010",
                                   "011101110111011101110111*1110111" };

// This function simulates collect data only for pattern MSDIAllFormatFail.uno.
//
// Load simulated failing cycles into the datalog cache.  The collect mode will define what type of data is stored.
// The collect size will determine the allocated size of the cache.  The maximum set of failing cycles is three,
// with failures matching those in MSDIAllFormatFail.uno.  numFailCycles controls the number of failing cycles
// actually stored, and firstFailCycle determines which failing cycle is the first one stored.  These last two
// parameters allow for // testing of various combinations of user CollectSize, the global datalog MaxFailCount,
// and various burst options that control where a burst starts, or whether failing cycles are ignored.
static void simulateCollectData(const DigitalCollectModeS& collectMode, const IntS& collectSize,
                                int numFailCycles, int firstFailCycle, int cycleOffset)
{
    const UTL::Pattern pat("MSDIAllFormatFail");

    UTLDigitalDlogSliceCache* dlogCache = UTLDigitalDlogCache::instance() -> GetDriverCache(XS::WFCompilerManager::instance() -> GetHardwareType(), UTLDigitalSlice(0, 1));	// HELP! Need Slice support
    UTLDigitalDlogSiteCache* dlogSiteCache;

    dlogCache->Initialize();                // setup datalog cache 
    if (!collectMode.Valid() || !collectSize.Valid() || collectSize < 1) {
        return;
    }

    EV_Pgid pgid(UTL_GetPgidFromPinML(dlogCache -> GetPatternPins()));
    int npins = 0;
    int *pins = pgid.GetPinList(npins);

    if (numFailCycles > collectSize)
        numFailCycles = collectSize;

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        // handle passing case separately
        if (numFailCycles == 0) {
            dlogSiteCache = dlogCache->GetSiteRecord(*siteItr, 0);
            // result = true, cycles = total burst cycles, vector = last vector in burst
            dlogSiteCache->SetPatternInfo(true, 116, pat, 23);
            continue;
        }

        int failCycleIdx = 0;
        if (firstFailCycle <= 37 && failCycleIdx < numFailCycles) {
            // fail cycle = 37, fail pins = 4, 14, 26
            dlogSiteCache = dlogCache->GetSiteRecord(*siteItr, failCycleIdx++);
            dlogSiteCache->SetPatternInfo(false, 37 - cycleOffset, pat, 6);
            if (collectMode == DIGITAL_COLLECT_PIN_FAILS) {
                dlogSiteCache->SetPinFail(pins[4], pinData[0][4]);
                dlogSiteCache->SetPinFail(pins[14], pinData[0][14]);
                dlogSiteCache->SetPinFail(pins[26], pinData[0][26]);
            }
            else if (collectMode == DIGITAL_COLLECT_ALL_PINS) {
                for (int pin = 0; pin < 32; pin++)
                    dlogSiteCache->SetPinStatus(pins[pin], true, pinData[0][pin]);
                dlogSiteCache->SetPinFail(pins[4], pinData[0][4]);
                dlogSiteCache->SetPinFail(pins[14], pinData[0][14]);
                dlogSiteCache->SetPinFail(pins[26], pinData[0][26]);
            }
        }

        if (firstFailCycle <= 41 && failCycleIdx < numFailCycles) {
            // fail cycle = 41, fail pins = 10
            dlogSiteCache = dlogCache->GetSiteRecord(*siteItr, failCycleIdx++);
            dlogSiteCache->SetPatternInfo(false, 41 - cycleOffset, pat, 10);
            if (collectMode == DIGITAL_COLLECT_PIN_FAILS) {
                dlogSiteCache->SetPinFail(pins[10], pinData[1][10]);
            }
            else if (collectMode == DIGITAL_COLLECT_ALL_PINS) {
                for (int pin = 0; pin < 32; pin++)
                    dlogSiteCache->SetPinStatus(pins[pin], true, pinData[1][pin]);
                dlogSiteCache->SetPinFail(pins[10], pinData[1][10]);
            }
        }

        if (firstFailCycle <= 45 && failCycleIdx < numFailCycles) {
            // fail cycle = 45, fail pins = 14
            dlogSiteCache = dlogCache->GetSiteRecord(*siteItr, failCycleIdx++);
            dlogSiteCache->SetPatternInfo(false, 45 - cycleOffset, pat, 14);
            if (collectMode == DIGITAL_COLLECT_PIN_FAILS) {
                dlogSiteCache->SetPinFail(pins[24], pinData[2][24]);
            }
            else if (collectMode == DIGITAL_COLLECT_ALL_PINS) {
                for (int pin = 0; pin < 32; pin++)
                    dlogSiteCache->SetPinStatus(pins[pin], true, pinData[2][pin]);
                dlogSiteCache->SetPinFail(pins[24], pinData[2][24]);
            }
        }
    }
}

// This function validates collect data only for pattern MSDIAllFormatFail.uno.
//
// note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside validateCollectData() which
//       is not a member of UnitTest::Test.
static void validateCollectData(const DigitalCollectModeS& collectMode, const IntS& collectSize,
                                int expectedFailCycles, int firstFailCycle, int cycleOffset,
                                const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    if (expectedFailCycles > collectSize)
        expectedFailCycles = collectSize;

    int expectedNumRecords = (expectedFailCycles < 1) ? 1 : expectedFailCycles;

    IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
    CHECK(numPatInfoRecs == expectedNumRecords);
    if (numPatInfoRecs != expectedNumRecords)
        cout << "    numPatInfoRecs = " << numPatInfoRecs << ",  Expected = " << expectedNumRecords << endl;

    //
    // check cycle fail data
    //

    DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
    // dumpPatternInfo(patternInfo);

    CHECK(patternInfo.Burst == UTL_VOID);
    CHECK(patternInfo.Setup != UTL_VOID);
    CHECK(patternInfo.Mode == collectMode);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        CHECK(patternInfo.Result[*siteItr] == (expectedFailCycles < 1) ? TM_PASS : TM_FAIL);
        CHECK(patternInfo.NumRecords[*siteItr] == expectedNumRecords);
        if (patternInfo.NumRecords[*siteItr] != expectedNumRecords) {
            cout << "    patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
            cout << ".  Expected = " << expectedNumRecords << endl;
        }
        else {
            if (expectedFailCycles == 0) {

                // passing case
                CHECK(patternInfo.Count[*siteItr][0] == 116);
                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.VecOffset[*siteItr][0] == 23);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "MSDIAllFormatFail");
                CHECK(patternInfo.SourceLine[*siteItr][0] == 35);
                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
            }
            else {

                // failing case
                int failCycleIdx = 0;
                if (firstFailCycle <= 37 && failCycleIdx < expectedFailCycles) {
                    CHECK(patternInfo.Count[*siteItr][failCycleIdx] == 37 - cycleOffset);
                    CHECK(patternInfo.PatternObject[*siteItr][failCycleIdx] != UTL_VOID);
                    CHECK(patternInfo.VecOffset[*siteItr][failCycleIdx] == 6);
                    CHECK(patternInfo.SourceFile[*siteItr][failCycleIdx] == "MSDIAllFormatFail");
                    CHECK(patternInfo.SourceLine[*siteItr][failCycleIdx] == 16);
                    CHECK(patternInfo.ScanRegister[*siteItr][failCycleIdx] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][failCycleIdx] == -1);
    
                    failCycleIdx++;
                }
    
                if (firstFailCycle <= 41 && failCycleIdx < expectedFailCycles) {
                    CHECK(patternInfo.Count[*siteItr][failCycleIdx] == 41 - cycleOffset);
                    CHECK(patternInfo.PatternObject[*siteItr][failCycleIdx] != UTL_VOID);
                    CHECK(patternInfo.VecOffset[*siteItr][failCycleIdx] == 10);
                    CHECK(patternInfo.SourceFile[*siteItr][failCycleIdx] == "MSDIAllFormatFail");
                    CHECK(patternInfo.SourceLine[*siteItr][failCycleIdx] == 21);
                    CHECK(patternInfo.ScanRegister[*siteItr][failCycleIdx] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][failCycleIdx] == -1);
    
                    failCycleIdx++;
                }
    
                if (firstFailCycle <= 45 && failCycleIdx < expectedFailCycles) {
                    CHECK(patternInfo.Count[*siteItr][failCycleIdx] == 45 - cycleOffset);
                    CHECK(patternInfo.PatternObject[*siteItr][failCycleIdx] != UTL_VOID);
                    CHECK(patternInfo.VecOffset[*siteItr][failCycleIdx] == 14);
                    CHECK(patternInfo.SourceFile[*siteItr][failCycleIdx] == "MSDIAllFormatFail");
                    CHECK(patternInfo.SourceLine[*siteItr][failCycleIdx] == 25);
                    CHECK(patternInfo.ScanRegister[*siteItr][failCycleIdx] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][failCycleIdx] == -1);
                }
            }
        }
    }

    if (collectMode == DIGITAL_COLLECT_PATTERN)         // no pin info if DIGITAL_COLLECT_PATTERN
        return;

    //
    // check pin fail data
    //

    DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
    // dumpPatternPinInfo(patternPinInfo);
    CHECK(patternPinInfo.Pins != UTL_VOID);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        CHECK(patternPinInfo.NumRecords[*siteItr] == expectedNumRecords);
        if (patternPinInfo.NumRecords[*siteItr] != expectedNumRecords) {
            cout << "    patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
            cout << ", Expected = " << expectedNumRecords << endl;
        }
        else if (expectedFailCycles > 0) {

	    StringS Str;
            int failCycleIdx = 0;
            if (firstFailCycle <= 37 && failCycleIdx < expectedFailCycles) {

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][failCycleIdx] == 3);    // three fails in this cycle
// Note: The PinInfo record always returns in the form of the PatternSetup pins, not the Header pins. There is a service on the class
//       to do the matrixing as the Header is also captured per cycle. This is how they can all co-exist. I re-did all your pin indexes
//       accordingly. .MED.
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][24] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][9] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][19] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][27] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][14] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][22] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][30] == true);

                if (collectMode == DIGITAL_COLLECT_PIN_FAILS) {
		    patternPinInfo.StuffComplexString(Str, *siteItr, failCycleIdx);
                    CHECK(Str == failData[0]);
                    if (Str != failData[0]) {
                        cout << "    patternPinInfo.StuffComplexString(" << *siteItr << ", " << failCycleIdx << ") = \"";
                        cout << Str << "\", Expected = \"";
                        cout << failData[0] << "\"" << endl;
                    }
                }
                else {
		    patternPinInfo.StuffComplexString(Str, *siteItr, failCycleIdx);
                    CHECK(Str == pinData[0]);
                    if (Str != pinData[0]) {
                        cout << "    patternPinInfo.StuffComplexString(" << *siteItr << ", " << failCycleIdx << ") = \"";
                        cout << Str << "\", Expected = \"";
                        cout << pinData[0] << "\"" << endl;
                    }
                }
                failCycleIdx++;
            }

            if (firstFailCycle <= 41 && failCycleIdx < expectedFailCycles) {

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][failCycleIdx] == 1);    // one fail in this cycle
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][18] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][26] == true);

                if (collectMode == DIGITAL_COLLECT_PIN_FAILS) {
		    patternPinInfo.StuffComplexString(Str, *siteItr, failCycleIdx);
                    CHECK(Str == failData[1]);
                    if (Str != failData[1]) {
                        cout << "    patternPinInfo.StuffComplexString(" << *siteItr << ", " << failCycleIdx << ") = \"";
                        cout << Str << "\", Expected = \"";
                        cout << failData[1] << "\"" << endl;
                    }
                }
                else {
		    patternPinInfo.StuffComplexString(Str, *siteItr, failCycleIdx);
                    CHECK(Str == pinData[1]);
                    if (Str != pinData[1]) {
                        cout << "    patternPinInfo.StuffComplexString(" << *siteItr << ", " << failCycleIdx << ") = \"";
                        cout << Str << "\", Expected = \"";
                        cout << pinData[1] << "\"" << endl;
                    }
                }
                failCycleIdx++;
            }

            if (firstFailCycle <= 45 && failCycleIdx < expectedFailCycles) {

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][failCycleIdx] == 1);    // one fail in this cycle
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][29] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][6] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][failCycleIdx][14] == true);

                if (collectMode == DIGITAL_COLLECT_PIN_FAILS) {
		    patternPinInfo.StuffComplexString(Str, *siteItr, failCycleIdx);
                    CHECK(Str == failData[2]);
                    if (Str != failData[2]) {
                        cout << "    patternPinInfo.StuffComplexString(" << *siteItr << ", " << failCycleIdx << ") = \"";
                        cout << Str << "\", Expected = \"";
                        cout << failData[2] << "\"" << endl;
                    }
                }
                else {
		    patternPinInfo.StuffComplexString(Str, *siteItr, failCycleIdx);
                    CHECK(Str == pinData[2]);
                    if (Str != pinData[2]) {
                        cout << "    patternPinInfo.StuffComplexString(" << *siteItr << ", " << failCycleIdx << ") = \"";
                        cout << Str << "\", Expected = \"";
                        cout << pinData[2] << "\"" << endl;
                    }
                }
                failCycleIdx++;
            }
        }
    }
}
// note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside validateCycleCount() which
//       is not a member of UnitTest::Test.
/*
static void validateCycleCount(int expectedCycleCount, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    int32 reg_err_flag = 0;
    int32 cycleCount = tr_read_int(0, TSTCA, ~0, &reg_err_flag);
    CHECK(cycleCount == expectedCycleCount);
    if (cycleCount != expectedCycleCount)
        cout << "    executed cycle count = " << cycleCount << ", Expected = " << expectedCycleCount << endl;
}
*/

// note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside validateBurstResult() which
//       is not a member of UnitTest::Test.
/*
static void validateBurstResult(const TMResultM& results, const TMResultS& expectedResult,
                                const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    CHECK(results == expectedResult);
    if (results != expectedResult)
        cout << "    Pass/Fail status = " << results << ", Expected = " << expectedResult << endl;
}
*/
// ***************************************************************************** *************************


//*********************************************************************************
//*********************************************************************************
/*
enum PatChangeType {
  substitute = 0; // substitute the given pattern for the existing one
  swap = 1;  // change any location with a 1 to a 0 and any location with 0 to 1
  fail = 2; // make any location with a 1 fail
};
struct PatChange { // there probably is already an object somewhere that does this better, need to find it
  int vector;  // the vector number to be changed
  int bits;  // bit field containing the changes (limited to 32)
  PatChangeType changeType;
};
struct PatExecResults {
  int vector;
  vector<int> expected; // the vector is as long as required to accomodate all the channels for the vector
  vector<int> actual; // the vector is as long as required to accomodate all the channels for the vector
  };
*/
/*
class DigitalPatternTestSupport {
  // what about threaded patterns?
public:
  DigitalPatternTestSupport( const char *PatName );
  void insertFails( vector<PatChange> patChanges );
  void runRandom( double time ); // makes random changes, executes the pattern, compares the result and continues until the time is up
  vector<PatExecResults> getResults(); // all results if for some reason you want to look through them
  vector<PatExecResults> getFailingResults(); // only the failing results, most used
  void analyzeFailures(vector<DigitalPatternTestSupport> otherData = null); // a place to put expert knowledge about how to debug pattern problems.  Simply prints out data to start
  
};
*/
TEST( Random_Pattern_Fails_Insertion )
{
  UnitTestSetupObjects setupObjects("Test_CapFail_104__0", "Mask1", "FuncLevels", "MSDICaptureFail1");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
	PinML allPins = "AllPins";
	
    bool connectedToTester = evc_RunTime::ConnectedToTester();
	
    if (connectedToTester)
      cout << "- Start of MSDI Burst Tests with random fails inserted - " << endl;
    else
      cout << "- Start of MSDI Burst Tests with random fails inserted - NO burst length or fail count validation if in simulation mode " << endl;
	
    //const StringS Patt_norm   = "MSDIAllFormat";        // short CPM-only pattern (MSDI) without failures
	
	// instantiate simulator
	// load pattern and execute first burst
	DigitalPatternTestSupport *dpts = new DigitalPatternTestSupport("MFailCapturePins1_CPM");
	// validate OK
	int secondsToRun = 10;
	// start a timer, and loop until timer done
	LTXC::Cosmos::MicroSecDelay delay((int)(secondsToRun * 1e6));
	while (!delay.isDone())  {
	  //   generate random fails
	  //   insert changes(fails) into simulator (we have to create, don't have the ability to simulate fails from a DUT in the Unison pattern simulator)
	  //   insert changes(fails) into tester via objectAccess (part of UTL pattern object)
	  dpts->insertRandomChanges(5, DPTS_Drive);
	  //dpts->Print();
	  //   burst the pattern
	  dpts->burst();
	  RunTime.Breakpoint("After Burst One Pattern","MFailCapturePins1_CPM");

	  //   validate the simulator results vs. the captureFails() results from the tester
	  dpts->validate(m_details, testResults_);  // "const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_" are part of the UnitTest object
	  // the validate method calls all of the types of validation below.  They can also be called individually
	  //dpts->validateTestResult(ResultsM, TM_PASS, m_details, testResults_);
	  //dpts->validateCycleCount(Patt_norm_cycles, m_details, testResults_);
	  //dpts->validateFailCount(expectedFailCount, m_details, testResults_);
	}
	// repeat above with a threaded pattern (can be added later)
	// adds a pattern dimension to the random generator, can generate random fails in random patterns
  }
}

TEST( insert_random_fails_multiple_patterns )
{
  UnitTestSetupObjects setupObjects("Test_CapFail_104__0", "Mask1", "FuncLevels", "MSDICaptureFail1");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {

	PinML allPins = "AllPins";
	
	int secondsToRun = 20;
    bool connectedToTester = evc_RunTime::ConnectedToTester();
	
    if (connectedToTester)
      cout << "- Start of MSDI Burst Tests with random fails inserted in multiple patterns - " << endl;
    else
      cout << "- Start of MSDI Burst Tests with random fails inserted in multiple patterns - NO burst length or fail count validation if in simulation mode " << endl;
	std::vector<DigitalPatternTestSupport*> *patterns;
	patterns = new std::vector<DigitalPatternTestSupport*>;
	patterns->push_back(new DigitalPatternTestSupport("MFailCapturePins1_CPM"));
	patterns->push_back(new DigitalPatternTestSupport("MFailCapturePins1_DPM"));
	patterns->push_back(new DigitalPatternTestSupport("MFailCapturePins1_Generic"));
	patterns->push_back(new DigitalPatternTestSupport("MFailCapturePins1_Generic_simple"));
	// add more patterns as they are added to the .uno and .una files
	
	std::vector<DigitalPatternTestSupport*>::iterator patIter;
	DigitalPatternTestSupport* tmpPTS;
	LTXC::Cosmos::MicroSecDelay delay((int)(secondsToRun * 1e6));
	while (!delay.isDone())  {
	  for ( patIter = patterns->begin(); patIter != patterns->end(); patIter++ ) {
		tmpPTS = *patIter;
		tmpPTS->insertRandomChanges(5, DPTS_Drive);
		tmpPTS->burst();
		tmpPTS->validate(m_details, testResults_);
	  }
	}
  }
}


// SPR166175 - This pattern was causing ObjectProcessor to crash when saving after modification.
TEST(modify_and_save_pattern)
{
    // This test can run in simulation mode, only execute during the EUT
    bool connectedToTester = evc_RunTime::ConnectedToTester();
    if (!connectedToTester)
    {
        static int RPT_COUNT = 10000;
        cout << "MODIFY AND SAVE PATTERN" << endl;
        cout << "-------------------------------------------------------" << endl;
        EVO_TIPattern *pattern = static_cast<EVO_TIPattern *>(TR_FindSymbol("SWITCH_SPEED_LNA_RX", EV_TI_PATTERN));
        Pattern pat("SWITCH_SPEED_LNA_RX");
        ostringstream rptCount;
        rptCount << "RPT " << RPT_COUNT++; // keep incrementing this so it always changes if the test is repeated
        pat.ChangeMicroInstruction(7, rptCount.str().c_str());
        pattern->Translate();
        //
        // There should only be 1 patternLV and it should be a CPM pattern
        int numPatternLVs = pattern->GetNumPatternLVs(EVP_ExecuteNormal);
        CHECK_EQUAL(1, pattern->GetNumPatternLVs(EVP_ExecuteNormal));
        PatternLV *cpm = pattern->GetLoadVariationI(0, EVP_ExecuteNormal, TRUE, 0);
        CHECK(cpm);
        CHECK_EQUAL(EV_CPM_PAT, cpm->GetPatternType().GetPatternContent());
    }
}


/*
TEST( Random_uInstruction_changes )
{
  // define logical structure for uInstructions so we can "randomly" change them.*** NEED, DON'T HAVE *** (starting small works)
  // e.g. loop includes a jmp to correct location.
  // still requires some conceptual design (start with pattern syntax document.  Focus on MSDI initially)
  // project: start with a subset of logical uInstructions, and expand logical structure.
  //   repeat is easy to start with because it doesn't have any dependencies (other than a cycle with another type 1 uInstruction)
  //
  // start a timer, and loop until timer done
  //   generate random uInstructions
  //   write changes to pattern object
  //   burst the pattern
  //   validate the simulator(segmentLookup) results vs. the count read from the tester
  //   extended:
  //     read pattern log (1K at a time) changing ignore count each time
  //     validate the simulator(segmentLookup) results vs. the pattern log from the tester

  // repeat above with a threaded pattern (can be added later)
  // adds a pattern dimension to the random generator, can generate random uInstructions in random patterns
}

TEST( Guided_Pattern_Fails_Insertion )
{
  // make a struct containing fail combinations which are likely to cause problems for the SW/system.  e.g. boundary conditions, etc.
  // run each condition and validate same as above
}

TEST( Guided_uInstruction_changes )
{
  // make a struct containing uInstruction combinations which are likely to cause problems for the SW/system.
  //   e.g. boundary conditions, stress CPM/DPM decision logic, etc.
  // run each condition and validate same as above
}

TEST( threading_pattern )
{
  // not worked out yet
}
*/
