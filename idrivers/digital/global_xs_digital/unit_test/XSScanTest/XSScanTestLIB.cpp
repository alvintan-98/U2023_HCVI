
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Patrick Mullin
// Module:      XSBurstTest.cpp
// Created:     July 10, 2008
//
// Description:
//
////////////////////////////////////////////////////////////////////////////////
#define TPA 1
#include "RegHandler.hxx"
#undef TPA
//#include <RunTimeData.hxx>
#include <cstdlib>
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <utl_PinML.h>
#include "WFCapture.hxx"
#include "TIPattern.hxx"
#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"
#include <algorithm>

#include <unit_test/LtxUtso.h>
using namespace std;
namespace {

}
ostream& operator<< (ostream& out, struct DigitalPatternPinStruct pinStruct);
ostream& operator<< (ostream& out, struct DigitalPatternInfoStruct& patternStruct);

//
// the datalog struct should contain one record with the expected pin, vector, scanregister and scanbit failing.
// Everything else should have been a pass.
void CheckPinCycleStatus (PinM pin, int vectorOffset, int scanRegister, vector<int> scanBits, struct DigitalPatternInfoStruct& patternStruct, struct DigitalPatternPinStruct &pinStruct)
{
    IMPORT_UT_CONTEXT();

    int numRecords = pinStruct.NumRecords[SITE_1];
    int numPins = pinStruct.Pins.GetNumPins();
    bool actualStatus = true;
    int pin_index = pinStruct.Pins.Find(pin);
    CHECK (pin_index >= 0);
    if (pin_index == -1) return;
    int expectNumRecords = std::max(1, (int)scanBits.size());
    CHECK_EQUAL (TM_FAIL, patternStruct.Result[SITE_1]);
    CHECK_EQUAL (expectNumRecords, numRecords);
    CHECK_EQUAL (vectorOffset, patternStruct.VecOffset[0]);
    CHECK_EQUAL (scanRegister, patternStruct.ScanRegister[0]);
    for (int recordIdx = 0; recordIdx < std::min(numRecords, expectNumRecords); recordIdx++)
    {   // search for the record based on the vectorOffset
        if (!scanBits.empty())
        {
            CHECK_EQUAL (scanBits[recordIdx], patternStruct.ScanBit[recordIdx]);
            if (scanBits[recordIdx] != patternStruct.ScanBit[recordIdx])
            {
                cout << "expected failing scan offset: ";
                for (vector<int>::iterator scanBitsItr = scanBits.begin(); scanBitsItr != scanBits.end(); scanBitsItr++)
                    cout << *scanBitsItr << ", ";
                cout << endl;
                cout << "actual failing scan offset: ";
                for (int i = 0; i < numRecords; i++)
                    cout << patternStruct.ScanBit[recordIdx] << ", ";
                cout << endl;
            }
        }
        else
            CHECK_EQUAL (-1, patternStruct.ScanBit[recordIdx]);
        if (patternStruct.VecOffset[recordIdx] == vectorOffset && 
            patternStruct.ScanRegister[recordIdx] == scanRegister)
        {
            for (int pinIdx = 0; pinIdx < numPins; pinIdx++)
            {
                bool expectedStatus = (pinStruct.Pins[pinIdx] != pin);
                CHECK_EQUAL (expectedStatus, pinStruct.PinStatus[SITE_1][recordIdx][pinIdx]);
                if (expectedStatus != pinStruct.PinStatus[SITE_1][recordIdx][pinIdx])
                {
                    cout << "Pin=" << pin.GetName() << " index=" << pin_index << " vec=" << vectorOffset << " scanReg=" << scanRegister << " recordIDx=" << recordIdx << endl;
                    for (int pinIdx = 0; pinIdx < numPins; pinIdx++)
                        cout << (pinStruct.PinStatus[SITE_1][recordIdx][pinIdx] ? ".":"F");
                    cout << endl;
                }
            }
            break;
        }
    }
}

#if DEBUG
ostream& operator<< (ostream& out, struct DigitalPatternPinStruct pinStruct)
{
    out << "Pins=" << pinStruct.Pins.GetText() << endl;
    out << "NumRecords=" << pinStruct.NumRecords.GetText() << endl;
    out << "FailingPinsCount=" << pinStruct.FailingPinsCount.GetText() << endl;
    out << "PinStatus=" << pinStruct.PinStatus.GetText() << endl;
    out << "DatalogChar=" << pinStruct.DatalogChar.GetText() << endl;
    out << "HeaderPinIndex=" << pinStruct.HeaderPinIndex.GetText() << endl;
    out << "HeaderPins=" << pinStruct.HeaderPins.GetText() << endl;
    return out;
}

