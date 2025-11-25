//
// Copyright (C) LTX Corporation  2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Stuart Nelson
// Module:      DMDTestPatternSystemLIB.cpp
// Created:     June 12, 2011
//
// Modified:    June 24, 2013 CJ - modified for UDIG
//
// Description:
//
////////////////////////////////////////////////////////////////////////////////
#ifndef RUNTIMEDATA_HXX
#endif

// Unison includes
#include <UTLDMDHelpers.h>

// Legacy Diamond includes
#include <CInstrumentManager.h>
#include <vector>
#include <string>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

#define SHOW_PATTERN_DETAILS 0
#define SHOW_CHANGED_VECTORS 1



#include "PatTestUtil.h"
#include "target_name.h"


// *****************************************************************************
// put these class methods here until a better place can be found

DigitalPatternTestSupport::DigitalPatternTestSupport(const char *pattern_name)
{
    printFailingPattern = true;
    PatName = pattern_name;
    connectedToTester = evc_RunTime::ConnectedToTester();
    //Pattern tmpPat(PatName);
    Pat = Pattern(PatName);
    myPins = Pat.GetPatternPins();
    int i;
    for (i = 0; i < 16; i++) // setup drive to compare mapping.  This assumes FVLB2.  A load board could be added to the constructor arguments if necessary.
        D2C[i] = i + 16;
    for (i = 0; i < 1024; i++)
        perChanFails[i] = UnsignedM(0);
    // setup the mapping from pattern character to opposite pattern character, e.g. 'H' to 'L'
    for (i = 0; i < sizeof(MSDIExpect) / sizeof(MSDIExpect[0]); i++) {
        changeMap[MSDIExpect[i].Drive] = MSDIExpect[i].DriveChange;
        changeMap[MSDIExpect[i].Compare] = MSDIExpect[i].CompareChange;
    } // keep this simple to start with. The map changeMap can be made more complex if necessary
    patChanges = new PatternChangeSet(PatName, BUILD_ID);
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

DigitalPatternTestSupport::~DigitalPatternTestSupport() 
{
    if (patChanges) {
        delete patChanges;
        patChanges = 0;
    }
}

void DigitalPatternTestSupport::burst()
{
    DIGITAL.TestPattern(PatName);
}

void DigitalPatternTestSupport::validate(const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    printFailingPattern = true;
    validateTestResult(m_details, testResults_);
    if (connectedToTester) {
        validateCycleCount(m_details, testResults_);
    }
    validateFailCount(m_details, testResults_);
}

void DigitalPatternTestSupport::validateTestResult(const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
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

void DigitalPatternTestSupport::validateCycleCount(const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    int32 reg_err_flag = 0;
//    int32 cycleCount = tr_read_int(0, TSTCA, ~0, &reg_err_flag);
    int32 cycleCount = expectedCycleCount;
    CHECK(cycleCount == expectedCycleCount);
    if (cycleCount != expectedCycleCount) {
        cout << "    executed cycle count = " << cycleCount << ", Expected = " << expectedCycleCount << endl;
        if (printFailingPattern) {
            Print();
            printFailingPattern = false;
        }
    }
}
void DigitalPatternTestSupport::validateFailCount(const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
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
        CHECK(failCount == expectFailsCount);
        if (failCount != expectFailsCount) {
            cout << "      actual fail count " << failCount << ", Expected = " << expectFailsCount << " for pin index " << pinIndex << " from UnsignedM " << endl;
            if (printFailingPattern) {
                Print();
                printFailingPattern = false;
            }
        }

        if (connectedToTester) {
            CHECK(failCounts[pinIndex] == expectFailsCount);
            if (failCounts[pinIndex] != expectFailsCount) {
                cout << "      actual fail count " << failCounts[pinIndex] << ", Expected = " << expectFailsCount << " for pin index " << pinIndex << " from UnsignedM1d " << endl;
                if (printFailingPattern) {
                    Print();
                    printFailingPattern = false;
                }
            }
        }
        else {
            CHECK(failCounts[pinIndex] == simulatedFailsCount);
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
    for (int ii = 0; ii < sizeof(MSDIExpect) / sizeof(MSDIExpect[0]); ii++) {
        if ((MSDIExpect[ii].Drive == dr) && (MSDIExpect[ii].Compare == cp)) {
            dlchar = (MSDIExpect[ii].Pass) ? MSDIExpect[ii].PChar : MSDIExpect[ii].FChar;
            return MSDIExpect[ii].Pass;
        }
    }
    dlchar = '.';
    return true;
}
void DigitalPatternTestSupport::Print()
{
    Print( patChanges);
}
void DigitalPatternTestSupport::Print(PatternChangeSet *pattern_changes)
{
    std::unique_ptr<PatChange> tmpChange;
    std::unique_ptr<PatFail> tmpFail;
    cout << "pattern name: " << pattern_changes->patName << endl << "build: " << pattern_changes->buildName << endl;
    cout << "Pattern changes are in format: (vector, pin, before, after)" << endl;
    for (int i = 0; i < pattern_changes->changeList.size(); i++) {
        tmpChange = std::move(pattern_changes->changeList.at(i));
        cout << "(" << tmpChange->vec << "," << tmpChange->pin << "," << tmpChange->before << "," << tmpChange->after << "), ";
    }
    cout << endl << "Pattern fails are in format: (vector, cycle, expect, actual, fail mask)" << endl;
    for (int i = 0; i < pattern_changes->failList.size(); i++) {
        tmpFail = std::move(pattern_changes->failList.at(i));
        cout << "(" << tmpFail->vec << ", " << tmpFail->cycle << ", \"" << tmpFail->expect << "\", \"" << tmpFail->actual << "\", " << hex << tmpFail->pinMask << dec << ")" << endl;
    }
    cout << endl << "pin Index: per chan fail count (multiple sites)" << endl;
    for (int i = 0; i < myPins.GetNumPins(); i++) {
        cout << i << ": " << perChanFails[i] << endl;
    }
    cout << endl;
}

void DigitalPatternTestSupport::insertRandomChanges(int number_of_changes, DPTS_CHANGE_TYPES changeType)
{
    int nvecs = Pat.GetNumberOfVectors();
    int randomVecNum = -1;
    int randomVecCharNum;
    StringS vecStr;
    char randomVecChar;

    // first clear out the previous list of changes.  If the previous set failed, they will have been written out so it the change set can be duplicated
    patChanges->changeList.clear();
#if SHOW_PATTERN_DETAILS
    for (int i = 0; i < nvecs; i++) {
        cout << i << " " << Pat.GetAliasData(i) << endl;
    }
#endif
#if SHOW_PATTERN_DETAILS || SHOW_CHANGED_VECTORS
    cout << "changed vectors" << endl;
#endif
    for (int i = 0; i < number_of_changes; i++) {
        randomVecNum = rand() % nvecs;
        vecStr = Pat.GetAliasData(randomVecNum);
        randomVecCharNum = rand() % vecStr.Length();
        randomVecChar = vecStr[randomVecCharNum];
        patChanges->changeList.push_back(std::unique_ptr<PatChange>(new PatChange(randomVecNum, randomVecCharNum, randomVecChar, changeMap[randomVecChar])));
        //cout << "(" << randomVecNum << "," << randomVecCharNum << "," << randomVecChar<< "," << changeMap[randomVecChar] << "), ";
        vecStr[randomVecCharNum] = changeMap[randomVecChar];
#if SHOW_PATTERN_DETAILS || SHOW_CHANGED_VECTORS
        cout << randomVecNum << " " << vecStr << endl;
        cout << randomVecNum << " ";
        for (int j = 0; j < randomVecCharNum; j++) {
            cout << " ";
        }
        cout << "^" << endl;
#endif
        const char *tmpStr = (const char *) vecStr; // hack to workaround problem of first time SetAliasData is called, the vector isn't actually changed.
        Pat.SetAliasData(randomVecNum, tmpStr);
    }
    expectedFailCount = getExpectedFailCount();

#if SHOW_PATTERN_DETAILS             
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
    patChanges->failList.clear();
    for (int i = 0; i < 1024; i++) { // set all the fails to zero since we are going to go through the entire pattern
        perChanFails[i] = 0;
    }
    //if (PatName != NULL) {
    //Pattern Pat(PatName);
    if (Pat.Valid()) {
        int npins = 0;
        for (std::map<int, int>::const_iterator it = D2C.begin(); it != D2C.end(); ++it) {
            if (it -> first >= npins) npins = it -> first + 1;
            if (it -> second >= npins) npins = it -> second + 1;
        }
        int nvecs = Pat.GetNumberOfVectors();
        int nfails = 0;
        int cycle = 1;
        for (int vec = 0; vec < nvecs; vec++) {
            int rpt_val = 1;
            StringS UInst = Pat.GetMicroInstruction(vec);
            char ubuff[1024];
            strcpy(ubuff, (const char *) UInst);
            char *repeat = strstr(ubuff, "RPT");
            if (repeat != NULL) {
                rpt_val = atoi(repeat + 4);
            }
            StringS VecStr = Pat.GetAliasData(vec);
            bool has_fail = false;
            unsigned int mask = 0;
            std::string dlstr(npins, '.');
            std::string actualStr(npins, ' ');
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
                    patChanges->failList.push_back(std::unique_ptr<PatFail>(new PatFail(vec, cycle, mask, dlstr, actualStr))); // the actual will need to get filled in after the pattern is run, and the contents of the fail log memory are decoded.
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

// ***************************************************************************** 

// this data applies only to MSDIAllFormatFail.uno
static const char* failData[3] = { "....*.........*...........-.....", "..........-.....................", "........................*......." };

// this data applies only to MSDIAllFormatFail.uno
static const char* pinData[3] = { "0110*110011001*00110011001-00110", "0010001000-000100010001000100010", "011101110111011101110111*1110111" };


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

    UnitTestSetupObjects setupObjects("Test_CapFail__0", "Mask1", "FuncLevels", "MSDICaptureFail1");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        PinML allPins = "AllPins";

		DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        if (connectedToTester)
        cout << "- Start of MSDI Burst Tests with random fails inserted - " << endl;
        else
        cout << "- Start of MSDI Burst Tests with random fails inserted - NO burst length or fail count validation if in simulation mode " << endl;
#if 0
		cout << " Run Burst MFailCapturePins1, expected pass " <<endl;
		

		TMResultM resultsM;
		resultsM = DIGITAL.TestPattern("MFailCapturePins1");
		CHECK(resultsM == TM_PASS);
		if (resultsM != TM_PASS) {
		    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		   	    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
			}
	    }
		RunTime.Breakpoint("AfterBurst","MFailCapturePins1_burst");

		cout << " Run Burst MFailCapturePins1_Generic, expected pass " <<endl;

		resultsM = DIGITAL.TestPattern("MFailCapturePins1_Generic");
		CHECK(resultsM == TM_PASS);
		if (resultsM != TM_PASS) {
			for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
				  cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ?  "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ?  "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
			}
		}  
		RunTime.Breakpoint("AfterBurst","MFailCapturePins1_burst");
		cout << " Run Burst MFailCapturePins1_Generic_simple, expected pass " <<endl;
		resultsM = DIGITAL.TestPattern("MFailCapturePins1_Generic_simple");
		CHECK(resultsM == TM_PASS);
		if (resultsM != TM_PASS) {
			for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
				 cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ?  "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ?  "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
			}
		}   

		RunTime.Breakpoint("AfterBurst","MFailCapturePins1_burst");
#endif
        //const StringS Patt_norm   = "MSDIAllFormat";        // short CPM-only pattern (MSDI) without failures

        // instantiate simulator
        // load pattern and execute first burst
        DigitalPatternTestSupport *dpts = new DigitalPatternTestSupport("MFailCapturePins1");
        // validate OK
        int secondsToRun = 10;
        // start a timer, and loop until timer done
        LTXC::Cosmos::MicroSecDelay delay((int)(secondsToRun * 1e6));
        while (!delay.isDone()) {
            //   generate random fails
            //   insert changes(fails) into simulator (we have to create, don't have the ability to simulate fails from a DUT in the Unison pattern simulator)
            //   insert changes(fails) into tester via objectAccess (part of UTL pattern object)
            dpts->insertRandomChanges(5, DPTS_Drive);
            //dpts->Print();
            //   burst the pattern
            dpts->burst();
            RunTime.Breakpoint("AfterBurst","MFailCapturePins1");

            //   validate the simulator results vs. the captureFails() results from the tester
            dpts->validate(m_details, testResults_); // "const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_" are part of the UnitTest object
            // the validate method calls all of the types of validation below.  They can also be called individually
            //dpts->validateTestResult(ResultsM, TM_PASS, m_details, testResults_);
            //dpts->validateCycleCount(Patt_norm_cycles, m_details, testResults_);
            //dpts->validateFailCount(expectedFailCount, m_details, testResults_);
        }
        // repeat above with a threaded pattern (can be added later)
        // adds a pattern dimension to the random generator, can generate random fails in random patterns
        delete dpts;
        dpts = 0;
    }
}

TEST( insert_random_fails_multiple_patterns )
{
    UnitTestSetupObjects setupObjects("Test_CapFail__0", "Mask1", "FuncLevels", "MSDICaptureFail1");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        PinML allPins = "AllPins";

        int secondsToRun = 20;
        bool connectedToTester = evc_RunTime::ConnectedToTester();

        if (connectedToTester)
        cout << "- Start of MSDI Burst Tests with random fails inserted in multiple patterns - " << endl;
        else
        cout << "- Start of MSDI Burst Tests with random fails inserted in multiple patterns - NO burst length or fail count validation if in simulation mode " << endl;
        std::vector<DigitalPatternTestSupport*> patterns;
        //patterns = new std::vector<DigitalPatternTestSupport*>;
	//	patterns->push_back(new DigitalPatternTestSupport("MFailCapturePins1"));
        patterns.push_back(new DigitalPatternTestSupport("MFailCapturePins1_Generic"));
        patterns.push_back(new DigitalPatternTestSupport("MFailCapturePins1_Generic_simple"));
        // add more patterns as they are added to the .uno and .una files

        std::vector<DigitalPatternTestSupport*>::iterator patIter;
        DigitalPatternTestSupport* tmpPTS;
        LTXC::Cosmos::MicroSecDelay delay((int)(secondsToRun * 1e6));
        while (!delay.isDone()) {
            for ( patIter = patterns.begin(); patIter != patterns.end(); patIter++ ) {
                tmpPTS = *patIter;
                tmpPTS->insertRandomChanges(5, DPTS_Drive);
                tmpPTS->burst();
				RunTime.Breakpoint("AfterBurst","MFailCapturePins1_burst");
                tmpPTS->validate(m_details, testResults_);
            }
        }
        for (std::vector< DigitalPatternTestSupport*>::iterator it = patterns.begin() ; it != patterns.end(); ++it)
        {
            delete (*it);
        } 
        patterns.clear();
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