ostream& operator<< (ostream& out, struct DigitalPatternInfoStruct& patternStruct)
{
    cout << patternStruct.BurstName.GetText() << endl;                ///< PatternBurstName that data was collected against
    cout << "Result=" << patternStruct.Result.GetText() << endl;
    cout << "Mode=" << patternStruct.Mode.GetText() << endl;
    cout << "NumRecords=" << patternStruct.NumRecords.GetText() << endl;
    int numRecords = patternStruct.NumRecords[SITE_1];
    for (int i = 0; i < numRecords; i++)
    {
        cout << "record[" << i << "]:";
        cout << " Count=" << patternStruct.Count[i].GetText();
        cout << " VecOffset=" << patternStruct.VecOffset[i].GetText();
        cout << " ScanRegister=" << patternStruct.ScanRegister[i].GetText();
        cout << " ScanBit=" << patternStruct.ScanBit[i].GetText();
        cout << endl;
    }
    return out;
}
#endif
/* ========================================================================================== */

bool OpvarEnabled (string opVarName)
{
    OpVar OpVar = OpVar::Find(opVarName.c_str());
    if (OpVar.Valid()) {
        const Expression expr = OpVar.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            return false;
        }
    }
    return true;
}

//*********************************************************************************
static bool DBDone = false;

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1075, 0, 100))); // FVLB2
}

TEST(InitializeAdapterBoard)
{
    static int dig_slots[] = { 13, 14, 15, 16, 18, 19, 20, 21, 45, 46, 47, 48, 50, 51, 52, 53,
                               77, 78, 79, 80, 82, 83, 84, 85, 109, 110, 111, 112, 114, 115, 116, 117 };
    if (DBDone == false) {
        BoolS slot_valid;
        StringS DB = "Site1_____";
        for (int ii = 0; ii < sizeof(dig_slots)/sizeof(dig_slots[0]); ii++) {
            BoardInfoStruct bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, dig_slots[ii], slot_valid);
            if (slot_valid == true) {
                if (bd.PartName == "TH_PECFX")
                    DB[6] = '1';
                else if (bd.PartName == "TH_PECFX2")
                    DB[7] = '2';
                else if (bd.PartName == "TH_PECHV")
                    DB[8] = 'V';
                else if (bd.PartName == "TH_PECHS")
                    DB[9] = 'S';
            }
        }
        Adapterboard AB(DB);
        if (AB.Valid()) {
            BaseSymbol *symb = TR_FindSymbol((const char *)DB);
            if (symb != NULL) {
                EV_CURTP -> SetActiveLoadboard(symb);
                std::cout << "Setting Adapterboard to " << DB << std::endl;
                DBDone = true;
            }
        }
    }
    CHECK(DBDone == true);
    PinML pins("AllPins");
    DLOG.Functional(pins, TM_PASS, UTL_VOID, "Pass", UTL_VOID, 10, ER_FAIL);
}


const char *
GetScanPinStringFromPinML (const PinML pins)
{
    static string pinString;
    pinString.clear();
    for (int pinIdx = 0; pinIdx < pins.GetNumPins(); pinIdx++)
    {
        if (pinIdx > 0) pinString += "+";
        pinString += (const char *)pins[pinIdx].GetName();
    }
    return pinString.c_str();
}

void
ExecuteWaveformCaptureAndCheckResults(EVW_WFCapture *wfc, string patternName, const UTL::PinML& pins)
{
    IMPORT_UT_CONTEXT();

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);
    wfc->Execute(); // execute the capture

    for (int pinIdx = 0; pinIdx < pins.GetNumPins(); pinIdx++)
    {
        const utl_PinSRec& pinSRec = UTL_GetPinRecFromPinM(pins[pinIdx], SITE_1);
        if (pinSRec.GetInstance() < 0) // skip null pins
            continue;

        cout << "Checking: " << pins[pinIdx].GetName() << " tester channel " << pinSRec.GetInstance() << endl;
        int pgid = pinSRec.GetPgid();

        if (!isSim())
        {
            double driveOffset = 0e-9;
            const double accuracy = max(50e-9, wfc->GetCacheGlobal().GetResolution() * 2);
            EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCResponse);
            EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid, EVW_WFCDrive);
            CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
            CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
            bool passed = wfd->CompareStreams(expectHandle, actualHandle, driveOffset, accuracy);
            CHECK(passed);
            if (!passed)
            {
                cout << "Pattern " << patternName << " failed on scan pin: " << pins[pinIdx].GetName() << endl;
                RunTime.Breakpoint("AfterFail", "AfterFailure");
            }
        }
    }
    delete wfd;
    wfc->SetResultDatalog(NULL);
}

//*********************************************************************************
// This test uses waveform capture to verify the scan pattern execution against waveform capture's
// simulation of the generic pattern. This can only be used to verify drive waveforms.
TEST(ScanPatternDrive)
{
    cout << "------------------------------------------------------------------" << endl;
    cout << "Entering ScanPatternDrive";
    if (!OpvarEnabled("ENABLE_SCAN_DRIVE_ONLY"))
    {
        cout << " -- disabled." << endl;
        return;
    }
    cout << endl;
    cout << "------------------------------------------------------------------" << endl;

    const char* patSetupName = "ScanPatternDrivePatSetup";
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(patSetupName, EV_PAT_SETUP);
    PinML TPins("AllPins");
    // Channels are doing capture on themselves, so we don't actually need them connected to the DUT.
    // Disconnect them to avoid TDR waveforms into the DUT board.
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("diag_levels", patSetupName);
    CHECK_ABORT_FAIL(setupObjects.Valid());

    // Loop over patterns
    for (int patternIdx = 0; patternIdx < patsetup->GetNumPatternListRows(); patternIdx++)
    {
        const char *patternName = patsetup->GetPatternListRowObjectName(patternIdx);
        EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(patternName, EV_TI_PATTERN);
        CHECK_ABORT_FAIL(tipat_ptr != NULL);
        UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        dsIter.Begin();
        UTLSrcPatVarSupport src_patlv = patSupport.GetSourcePatternVar(*dsIter);
        const UTL::PinML scanPins = src_patlv.GetScanPins();
	XS_PatternLV *patlv = XS_PatternLVManager::Instance()->GetPatternLV(patternName, XS_DPM_PAT, *dsIter);
        CHECK_ABORT_FAIL(patlv);
        if (!patlv->IsScanPatternType())
            continue;

        cout << "Executing wfcapture on pattern:" << patternName;
        if (!OpvarEnabled(string("OpVar")+patternName))
        {
            cout << " -- disabled." << endl;
            continue;
        }
        cout << endl;
        const TMResultM& ResultsM = DIGITAL.TestPattern(patternName, false, TM_PASS);

        // Setup the waveform capture
        EVW_WFCapture *wfc = static_cast<EVW_WFCapture *>(TR_FindSymbol ("ScanTestCapture", EV_WFCAPTURE));
        CHECK_ABORT_FAIL(wfc);

        char buffer[80];
        sprintf (buffer, "%d", patlv->GetPatternCount() - 4); // stop capturing a few cycles early, to avoid capture
                                                              // glitches that occur at the end of the pattern
        wfc->SetPins (0, GetScanPinStringFromPinML(scanPins));
        wfc->SetStop(buffer);
        RunTime.Breakpoint("AfterBurst", StringS(patternName));
        if (tr_sp->reset_flag != EVs_RUN_MODE) return;
        // Execute the waveform capture and check the results
        ExecuteWaveformCaptureAndCheckResults(wfc, patternName, scanPins);

    }

    // Loop over bursts
    for (int burstIdx = 0; burstIdx < patsetup->GetNumPatternBursts (); burstIdx++)
    {

        UTL::PinML scanPins;
        int burstCycleCount = 0;
        const char *burstName = patsetup->GetPatternBurstName(burstIdx);
        int numBurstRows = patsetup->GetPatternBurstNumRows(burstIdx);
        for (int burstRowIdx = 0; burstRowIdx < numBurstRows; burstRowIdx++)
        {
            const char *patternName = patsetup->GetPatternBurstRowPatternName(burstIdx, burstRowIdx);
            EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(patternName, EV_TI_PATTERN); 
            CHECK_ABORT_FAIL(tipat_ptr != NULL);
            UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());
            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            dsIter.Begin();
            UTLSrcPatVarSupport src_patlv = patSupport.GetSourcePatternVar(*dsIter);
            scanPins += src_patlv.GetScanPins(); // all of the patterns that have scan pins should have the same scan pins
            XS_PatternLV *patlv = XS_PatternLVManager::Instance()->GetPatternLV(patternName, XS_DPM_PAT, *dsIter);
            CHECK_ABORT_FAIL(patlv);
            burstCycleCount += patlv->GetPatternCount();
        }

        cout << "Executing wfcapture on burst:" << burstName;
        if (!OpvarEnabled(string("OpVar")+burstName))
        {
            cout << " -- disabled." << endl;
            continue;
        }
        cout << endl;
        const TMResultM& ResultsM = DIGITAL.TestPattern(burstName, false, TM_PASS);

        // Setup the waveform capture
        EVW_WFCapture *wfc = static_cast<EVW_WFCapture *>(TR_FindSymbol ("ScanTestCapture", EV_WFCAPTURE));
        CHECK_ABORT_FAIL(wfc);

        char buffer[80];
        sprintf (buffer, "%d", burstCycleCount - 4); // stop capturing a few cycles early, to avoid capture
                                                     // glitches that occur at the end of the pattern
        wfc->SetPins (0, GetScanPinStringFromPinML(scanPins));
        wfc->SetStop(buffer);
        RunTime.Breakpoint("AfterBurst", StringS(burstName));
        if (tr_sp->reset_flag != EVs_RUN_MODE) return;

        // Execute the waveform capture and check the results
        ExecuteWaveformCaptureAndCheckResults(wfc, burstName, scanPins);
    }
}

//
// This test just executes patterns and bursts and validates that they passed. So long as the drive and compare waveforms
// are in agreement, the patterns will pass. And since the previous test validated the drive waveforms, this should be a
// pretty good test of the compare waveforms. Note that for this test, we will have to choose the scan configurations that
// contain both drive and compare pins.
TEST(ScanPatternDriveCompare)
{
    cout << "------------------------------------------------------------------" << endl;
    cout << "Entering ScanPatternDriveCompare";
    if (!OpvarEnabled("ENABLE_SCAN_DRIVE_COMPARE"))
    {
        cout << " -- disabled." << endl;
        return;
    }
    cout << endl;
    cout << "------------------------------------------------------------------" << endl;

    const char* patSetupName = "ScanPatternDriveComparePatSetup";
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(patSetupName, EV_PAT_SETUP);
    PinML TPins("AllPins");

    // This test requires the FVLB2 which wires channel 1->9, 2->10 ... 8->18
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("diag_levels", patSetupName);
    CHECK_ABORT_FAIL(setupObjects.Valid());

    // Loop over patterns
    for (int patternIdx = 0; patternIdx < patsetup->GetNumPatternListRows(); patternIdx++)
    {
        const char *patternName = patsetup->GetPatternListRowObjectName(patternIdx);
        EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(patternName, EV_TI_PATTERN);
        CHECK_ABORT_FAIL(tipat_ptr != NULL);
        UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        dsIter.Begin();
        UTLSrcPatVarSupport src_patlv = patSupport.GetSourcePatternVar(*dsIter);
        const UTL::PinML scanPins = src_patlv.GetScanPins();
	XS_PatternLV *patlv = XS_PatternLVManager::Instance()->GetPatternLV(patternName, XS_DPM_PAT, *dsIter);
        CHECK_ABORT_FAIL(patlv);

        cout << "Running TestPattern() on pattern:" << patternName;
        if (!OpvarEnabled(string("OpVar")+patternName))
        {
            cout << " -- disabled." << endl;
            continue;
        }
        cout << endl;
        const TMResultM& ResultsM = DIGITAL.TestPattern(patternName, false, TM_PASS);
        RunTime.Breakpoint("AfterBurst", StringS(patternName));
        if (tr_sp->reset_flag != EVs_RUN_MODE) return;

        // Note: validate result
        CHECK_EQUAL(TM_PASS, ResultsM);

        int testCount = evReg.Read (TSTCA, 0);
        CHECK_EQUAL (patlv->GetPatternCount(), testCount);
    }

    // Loop over bursts
    for (int burstIdx = 0; burstIdx < patsetup->GetNumPatternBursts (); burstIdx++)
    {

        UTL::PinML scanPins;
        int burstCycleCount = 0;
        const char *burstName = patsetup->GetPatternBurstName(burstIdx);
        int numBurstRows = patsetup->GetPatternBurstNumRows(burstIdx);
        for (int burstRowIdx = 0; burstRowIdx < numBurstRows; burstRowIdx++)
        {
            const char *patternName = patsetup->GetPatternBurstRowPatternName(burstIdx, burstRowIdx);
            EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(patternName, EV_TI_PATTERN); 
            CHECK_ABORT_FAIL(tipat_ptr != NULL);
            UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());
            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            dsIter.Begin();
            UTLSrcPatVarSupport src_patlv = patSupport.GetSourcePatternVar(*dsIter);
            scanPins += src_patlv.GetScanPins(); // all of the patterns that have scan pins should have the same scan pins
            XS_PatternLV *patlv = XS_PatternLVManager::Instance()->GetPatternLV(patternName, XS_DPM_PAT, *dsIter);
            CHECK_ABORT_FAIL(patlv);
            burstCycleCount += patlv->GetPatternCount();
        }

        cout << "Running TestPattern() on burst:" << burstName;
        if (!OpvarEnabled(string("OpVar")+burstName))
        {
            cout << " -- disabled." << endl;
            continue;
        }
        cout << endl;
        const TMResultM& ResultsM = DIGITAL.TestPattern(burstName, false, TM_PASS);
        RunTime.Breakpoint("AfterBurst", StringS(burstName));
        if (tr_sp->reset_flag != EVs_RUN_MODE) return;

        // Note: validate result
        CHECK_EQUAL(TM_PASS, ResultsM);

        // Note: read tstca and verify that it matches the pattern count
        int testCount = evReg.Read (TSTCA, 0);
        CHECK_EQUAL (burstCycleCount, testCount);
    }
}

//
// The vectorData can contain spaces. This function skips over spaces to
// find the correct data.
int GetAliasCharIndex(const string &vectorData, int pinIndex, int cycle = 1, int dataRatio = 1)
{
    bool isScanData = (vectorData.find_first_of(';')!= string::npos);
    if (isScanData)
    {
        size_t pos = 0;
        for (int i = 0; i < pinIndex; i++)
        {
            pos = vectorData.find_first_of(';', pos);
            if (pos == vectorData.npos)
                break;
            pos++;
        }
        if (pos != vectorData.npos)
            return pos;
    }
    else
    {
        int dataIndex = pinIndex * dataRatio + (cycle - 1) % dataRatio; 
        for (int idx = 0, nonSpaceIndex = 0; idx < vectorData.size(); idx++)
        {
            if ((dataIndex == nonSpaceIndex) && (vectorData[idx] != ' '))
                return (idx);
            nonSpaceIndex += (vectorData[idx] == ' ') ? 0 : 1;
        }
    }
    return (-1);
}

//
// Invert an alias in the input string
void invertAlias (string &aliasData, int pinIndex)
{
    map<char, char> flipAliasMap = { {'0', '1'}, {'1', '0'}, {'L', 'H'}, {'H','L'} };

    int index = GetAliasCharIndex (aliasData, pinIndex);
    char alias = aliasData[index];

    // Change 0->1 1->0 L->H H->L, This should cause a failure on this cycle/pin
    map<char, char>::const_iterator flippedCharIter = flipAliasMap.find(alias);
    if (flippedCharIter == flipAliasMap.end()) return;
    aliasData[index] = flippedCharIter->second;
}

//
// Invert an alias in the input string
void invertScanAlias (string &aliasData, int scanPinIndex, int scanChainOffset)
{
    map<char, char> flipAliasMap = { {'0', '1'}, {'1', '0'}, {'L', 'H'}, {'H','L'} };

    int index = GetAliasCharIndex (aliasData, scanPinIndex) + scanChainOffset;
    char alias = aliasData[index];

    // Change 0->1 1->0 L->H H->L, This should cause a failure on this cycle/pin
    map<char, char>::const_iterator flippedCharIter = flipAliasMap.find(alias);
    if (flippedCharIter == flipAliasMap.end()) return;
    aliasData[index] = flippedCharIter->second;
}

//
// This test performs the following types of incremental edits and verifies the results for correctness.
//	Modification of vector data in a parallel vector
//	Modification of microinstruction on a parallel vector
//	Modification of vector data in a background vector
//	Modification of vector data in a scan chain
//	Insertion of a parallel vector
//	Deletion of a parallel vector
//	Deletion of a scan vector
TEST(ScanPatternIncrementalEdit)
{
    // Drive pin changes will register on the compare channel. So this maps
    // the drive compare pins in PatScan1111 to the compare pins. Note that
    std::map<int, int> failPinMap = {
        { UTL_GetPgidFromPinM(PinM("P000")), UTL_GetPgidFromPinM(PinM("P008")) },
        { UTL_GetPgidFromPinM(PinM("P004")), UTL_GetPgidFromPinM(PinM("P012")) },
        { UTL_GetPgidFromPinM(PinM("P016")), UTL_GetPgidFromPinM(PinM("P024")) },
        { UTL_GetPgidFromPinM(PinM("P020")), UTL_GetPgidFromPinM(PinM("P028")) },
        { UTL_GetPgidFromPinM(PinM("P032")), UTL_GetPgidFromPinM(PinM("P040")) },
        { UTL_GetPgidFromPinM(PinM("P036")), UTL_GetPgidFromPinM(PinM("P044")) },
        { UTL_GetPgidFromPinM(PinM("P064")), UTL_GetPgidFromPinM(PinM("P072")) },
        { UTL_GetPgidFromPinM(PinM("P068")), UTL_GetPgidFromPinM(PinM("P076")) },
    };

    map<char, char> flipAliasMap = { {'0', '1'}, {'1', '0'}, {'L', 'H'}, {'H','L'} };
    DigitalCollectModeS collectMode = DIGITAL_COLLECT_PIN_FAILS;
    IntS collectSize = 100;
    TMResultM ResultsM;
    char breakpointMsg[80];

    cout << "------------------------------------------------------------------" << endl;
    cout << "Entering ScanPatternIncrementalEdit";
    if (!OpvarEnabled("ENABLE_SCAN_INCREMENTAL_EDIT"))
    {
        cout << " -- disabled." << endl;
        return;
    }
    cout << endl;
    cout << "------------------------------------------------------------------" << endl;

    const char* patSetupName = "ScanPatternDriveComparePatSetup";
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(patSetupName, EV_PAT_SETUP);

    // This test requires the FVLB2 which wires channel 1->9, 2->10 ... 8->18
    UnitTestSetupObjects setupObjects("diag_levels", patSetupName);
    CHECK_ABORT_FAIL(setupObjects.Valid());

    const char *patternName = "PatScan1111";
    // I'm executing this pattern as the second pattern of a burst, just to prove that datalog
    // can correctly pick up on the scan register and offset.
    const char *burstName = "MultipleScanPatterns";
    int domainId = 0;
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(patternName, EV_TI_PATTERN);
    CHECK_ABORT_FAIL(tipat_ptr != NULL);
    PatternLV *patternLV = tipat_ptr ? tipat_ptr->GetGenericPatternLV(domainId) : NULL;
    CHECK_ABORT_FAIL(patternLV);

    PinML patternPins = UTL_GetPinMLFromPgid(patternLV->GetLVPins());
    DIGITAL.Connect(patternPins, DIGITAL_DCL_TO_DUT);

    UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());
    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
    dsIter.Begin();
    UTLSrcPatVarSupport src_patlv = patSupport.GetSourcePatternVar(*dsIter);
    const UTL::PinML scanPins = src_patlv.GetScanPins();
    vector<pair<int,int>> scanVectors = src_patlv.GetScanVectorList();
    XS_PatternLV *patlv = XS_PatternLVManager::Instance()->GetPatternLV(patternName, XS_DPM_PAT, *dsIter);
    CHECK_ABORT_FAIL(patlv);
    //
    // Initial TestPattern just to verify that it properly executes.
    cout << "Running TestPattern() on pattern:" << patternName;
    cout << endl;

    ResultsM = DIGITAL.TestPattern(burstName, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
    DigitalPatternInfoStruct patInfo = DIGITAL.GetPatternInfo();
    CHECK_EQUAL (TM_PASS, patInfo.Result[SITE_1]);

    sprintf (breakpointMsg, "%s initial execution", patternName);
    RunTime.Breakpoint("AfterBurst", StringS(breakpointMsg));
    if (tr_sp->reset_flag != EVs_RUN_MODE) return;

    bool firstPin = true;
    for (int pinIdx = 0; pinIdx < scanPins.GetNumPins(); pinIdx++)
    {
        PinM testPin = scanPins[pinIdx];
        const utl_PinSRec& pinSRec = UTL_GetPinRecFromPinM(scanPins[pinIdx], SITE_1);
        if (pinSRec.GetInstance() < 0) // skip null pins
            continue;

        int scanPinIndex = scanPins.Find(testPin);
        CHECK_ABORT_FAIL(scanPinIndex >= 0);
        int pinIndex = patternPins.Find(testPin);
        CHECK_ABORT_FAIL(pinIndex >= 0);

        cout << "Checking: " << testPin.GetName() << " tester channel " << pinSRec.GetInstance() << endl;
        int pgid = pinSRec.GetPgid();
        
        //
        // Modify vector data in both parallel vector and scan vectors (background)
        for (int vectorOffset = 0; vectorOffset < patternLV->GetPatternSize(); vectorOffset++)
        {
            // see if this vector is a scan vector
            bool scanVector = false;
            int scanChainIndex = 0;
            int numScanChains = scanVectors.size();
            for (scanChainIndex = 0; scanChainIndex < numScanChains; scanChainIndex++)
            {
                if (vectorOffset == scanVectors[scanChainIndex].first)
                {
                    scanVector = true;
                    break;
                }
            }
                
            //
            // Test the first 2 parallel and all of the scan vectors
            if (!scanVector && vectorOffset >= 2)
                continue;

            int scanChainLength =  scanVector ? scanVectors[scanChainIndex].second : 0;
            //
            // modify a sampling of elements of the scan chain
            vector<int> scanChainOffsets;
            for (int i = scanChainIndex; i < scanChainLength; i += 10)
                scanChainOffsets.push_back(i);
            //
            // Get the vector data for this vector, could be parallel or scan data
            string aliasData;
            CHECK(patternLV->GetVectorAliases(vectorOffset, aliasData));
            string originalAliasData = aliasData;
            //
            // Modify the vector data such that the pattern will fail on this vector
            if (scanVector)
            {
                if (scanPinIndex >= 0)
                {   // flip several data bits in the scan chain
                    for (vector<int>::iterator itr = scanChainOffsets.begin(); 
                          itr < scanChainOffsets.end(); itr++)
                        invertScanAlias(aliasData, scanPinIndex, *itr);
                }
                else
                    continue;
            }
            else
                invertAlias(aliasData,  pinIndex);                          // Flip vector data
            CHECK(patternLV->SetVectorAliases(vectorOffset, aliasData)); // Set the changed alias data into the pattern

            // Execute the pattern with datalogging enabled
            ResultsM = DIGITAL.TestPattern(burstName, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
            // Use the datalog results to test that the pattern failed in the way that we expected
            DigitalPatternInfoStruct patInfo = DIGITAL.GetPatternInfo();
            DigitalPatternPinStruct pinInfo = DIGITAL.GetPatternPinInfo();
            int scanRegister = (scanVector) ? scanChainIndex : -1;
            PinM failPin = (failPinMap.count(pgid)) ? UTL_GetPinMFromPgid(failPinMap[pgid]) : testPin;
            CheckPinCycleStatus (failPin, vectorOffset, scanRegister, scanChainOffsets, patInfo, pinInfo);
            // debug breakpoint
            sprintf(breakpointMsg, "%s modified vec%d pin%s", patternName, vectorOffset, (const char *)testPin.GetName());
            RunTime.Breakpoint("AfterBurst", StringS(breakpointMsg));
            if (tr_sp->reset_flag != EVs_RUN_MODE) return;
            //
            // restore the original vector data
            CHECK(patternLV->SetVectorAliases(vectorOffset, originalAliasData)); // Restore original vector data
        }
        break; // break after one pin, checking more is excessive
    }
}

TEST(ScanPatternMicroinstructionEdit)
{
    char breakpointMsg[80];
    TMResultM ResultsM;
    cout << "------------------------------------------------------------------" << endl;
    cout << "Entering ScanPatternMicroinstructionEdit";
    if (!OpvarEnabled("ENABLE_SCAN_MICROINSTRUCTION_EDIT"))
    {
        cout << " -- disabled." << endl;
        return;
    }
    cout << endl;
    cout << "------------------------------------------------------------------" << endl;

    const char* patSetupName = "ScanPatternDriveComparePatSetup";
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(patSetupName, EV_PAT_SETUP);

    // This test requires the FVLB2 which wires channel 1->9, 2->10 ... 8->18
    UnitTestSetupObjects setupObjects("diag_levels", patSetupName);
    CHECK_ABORT_FAIL(setupObjects.Valid());

    const char *patternName = "PatScan1111";
    int domainId = 0;
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(patternName, EV_TI_PATTERN);
    CHECK_ABORT_FAIL(tipat_ptr != NULL);
    PatternLV *patternLV = tipat_ptr ? tipat_ptr->GetGenericPatternLV(domainId) : NULL;
    CHECK_ABORT_FAIL(patternLV);

    UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());
    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
    dsIter.Begin();

    PinML patternPins = UTL_GetPinMLFromPgid(patternLV->GetLVPins());
    DIGITAL.Connect(patternPins, DIGITAL_DCL_TO_DUT);
    XS_PatternLV *patlv = XS_PatternLVManager::Instance()->GetPatternLV(patternName, XS_DPM_PAT, *dsIter);
    CHECK_ABORT_FAIL(patlv);

    cout << patternName << " initial execution." << endl;
    ResultsM = DIGITAL.TestPattern(patternName, false, TM_PASS);            // Execute test
    int originalCount = patlv->GetPatternCount();

    sprintf (breakpointMsg, "%s initial execution", patternName);
    RunTime.Breakpoint("AfterBurst", StringS(breakpointMsg));
    if (tr_sp->reset_flag != EVs_RUN_MODE) return;
    //
    // Test: Modification of microinstruction on a parallel vector
    // Add a RPT to an existing vector
    int rptVector = 3;
    cout << patternName << " adding RPT 10 microinstruction." << endl;
    CHECK_EQUAL(true, patternLV->SetMicroInstruction(rptVector, "RPT 10")); // repeat 10x, adding 9 cycles
    ResultsM = DIGITAL.TestPattern(patternName, false, TM_PASS);            // Execute test
    CHECK_EQUAL(TM_PASS, ResultsM);                                         // validate result
    CHECK_EQUAL(originalCount+9, patlv->GetPatternCount());
    CHECK_EQUAL (originalCount+9, evReg.Read (TSTCA, 0));      // Validate test count

    // debug breakpoint
    sprintf(breakpointMsg, "%s modified microinstruction", patternName);
    RunTime.Breakpoint("AfterBurst", StringS(breakpointMsg));

    cout << patternName << " restoring original microinstruction." << endl;
    CHECK_EQUAL(true, patternLV->SetMicroInstruction(rptVector, "")); // Restore the original microinstruction
    ResultsM = DIGITAL.TestPattern(patternName, false, TM_PASS);            // Execute test
    CHECK_EQUAL(TM_PASS, ResultsM);                                         // validate result
    CHECK_EQUAL(originalCount, patlv->GetPatternCount());
    CHECK_EQUAL (originalCount, evReg.Read (TSTCA, 0));      // Validate test count
    // debug breakpoint
    sprintf(breakpointMsg, "%s restored microinstruction", patternName);
    RunTime.Breakpoint("AfterBurst", StringS(breakpointMsg));
}

TEST(VectorInsertDeleteTest)
{
    char breakpointMsg[80];
    TMResultM ResultsM;
    cout << "------------------------------------------------------------------" << endl;
    cout << "Entering VectorInsertDeleteTest";
    if (!OpvarEnabled("ENABLE_VECTOR_INSERT_DELETE"))
    {
        cout << " -- disabled." << endl;
        return;
    }
    cout << endl;
    cout << "------------------------------------------------------------------" << endl;

    const char* patSetupName = "ScanPatternDrivePatSetup";
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(patSetupName, EV_PAT_SETUP);

    // This test requires the FVLB2 which wires channel 1->9, 2->10 ... 8->18
    UnitTestSetupObjects setupObjects("diag_levels", patSetupName);
    CHECK_ABORT_FAIL(setupObjects.Valid());
    PinML TPins("AllPins");
    // Channels are doing capture on themselves, so we don't actually need them connected to the DUT.
    // Disconnect them to avoid TDR waveforms into the DUT board.
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);

    const char *patternName = "PatScan1111";
    int domainId = 0;
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol(patternName, EV_TI_PATTERN);
    CHECK_ABORT_FAIL(tipat_ptr != NULL);
    PatternLV *patternLV = tipat_ptr ? tipat_ptr->GetGenericPatternLV(domainId) : NULL;
    CHECK_ABORT_FAIL(patternLV);
    UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());
    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
    dsIter.Begin();
    UTLSrcPatVarSupport src_patlv = patSupport.GetSourcePatternVar(*dsIter);
    const UTL::PinML scanPins = src_patlv.GetScanPins();
    XS_PatternLV *patlv = XS_PatternLVManager::Instance()->GetPatternLV(patternName, XS_DPM_PAT, *dsIter);
    CHECK_ABORT_FAIL(patlv);

    cout << "Testing pattern:" << patternName;
    ResultsM = DIGITAL.TestPattern(patternName, false, TM_PASS);
    sprintf (breakpointMsg, "%s initial execution", patternName);
    RunTime.Breakpoint("AfterBurst", StringS(breakpointMsg));
    //
    // Test: Insertion of a parallel vector
    int copyVector = 0;
    int insertLocation = 3;
    string vectorData;
    CHECK(patternLV->GetVectorAliases(copyVector, vectorData));                    // copy some vector data
    CHECK_EQUAL(0, patternLV->InsertVector(insertLocation));                          // insert a new vector
    CHECK(patternLV->SetVectorAliases(insertLocation, vectorData));                    // set the failing alias info
    CHECK_EQUAL(0, patternLV->ChangeWaveformRef(insertLocation, vectorData.c_str(), "T0")); // set the waveform table

    ResultsM = DIGITAL.TestPattern(patternName, false, TM_PASS);
    sprintf (breakpointMsg, "%s after insert vector", patternName);
    RunTime.Breakpoint("AfterBurst", StringS(breakpointMsg));
    if (tr_sp->reset_flag != EVs_RUN_MODE) return;

    // Setup the waveform capture
    EVW_WFCapture *wfc = static_cast<EVW_WFCapture *>(TR_FindSymbol ("ScanTestCapture", EV_WFCAPTURE));
    CHECK_ABORT_FAIL(wfc);

    char buffer[80];
    sprintf (buffer, "%d", patlv->GetPatternCount() - 4); // stop capturing a few cycles early, to avoid capture
                                                          // glitches that occur at the end of the pattern
    wfc->SetPins (0, GetScanPinStringFromPinML(scanPins));
    wfc->SetStop(buffer);
    // Execute the waveform capture and check the results
    ExecuteWaveformCaptureAndCheckResults(wfc, patternName, scanPins);

    //
    // Delete the inserted vector
    CHECK_EQUAL(0, patternLV->DeleteVector(insertLocation));
    ResultsM = DIGITAL.TestPattern(patternName, false, TM_PASS);
    sprintf (breakpointMsg, "%s after delete parallel vector", patternName);
    RunTime.Breakpoint("AfterBurst", StringS(breakpointMsg));
    if (tr_sp->reset_flag != EVs_RUN_MODE) return;
    // Execute the waveform capture and check the results
    ExecuteWaveformCaptureAndCheckResults(wfc, patternName, scanPins);

    //
    // Test: Deletion of a scan vector
    int scanVector = 4;
    CHECK_EQUAL(0, patternLV->DeleteVector(scanVector));
    ResultsM = DIGITAL.TestPattern(patternName, false, TM_PASS);
    sprintf (breakpointMsg, "%s after delete scan vector", patternName);
    RunTime.Breakpoint("AfterBurst", StringS(breakpointMsg));
    if (tr_sp->reset_flag != EVs_RUN_MODE) return;
    // Execute the waveform capture and check the results
    ExecuteWaveformCaptureAndCheckResults(wfc, patternName, scanPins);

    //
    // Force pattern reload

    // put the original pattern back (revert the pattern object to the original upf file contents).
    const char *upfPath = tipat_ptr->GetOrigEpfPathName();
    CHECK(upfPath != NULL);
    const char *unoPath = tipat_ptr->GetEvoPathName();
    CHECK(unoPath != NULL);
    const char *fileName = tipat_ptr->GetFileName();
    CHECK(fileName != NULL);
    EV_Cpgid cpgid = tipat_ptr->GetCpgid();
    const char *pgname = cpgid.GetName();

    bool istatus = tipat_ptr->RemapPattern(upfPath, unoPath, fileName, pgname, 0);
    CHECK(istatus == 0);

    patlv->RemapPattern(); 

}
