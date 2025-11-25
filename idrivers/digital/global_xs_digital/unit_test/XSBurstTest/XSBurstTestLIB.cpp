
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
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include <cstdlib>
#include <rtts_stubs.h>
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <utl_PinML.h>
#include "support_lib/xs_digital/waveform_compiler/XS_WFCompiler.h"

#include <unit_test/LtxUtso.h>

// Current the test count and the IGEN can get out of sync when using flags. The JSRI test
// used to use the test count to determine which subroutine was called. Because this is not
// working correctly the test has been changed to use Load Counter D. When the test count
// problem is fixed remove this define.
#define FLAGS_BROKEN 1


namespace {
    const int32 ENABLE_BURST_CONTROL_X1        = 0x00000001;
    const int32 ENABLE_BURST_CONTROL_X2        = 0x00000002;
    const int32 ENABLE_FLAG_COUNTER_X1         = 0x00000004;
    const int32 ENABLE_FLAG_COUNTER_X2         = 0x00000008;
    const int32 ENABLE_DATALOG_TEST_X1         = 0x00000010;
    const int32 ENABLE_DATALOG_TEST_X2         = 0x00000020;
    const int32 ENABLE_FAILLOG_TEST_X1         = 0x00000040;
    const int32 ENABLE_FAILLOG_TEST_X2         = 0x00000080;
    const int32 ENABLE_KEEPALIVE_TEST_X1       = 0x00000100;
    const int32 ENABLE_KEEPALIVE_TEST_X2       = 0x00000200;
    const int32 ENABLE_JUMPJSR_TEST_X1         = 0x00000400;
    const int32 ENABLE_JUMPJSR_TEST_X2         = 0x00000800;
    const int32 ENABLE_STOP_TEST_X1            = 0x00001000;
    const int32 ENABLE_STOP_TEST_X2            = 0x00002000;
    const int32 ENABLE_WALKING_FAIL_TEST_X1    = 0x00004000;
    const int32 ENABLE_WALKING_FAIL_TEST_X2    = 0x00008000;
    const int32 ENABLE_DUMP_INFO               = 0x00010000;
    const int32 ENABLE_FAIL_TESTS              = 0x10000000;

    unsigned int hut_debug_code                = 0;

    const StringS Burst_one_dpm                = "Burst_1_DPM";            // Burst with one DPM-only pattern without failures
    const StringS Burst_three_dpm              = "Burst_3_DPM";            // Burst with three DPM-only patterns without failures
    const StringS Burst_one_cpm                = "Burst_1_CPM";            // Burst with one CPM-only pattern without failures
    const StringS Burst_three_cpm              = "Burst_3_CPM";            // Burst with three CPM-only patterns without failures
    const StringS Burst_one_cpm_one_dpm_pat    = "Burst_2_CPM_DPM";        // Burst with one CPM-only and one DPM-only patterns without failures
    const StringS Burst_one_dpm_one_cpm_pat    = "Burst_2_DPM_CPM";        // Burst with one DPM-only and one CPM-only patterns without failures
    const StringS Burst_dpm_fail               = "Burst_1_DPM_fail";       // Burst with one DPM-only pattern with failures
    const StringS Burst_cpm_fail               = "Burst_1_CPM_fail";       // Burst with one CPM-only pattern with failures
    const StringS Burst_dpm_long               = "Burst_DPM_long";         // Burst with long DPM 
    const StringS Burst_cpm_long               = "Burst_CPM_long";         // Burst with long CPM
    const StringS Burst_cpm_fail_igf_pass      = "Burst_CPM_fail_igf_pass";
    const StringS Burst_cpm_fail_igf_fail      = "Burst_CPM_fail_igf_fail";
    const StringS Burst_cpm_fail_igf_mid       = "Burst_CPM_fail_igf_mid";
    const StringS Burst_dpm_soc                = "Burst_DPM_SOC";
    const StringS Burst_cpm_soc                = "Burst_CPM_SOC";
    const StringS Burst_cpm_chkLabel           = "Burst_CPM_ChkLabel";
    const StringS Burst_cpm_infloop            = "Burst_CPM_INFLOOP";
    const StringS Burst_FlagsCPU               = "Burst_FlagsCPU";
    const StringS Burst_Counters               = "Burst_Counters";
    const StringS Burst_FlagsCPUFail           = "Burst_FlagsCPUFail";
    const StringS Burst_FailCounter            = "Burst_FailCounter";
    const StringS Burst_TestCountInhibit       = "Burst_TestCountInhibit";
    const StringS Burst_FlagF123               = "Burst_FlagF123";
    const StringS Burst_JMPJSR                 = "Burst_JMPJSR";
    const StringS Burst_JSRICaseA              = "Burst_JSRICaseA";
    const StringS Burst_JSRICaseB              = "Burst_JSRICaseB";
    const StringS Burst_WalkingTest            = "Burst_WalkingTest";

    const StringS Patt_dpm                     = "PatDPM";                 // short DPM-only pattern without failures
    const StringS Patt_dpm_1                   = "PatDPM_1";               // short DPM-only pattern without failures
    const StringS Patt_dpm_2                   = "PatDPM_2";               // short DPM-only pattern without failures
    const StringS Patt_dpm_fail                = "PatDPM_fail";            // short DPM-only pattern with failures
    const StringS Patt_dpm_fail_mask           = "PatDPM_fail_mask";       // short DPM-only pattern with failures to test masked pins
    const StringS Patt_cpm                     = "PatCPM";                 // short CPM-only pattern without failures
    const StringS Patt_cpm_1                   = "PatCPM_1";               // short CPM-only pattern without failures
    const StringS Patt_cpm_2                   = "PatCPM_2";               // short CPM-only pattern without failures
    const StringS Patt_cpm_fail                = "PatCPM_fail";            // short CPM-only pattern with failures
    const StringS Patt_cpm_chklabel            = "PatCPM.PatCPM_st" ;
    const StringS Patt_dpm_long                = "PatDPM_LargeRPT";
    const StringS Patt_cpm_long                = "PatCPM_LargeRPT";
    const StringS Patt_KAPUp                   = "PatKAPCountUp";
    const StringS Patt_KAPDn                   = "PatKAPCountDn";
    const StringS Patt_stop_fail               = "PatCPM_WithKA.StartStopFail";
    const StringS Patt_stop_idle               = "PatCPM_WithKA.StartStopIdle";
    const StringS Patt_stop_ka                 = "PatCPM_WithKA.StartStopKA";
    const StringS Patt_cont_ka                 = "PatCPM_WithKA.StartContKA";
    const StringS Patt_cpm_flags_counters      = "PatCPM_FlagsCounters";

    const StringS Burst_one_dpmx2              = "Burst_1_DPMx2";          // Burst with one DPM-only pattern without failures
    const StringS Burst_three_dpmx2            = "Burst_3_DPMx2";          // Burst with three DPM-only patterns without failures
    const StringS Burst_one_cpmx2              = "Burst_1_CPMx2";          // Burst with one CPM-only pattern without failures
    const StringS Burst_three_cpmx2            = "Burst_3_CPMx2";          // Burst with three CPM-only patterns without failures
    const StringS Burst_one_cpm_one_dpm_patx2  = "Burst_2_CPM_DPMx2";      // Burst with one CPM-only and one DPM-only patterns without failures
    const StringS Burst_dpm_failx2             = "Burst_1_DPM_failx2";     // Burst with one DPM-only pattern with failures
    const StringS Burst_cpm_failx2             = "Burst_1_CPM_failx2";     // Burst with one CPM-only pattern with failures
    const StringS Burst_dpmx2_long             = "Burst_DPMx2_long";       // Burst with long DPM 
    const StringS Burst_cpmx2_long             = "Burst_CPMx2_long";       // Burst with long CPM
    const StringS Burst_cpm_failx2_igf_pass    = "Burst_CPM_failx2_igf_pass";
    const StringS Burst_cpm_failx2_igf_fail    = "Burst_CPM_failx2_igf_fail";
    const StringS Burst_cpm_failx2_igf_mid     = "Burst_CPM_failx2_igf_mid";
    const StringS Burst_dpmx2_soc              = "Burst_DPMx2_SOC";
    const StringS Burst_cpmx2_soc              = "Burst_CPMx2_SOC";
    const StringS Burst_cpmx2_ckhLabel         = "Burst_CPMx2_ChkLabel";
    const StringS Burst_cpmx2_infloop          = "Burst_CPMx2_INFLOOP";
    const StringS Burst_FlagsCPUx2             = "Burst_FlagsCPUx2";
    const StringS Burst_Countersx2             = "Burst_Countersx2";
    const StringS Burst_FlagsCPUFailx2         = "Burst_FlagsCPUFailx2";
    const StringS Burst_FailCounterx2          = "Burst_FailCounterx2";
    const StringS Burst_TestCountInhibitx2     = "Burst_TestCountInhibitx2";
    const StringS Burst_FlagF123x2             = "Burst_FlagF123x2";
    const StringS Burst_JMPJSRx2               = "Burst_JMPJSRx2";
    const StringS Burst_JSRICaseAx2            = "Burst_JSRICaseAx2";
    const StringS Burst_JSRICaseBx2            = "Burst_JSRICaseBx2";
    const StringS Burst_WalkingTestx2          = "Burst_WalkingTestx2";
 
    const StringS Patt_dpmx2                   = "PatDPMx2";               // short DPM-only pattern without failures
    const StringS Patt_dpm_1x2                 = "PatDPM_1x2";             // short DPM-only pattern without failures
    const StringS Patt_dpm_2x2                 = "PatDPM_2x2";             // short DPM-only pattern without failures
    const StringS Patt_dpm_failx2              = "PatDPM_failx2";          // short DPM-only pattern with failures
    const StringS Patt_cpmx2                   = "PatCPMx2";               // short CPM-only pattern without failures
    const StringS Patt_cpm_1x2                 = "PatCPM_1x2";             // short CPM-only pattern without failures
    const StringS Patt_cpm_2x2                 = "PatCPM_2x2";             // short CPM-only pattern without failures
    const StringS Patt_cpm_failx2              = "PatCPM_failx2";          // short CPM-only pattern with failures
    const StringS Patt_cpmx2_chklabel          = "PatCPMx2.PatCPMx2_st" ;
    const StringS Patt_dpmx2_long              = "PatDPM_LargeRPTx2";
    const StringS Patt_cpmx2_long              = "PatCPM_LargeRPTx2";
    const StringS Patt_KAPUpx2                 = "PatKAPCountUpx2";
    const StringS Patt_KAPDnx2                 = "PatKAPCountDnx2";
    const StringS Patt_stop_failx2             = "PatCPM_WithKAx2.StartStopFail";
    const StringS Patt_stop_idlex2             = "PatCPM_WithKAx2.StartStopIdle";
    const StringS Patt_stop_kax2               = "PatCPM_WithKAx2.StartStopKA";
    const StringS Patt_cont_kax2               = "PatCPM_WithKAx2.StartContKA";

    const int PatCPM_cycles                    = 249;   
    const int PatCPM_1_cycles                  = 2579; 
    const int PatCPM_1x2_cycles                = 274 * 2;      
    const int PatCPM_2_cycles                  = 114;   
    const int PatCPM_2x2_cycles                = 231 * 2;   
    const int PatCPM_InfLoop_cycles            = 380;   
    const int PatCPM_InfLoopx2_cycles          = 1324;  
    const int PatCPM_LargeRPT_cycles           = 13118; 
    const int PatCPM_LargeRPTx2_cycles         = 13980 * 2; 
    const int PatCPM_WithKA_cycles             = 116;   
    const int PatCPM_fail_cycles               = 312;   
    const int PatCPM_failx2_cycles             = 22 * 2;    
    const int PatCPMx2_cycles                  = 281 * 2;
    const int Pat_stop_fail_cycles             = 34;
    const int Pat_stop_fail_cyclesx2           = 34;
    const int Pat_stop_idle_cycles             = 44;
    const int Pat_stop_idle_cyclesx2           = 44;
    const int Pat_stop_ka_cycles               = 79;	// 7 + 72 for first KAP loop
    const int Pat_stop_ka_cyclesx2             = 174;
    const int Pat_cont_ka_cycles               = 143;	// 71 + 72 for first KAP loop
    const int Pat_cont_ka_cyclesx2             = 228;
    const int Pat_stop_no_ka_cycles            = 7;
    const int Pat_stop_no_ka_cyclesx2          = 14;
    const int Pat_cont_no_ka_cycles            = 71;
    const int Pat_cont_no_ka_cyclesx2          = 40;

    const int PatDPM_cycles                    = 291;
    const int PatDPM_1_cycles                  = 802;
    const int PatDPM_1x2_cycles                = 66 * 2;
    const int PatDPM_2_cycles                  = 282;  
    const int PatDPM_2x2_cycles                = 51 * 2;
    const int PatDPM_LargeRPT_cycles           = 13283;
    const int PatDPM_LargeRPTx2_cycles         = 15486 * 2;
    const int PatDPM_fail_cycles               = 322;
    const int PatDPM_failx2_cycles             = 22 * 2;
    const int PatDPMx2_cycles                  = 12 * 2;  

    const int Burst_one_dpm_cycles             = 291;   // PatDPM          291
    const int Burst_dpm_fail_cycles            = 322;   // PatDPM_Fail     322
    const int Burst_three_dpm_cycles           = 1375;  // PatDPM + PatDPM_1 + PatDPM_2 = 291 + 802 + 282  = 1375
    const int Burst_dpm_soc_cycles             = 11000; // PatDPM_LargeRPT 13283 SOC 11000   why 0 ????
    const int Burst_dpm_long_cycles            = 13283; // PatDPM_LargeRPT 13283
    const int Burst_one_dpmx2_cycles           = 12 * 2;    // PatDPMx2        12
    const int Burst_dpm_failx2_cycles          = 22 * 2;    // PatDPM_failx2   22
    const int Burst_three_dpmx2_cycles         = 139 * 2;   // PatDPMx2 + PatDPM_1x2 + PatDPM_2x2 = 12 + 66 + 61 = 139
    const int Burst_dpmx2_soc_cycles           = 11000; // PatDPM_LargeRPTx2 15476 SOC 11000 why 0 ???? 
    const int Burst_dpmx2_long_cycles          = 15486 * 2; // PatDPM_LargeRPTx2 15486 

    const int Burst_one_cpm_cycles             = 249;   // PatCPM          249 (if last vector is CPM only 1 cycle of that vector is executed)
    const int Burst_cpm_fail_cycles            = 281;   // PatCPM_fail     281 (if last vector is CPM only 1 cycle of that vector is executed)
    const int Burst_three_cpm_cycles           = 2880;  // PatCPM + PatCPM_1 + PatCPM_2 = 280 + 2579 + 114 = 2973
    const int Burst_cpm_soc_cycles             = 10000; // PatCPM_LargeRPT 13118 SOC 10000
    const int Burst_cpm_long_cycles            = 13118; // PatCPM_LargeRPT 13118
    const int Burst_one_cpmx2_cycles           = 281 * 2;   // PatCPMx2        281
    const int Burst_cpm_failx2_cycles          = 22 * 2;    // PatCPM_failx2   22
    const int Burst_three_cpmx2_cycles         = 786 * 2;   // PatCPMx2 + PatCPM_1x2 + PatCPM_2x2 = 281 + 274 + 231 = 786
    const int Burst_cpmx2_soc_cycles           = 10000; // PatCPM_LargeRPTx2 13980 SOC 10000    why 0 ????
    const int Burst_cpmx2_long_cycles          = 13980 * 2; // PatCPM_LargeRPTx2 13980
    const int Burst_two_cpm_dpm_cycles         = PatCPM_cycles + PatDPM_cycles;

    const int Burst_one_cpm_one_dpm_cycles     = 571;   // PatCPM + PatDPM = 280 + 291 = 571
    const int Burst_one_cpm_one_dpmx2_cycles   = 293 * 2;   // PatCPMx2 + PatDPMx2 = 281 + 12 = 293

    const int Burst_FlagsCPU_cycles            = 183;
    const int Burst_Counters_cycles            = 186;
    const int Burst_FlagsCPUFail_cycles        = 187;
    const int Burst_FailCounter_cycles         = 231;
    const int Burst_TestInhibit_cycles         = 20;
    const int Burst_TestCountInh_total_cycles  = 339;
    const int Burst_TestCountInhibit_cycles    = Burst_TestCountInh_total_cycles - Burst_TestInhibit_cycles; // 319
    const int Burst_FlagF123_cycles            = 184;
    const int Burst_JMPJSR_cycles              = 400;
    const int Burst_WalkingTest_cycles         = 48;
        
    const int Burst_FlagsCPUx2_cycles            = 183*2;
    const int Burst_Countersx2_cycles            = 186*2;
    const int Burst_FlagsCPUFailx2_cycles        = 187*2;
    const int Burst_FailCounterx2_cycles         = 231*2;
    const int Burst_TestInhibitx2_cycles         = 20*2;
    const int Burst_TestCountInhx2_total_cycles  = 339*2;
    const int Burst_TestCountInhibitx2_cycles    = Burst_TestCountInhx2_total_cycles - Burst_TestInhibitx2_cycles; // 319*2
    const int Burst_FlagF123x2_cycles            = 184*2;
    const int Burst_JMPJSRx2_cycles              = 222*2;
    const int Burst_WalkingTestx2_cycles         = 48*2;

    const bool dlog = true;
    const bool nodlog = false;

    struct XS_StopInfoStruct
    {
    public:
        StringS Burst;
        StringS expSourceFile;
        TMResultS expResult;
        bool enaKA;
        int expCycCnt;
        int expVecOffset;
        int expSourceLine;
        int expNumRecords;
        int expFailingPinsCount;
    };

}

/* ========================================================================================== */

//----------------------------------------------------------------------------
void DumpPatternInfo(const DigitalPatternInfoStruct& patternInfo)
{
    if (!(hut_debug_code & ENABLE_DUMP_INFO)) return;

    cout << "    PatternInfo:" << endl;
    cout << "        BurstName = " << patternInfo.BurstName << endl;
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
    cout << "        DomainName = " << patternInfo.DomainName << endl;
    cout << "        DataRatio = " << patternInfo.DataRatio << endl;
    cout << "        MTDCount = " << patternInfo.MTDCount << endl;
    cout << "        MTDVecOffset = " << patternInfo.MTDVecOffset << endl;
    cout << "        MTDSourceLine = " << patternInfo.MTDSourceLine << endl;
}

void DumpPatternPinInfo(const DigitalPatternPinStruct& pinInfo)
{
    if (!(hut_debug_code & ENABLE_DUMP_INFO)) return;
    cout << "    PatternPinInfo:" << endl;
    int nPins = pinInfo.Pins.GetNumPins();
    cout << "      Pins =";
    for (int i = 0; i < nPins; i++)
        cout << " " << pinInfo.Pins[i].GetName();
    cout << endl;

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        cout << "      Site " << *siteItr << ":" << endl;
        int numRecs = pinInfo.NumRecords[*siteItr];
        cout << "        NumRecords = " << numRecs << endl;
        for (int rec = 0; rec < numRecs; rec++) {
            cout << "        Record " << rec << ":" << endl;
            cout << "          FailingPinsCount = " << pinInfo.FailingPinsCount[*siteItr][rec] << endl;
            cout << "          PinStatus =   ";
            for (int i = 0; i < nPins; i++)
                cout << pinInfo.PinStatus[*siteItr][rec][i];
            cout << endl;
            cout << "          DatalogChar = " << pinInfo.DatalogChar[*siteItr][rec] << endl;
        }
    }

    int numHdrs = pinInfo.HeaderPins.GetSize();
    for (int i = 0; i < numHdrs; i++) {
        PinML headerPins = pinInfo.HeaderPins[i];
        cout << "HeaderPins[" << i << "]:";
        nPins = headerPins.GetNumPins();
        for (int j = 0; j < nPins; j++)
            cout << " " << headerPins[j].GetName();
        cout << endl;
    }
}


//----------------------------------------------------------------------------
void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

void Breakpoint(const char* BPName, unsigned int hut_debug)
{
   if (hut_debug_code & hut_debug)
      EV_BreakPoint(BPName);
   else
      Breakpoint(BPName);
}

//----------------------------------------------------------------------------
bool IsBreakpointSet(const char* BPName, unsigned int hut_debug)
{
   bool brk = FALSE;
    if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName))) brk = TRUE;
    return (brk);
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

// ***************************************************************************** 
// note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside validateCycleCount() which
//       is not a member of UnitTest::Test.
static void validateCycleCount(const PinML &pins, int expectedCycleCount, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_, bool is_evX2 = false)
{
    int32 cycleCount = 0;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    int multi = is_evX2 ? 2 : 1;
    int32 error_code;
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        int tch = (*it1).GetInstance();
        cycleCount =tr_read_int(TPA_0, TSTCB, ~tch, &error_code) * multi; 
        if ((cycleCount > 0) && (cycleCount < TR_NO_INT))
            break;
    }
    CHECK(cycleCount == expectedCycleCount);
    if (cycleCount != expectedCycleCount)
        cout << "    executed cycle count = " << cycleCount << ", Expected = " << expectedCycleCount << endl;
}

// note: m_details and testResults_ are UnitTest::Test class member data or member function parameters.
//       Passing them as parameters allows the CHECK macros to be used inside validateBurstResult() which
//       is not a member of UnitTest::Test.
static void validateBurstResult(const TMResultM& resultM, const TMResultS& expectedResult,
                                const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    CHECK(resultM == expectedResult);
    if (resultM != expectedResult) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = "
                    << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                            : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                               : ((resultM[*siteItr] == TM_NOTEST) ? "TM_NOTEST"
                                    : "TM_TIMEOUT")))
                    << ".  Expected = " << expectedResult << endl;
        }
    }
}

//*********************************************************************************
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1075, 0, 100))); // FVLB2
}

//*********************************************************************************
static bool DBDone = false;
static int DBInstalled = 0;
static const int FX1Mask =  0x1;
static const int FX2Mask =  0x2;
static const int FXHVMask = 0x4;
static const int FXHSMask = 0x8;

TEST(XSBurstTestInitOpvar)
{
    // This must be the second test
    hut_debug_code = 0;
    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = atoi(HUT_DEBUG_STRING);
        std::cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING 
                  << " - hut_debug_code = " << hut_debug_code << " (0x" 
                  << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "ENABLE_BURST_CONTROL_X1", ENABLE_BURST_CONTROL_X1},
            { "ENABLE_BURST_CONTROL_X2", ENABLE_BURST_CONTROL_X2},
            { "ENABLE_FLAG_COUNTER_X1", ENABLE_FLAG_COUNTER_X1},
            { "ENABLE_FLAG_COUNTER_X1", ENABLE_FLAG_COUNTER_X2},
            { "ENABLE_DATALOG_TEST_X1", ENABLE_DATALOG_TEST_X1},
            { "ENABLE_DATALOG_TEST_X2", ENABLE_DATALOG_TEST_X2},
            { "ENABLE_FAILLOG_TEST_X1", ENABLE_FAILLOG_TEST_X1},
            { "ENABLE_FAILLOG_TEST_X2", ENABLE_FAILLOG_TEST_X2},
            { "ENABLE_KEEPALIVE_TEST_X1", ENABLE_KEEPALIVE_TEST_X1},
            { "ENABLE_KEEPALIVE_TEST_X2", ENABLE_KEEPALIVE_TEST_X2},
            { "ENABLE_JUMPJSR_TEST_X1", ENABLE_JUMPJSR_TEST_X1},
            { "ENABLE_JUMPJSR_TEST_X2", ENABLE_JUMPJSR_TEST_X2},
            { "ENABLE_STOP_TEST_X1", ENABLE_STOP_TEST_X1},
            { "ENABLE_STOP_TEST_X2", ENABLE_STOP_TEST_X2},
            { "ENABLE_WALKING_FAIL_TEST_X1", ENABLE_WALKING_FAIL_TEST_X1},
            { "ENABLE_WALKING_FAIL_TEST_X2", ENABLE_WALKING_FAIL_TEST_X2},
            { "ENABLE_DUMP_INFO", ENABLE_DUMP_INFO},
            { "ENABLE_FAIL_TESTS", ENABLE_FAIL_TESTS}
        };

        const int opvar_hut_debug_array_size = sizeof(opvar_hut_debug_array) / sizeof(opvar_hut_debug_array[0]);
        for (int ii = 0; ii < opvar_hut_debug_array_size; ++ii) {
            OpVar OpVar = OpVar::Find(opvar_hut_debug_array[ii].OpVarName);
            if (OpVar.Valid()) {
                const Expression expr = OpVar.GetContent();
                if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
                    hut_debug_code |= opvar_hut_debug_array[ii].HutDebugValue;
                }
            }
            else {
                std::cout << "WARNING: OpVar: " << opvar_hut_debug_array[ii].OpVarName << " is NOT defined, but used." << std::endl;
            }
        } // for (int ii = 0; ...)
        std::cout << "HUT_DEBUG (OpVar) : hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    }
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
                if (bd.PartName == "TH_PECFX") {
                    DB[6] = '1';
                    DBInstalled |= FX1Mask;
                }
                else if (bd.PartName == "TH_PECFX2") {
                    DB[7] = '2';
                    DBInstalled |= FX2Mask;
                }
                else if (bd.PartName == "TH_PECHV") {
                    DB[8] = 'V';
                    DBInstalled |= FXHVMask;
                }
                else if (bd.PartName == "TH_PECHS") {
                    DB[9] = 'S';
                    DBInstalled |= FXHSMask;
                }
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
    PinML pins("TPins");
    DLOG.Functional(pins, TM_PASS, UTL_VOID, "Pass", UTL_VOID, 10, ER_FAIL);
}

//*********************************************************************************
  
TEST(XSBurstControl_x1)
{
    if (((hut_debug_code & ENABLE_BURST_CONTROL_X1) == 0)  || !DBDone ) {
        cout << endl << "Skipping XSBurstControl_x1 tests" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X1", "DCMask", "ACMask", "FmtLevels", "PatSetup_X1");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X1");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();

        if (connectedToTester)
            cout << "- Start of XS BurstControl Tests evX1- " << endl;
        else
            cout << "- Start of XS BurstControl Tests evX1 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM status;
        TMResultM ResultsM;
//DPM only 
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_1:1 Running TestPattern() with passing  DPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpm, false, TM_PASS);
        RunTime.Breakpoint("after_test_dpm", StringS("TestPattern - DPM\n"));

        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Burst_one_dpm_cycles, m_details, testResults_);
 
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_1:2 Running TestPattern() with passing large RPT DPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpm_long, false, TM_PASS);
        RunTime.Breakpoint("after_test_dpm_long", StringS("TestPattern - DPM\n"));

        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Burst_dpm_long_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:3 Running TestPattern() with failing DPM pattern" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Patt_dpm_fail, false, TM_FAIL);
         RunTime.Breakpoint("after_test_dpm", StringS("TestPattern - DPM fail\n"));
 
         validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_fail_cycles, m_details, testResults_);
        
         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:4 Running TestPattern() with passing  Burst with one DPM pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_one_dpm, false, TM_PASS);
         RunTime.Breakpoint("After_Test_Burst_1_DPM", StringS("TestPattern Burst - 1 DPM\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_one_dpm_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:5 Running TestPattern() with passing  Burst with three DPM patterns" << endl; 
         cout << "------------------------------------------------------------------" << endl;       
         ResultsM = DIGITAL.TestPattern(Burst_three_dpm, false, TM_PASS);
         RunTime.Breakpoint("After_Test_Burst_3_DPM", StringS("TestPattern Burst - 3 DPM\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_three_dpm_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:6 Running TestPattern() with failing burst one DPM pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_dpm_fail, false, TM_FAIL);
         RunTime.Breakpoint("After_Test_DPM_fail", StringS("TestPattern - DPM fail\n"));

         validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_fail_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:7 Running TestPattern() with passing burst DPM pattern with PatternRow and SOC setup" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_dpm_soc, false, TM_PASS );
         RunTime.Breakpoint("After_Test_Burst_dpm_soc", StringS("TestPattern Burst - DPM_SOC\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_soc_cycles, m_details, testResults_);

// ExecutePattern                  
         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:8 Running ExecutePattern(),WaitForPatternResult() with passing  DPM pattern" << endl;
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Patt_dpm_long);
         RunTime.Breakpoint("after_test_Patt_dpm_long", StringS("ExecutePattern - DPM\n"));
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
         CHECK(status == DIGITAL_PATTERN_IDLE);
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_long_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:9 Running ExecutePattern(),WaitForPatternResult() with passing  Burst with one DPM pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Burst_dpm_long);
         RunTime.Breakpoint("After_Test_Burst_1_DPM_long", StringS("ExecutePattern Burst - 1 DPM\n"));
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
         CHECK(status == DIGITAL_PATTERN_IDLE);
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_long_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:10 Running ExecutePattern(),WaitForPatternResult() with passing  Burst with three DPM patterns" << endl; 
         cout << "------------------------------------------------------------------" << endl;       
         DIGITAL.ExecutePattern(Burst_three_dpm);
         RunTime.Breakpoint("After_Test_Burst_3_DPM", StringS("ExecutePattern Burst - 3 DPM\n"));
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
         CHECK(status == DIGITAL_PATTERN_IDLE);
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_three_dpm_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:11 Running ExecutePattern(),WaitForPatternResult() with failing burst one DPM pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Patt_dpm_fail);
         RunTime.Breakpoint("After_Test_DPM_fail", StringS("ExecutePattern - DPM fail\n"));
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
         CHECK(status == DIGITAL_PATTERN_IDLE);
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_fail_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:12 Running ExecutePattern(),ReadPatternStatus(),WaitForPatternResult() with passing burst DPM pattern with PatternRow and SOC setup" << endl;
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Burst_dpm_soc);
         RunTime.Breakpoint("After_Test_Burst_dpm_soc", StringS("ExecutePattern Burst - DPM SOC\n"));
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
         CHECK(status == DIGITAL_PATTERN_IDLE);
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_soc_cycles, m_details, testResults_);

//CPM only tests        
         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:13 Running TestPattern() with passing  CPM pattern" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Patt_cpm);
         RunTime.Breakpoint("After_Test_CPM", StringS("TestPattern - CPM\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_one_cpm_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:14 Running TestPattern() with passing large RPT CPM pattern" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Patt_cpm_long, false, TM_PASS);
         RunTime.Breakpoint("after_test_cpm_long", StringS("TestPattern - DPM\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_long_cycles, m_details, testResults_);

          cout << "------------------------------------------------------------------" << endl;
          cout << "Test_1:15 Running TestPattern() with failing CPM pattern" << endl;
          cout << "------------------------------------------------------------------" << endl;
          ResultsM = DIGITAL.TestPattern(Patt_cpm_fail, false, TM_FAIL);
          RunTime.Breakpoint("after_test_cpm_fail", StringS("TestPattern - CPM fail\n"));

          validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
          if (connectedToTester)
              validateCycleCount(TPins, Burst_cpm_fail_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:16 Running TestPattern() with passing  CPM pattern with label" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Patt_cpm_chklabel);
         RunTime.Breakpoint("After_Test_CPM", StringS("TestPattern - CPM Label\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_one_cpm_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:17 Running TestPattern() with passing  Burst with one CPM pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_one_cpm);
         RunTime.Breakpoint("After_Test_Burst_1_CPM", StringS("TestPattern Burst - 1 CPM\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_one_cpm_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:18 Running TestPattern() with passing  Burst with three CPM patterns" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_three_cpm);
         RunTime.Breakpoint("After_Test_Burst_3_CPM", StringS("TestPattern Burst - 3 CPM\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_three_cpm_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:19 Running TestPattern() with failing CPM pattern" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_cpm_fail);
         RunTime.Breakpoint("After_Test_CPM_fail", StringS("TestPattern - CPM fail\n"));
            
         validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_fail_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:20 Running TestPattern() with passing  long CPM pattern" << endl;
         cout << "------------------------------------------------------------------" << endl;

         ResultsM = DIGITAL.TestPattern(Patt_cpm_long);
         RunTime.Breakpoint("After_Test_CPM_long", StringS("TestPattern - CPM long\n"));
            
         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_long_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:21 Running TestPattern() with passing  CPM burst using pattern label" << endl;
         cout << "------------------------------------------------------------------" << endl;

         ResultsM = DIGITAL.TestPattern(Patt_cpm_chklabel);
         RunTime.Breakpoint("After_Test_CPM_chklabel", StringS("TestPattern - CPM long\n"));
            
         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_one_cpm_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:22 Running TestPattern() with passing burst CPM pattern with PatternRow and SOC setup" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_cpm_soc, false, TM_PASS );
         RunTime.Breakpoint("After_Test_Burst_cpm_soc", StringS("TestPattern Burst - CPM_SOC\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_soc_cycles, m_details, testResults_);

// ExecutePattern                  
         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:23 Running ExecutePattern(),WaitForPatternResult() with passing  long CPM pattern" << endl;
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Patt_cpm_long);
         RunTime.Breakpoint("after_test_Patt_cpm_long", StringS("ExecutePattern - CPM\n"));
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_long_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:24 Running ExecutePattern(),WaitForPatternResult() with passing  Burst with one CPM pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Burst_cpm_long);
         RunTime.Breakpoint("After_Test_Burst_1_CPM_long", StringS("ExecutePattern Burst - 1 DPM\n"));
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST); 

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_long_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:25 Running ExecutePattern(),WaitForPatternResult() with passing  Burst with three CPM patterns" << endl; 
         cout << "------------------------------------------------------------------" << endl;       
         DIGITAL.ExecutePattern(Burst_three_cpm);
         RunTime.Breakpoint("After_Test_Burst_3_CPM", StringS("ExecutePattern Burst - 3 CPM\n"));
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_three_cpm_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:26 Running ExecutePattern(),WaitForPatternResult() with failing burst one CPM pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Patt_cpm_fail);
         RunTime.Breakpoint("After_Test_DPM_fail", StringS("ExecutePattern - CPM fail\n"));
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_fail_cycles, m_details, testResults_);
 
         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:27 Running ExecutePattern(),ReadPatternStatus(),WaitForPatternResult() with passing burst CPM pattern with PatternRow and SOC setup" << endl;
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Burst_cpm_soc);
         RunTime.Breakpoint("After_Test_Burst_cpm_soc", StringS("ExecutePattern Burst - CPM SOC\n"));
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
         CHECK(status == DIGITAL_PATTERN_IDLE);
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_soc_cycles, m_details, testResults_);

         DIGITAL.SetTimeout(1.0);
         // StartPattern 
         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_1:28 Running StartPattern(), ReadPatternStatus(), AbortPattern() with passing infinite cpm burst" << endl;
         cout << "------------------------------------------------------------------" << endl;
         unsigned int poll_cnt = 0;
         double timeoutLimit = DIGITAL.GetTimeout();
         time_t startTime= time(NULL);
         DIGITAL.StartPattern(Burst_cpm_infloop);
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
         do {
             poll_cnt++;
             time_t now = time(NULL);
             double globalElapsedTime = now - startTime;
             if ( globalElapsedTime >= timeoutLimit ) {
                 cout << "Timeout after StartPattern" << endl;
                 DIGITAL.AbortPattern();
             }
             DIGITAL.ReadPatternStatus(status);
         } while (status == DIGITAL_PATTERN_RUNNING); 
         DIGITAL.ReadPatternStatus(status);
         CHECK(status == DIGITAL_PATTERN_IDLE);                                                             

         cout << "--------------------------------------------------" << endl;
         cout << "  Test_1:29 Performing StartPattern(), WaitForPattern() with passing infinite loop cpm burst"   << endl;
         cout << "--------------------------------------------------" << endl;
         DIGITAL.StartPattern(Burst_cpm_infloop);  
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
         CHECK(status == DIGITAL_PATTERN_RUNNING);
         DIGITAL.WaitForPattern();
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
         CHECK(status == DIGITAL_PATTERN_IDLE);

         cout << "--------------------------------------------------------" << endl;
         cout << "  Test_1:30 Performing StartPattern(), WaitForPatternResult()"   << endl;
         cout << "--------------------------------------------------------" << endl;
         DIGITAL.StartPattern(Burst_cpm_infloop);
         ResultsM = DIGITAL.WaitForPatternResult(TM_TIMEOUT);
         DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
             ResultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
         CHECK(status == DIGITAL_PATTERN_IDLE);
         validateBurstResult(ResultsM, TM_TIMEOUT, m_details, testResults_);
         
         cout << "-------------------------------------------------" << endl;
         cout << "  Test_1:31 Performing StartPattern(), Abort Pattern()"   << endl;
         cout << "-------------------------------------------------" << endl;
         DIGITAL.StartPattern(Burst_cpm_infloop);
         TIME.Wait(1.0);
         DIGITAL.AbortPattern();
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
         CHECK(status == DIGITAL_PATTERN_IDLE);

         cout << "------------------------------------------------------------------" << endl;
         cout << "  Test_1:32 Performing TestPattern() with passing burst pass- fail CPM pattern with IgnoreCount setup after failed section" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_cpm_fail_igf_pass);
         RunTime.Breakpoint("After_Test_CPM_fail_igf_pass", StringS("TestPattern - CPM fail igf\n"));
         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_fail_cycles, m_details, testResults_);
        
         cout << "------------------------------------------------------------------" << endl;
         cout << "  Test_1:33 Performing TestPattern() with passing burst fail- fail CPM pattern with IgnoreCount setup prior to failed section" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_cpm_fail_igf_fail);
         RunTime.Breakpoint("After_Test_CPM_fail_igf_fail", StringS("TestPattern - CPM fail igf\n"));
         validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_fail_cycles, m_details, testResults_);

         cout << "------------------------------------------------------------------" << endl;
         cout << "  Test_1:34 Performing TestPattern() with passing burst fail- fail CPM pattern with IgnoreCount setup in the middle of failed section" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_cpm_fail_igf_mid);
         RunTime.Breakpoint("After_Test_CPM_fail_igf_mid", StringS("TestPattern - CPM fail igf\n"));
         validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_fail_cycles, m_details, testResults_);
        
         //CPM and DPM mix Burst tests        
         cout << "------------------------------------------------------------------" << endl;
         cout << "  Test_1:35 Performing TestPattern() with passing  Burst with one CPM and one DPM patterns" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_one_cpm_one_dpm_pat);
         RunTime.Breakpoint("After_Test_Burst_1_CPM_1_DPM", StringS("TestPattern Burst - 1 CPM 1 DPM\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_two_cpm_dpm_cycles, m_details, testResults_);
         
         cout << "------------------------------------------------------------------" << endl;
         cout << "  Test_1:36 Performing TestPattern() with passing  Burst with one DPM and one CPM patterns" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_one_dpm_one_cpm_pat);
         RunTime.Breakpoint("After_Test_Burst_1_DPM_1_CPM", StringS("TestPattern Burst - 1 DPM 1 CPM\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_two_cpm_dpm_cycles, m_details, testResults_);
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    cout << "- End of XSBurstControl evX1 Tests -" << endl;
}


TEST(XSBurstControl_x2)
{
    if (((hut_debug_code & ENABLE_BURST_CONTROL_X2) == 0) || !DBDone ) {
        cout << endl << "Skipping XSBurstControl_x2tests" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X2", "DCMask", "ACMask", "FmtLevels", "PatSetup_X2");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X2");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();

        if (connectedToTester)
            cout << "- Start of XS BurstControl Tests evX2- " << endl;
        else
            cout << "- Start of XS BurstControl Tests evX2 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM status;
        TMResultM ResultsM;
//DPM only 
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_2:1 Running TestPattern() with passing  DPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpmx2, false, TM_PASS);
        RunTime.Breakpoint("after_test_dpmx2", StringS("TestPattern - DPMx2\n"));

        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Burst_one_dpmx2_cycles, m_details, testResults_, true);
 
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_2:2 Running TestPattern() with passing large RPT DPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpmx2_long, false, TM_PASS);
        RunTime.Breakpoint("after_test_dpmx2_long", StringS("TestPattern - long DPMx2\n"));

        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Burst_dpmx2_long_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:3 Running TestPattern() with failing DPMx2 pattern" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Patt_dpm_failx2, false, TM_FAIL);
         RunTime.Breakpoint("after_test_dpm_failx2", StringS("TestPattern - DPMx2 fail\n"));
 
         validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_failx2_cycles, m_details, testResults_, true);
        
         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:4 Running TestPattern() with passing  Burst with one DPM pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_one_dpmx2, false, TM_PASS);
         RunTime.Breakpoint("After_Test_Burst_1_DPMx2", StringS("TestPattern Burst - 1 DPMx2\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_one_dpmx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:5 Running TestPattern() with passing  Burst with three DPMx2 patterns" << endl; 
         cout << "------------------------------------------------------------------" << endl;       
         ResultsM = DIGITAL.TestPattern(Burst_three_dpmx2, false, TM_PASS);
         RunTime.Breakpoint("After_Test_Burst_3_DPMx2", StringS("TestPattern Burst - 3 DPMx2\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_three_dpmx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:6 Running TestPattern() with failing burst one DPMx2 pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_dpm_failx2, false, TM_FAIL);
         RunTime.Breakpoint("After_Test_dpmx2_fail", StringS("TestPattern - DPMx2 fail\n"));

         validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_failx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:7 Running TestPattern() with passing burst DPMx2 pattern with PatternRow and SOC setup" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_dpmx2_soc, false, TM_PASS );
         RunTime.Breakpoint("After_Test_Burst_dpmx2_soc", StringS("TestPattern Burst - DPM_SOC\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpmx2_soc_cycles, m_details, testResults_, true);

// ExecutePattern                  
         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:8 Running ExecutePattern(),WaitForPatternResult() with passing  long DPMx2 pattern" << endl;
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Patt_dpmx2_long);
         RunTime.Breakpoint("after_test_Patt_dpmx2_long", StringS("ExecutePattern - DPM\n"));
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpmx2_long_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:9 Running ExecutePattern(),WaitForPatternResult() with passing  Burst with one DPMx2 long pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Burst_dpmx2_long);
         RunTime.Breakpoint("After_Test_Burst_dpmx2_long", StringS("ExecutePattern Burst - 1 DPM\n"));
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpmx2_long_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:10 Running ExecutePattern(),WaitForPatternResult() with passing  Burst with three DPMx2 patterns" << endl; 
         cout << "------------------------------------------------------------------" << endl;       
         DIGITAL.ExecutePattern(Burst_three_dpmx2);
         RunTime.Breakpoint("After_Test_Burst_3_DPMx2", StringS("ExecutePattern Burst - 3 DPMx2\n"));
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_three_dpmx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:11 Running ExecutePattern(),WaitForPatternResult() with failing burst one DPMx2 pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Patt_dpm_failx2);
         RunTime.Breakpoint("After_Test_dpmx2_fail", StringS("ExecutePattern - DPM fail\n"));
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_failx2_cycles, m_details, testResults_, true);

//CPM only tests        
         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:12 Running TestPattern() with passing  CPMx2 pattern" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Patt_cpmx2);
         RunTime.Breakpoint("After_Test_CPMx2", StringS("TestPattern - CPMx2\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_one_cpmx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:13 Running TestPattern() with passing large RPT CPMx2 pattern" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Patt_cpmx2_long, false, TM_PASS);
         RunTime.Breakpoint("after_test_cpmx2_long", StringS("TestPattern - CPMx2\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpmx2_long_cycles, m_details, testResults_, true);

          cout << "------------------------------------------------------------------" << endl;
          cout << "Test_2:14 Running TestPattern() with failing CPMx2 pattern" << endl;
          cout << "------------------------------------------------------------------" << endl;
          ResultsM = DIGITAL.TestPattern(Patt_cpm_failx2, false, TM_FAIL);
          RunTime.Breakpoint("after_test_cpm_failx2", StringS("TestPattern - CPMx2 fail\n"));

          validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
          if (connectedToTester)
              validateCycleCount(TPins, Burst_cpm_failx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:15 Running TestPattern() with passing  CPMx2 pattern with label" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Patt_cpmx2_chklabel);
         RunTime.Breakpoint("After_Test_CPM", StringS("TestPattern - CPM Label\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_one_cpmx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:16 Running TestPattern() with passing  Burst with one CPMx2 pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_one_cpmx2);
         RunTime.Breakpoint("After_Test_Burst_1_CPM", StringS("TestPattern Burst - 1 CPM\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_one_cpmx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:17 Running TestPattern() with passing  Burst with three CPMx2 patterns" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_three_cpmx2);
         RunTime.Breakpoint("After_Test_Burst_3_CPMx2", StringS("TestPattern Burst - 3 CPMx2\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_three_cpmx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:18 Running TestPattern() with failing CPMx2 pattern" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_cpm_failx2);
         RunTime.Breakpoint("After_Test_CPMx2_fail", StringS("TestPattern - CPMx2 fail\n"));
            
         validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_failx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:19 Running TestPattern() with passing  long CPMx2 pattern" << endl;
         cout << "------------------------------------------------------------------" << endl;

         ResultsM = DIGITAL.TestPattern(Patt_cpmx2_long);
         RunTime.Breakpoint("After_Test_cpmx2_long", StringS("TestPattern - CPMx2 long\n"));
            
         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpmx2_long_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:20 Running TestPattern() with passing  CPMx2 burst using pattern label" << endl;
         cout << "------------------------------------------------------------------" << endl;

         ResultsM = DIGITAL.TestPattern(Patt_cpmx2_chklabel);
         RunTime.Breakpoint("After_Test_cpmx2_chklabel", StringS("TestPattern - CPMx2 label\n"));
            
         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_one_cpmx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_2:21 Running TestPattern() with passing burst CPMx2 pattern with PatternRow and SOC setup" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_cpmx2_soc, false, TM_PASS );
         RunTime.Breakpoint("After_Test_Burst_cpmx2_soc", StringS("TestPattern Burst - CPMx2_SOC\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpmx2_soc_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "  Test_2:22 Running TestPattern() with passing burst pass- fail CPMx2 pattern with IgnoreCount setup after failed section" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_cpm_failx2_igf_pass);
         RunTime.Breakpoint("After_Test_CPM_failx2_igf_pass", StringS("TestPattern - CPMx2 fail igf\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_failx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "  Test_2:23 Running TestPattern() with passing burst fail- fail CPMx2 pattern with IgnoreCount setup prior to failed section" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_cpm_failx2_igf_fail);
         RunTime.Breakpoint("After_Test_CPM_failx2_igf_fail", StringS("TestPattern - CPMx2 fail igf\n"));

         validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_failx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "  Test_2:24 Running TestPattern() with passing burst fail- fail CPMx2 pattern with IgnoreCount setup in the middle of failed section" << endl;
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_cpm_failx2_igf_mid);
         RunTime.Breakpoint("After_Test_CPM_failx2_igf_mid", StringS("TestPattern - CPMx2 fail igf\n"));

         validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_failx2_cycles, m_details, testResults_, true);

// ExecutePattern                  
         cout << "------------------------------------------------------------------" << endl;
         cout << "  Test_2:25 Running ExecutePattern(),WaitForPatternResult() with passing  long CPMx2 pattern" << endl;
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Patt_cpmx2_long);
         RunTime.Breakpoint("after_test_Patt_cpmx2_long", StringS("ExecutePattern - CPM\n"));
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpmx2_long_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "  Test_2:26 Running ExecutePattern(),WaitForPatternResult() with passing  Burst with one CPM pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Burst_cpmx2_long);
         RunTime.Breakpoint("After_Test_Burst_1_cpmx2_long", StringS("ExecutePattern Burst - 1 CPMx2\n"));
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpmx2_long_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "  Test_2:27 Running ExecutePattern(),WaitForPatternResult() with passing  Burst with three CPMx2 patterns" << endl; 
         cout << "------------------------------------------------------------------" << endl;       
         DIGITAL.ExecutePattern(Burst_three_cpmx2);
         RunTime.Breakpoint("After_Test_Burst_3_CPMx2", StringS("ExecutePattern Burst - 3 CPMx2\n"));
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_three_cpmx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "  Test_2:28 Running ExecutePattern(),WaitForPatternResult() with failing burst one CPMx2 pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Patt_cpm_failx2);
         RunTime.Breakpoint("After_Test_dpm_failx2", StringS("ExecutePattern - CPMx2 fail\n"));
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpm_failx2_cycles, m_details, testResults_, true);

         cout << "------------------------------------------------------------------" << endl;
         cout << "  Test_2:29 Running ExecutePattern(),ReadPatternStatus(),WaitForPatternResult() with passing burst CPMx2 pattern with PatternRow and SOC setup" << endl;
         cout << "------------------------------------------------------------------" << endl;
         DIGITAL.ExecutePattern(Burst_cpmx2_soc);
         RunTime.Breakpoint("After_Test_Burst_cpmx2_soc", StringS("ExecutePattern Burst - CPMx2 SOC\n"));
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
         CHECK(status == DIGITAL_PATTERN_IDLE);
         ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);

         validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_cpmx2_soc_cycles, m_details, testResults_, true);

         // StartPattern 
         DIGITAL.SetTimeout(1.0);
         cout << "------------------------------------------------------------------" << endl;
         cout << "  Test_2:30 Running StartPattern(), ReadPatternStatus(), AbortPattern() with passing infinite cpmx2 burst" << endl;
         cout << "------------------------------------------------------------------" << endl;
         unsigned int poll_cnt = 0;
         double timeoutLimit = DIGITAL.GetTimeout();
         time_t startTime= time(NULL);
         DIGITAL.StartPattern(Burst_cpmx2_infloop);
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
         do {
             poll_cnt++;
             time_t now = time(NULL);
             double globalElapsedTime = now - startTime;
             if ( globalElapsedTime >= timeoutLimit ) {
                 cout << "Timeout after StartPattern" << endl;
                 DIGITAL.AbortPattern();
             }
             DIGITAL.ReadPatternStatus(status);
         } while (status == DIGITAL_PATTERN_RUNNING); 
         DIGITAL.ReadPatternStatus(status);
         CHECK(status == DIGITAL_PATTERN_IDLE);                                                             
         cout << "--------------------------------------------------" << endl;
         cout << "  Test_2:31 Performing StartPattern(), WaitForPattern() with passing infinite loop cpmx2 burst"   << endl;
         cout << "--------------------------------------------------" << endl;
         DIGITAL.StartPattern(Burst_cpmx2_infloop);  
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
         CHECK(status == DIGITAL_PATTERN_RUNNING);
         DIGITAL.WaitForPattern();
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
         CHECK(status == DIGITAL_PATTERN_IDLE);

         cout << "--------------------------------------------------------" << endl;
         cout << "  Test_2:32 Performing StartPattern(), WaitForPatternResult()"   << endl;
         cout << "--------------------------------------------------------" << endl;
         DIGITAL.StartPattern(Burst_cpmx2_infloop);
         ResultsM = DIGITAL.WaitForPatternResult(TM_TIMEOUT);
         DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
             ResultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
         CHECK(status == DIGITAL_PATTERN_IDLE);
         validateBurstResult(ResultsM, TM_TIMEOUT, m_details, testResults_);
         
         cout << "-------------------------------------------------" << endl;
         cout << "  Test_2:33 Performing StartPattern(), Abort Pattern()"   << endl;
         cout << "-------------------------------------------------" << endl;
         DIGITAL.StartPattern(Burst_cpmx2_infloop);
         TIME.Wait(1.0);
         DIGITAL.AbortPattern();
         DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
         CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    cout << "- End of XSBurstControlx2 Tests -" << endl;
}


TEST(XSFlagsCounters_x1)
{
    if (((hut_debug_code & ENABLE_FLAG_COUNTER_X1) == 0) || !DBDone ) {
        cout << endl << "Skipping XSFlagsCounters_exX1 tests" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X1", "DCMask", "ACMask", "FmtLevels", "PatSetup_X1");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X1");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS FlagsCounters Tests evX1- " << endl;
        else
            cout << "- Start of XS FlagsCounters Tests evX1 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM run_status;
        TMResultM ResultsM;
        BoolM flags;
        BoolM status;
        BoolM1D pinFailFlags;
        UnsignedM count;
        UnsignedM cycleCounter;   
        UnsignedM inhibitCounter;
        UnsignedM1D pinFailCounts(TPins.GetNumPins(), UnsignedM(1));
        int NumPins = TPins.GetNumPins();

        bool expPinFailFlags[2][96] = {
            {false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false },
            {false, false, false, false, false, false, false, false,  \
             true, true, true, true, true, true, false, false,       \
             false, false, false, false, false, false, false, false,  \
             false, true, true, true, true, true, true, false,       \
             false, false, false, false, false, false, false, false,  \
             false, false, true, true, true, true, true, true,       \
             false, false, false, false, false, false, false, false,   \
             true, false, false, true, true, true, true, true,  \
             false, false, false, false, false, false, false, false,  \
             true, true, false, false, true, true, true, true,       \
             false, false, false, false, false, false, false, false,  \
             true, true, true, false, false, true, true, true},
        };

        int expPinFailCount[2][96] = {
            {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
            {0,0,0,0,0,0,0,0,  \
             1,1,1,1,1,1,0,0,  \
             0,0,0,0,0,0,0,0,  \
             0,1,1,1,1,1,1,0,  \
             0,0,0,0,0,0,0,0,  \
             0,0,1,1,1,1,1,1,  \
             0,0,0,0,0,0,0,0,  \
             1,0,0,1,1,1,1,1,  \
             0,0,0,0,0,0,0,0,  \
             1,1,0,0,1,1,1,1,  \
             0,0,0,0,0,0,0,0,  \
             1,1,1,0,0,1,1,1},
        };
        cout << "-----------------------------------------------" << endl;
        cout << "  Test_3:1 Performing general SetFlag / ReadFlag / WaitForFlag" << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.SetTimeout(1);
        // check CPU flag
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(status == true);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
            CHECK(status == true);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
            CHECK(status == true);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
            CHECK(status == true);
        }

        cout << "-----------------------------------------------" << endl;
        cout << "  Test_3:2 Performing SetFlag / ReadFlag / WaitForFlag F1"   << endl;
        cout << "-----------------------------------------------" << endl;

        // check F1 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(status == true);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
            CHECK(status == true);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
            CHECK(status == true);
        }

        cout << "-----------------------------------------------" << endl;
        cout << "  Test_3:3 Performing SetFlag / ReadFlag / WaitForFlag F2" << endl;
        cout << "-----------------------------------------------" << endl;

        // check F2 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(status == true);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
            CHECK(status == true);
        }

        cout << "-----------------------------------------------" << endl;
        cout << "  Test_3:4 Performing SetFlag / ReadFlag / WaitForFlag F3" << endl;
        cout << "-----------------------------------------------" << endl;

        // check F3 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, true);
        CHECK(flags == true);
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(status == true);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
            CHECK(status == false);
        }

        // restore original values so test can be run repeatedly
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, false);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
            CHECK(status == false);
        }

        cout << "-----------------------------------------------" << endl;
        cout << "  Test_3:5 Performing ReadFlag(DIGITAL_FLAG_FAIL) Pin FailFlag with Burst_FailCounter"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.SetTimeout(2);

        // check per pin FLAG_FAIL
        DIGITAL.ExecutePattern(Burst_FailCounter);
        DIGITAL.ReadFlag(TPins, DIGITAL_FLAG_FAIL, pinFailFlags, true);
        if ( connectedToTester ) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int pp = 0; pp < NumPins; pp++) {
                    if (TPins[pp].GetPinType() != "NoPin") {
                        int pgid = utl_PinMCast(TPins[pp]).GetPgid();
                        CHECK_EQUAL(expPinFailFlags[*siteItr][pgid], pinFailFlags[*siteItr][pp]);
                        if (expPinFailFlags[*siteItr][pgid] != pinFailFlags[*siteItr][pp])
                            cout << "pinFailFlags[" << *siteItr << "][" << pp << "] = " << pinFailFlags[*siteItr][pp] << endl;
                    }
                }
            }
            DIGITAL.ReadCounter(TPins, DIGITAL_FAIL_COUNTER, pinFailCounts, UnsignedM(1));
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int pp = 0; pp < NumPins; pp++) {
                    if (TPins[pp].GetPinType() != "NoPin") {
                        int pgid = utl_PinMCast(TPins[pp]).GetPgid();
                        CHECK_EQUAL(expPinFailCount[*siteItr][pgid], pinFailCounts[*siteItr][pp]);
                        if (expPinFailCount[*siteItr][pgid] != pinFailCounts[*siteItr][pp])
                            cout << "pinFailCounts[" << *siteItr << "][" << pp << "] = " << pinFailCounts[*siteItr][pp] << endl;
                    }
                }
            }
        }
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After ExecutePattern - Burst_FailCounter\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "  Test_3:6 Running ReadCounter(DIGITAL_CYCLE_COUNTER,..) with Burst_TestCountInhibit" << endl;
        cout << "------------------------------------------------------------------" << endl;

        ResultsM = DIGITAL.TestPattern(Burst_TestCountInhibit, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Burst_TestCountInhibit_cycles, m_details, testResults_);

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounter, Burst_TestCountInhibit_cycles);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(Burst_TestCountInhibit_cycles, cycleCounter[*siteItr]);
        }
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After TestPattern - Burst_TestCountInhibit\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "  Test_3:7 Running ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER,..) with Burst_TestCountInhibit" << endl;
        cout << "------------------------------------------------------------------" << endl;

        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCounter, Burst_TestInhibit_cycles);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(Burst_TestInhibit_cycles, cycleCounter[*siteItr]);
        }

        cout << "--------------------------------------------------------" << endl;
        cout << "  Test_3:8 Performing StartPattern(Burst_Counters) with loop on CPU flag" << endl;
        cout << "  Testing Counter C1/2/3/4 and fail counter." << endl;
        cout << "--------------------------------------------------------" << endl;

        DIGITAL.StartPattern(Burst_Counters);       
        DIGITAL.ReadPatternStatus(run_status, DIGITAL_PATTERN_RUNNING);
        CHECK(run_status == DIGITAL_PATTERN_RUNNING);
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After StartPattern - Burst_Counters, RUNNING, NOTEST)\n"));

        // the counter should be orginal value
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, count, 128);
        CHECK_EQUAL(128, count) ;
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, count, 64);
        CHECK_EQUAL(64, count);
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, count, 256);
        CHECK_EQUAL(256, count);
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CD, count, 8);
        CHECK_EQUAL(8, count);
      
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After - ReadCounter(CA/CB/CC/CD)\n"));

        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, true);
        CHECK(flags == true);
        // wait for the CPU flag to be set, clear it, and wait for it to be clear
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(status == false);
        }
        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);
 
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);

        // the counters should be decrement by 1.
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, count, 127);
        CHECK_EQUAL(127, count) ;
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, count, 63);
        CHECK_EQUAL(63, count);
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, count, 255);
        CHECK_EQUAL(255, count);
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CD, count, 7);
        CHECK_EQUAL(7, count);
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After ReadCounter(CA/CB/CC/CD --)\n"));

        cout << "------------------------------------------------------------" << endl;
        cout << "  Test_3:9 Performing StartPattern(Burst_FlagF123) with Loop on F1/F2/F3 flags" << endl;
        cout << "------------------------------------------------------------" << endl;         

        DIGITAL.SetTimeout(5);
        DIGITAL.StartPattern(Burst_FlagF123);
        DIGITAL.ReadPatternStatus(run_status, DIGITAL_PATTERN_RUNNING);
        CHECK(run_status == DIGITAL_PATTERN_RUNNING);
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After StartPattern - Burst_FlagF123 runStatus=RUNNING)\n"));

        if ( connectedToTester ) {
          // wait for F1 to be set, then clear it and wait for F1 to be clear
          status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
          CHECK(status == false);
          DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
          status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, false);
          CHECK(status == false);

          // wait for F2 to be set, then clear it and wait for F2 to be clear
          status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
          CHECK(status == false);
          DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
          status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
          CHECK(status == false);

          // wait for F3 to be set, then clear it and wait for F3 to be clear
          status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
          CHECK(status == false);
          DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
          status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
          CHECK(status == false);
        }
        ResultsM = DIGITAL.WaitForPatternResult(TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);

        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After WaitForPatternResult(TM_PASS)\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "    Test_3:9:1 Running TestPattern() with passing  CPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpm);
        RunTime.Breakpoint("After_Test_CPM", StringS("TestPattern - CPM\n"));

        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Burst_one_cpm_cycles, m_details, testResults_);

        cout << "---------------------------------------------------------" <<endl;
        cout << "  Test_3:10 Performing StartPattern(Burst_FlagsCPU) with Loop on CPU flag" << endl;
        cout << "---------------------------------------------------------" << endl;

        DIGITAL.SetTimeout(2);
        DIGITAL.StartPattern("Burst_FlagsCPU");
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        DIGITAL.ReadPatternStatus(run_status, DIGITAL_PATTERN_RUNNING);
        CHECK(run_status == DIGITAL_PATTERN_RUNNING);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After StartPattern - Burst_FlagCPU, TM_NOTEST, RUNNING)\n"));

        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, true);
        CHECK(flags == true);
        // wait for the CPU flag to be set, clear it, and wait for it to be clear
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(status == false);
        }

        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After ReadFlag/WaitForFlag(CPU, true))\n"));
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After SetFlag/WaitForFalg(CPU, false))\n"));
        ResultsM = DIGITAL.WaitForPatternResult(TM_PASS);
        DIGITAL.ReadPatternStatus(run_status, DIGITAL_PATTERN_IDLE);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);

        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After WaitForPatternResult(TM_PASS)\n"));

        cout << "---------------------------------------------------------" <<endl;
        cout << "  Test_3:11 Performing ExecutePattern(Burst_FlagsCPUFail) with Loop on CPU flag" << endl;
        cout << "---------------------------------------------------------" << endl;;

        DIGITAL.SetTimeout(5);
        DIGITAL.ExecutePattern(Burst_FlagsCPUFail);
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After ExecutePattern - Burst_FlagCPUFail, TM_NOTEST, RUNNING)\n"));

        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, true);
        CHECK(flags == true);
        // wait for the CPU flag to be set, clear it, and wait for it to be clear
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(status == false);
        }

        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After ReadFlag/WaitForFlag(CPU, true))\n"));
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After SetFlag/WaitForFalg(CPU, false))\n"));
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After WaitForPatternResult(TM_NOTEST)\n"));

        cout << "-----------------------------------------------------" << endl; 
        cout << "  Test_3:12 Performing TestPattern(Burst_FlagsCPU, TM_NOTEST) with Loop on CPU flag" << endl;
        cout << "-----------------------------------------------------" << endl;
        DIGITAL.SetTimeout(1);
        ResultsM = DIGITAL.TestPattern(Burst_FlagsCPU, false, TM_NOTEST);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After ExecutePattern - Burst_FlagsCPU and WaitForPatternResult(TM_NOTEST))\n"));

        // insure we're in the LOOP_CPU pattern loop
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, true);
        CHECK(flags == true);
        // wait for the CPU flag to be set, clear it, and wait for it to be clear
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(status == false);
        }

        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After ReadFlag/WaitForFlag(CPU, true))\n"));
        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);

        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After SetFlag/WaitForFalg(CPU, false))\n"));
        ResultsM = DIGITAL.WaitForPatternResult(TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After WaitForPatternResult(TM_PASS))\n"));
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    std::cout << "End of XS Flags Counters evX1 tests" << std::endl;
}


TEST(XSFlagsCounters_x2)
{
    if (((hut_debug_code & ENABLE_FLAG_COUNTER_X2) == 0) || !DBDone ) {
        cout << endl << "Skipping XSFlagsCounters_evX2 tests" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X2", "DCMask", "ACMask", "FmtLevels", "PatSetup_X2");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X2");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS FlagsCounters Tests evX2- " << endl;
        else
            cout << "- Start of XS FlagsCounters Tests evX2 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM run_status;
        TMResultM ResultsM;
        BoolM flags;
        BoolM status;
        BoolM1D pinFailFlags;
        UnsignedM count;
        UnsignedM cycleCounter;   
        UnsignedM inhibitCounter;
        UnsignedM1D pinFailCounts(TPins.GetNumPins(), UnsignedM(1));
        int NumPins = TPins.GetNumPins();

        bool expPinFailFlags[2][96] = {
            {false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false },
            {false, false, false, false, false, false, false, false,  \
             true, true, true, true, true, false, false, false,       \
             false, false, false, false, false, false, false, false,  \
             false, true, true, true, true, true, false, false,       \
             false, false, false, false, false, false, false, false,  \
             false, false, true, true, true, true, true, false,       \
             false, false, false, false, false, false, false, false,   \
             false, false, false, true, true, true, true, true,  \
             false, false, false, false, false, false, false, false,  \
             true, false, false, false, true, true, true, true,       \
             false, false, false, false, false, false, false, false,  \
             true, true, false, false, false, true, true, true},
        };

        int expPinFailCount[2][96] = {
            {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
            {0,0,0,0,0,0,0,0,  \
             1,2,3,2,1,0,0,0,  \
             0,0,0,0,0,0,0,0,  \
             0,1,2,4,3,2,0,0,  \
             0,0,0,0,0,0,0,0,  \
             0,0,1,2,4,3,2,0,  \
             0,0,0,0,0,0,0,0,  \
             0,0,0,1,2,4,3,2,  \
             0,0,0,0,0,0,0,0,  \
             1,0,0,0,1,2,3,2,  \
             0,0,0,0,0,0,0,0,  \
             3,2,0,0,0,1,2,4} 
            };
        cout << "-----------------------------------------------" << endl;
        cout << "  Test_4:1 Performing general SetFlag / ReadFlag / WaitForFlag" << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.SetTimeout(2);

        // check CPU flag
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(status == true);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
            CHECK(status == true);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
            CHECK(status == true);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
            CHECK(status == true);
        }

        cout << "-----------------------------------------------" << endl;
        cout << "  Test_4:2 Performing SetFlag / ReadFlag / WaitForFlag F1"   << endl;
        cout << "-----------------------------------------------" << endl;

        // check F1 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(status == true);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
            CHECK(status == true);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
            CHECK(status == true);
        }

        cout << "-----------------------------------------------" << endl;
        cout << "  Test_4:3 Performing SetFlag / ReadFlag / WaitForFlag F2" << endl;
        cout << "-----------------------------------------------" << endl;

        // check F2 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(status == true);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
            CHECK(status == true);
        }

        cout << "-----------------------------------------------" << endl;
        cout << "  Test_4:4 Performing SetFlag / ReadFlag / WaitForFlag F3" << endl;
        cout << "-----------------------------------------------" << endl;

        // check F3 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, true);
        CHECK(flags == true);
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(status == true);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
            CHECK(status == false);
        }

        // restore original values so test can be run repeatedly
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, false);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
            CHECK(status == false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
            CHECK(status == false);
        }

        cout << "-----------------------------------------------" << endl;
        cout << "  Test_4:5 Performing ReadFlag(DIGITAL_FLAG_FAIL) Pin FailFlag with Burst_FailCounter"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.SetTimeout(2);

        // check per pin FLAG_FAIL
        DIGITAL.ExecutePattern(Burst_FailCounterx2);
        DIGITAL.ReadFlag(TPins, DIGITAL_FLAG_FAIL, pinFailFlags, true);
        if ( connectedToTester ) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int pp = 0; pp < NumPins; pp++) {
                    if (TPins[pp].GetPinType() != "NoPin") {
                        int pgid = utl_PinMCast(TPins[pp]).GetPgid();
                        CHECK_EQUAL(expPinFailFlags[*siteItr][pgid], pinFailFlags[*siteItr][pp]);
                        if (expPinFailFlags[*siteItr][pgid] != pinFailFlags[*siteItr][pp])
                            cout << "pinFailFlags[" << *siteItr << "][" << pp << "] = " << pinFailFlags[*siteItr][pp] << endl;
                    }
                }
            }
            DIGITAL.ReadCounter(TPins, DIGITAL_FAIL_COUNTER, pinFailCounts, UnsignedM(1));
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int pp = 0; pp < NumPins; pp++) {
                    if (TPins[pp].GetPinType() != "NoPin") {
                        int pgid = utl_PinMCast(TPins[pp]).GetPgid();
                        CHECK_EQUAL(expPinFailCount[*siteItr][pgid], pinFailCounts[*siteItr][pp]);
                        if (expPinFailCount[*siteItr][pgid] != pinFailCounts[*siteItr][pp])
                            cout << "pinFailCounts[" << *siteItr << "][" << pp << "] = " << pinFailCounts[*siteItr][pp] << endl;
                    }
                }
            }
        }
        RunTime.Breakpoint("AfterFlagCounterTestx2", StringS("After ExecutePattern - Burst_FailCounterx2, ReadFlag, ReadCounter\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "  Test_4:6 Running ReadCounter(DIGITAL_CYCLE_COUNTER,..) with Burst_TestCountInhibitx2" << endl;
        cout << "------------------------------------------------------------------" << endl;

        ResultsM = DIGITAL.TestPattern(Burst_TestCountInhibitx2, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Burst_TestCountInhibitx2_cycles, m_details, testResults_, true);

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCounter, Burst_TestCountInhibitx2_cycles);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(Burst_TestCountInhibitx2_cycles, cycleCounter[*siteItr]);
        }
        RunTime.Breakpoint("AfterFlagCounterTestx2", StringS("After TestPattern - Burst_TestCountInhibitx2, TM_PASS, ReadCounter\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "  Test_4:7 Running ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER,..) with Burst_TestCountInhibitx2" << endl;
        cout << "------------------------------------------------------------------" << endl;

        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCounter, Burst_TestInhibitx2_cycles);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(Burst_TestInhibitx2_cycles, cycleCounter[*siteItr]);
        }

        cout << "--------------------------------------------------------" << endl;
        cout << "  Test_4:8 Performing ExecutePattern(Burst_Countersx2) with repeat on CPU flag" << endl;
        cout << "  Testing Counter C1/2/3/4 and fail counter." << endl;
        cout << "--------------------------------------------------------" << endl;

        DIGITAL.ExecutePattern("Burst_Countersx2");    
        DIGITAL.ReadPatternStatus(run_status, DIGITAL_PATTERN_RUNNING);
        CHECK(run_status == DIGITAL_PATTERN_RUNNING);
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
        RunTime.Breakpoint("AfterFlagCounterTestx2", StringS("After ExecutePattern - Burst_Countersx2, RUNNING, TM_NOTEST)\n"));

        // the counter should be orginal value
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, count, 128);
        CHECK_EQUAL(128, count) ;
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, count, 64);
        CHECK_EQUAL(64, count);
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, count, 256);
        CHECK_EQUAL(256, count);
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CD, count, 8);
        CHECK_EQUAL(8, count);

        RunTime.Breakpoint("AfterFlagCounterTestx2", StringS("After ReadCounter(CA/CB/CCC/CD)\n"));

        // advance past the repeat CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);

        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);

        // the counters should be decrement by 1.
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, count, 127);
        CHECK_EQUAL(127, count) ;
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, count, 63);
        CHECK_EQUAL(63, count);
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, count, 255);
        CHECK_EQUAL(255, count);
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CD, count, 7);
        CHECK_EQUAL(7, count);
        RunTime.Breakpoint("AfterFlagCounterTestx2", StringS("After ReadCounter(CA/CB/CCC/CD --)\n"));

        cout << "------------------------------------------------------------" << endl;
        cout << "  Test_4:9 Performing StartPattern(Burst_FlagF123x2) with Loop on F1/F2/F3 flags" << endl;
        cout << "------------------------------------------------------------" << endl;         

        DIGITAL.SetTimeout(10);
        DIGITAL.StartPattern("Burst_FlagF123x2");
        DIGITAL.ReadPatternStatus(run_status, DIGITAL_PATTERN_RUNNING);
        CHECK(run_status == DIGITAL_PATTERN_RUNNING);
        RunTime.Breakpoint("AfterFlagCounterTestx2", StringS("After StartPattern - Burst_FlagF123x2 start, RUNNING)\n"));

        if ( connectedToTester ) {
          // wait for F1 to be set, then clear it and wait for F1 to be clear
          status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
          CHECK(status == false);
          DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
          status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, false);
          CHECK(status == false);

          // wait for F2 to be set, then clear it and wait for F2 to be clear
          status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
          CHECK(status == false);
          DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
          status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
          CHECK(status == false);

          // wait for F3 to be set, then clear it and wait for F3 to be clear
          status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
          CHECK(status == false);
          DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
          status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
          CHECK(status == false);
        }
        ResultsM = DIGITAL.WaitForPatternResult(TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        RunTime.Breakpoint("AfterFlagCounterTestx2", StringS("After WaitForPatternResult(TM_PASS))\n"));

        cout << "---------------------------------------------------------" <<endl;
        cout << "  Test_4:10 Performing StartPattern(Burst_FlagsCPUx2) with Loop on CPU flag" << endl;
        cout << "---------------------------------------------------------" << endl;

        DIGITAL.SetTimeout(10);
        DIGITAL.StartPattern("Burst_FlagsCPUx2");
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        DIGITAL.ReadPatternStatus(run_status, DIGITAL_PATTERN_RUNNING);
        CHECK(run_status == DIGITAL_PATTERN_RUNNING);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
        RunTime.Breakpoint("AfterFlagCounterTestx2", StringS("After ExecutePattern - Burst_FlagCPUx2, TM_NOTEST, RUNNING)\n"));

        // make sure we are in CPU loop
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, true);
        CHECK(flags == true);
        // ensure and wait for it to be in cpu loop
        if ( connectedToTester ) {
          status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
          CHECK(status == false);
        }
        // clear it and wait for it to be cleared
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);        
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);
        ResultsM = DIGITAL.WaitForPatternResult(TM_PASS);
        DIGITAL.ReadPatternStatus(run_status, DIGITAL_PATTERN_IDLE);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        RunTime.Breakpoint("AfterFlagCounterTestx2", StringS("After WaitForPatternResult(TM_FAIL)\n"));

        cout << "---------------------------------------------------------" <<endl;
        cout << "  Test_4:11 Performing ExecutePattern(Burst_FlagsCPUFailx2) with Loop on CPU flag" << endl;
        cout << "---------------------------------------------------------" << endl;

        DIGITAL.SetTimeout(5);
        DIGITAL.ExecutePattern(Burst_FlagsCPUFailx2);
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After ExecutePattern - Burst_FlagCPUFailx2, TM_NOTEST, RUNNING)\n"));

        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, true);
        CHECK(flags == true);
        // wait for the CPU flag to be set, clear it, and wait for it to be clear
        if ( connectedToTester ) {
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(status == false);
        }

        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After ReadFlag/WaitForFlag(CPU, true))\n"));
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After SetFlag/WaitForFalg(CPU, false))\n"));
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
        RunTime.Breakpoint("AfterFlagCounterTest", StringS("After WaitForPatternResult(TM_NOTEST)\n"));

        cout << "-----------------------------------------------------" << endl; 
        cout << "  Test_4:12 Performing TestPattern(Burst_FlagsCPUx2) with Loop on CPU flag" << endl;
        cout << "-----------------------------------------------------" << endl;

        DIGITAL.TestPattern(Burst_FlagsCPUx2, false, TM_NOTEST);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
        RunTime.Breakpoint("AfterFlagCounterTestx2", StringS("After TestPattern - Burst_FlagCPUx2 start, TM_NOTEST)\n"));

        // insure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if ( connectedToTester ) CHECK(status == false);

        // clear the CPU loop and wait for it to be clear
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);

        ResultsM = DIGITAL.WaitForPatternResult(TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        RunTime.Breakpoint("AfterFlagCounterTestx2", StringS("After WaitForPatternResult(TM_PASS))\n"));
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    std::cout << "End of XS Flags Counters evX2 tests" << std::endl;
}

//*********************************************************************************

// xseries includes

#if 0   // Denise: Currently not working as AdapterBoard has changed
//
// This test verifies that CPM patterns are being loaded correctly and that CPM Overlay
// is working.
TEST (CPMLoadOverlay)
{
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    // typedefs to make my STL mess prettier
    typedef vector<string> PatternList;
    typedef pair<string, PatternList> SetupPatternListPair;
    vector<SetupPatternListPair> setups;

    PatternList dr1patterns;
    dr1patterns.push_back("PatCPMClearDataRatio1");
    dr1patterns.push_back("PatCPM2DataRatio1");
    dr1patterns.push_back("PatCPMClearDataRatio1");
    dr1patterns.push_back("PatCPM1DataRatio1");
    setups.push_back(make_pair(string("SetupCPMLoadDataRatio1"), dr1patterns));

    PatternList dr2patterns;
    dr2patterns.push_back("PatCPMClearDataRatio2");
    dr2patterns.push_back("PatCPM1DataRatio2");
    dr2patterns.push_back("PatCPMClearDataRatio2");
    setups.push_back(make_pair(string("SetupCPMLoadDataRatio2"), dr2patterns));

    for (vector<SetupPatternListPair>::iterator setupIter = setups.begin(); setupIter != setups.end(); setupIter++)
    {
        string& patternSetupName = setupIter->first;
        PatternList& patterns = setupIter->second;

        UnitTestSetupObjects ut(patternSetupName.c_str());
        cout << "Pattern Setup " << patternSetupName << endl;

        for (vector<string>::iterator patternIter = patterns.begin(); patternIter != patterns.end(); patternIter++)
        {
            DIGITAL.TestPattern((*patternIter).c_str());
            RunTime.Breakpoint("CPM pattern loaded", StringS((*patternIter).c_str()));
            EVO_TIPattern *tipat_ptr = (EVO_TIPattern *)TR_FindSymbol((*patternIter).c_str(), EV_TI_PATTERN);
            CHECK_ABORT_FAIL(tipat_ptr != NULL);
            UTLPatternSupport patSupport(tipat_ptr->GetTIPatternID());
            UTLPatternNamespaceSupport patternNamespaceSupport = patSupport.GetPatternNameSpace();
            XS_TimeSetLookup* timeset_lookup = XS_TSLookupManager::Instance()->GetTimeSetLookup(patternNamespaceSupport.GetID());
            CHECK_ABORT_FAIL(timeset_lookup != NULL);

            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            // Iterate digital slices
            for (dsIter.Begin(); !dsIter.End(); ++dsIter)
            {
                int dataRatio = (*dsIter).GetDataRatio();
                // get the XS version of the pattern, if any
                UTLPatternType cpatType(XS_CPM_PAT, digital_typeid, dataRatio);
                UTLPatternType dpatType(XS_DPM_PAT, digital_typeid, dataRatio);
                UTLInstrPatVarSupport cpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, cpatType);
                XS_PatternLV *cpatlv = XS_PatternLVManager::Instance()->GetPatternLV(cpat_translv.GetID());
                UTLInstrPatVarSupport dpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, dpatType);
                XS_PatternLV *dpatlv = XS_PatternLVManager::Instance()->GetPatternLV(dpat_translv.GetID());

                UTLSrcPatVarSupport src_patlv = (cpatlv != NULL) ? cpat_translv.GetSourcePatLV() : dpat_translv.GetSourcePatLV();
                XS_PatternLV *dest_patlv = (cpatlv != NULL) ? cpatlv : dpatlv;
                CHECK_ABORT_FAIL(dest_patlv != NULL);

                // Get the physical load address.
                int cpm_load_addr = (cpatlv != NULL) ? cpatlv->GetPhysicalAddr() : -1;
                int dpm_load_addr = (dpatlv != NULL) ? dpatlv->GetPhysicalAddr() : -1;
                cout << "pattern " << *patternIter << " cpm load addr=" << cpm_load_addr << " dpm load addr=" << dpm_load_addr << endl;

                map<int, vector<int> > LtoGCellids;
                int imode = 0;
                map<int, unsigned8 *> lts_addr_array;

                // vector_data_index is in terms of the vector data cellids in the patLV (source vectors * data ratio)
                int numVec =  dest_patlv->GetPatternSize();
                int step = (numVec < 100) ? 1 : (numVec / 100);
                map<int, vector<int16> > src_cellids;
                map<int, int> current_block_start;
                map<int, int> current_block_end;
                for (int vector_data_index = 0, block_index = 0; vector_data_index < numVec; vector_data_index+=step)
                {
                    int source_vector = vector_data_index / dataRatio; // vector index in terms of user vectors
                    int data_ratio_index = vector_data_index % dataRatio; // the offset of this vector data within the source vector
                    // convert the source vector to its destination in the dest patlv
                    // this is identical in cpm and dpm, so it doesn't matter which one we use
                    int dest_vector = -1, dest_vector_end = -1;
                    int destLV = dest_patlv->GetGenericDestAddress(source_vector, dest_vector, dest_vector_end);

                    // GetGenericDestAddress returns the address in terms of user vectors (does not take DataRatio into account)
                    int dest_vector_data_index = dest_vector * dataRatio + data_ratio_index;

                    // destLV tells us whether the vector lives in CPM or DPM
                    dest_patlv = (destLV == EV_CPM_PAT) ? cpatlv : dpatlv;
                    CHECK_ABORT_FAIL(dest_patlv != NULL);

                    PinML patternPins = patSupport.GetPins(*dsIter);
                    for (PinMLIter patternPinsIter = patternPins.Begin(); !patternPinsIter.End(); ++patternPinsIter)
                    {
                        int pin_pgid = UTL_GetPgidFromPinM(*patternPinsIter);

                        if (LtoGCellids.count(pin_pgid) == 0)
                            LtoGCellids[pin_pgid] = src_patlv.GetLCellIdToCellIdLookup(pin_pgid); 

                        if (lts_addr_array.count(pin_pgid) == 0)
                        {
                            int imode = 0;
                            lts_addr_array[pin_pgid] = timeset_lookup->GetLTSAddresses(pin_pgid, imode);
                            CHECK_ABORT_FAIL(lts_addr_array[pin_pgid] != NULL);
                        }
                        // get cellids from the source pattern, GetGenericPinBlock works off of user vectors
                        if (src_cellids.count(pin_pgid) == 0 || vector_data_index >= current_block_end[pin_pgid])
                        {
                            int block_start_vec = 0, src_block_size = 0; 
                            src_cellids[pin_pgid] = dest_patlv->GetGenericPinBlock(source_vector, pin_pgid, block_start_vec, src_block_size);
                            current_block_start[pin_pgid] = block_start_vec * dataRatio;
                            current_block_end[pin_pgid] = (block_start_vec + src_block_size) * dataRatio;
                        }

                        int vector_data_block_offset = vector_data_index - current_block_start[pin_pgid]; // convert to data ratio vectors
                        int16_t src_cellid = src_cellids[pin_pgid][vector_data_block_offset];
                        int src_ltsa = lts_addr_array[pin_pgid][LtoGCellids[pin_pgid][src_cellid]];

                        if (destLV == EV_CPM_PAT)
                        {
                            int vectorAddress = cpm_load_addr + dest_vector_data_index;
                            evWrite (CPMPTR, pin_pgid, vectorAddress);
                            int32 regData;
                            evRead (FACPM, pin_pgid, regData);

/* FACPM / FADPM register looks like this:
+-----+-----------------+-----+-----------------+-----+-----------------+-----+-----------------+
| SS0 |     CPDAT0      | SS1 |     CPDAT1      | SS2 |     CPDAT2      | SS3 |     CPDAT3      |
+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0
 */
                            int vecDataFieldOffset = (3 - (vectorAddress % 4)) * 8;
                            int tsAddr = (regData >> vecDataFieldOffset) & 0x3f;
                            int ss = (regData >> vecDataFieldOffset+6) & 0x3;
                            CHECK_EQUAL (0, ss);
                            if (ss != 0)
                                break;
//                            CHECK_EQUAL (src_ltsa, tsAddr);
                            cout << tsAddr;
                        }
                        else
                        {
                            int vectorAddress = dpm_load_addr + dest_vector_data_index;
                            evWrite (DPASTR, 0, vectorAddress);
                            int32 regData;
                            evRead (FADPM, pin_pgid, regData);

                            int vecDataFieldOffset = (3 - (vectorAddress % 4)) * 8;
                            int tsAddr = (regData >> vecDataFieldOffset) & 0x3f;
                            CHECK_EQUAL (src_ltsa, tsAddr);
                        }
                    }
  cout << endl;
                }
            }
        }
    }
}

//
// This is just a test to make sure that the HWMS flag throws an error
TEST (MSDIHWMS)
{
  UnitTestSetupObjects setupObjects("DiagFlow_OnStart_0_0__0", "Mask1", "diag_levels", "Setup1");
    DIGITAL.ExecutePattern("MSDIHWMS");
  }
#endif

// ***************************************************************************** 

struct xs_PatDlogRec {
    bool IsPass;
    int Count;
    const char *Pat;
    int Offset;
    const char *File;
    int FOffset;
    int ScanReg;
    int ScanBit;
    PinML FailPins;
};

//	IsPass	Count		PatName		Offset	File		FOffset,	ScanReg,	ScanBit		FailPins
static struct xs_PatDlogRec PassDPM[]  = {
    { 	true,	PatDPM_cycles,		Patt_dpm,	68,	Patt_dpm,	81,		-1,		-1,		UTL_VOID }
};
static struct xs_PatDlogRec PassCPM[]  = {
    { 	true,	PatCPM_cycles,		Patt_cpm,	117,	Patt_cpm,	133,		-1,		-1,		UTL_VOID }
};
static struct xs_PatDlogRec FailDPM[] = {
    { 	false,	71,			Patt_dpm_fail,	9,	Patt_dpm_fail,	22,		-1,		-1,		"P08+P25+P42+P59+P76+P93" },
    {	false,	73,			Patt_dpm_fail,	11,	Patt_dpm_fail,	24,		-1,		-1,		"P09+P26+P43+P60+P77+P94" },
    { 	false,	76,			Patt_dpm_fail,	14,	Patt_dpm_fail,	27,		-1,		-1,		"P10+P27+P44+P61+P78+P95" },
    { 	false,	79,			Patt_dpm_fail,	17,	Patt_dpm_fail,	30,		-1,		-1,		"P11+P28+P45+P62+P79+P88" },
    { 	false,	82,			Patt_dpm_fail,	20,	Patt_dpm_fail,	33,		-1,		-1,		"P12+P29+P46+P63+P72+P89" },
    { 	false,	88,			Patt_dpm_fail,	26,	Patt_dpm_fail,	39,		-1,		-1,		"P13+P30+P47+P56+P73+P90" },
};
static struct xs_PatDlogRec FailCPM[] = {
    { 	false,	50,			Patt_cpm_fail,	19,	Patt_cpm_fail,	33,		-1,		-1,		"P08+P25+P42+P59+P76+P93" },
    { 	false,	52,			Patt_cpm_fail,	21,	Patt_cpm_fail,	35,		-1,		-1,		"P09+P26+P43+P60+P77+P94" },
    { 	false,	55,			Patt_cpm_fail,	24,	Patt_cpm_fail,	38,		-1,		-1,		"P10+P27+P44+P61+P78+P95" },
    { 	false,	58,			Patt_cpm_fail,	27,	Patt_cpm_fail,	41,		-1,		-1,		"P11+P28+P45+P62+P79+P88" },
    { 	false,	61,			Patt_cpm_fail,	30,	Patt_cpm_fail,	44,		-1,		-1,		"P12+P29+P46+P63+P72+P89" },
    { 	false,	67,			Patt_cpm_fail,	36,	Patt_cpm_fail,	50,		-1,		-1,		"P13+P30+P47+P56+P73+P90" }
};
static struct xs_PatDlogRec PassDPMx2[]  = {
    { 	true,	PatDPMx2_cycles,	Patt_dpmx2,	11,	Patt_dpmx2,	26,		-1,		-1,		UTL_VOID }
};
static struct xs_PatDlogRec PassCPMx2[]  = {
    { 	true,	PatCPMx2_cycles,	Patt_cpmx2,	42,	Patt_cpmx2,	60,		-1,		-1,		UTL_VOID }
};
static struct xs_PatDlogRec FailDPMx2[] = {
    { 	false,	5,			Patt_dpm_failx2,	2,	Patt_dpm_failx2,	17,		-1,		-1,		"P08+P10+P25+P27+P42+P44+P59+P61+P76+P78+P93+P95" },
    { 	false,	6,			Patt_dpm_failx2,	2,	Patt_dpm_failx2,	17,		-1,		-1,		"P09+P10+P26+P27+P43+P44+P60+P61+P77+P78+P94+P95" },
    { 	false,	25,			Patt_dpm_failx2,	12,	Patt_dpm_failx2,	27,		-1,		-1,		"P09+P11+P26+P28+P43+P45+P60+P62+P77+P79+P94+P88" },
    { 	false,	26,			Patt_dpm_failx2,	12,	Patt_dpm_failx2,	27,		-1,		-1,		"P10+P11+P27+P28+P44+P45+P61+P62+P78+P79+P95+P88" }
};
static struct xs_PatDlogRec FailCPMx2[] = {
    { 	false,	5,			Patt_cpm_failx2,	2,	Patt_cpm_failx2,	18,		-1,		-1,		"P08+P10+P25+P27+P42+P44+P59+P61+P76+P78+P93+P95" },
    { 	false,	6,			Patt_cpm_failx2,	2,	Patt_cpm_failx2,	18,		-1,		-1,		"P09+P10+P26+P27+P43+P44+P60+P61+P77+P78+P94+P95" },
    { 	false,	13,			Patt_cpm_failx2,	6,	Patt_cpm_failx2,	22,		-1,		-1,		"P09+P11+P26+P28+P43+P45+P60+P62+P77+P79+P94+P88" },
    { 	false,	14,			Patt_cpm_failx2,	6,	Patt_cpm_failx2,	22,		-1,		-1,		"P10+P11+P27+P28+P44+P45+P61+P62+P78+P79+P95+P88" },
    { 	false,	25,			Patt_cpm_failx2,	12,	Patt_cpm_failx2,	28,		-1,		-1,		"P10+P12+P27+P29+P44+P46+P61+P63+P78+P72+P95+P89" },
    { 	false,	26,			Patt_cpm_failx2,	12,	Patt_cpm_failx2,	28,		-1,		-1,		"P11+P12+P28+P29+P45+P46+P62+P63+P79+P72+P88+P89" }
};

static struct xs_PatDlogRec FailDPM_MaskedPins[] = {
    { 	false,	71,			Patt_dpm_fail_mask,	9,	Patt_dpm_fail_mask,	22,		-1,		-1,		"P10+P26+P42+P58+P74+P90" },
    { 	false,	73,			Patt_dpm_fail_mask,	11,	Patt_dpm_fail_mask,	24,		-1,		-1,		"P12+P28+P44+P60+P76+P92" },
    { 	false,	76,			Patt_dpm_fail_mask,	14,	Patt_dpm_fail_mask,	27,		-1,		-1,		"P10+P26+P42+P58+P74+P90" },
    { 	false,	79,			Patt_dpm_fail_mask,	17,	Patt_dpm_fail_mask,	30,		-1,		-1,		"P12+P28+P44+P60+P76+P92" },
    { 	false,	82,			Patt_dpm_fail_mask,	20,	Patt_dpm_fail_mask,	33,		-1,		-1,		"P10+P26+P42+P58+P74+P90" },
    { 	false,	88,			Patt_dpm_fail_mask,	26,	Patt_dpm_fail_mask,	39,		-1,		-1,		"P12+P28+P44+P60+P76+P92" },
};

struct xs_PatDlogSet {
   struct xs_PatDlogRec *Rec;
   int NRecs;
};

static struct xs_PatDlogSet DlogRecs[] = {
    {	PassDPM,	sizeof(PassDPM)/sizeof(PassDPM[0]) },
    {	PassCPM,	sizeof(PassCPM)/sizeof(PassCPM[0]) },
    {	FailDPM,	sizeof(FailDPM)/sizeof(FailDPM[0]) },
    {	FailCPM,	sizeof(FailCPM)/sizeof(FailCPM[0]) },
    {	PassDPMx2,	sizeof(PassDPMx2)/sizeof(PassDPMx2[0]) },
    {	PassCPMx2,	sizeof(PassCPMx2)/sizeof(PassCPMx2[0]) },
    {	FailDPMx2,	sizeof(FailDPMx2)/sizeof(FailDPMx2[0]) },
    {	FailCPMx2,	sizeof(FailCPMx2)/sizeof(FailCPMx2[0]) },
    {	FailDPM_MaskedPins,	sizeof(FailDPM_MaskedPins)/sizeof(FailDPM_MaskedPins[0]) },
}
;

static void validateFailLog(const PinML &pins, const DigitalPackedFailsStruct &data, int log_rec, DIGITAL_PACK_MODE pmode, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    int ii = 0;
    CHECK((log_rec >= 0) && (log_rec < (sizeof(DlogRecs)/sizeof(DlogRecs[0]))));
    if ((log_rec >= 0) && (log_rec < (sizeof(DlogRecs)/sizeof(DlogRecs[0])))) {
        xs_PatDlogRec *patRec = DlogRecs[log_rec].Rec;
        int numRec = DlogRecs[log_rec].NRecs;
        SITE first_site = *(ActiveSites.Begin());
        int npins = pins.GetNumPins();
        int npin_words = (npins + 31) / 32;
        int nfails = (patRec -> IsPass) ? 0 : numRec;
        if (nfails > 0) {
            if (pmode == DIGITAL_PACK_BY_PINS) {
                int nwords_per_pin = (numRec + 31) / 32;
                CHECK(data.DataWordSize == nwords_per_pin);
                if (data.DataWordSize != nwords_per_pin)
                    cout << "    DataWordSize = " << data.DataWordSize << ",  Expected = " << nwords_per_pin << endl;
                int data_size = nwords_per_pin * npins;
                CHECK(data.Data.GetSize() == data_size);
                if (data.Data.GetSize() != data_size)
                    cout << "    Data.GetSize() = " << data.Data.GetSize() << ",  Expected = " << data_size << endl;
                for (ii = 0; ii < npins; ii++) {
                    std::vector<unsigned int> compare(nwords_per_pin, 0);
                    for (int fn = 0; fn < numRec; fn++)
                        if (patRec[fn].FailPins >= pins[ii])
                            compare[fn >> 5] |= (0x80000000 >> (fn & 0x1F));
                    int ncomp = (data.DataWordSize[first_site] < nwords_per_pin) ? (int)data.DataWordSize[first_site] : nwords_per_pin;
                    for (int wd = 0; wd < ncomp; wd++) {
                        int offs = (ii * nwords_per_pin) + wd;
                        CHECK(data.Data[first_site][offs] == compare[wd]);
                        if (data.Data[first_site][offs] != compare[wd])
                            cout << "    Data[" << offs << "] = " << data.Data[first_site][offs] << ",  Expected = " << compare[wd]<< endl;
                    }
                }
            }
            else {		// DIGITAL_PACK_BY_CYCLE
                int nwords_per_fail = npin_words;
                CHECK(data.DataWordSize == nwords_per_fail);
                if (data.DataWordSize != nwords_per_fail)
                    cout << "    DataWordSize = " << data.DataWordSize << ",  Expected = " << nwords_per_fail << endl;
                int data_size = nwords_per_fail * nfails;
                CHECK(data.Data.GetSize() == data_size);
                if (data.Data.GetSize() != data_size)
                    cout << "    Data.GetSize() = " << data.Data.GetSize() << ",  Expected = " << data_size << endl;
                for (ii = 0; ii < nfails; ii++) {
                    std::vector<unsigned int> compare(nwords_per_fail, 0);
                    for (int pi = 0; pi < npins; pi++)
                        if (patRec[ii].FailPins >= pins[pi])
                            compare[pi >> 5] |= (0x80000000 >> (pi & 0x1F));
                    int ncomp = (data.DataWordSize[first_site] < nwords_per_fail) ? (int)data.DataWordSize[first_site] : nwords_per_fail;
                    for (int wd = 0; wd < ncomp; wd++) {
                        int offs = (ii * nwords_per_fail) + wd;
                        CHECK(data.Data[first_site][offs] == compare[wd]);
                        if (data.Data[first_site][offs] != compare[wd])
                            cout << "    Data[" << offs << "] = " << data.Data[first_site][ii] << ",  Expected = " << compare[wd]<< endl;
                    }
                }
            }
            CHECK(data.CycleCount == nfails);
            if (data.CycleCount != nfails)
                cout << "    CycleCount = " << data.CycleCount << ",  Expected = " << nfails << endl;
            int fsize = (data.CycleCount[first_site] < nfails) ? (int)data.CycleCount[first_site] : nfails;
            for (ii = 0; ii < fsize; ii++) {
                CHECK(data.FailCycles[first_site][ii] == patRec[ii].Count);
                if (data.FailCycles[first_site][ii] != patRec[ii].Count)
                    cout << "    FailCycles[" << ii << "] = " << data.FailCycles[first_site][ii] << ",  Expected = " << patRec[ii].Count << endl;
            }
        }
        else {				// passing  pattern, SB no fail records
            CHECK(data.Data.GetSize() == 0);
            if (data.Data.GetSize() != 0)
                cout << "    Data.GetSize() = " << data.Data.GetSize() << ",  Expected = " << 0 << endl;
            CHECK(data.DataWordSize == 0);
            if (data.DataWordSize != 0)
                cout << "    DataWordSize = " << data.DataWordSize << ",  Expected = " << 0 << endl;
            CHECK(data.CycleCount == 0);
            if (data.CycleCount != 0)
                cout << "    CycleCount = " << data.CycleCount << ",  Expected = " << 0 << endl;
            CHECK(data.FailCycles.GetSize() == 0);
            if (data.FailCycles.GetSize() != 0)
                cout << "    FailCycles.GetSize() = " << data.FailCycles.GetSize() << ",  Expected = " << 0 << endl;
        } 
    }
}

static void validateDatalog(const PinML &pins, const UTL::PatternSetup &setup, int dlog_rec, DIGITAL_COLLECT_MODE dlog_mode, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    CHECK((dlog_rec >= 0) && (dlog_rec < (sizeof(DlogRecs)/sizeof(DlogRecs[0]))));
    if ((dlog_rec >= 0) && (dlog_rec < (sizeof(DlogRecs)/sizeof(DlogRecs[0])))) {
        xs_PatDlogRec *patRec = DlogRecs[dlog_rec].Rec;
        int expectedNumRecords = DlogRecs[dlog_rec].NRecs;

        SITE first_site = *(ActiveSites.Begin());
        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == expectedNumRecords);
        if (numPatInfoRecs != expectedNumRecords)
            cout << "    numPatInfoRecs = " << numPatInfoRecs << ",  Expected = " << expectedNumRecords << endl;
        int nrecs = numPatInfoRecs[first_site];
        if (nrecs > expectedNumRecords)
            nrecs = expectedNumRecords;
 
        DigitalPatternInfoStruct patInfo = DIGITAL.GetPatternInfo();
        CHECK(patInfo.NumRecords == expectedNumRecords);
        if (patInfo.NumRecords != expectedNumRecords)
            cout << "    patInfo.NumRecords = " << patInfo.NumRecords << ",  Expected = " << expectedNumRecords << endl;
        CHECK(patInfo.BurstName == patRec -> Pat);
        if (patInfo.BurstName != patRec -> Pat)
            cout << "    patInfo.BurstName = " << patInfo.BurstName << ",  Expected = " << patRec -> Pat << endl;
        CHECK(patInfo.Burst == UTL_VOID);
        if (patInfo.Burst != UTL_VOID)
            cout << "    patInfo.Burst = " << patInfo.Burst << ",  Expected = " << "UTL_VOID" << endl;
        CHECK(patInfo.Setup != UTL_VOID);
        if (patInfo.Setup == UTL_VOID)
            cout << "    patInfo.Setup = " << patInfo.Setup << ",  Expected = " << "!= UTL_VOID" << endl;
        TMResultM expectResult = (patRec -> IsPass) ? TM_PASS : TM_FAIL;
        CHECK(patInfo.Result == expectResult);
        if (patInfo.Result != expectResult)
            cout << "    patInfo.Result = " << patInfo.Result << ",  Expected = " << expectResult << endl;
        for (int ii = 0; ii < nrecs; ii++) {
            CHECK(patInfo.Count[ii] == patRec[ii].Count);
            if (patInfo.Count[ii] != patRec[ii].Count)
                cout << "    patInfo.Count[" << ii << "] = " << patInfo.Count[ii] << ",  Expected = " << patRec[ii].Count << endl;
            CHECK(patInfo.PatternObject[ii] == patRec[ii].Pat);
            if (patInfo.PatternObject[ii] != patRec[ii].Pat)
                cout << "    patInfo.PatternObject[" << ii << "] = " << patInfo.PatternObject[ii] << ",  Expected = " << patRec[ii].Pat << endl;
            CHECK(patInfo.VecOffset[ii] == patRec[ii].Offset);
            if (patInfo.VecOffset[ii] != patRec[ii].Offset)
                cout << "    patInfo.VecOffset[" << ii << "] = " << patInfo.VecOffset[ii] << ",  Expected = " << patRec[ii].Offset << endl;
            CHECK(patInfo.SourceFile[ii] == patRec[ii].File);
            if (patInfo.SourceFile[ii] != patRec[ii].File)
                cout << "    patInfo.SourceFile[" << ii << "] = " << patInfo.SourceFile[ii] << ",  Expected = " << patRec[ii].File << endl;
            CHECK(patInfo.SourceLine[ii] == patRec[ii].FOffset);
            if (patInfo.SourceLine[ii] != patRec[ii].FOffset)
                cout << "    patInfo.SourceLine[" << ii << "] = " << patInfo.SourceLine[ii] << ",  Expected = " << patRec[ii].FOffset << endl;
            CHECK(patInfo.ScanRegister[ii] == patRec[ii].ScanReg);
            if (patInfo.ScanRegister[ii] != patRec[ii].ScanReg)
                cout << "    patInfo.ScanRegister[" << ii << "] = " << patInfo.ScanRegister[ii] << ",  Expected = " << patRec[ii].ScanReg << endl;
            CHECK(patInfo.ScanRegister[ii] == patRec[ii].ScanReg);
            if (patInfo.ScanRegister[ii] != patRec[ii].ScanReg)
                cout << "    patInfo.ScanRegister[" << ii << "] = " << patInfo.ScanRegister[ii] << ",  Expected = " << patRec[ii].ScanReg << endl;
        }

        DigitalPatternPinStruct pinInfo = DIGITAL.GetPatternPinInfo();
        if ((dlog_mode == DIGITAL_COLLECT_PIN_FAILS) || (dlog_mode == DIGITAL_COLLECT_ALL_PINS)) {
            PinML setup_pins = setup.GetPatternPins();
            CHECK(pinInfo.NumRecords == expectedNumRecords);
            if (pinInfo.NumRecords != expectedNumRecords)
                cout << "    pinInfo.NumRecords = " << pinInfo.NumRecords << ",  Expected = " << expectedNumRecords << endl;
            CHECK(pinInfo.Pins == setup_pins);
            if (pinInfo.Pins != setup_pins)
                cout << "    pinInfo.Pins = " << pinInfo.Pins << ",  Expected = " << setup_pins << endl;
            for (int ii = 0; ii < nrecs; ii++) {
                PinML fpins = patRec[ii].FailPins * pins;
                int nfpins = fpins.GetNumPins();
                CHECK(pinInfo.FailingPinsCount[ii] == nfpins);
                if (pinInfo.FailingPinsCount[ii] != nfpins)
                    cout << "    pinInfo.FailingPinsCount[" << ii << "] = " << pinInfo.FailingPinsCount[ii] << ",  Expected = " << nfpins << endl;
                int npins = pinInfo.Pins.GetNumPins();
                for (int pi = 0; pi < npins; pi++) {
                    int loc = fpins.Find(pinInfo.Pins[pi]);
                    bool expect_stat = (loc >= 0) ? false : true;
                    CHECK(pinInfo.PinStatus[ii][pi] == expect_stat);
                    if (pinInfo.PinStatus[ii][pi] != expect_stat)
                        cout << "    pinInfo.PinStatus[" << ii << "][" << pi << "] = " << pinInfo.PinStatus[ii][pi] << ",  Expected = " << expect_stat << endl;
                    if (expect_stat) {
                        CHECK(pinInfo.DatalogChar[first_site][ii][pi] == '.');
                        if (pinInfo.DatalogChar[first_site][ii][pi] != '.')
                            cout << "    pinInfo.DatalogChar[" << ii << "][" << pi << "] = " << pinInfo.DatalogChar[first_site][ii][pi] << ",  Expected = " << '.' << endl;
                    }
                    else {
                        CHECK(pinInfo.DatalogChar[first_site][ii][pi] != '.');
                        if (pinInfo.DatalogChar[first_site][ii][pi] == '.')
                            cout << "    pinInfo.DatalogChar[" << ii << "][" << pi << "] = " << pinInfo.DatalogChar[first_site][ii][pi] << ",  Expected != " << '.' << endl;
                    }
                }
            }
        }
        else {
            CHECK(pinInfo.NumRecords == 0);
            if (pinInfo.NumRecords != 0)
                cout << "    pinInfo.NumRecords = " << pinInfo.NumRecords << ",  Expected = " << 0 << endl;
        }
    }
}

// ***************************************************************************** 

TEST(XSFailLogTest_x1)
{
    if (((hut_debug_code & ENABLE_FAILLOG_TEST_X1) == 0) || !DBDone ) {
        cout << endl << "Skipping XSFailLog_x1 tests" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X1", "DCMask", "ACMask", "FmtLevels", "PatSetup_X1");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X1");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS FailLog Tests evX1- " << endl;
        else
            cout << "- Start of XS FailLog Tests evX1 - NO burst length validation if in simulation mode " << endl;

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_5:1 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_PINS with passing DPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        DigitalPackedFailsStruct fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpm, 1, DIGITAL_PACK_BY_PINS, 1, PatDPM_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 0, DIGITAL_PACK_BY_PINS, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog", StringS("CaptureFailCycles - DPM\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_5:2 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with passing DPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpm, 1, DIGITAL_PACK_BY_CYCLE, 1, PatDPM_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 0, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog", StringS("CaptureFailCycles - DPM\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_5:3 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_PINS with passing CPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_cpm, 1, DIGITAL_PACK_BY_PINS, 1, PatCPM_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 1, DIGITAL_PACK_BY_PINS, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog", StringS("CaptureFailCycles - CPM\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_5:4 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with passing CPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_cpm, 1, DIGITAL_PACK_BY_CYCLE, 1, PatCPM_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 1, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog", StringS("CaptureFailCycles - CPM\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_5:5 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_PINS with failing DPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpm_fail, 1, DIGITAL_PACK_BY_PINS, 1, Burst_dpm_fail_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 2, DIGITAL_PACK_BY_PINS, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog", StringS("CaptureFailCycles - DPM fail\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_5:6 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with failing DPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpm_fail, 1, DIGITAL_PACK_BY_CYCLE, 1, Burst_dpm_fail_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 2, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog", StringS("CaptureFailCycles - DPM fail\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_5:7 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_PINS with failing CPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_cpm_fail, 1, DIGITAL_PACK_BY_PINS, 1, Burst_cpm_fail_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 3, DIGITAL_PACK_BY_PINS, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog", StringS("CaptureFailCycles - CPM fail\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_5:8 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with failing CPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_cpm_fail, 1, DIGITAL_PACK_BY_CYCLE, 1, Burst_cpm_fail_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 3, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog", StringS("CaptureFailCycles - CPM fail\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_5:9 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with passing DPM pattern, startCycle = -1" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpm, 1, DIGITAL_PACK_BY_CYCLE, -1, PatDPM_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 0, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog", StringS("CaptureFailCycles - DPM\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_5:10 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with failing DPM pattern, startCycle = -1" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpm_fail, 1, DIGITAL_PACK_BY_CYCLE, -1, Burst_dpm_fail_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 0, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_5:11 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with passing DPM pattern, startCycle = 0" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpm, 1, DIGITAL_PACK_BY_CYCLE, 0, PatDPM_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 0, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog", StringS("CaptureFailCycles - DPM\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_5:12 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with failing DPM pattern, startCycle = 0" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpm_fail, 1, DIGITAL_PACK_BY_CYCLE, 0, Burst_dpm_fail_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 0, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);


    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    std::cout << "- End of FailLog evX1 Tests -" << std::endl;
}

// ***************************************************************************** 

TEST(XSFailLogTest_x2)
{
    if (((hut_debug_code & ENABLE_FAILLOG_TEST_X2) == 0) || !DBDone ) {
        cout << endl << "Skipping XSFailLog_x2 tests" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X2", "DCMask", "ACMask", "FmtLevels", "PatSetup_X2");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X2");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS FailLog Tests evX2- " << endl;
        else
            cout << "- Start of XS FailLog Tests evX2 - NO burst length validation if in simulation mode " << endl;

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_6:1 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_PINS with passing DPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        DigitalPackedFailsStruct fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpmx2, 1, DIGITAL_PACK_BY_PINS, 1, PatDPMx2_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 4, DIGITAL_PACK_BY_PINS, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog_x2", StringS("CaptureFailCycles - DPM\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_6:2 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with passing DPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpmx2, 1, DIGITAL_PACK_BY_CYCLE, 1, PatDPMx2_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 4, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog_x2", StringS("CaptureFailCycles - DPM\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_6:3 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_PINS with passing CPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_cpmx2, 1, DIGITAL_PACK_BY_PINS, 1, PatCPMx2_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 5, DIGITAL_PACK_BY_PINS, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog_x2", StringS("CaptureFailCycles - CPM\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_6:4 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with passing CPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_cpmx2, 1, DIGITAL_PACK_BY_CYCLE, 1, PatCPMx2_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 5, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog_x2", StringS("CaptureFailCycles - CPM\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_6:5 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_PINS with failing DPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpm_failx2, 1, DIGITAL_PACK_BY_PINS, 1, PatDPM_failx2_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 6, DIGITAL_PACK_BY_PINS, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog_x2", StringS("CaptureFailCycles - DPM fail\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_6:6 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with failing DPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpm_failx2, 1, DIGITAL_PACK_BY_CYCLE, 1, PatDPM_failx2_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 6, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog_x2", StringS("CaptureFailCycles - DPM fail\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_6:7 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_PINS with failing CPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_cpm_failx2, 1, DIGITAL_PACK_BY_PINS, 1, Burst_cpm_failx2_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 7, DIGITAL_PACK_BY_PINS, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog_x2", StringS("CaptureFailCycles - CPM fail\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_6:8 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with failing CPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_cpm_failx2, 1, DIGITAL_PACK_BY_CYCLE, 1, Burst_cpm_failx2_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 7, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);
        RunTime.Breakpoint("after_test_faillog_x2", StringS("CaptureFailCycles - CPM fail\n"));
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    std::cout << "- End of FailLog evX2 Tests -" << std::endl;
}

// ***************************************************************************** 
// SPR163002 - In this bug, the X-Series capture fails driver was failing on channels
// previously masked by MaskUntestedPins. Ensure that this behavior is fixed.
TEST(XSFailLogTest_x1_MaskPins)
{
    if (((hut_debug_code & ENABLE_FAILLOG_TEST_X1) == 0) || !DBDone ) {
        cout << endl << "Skipping XSFailLogTest_x1_MaskPins tests" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X1", "DCMask", "ACMask", "FmtLevels", "PatSetup_X1");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X1");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS FailLog ActivePin Tests evX1- " << endl;
        else
            cout << "- Start of XS FailLog ActivePin Tests evX1 - NO burst length validation if in simulation mode " << endl;

        setup1.SetActivePins(PinML("EvenPins-P08-P14-P24-P30-P40-P46-P56-P62-P72-P78-P88-P94"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_6:9 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with failing DPM pattern with masked pins" << endl;
        cout << "------------------------------------------------------------------" << endl;
        DigitalPackedFailsStruct fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpm_fail_mask, 1, DIGITAL_PACK_BY_CYCLE, 1, Burst_dpm_fail_cycles);
        if (connectedToTester)
            validateFailLog(TPins, fails, 8, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);

        RunTime.Breakpoint("after_test_faillog", StringS("CaptureFailCycles - DPM fail\n"));
    }
}

// ***************************************************************************** 

TEST(XSDatalogTest_x1)
{
    if (((hut_debug_code & ENABLE_DATALOG_TEST_X1) == 0) || !DBDone ) {
        cout << endl << "Skipping XSDatalog_x1 tests" << endl;
        return;
    }

    DatalogFilterS Ena = TestProg.GetDatalogEnable();
    if (Ena != DATALOG_FILTER_OFF) {
        // skip the test if datalog is turned on from the optool.
        cout << endl << "Skipping XSDatalog_x1 Test, Datalogger on optool is turned on" << endl;
        return;
    }


    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X1", "DCMask", "ACMask", "FmtLevels", "PatSetup_X1");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X1");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS Datalog Tests evX1- " << endl;
        else
            cout << "- Start of XS Datalog Tests evX1 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM status;
        TMResultM ResultsM;
        DigitalCollectModeS collectMode = DIGITAL_COLLECT_PATTERN;
        IntS collectSize = 10;

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_7:1 Testing Datalog DIGITAL_COLLECT_PATTERN with passing DPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpm, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
        RunTime.Breakpoint("after_test_datalog", StringS("TestPattern - DPM\n"));
 
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatDPM_cycles, m_details, testResults_);
            validateDatalog(TPins, setup1, 0, DIGITAL_COLLECT_PATTERN, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_7:2 Testing Datalog DIGITAL_COLLECT_PATTERN with passing CPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpm, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
        RunTime.Breakpoint("after_test_datalog", StringS("TestPattern - CPM\n"));
 
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatCPM_cycles, m_details, testResults_);
            validateDatalog(TPins, setup1, 1, DIGITAL_COLLECT_PATTERN, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_7:3 Testing Datalog DIGITAL_COLLECT_PATTERN with failing DPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpm_fail, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
        RunTime.Breakpoint("after_test_datalog", StringS("TestPattern - DPM fail\n"));
 
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, Burst_dpm_fail_cycles, m_details, testResults_);
            validateDatalog(TPins, setup1, 2, DIGITAL_COLLECT_PATTERN, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_7:4 Testing Datalog DIGITAL_COLLECT_PATTERN with failing CPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpm_fail, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
        RunTime.Breakpoint("after_test_datalog", StringS("TestPattern - CPM fail\n"));
 
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, Burst_cpm_fail_cycles, m_details, testResults_);
            validateDatalog(TPins, setup1, 3, DIGITAL_COLLECT_PATTERN, m_details, testResults_);
        }

        collectMode = DIGITAL_COLLECT_PIN_FAILS;
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_7:5 Testing Datalog DIGITAL_COLLECT_PIN_FAILS with passing DPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpm, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
        RunTime.Breakpoint("after_test_datalog", StringS("TestPattern - DPM\n"));
 
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatDPM_cycles, m_details, testResults_);
            validateDatalog(TPins, setup1, 0, DIGITAL_COLLECT_PIN_FAILS, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_7:6 Testing Datalog DIGITAL_COLLECT_PIN_FAILS with passing CPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpm, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
        RunTime.Breakpoint("after_test_datalog", StringS("TestPattern - CPM\n"));
 
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatCPM_cycles, m_details, testResults_);
            validateDatalog(TPins, setup1, 1, DIGITAL_COLLECT_PIN_FAILS, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_7:7 Testing Datalog DIGITAL_COLLECT_PIN_FAILS with failing DPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpm_fail, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
        RunTime.Breakpoint("after_test_datalog", StringS("TestPattern - DPM fail\n"));
 
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, Burst_dpm_fail_cycles, m_details, testResults_);
            validateDatalog(TPins, setup1, 2, DIGITAL_COLLECT_PIN_FAILS, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_7:8 Testing Datalog DIGITAL_COLLECT_PIN_FAILS with failing CPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpm_fail, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
        RunTime.Breakpoint("after_test_datalog", StringS("TestPattern - CPM fail\n"));
 
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, Burst_cpm_fail_cycles, m_details, testResults_);
            validateDatalog(TPins, setup1, 3, DIGITAL_COLLECT_PIN_FAILS, m_details, testResults_);
        }

        collectMode = DIGITAL_COLLECT_ALL_PINS;
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_7:9 Testing Datalog DIGITAL_COLLECT_ALL_PINS with passing DPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpm, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
        RunTime.Breakpoint("after_test_datalog", StringS("TestPattern - DPM\n"));
 
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatDPM_cycles, m_details, testResults_);
            validateDatalog(TPins, setup1, 0, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_7:10 Testing Datalog DIGITAL_COLLECT_ALL_PINS with passing CPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpm, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
        RunTime.Breakpoint("after_test_datalog", StringS("TestPattern - CPM\n"));
 
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatCPM_cycles, m_details, testResults_);
            validateDatalog(TPins, setup1, 1, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_7:11 Testing Datalog DIGITAL_COLLECT_ALL_PINS with failing DPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpm_fail, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
        RunTime.Breakpoint("after_test_datalog", StringS("TestPattern - DPM fail\n"));
 
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, Burst_dpm_fail_cycles, m_details, testResults_);
            validateDatalog(TPins, setup1, 2, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_7:12 Testing Datalog DIGITAL_COLLECT_ALL_PINS with failing CPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpm_fail, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
        RunTime.Breakpoint("after_test_datalog", StringS("TestPattern - CPM fail\n"));
 
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, Burst_cpm_fail_cycles, m_details, testResults_);
            validateDatalog(TPins, setup1, 3, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
        }
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    std::cout << "- End of Datalog evX1 Tests -" << std::endl;
}

// ***************************************************************************** 

TEST(XSDatalogTest_x2)
{
    if (((hut_debug_code & ENABLE_DATALOG_TEST_X2) == 0) || !DBDone ) {
        cout << endl << "Skipping XSDatalog_x2 tests" << endl;
        return;
    }

    DatalogFilterS Ena = TestProg.GetDatalogEnable();
    if (Ena != DATALOG_FILTER_OFF) {
        // skip the test if datalog is turned on from the optool.
        cout << endl << "Skipping XSDatalog_x2 Test, Datalogger on optool is turned on" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X2", "DCMask", "ACMask", "FmtLevels", "PatSetup_X2");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X2");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS Datalog Tests evX2 - " << endl;
        else
            cout << "- Start of XS Datalog Tests evX2 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM status;
        TMResultM ResultsM;
        DigitalCollectModeS collectMode = DIGITAL_COLLECT_PATTERN;
        IntS collectSize = 10;

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_8:1 Testing Datalog DIGITAL_COLLECT_PATTERN with passing DPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpmx2, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
        RunTime.Breakpoint("after_test_datalog_x2", StringS("TestPattern - DPMx2\n"));
 
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatDPMx2_cycles, m_details, testResults_, true);
            validateDatalog(TPins, setup1, 4, DIGITAL_COLLECT_PATTERN, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_8:2 Testing Datalog DIGITAL_COLLECT_PATTERN with passing CPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpmx2, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
        RunTime.Breakpoint("after_test_datalog_x2", StringS("TestPattern - CPMx2\n"));
 
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatCPMx2_cycles, m_details, testResults_, true);
            validateDatalog(TPins, setup1, 5, DIGITAL_COLLECT_PATTERN, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_8:3 Testing Datalog DIGITAL_COLLECT_PATTERN with failing DPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpm_failx2, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
        RunTime.Breakpoint("after_test_datalog_x2", StringS("TestPattern - DPMx2 fail\n"));
 
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatDPM_failx2_cycles, m_details, testResults_, true);
            validateDatalog(TPins, setup1, 6, DIGITAL_COLLECT_PATTERN, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_8:4 Testing Datalog DIGITAL_COLLECT_PATTERN with failing CPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpm_failx2, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
        RunTime.Breakpoint("after_test_datalog_x2", StringS("TestPattern - CPMx2 fail\n"));
 
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, Burst_cpm_failx2_cycles, m_details, testResults_, true);
            validateDatalog(TPins, setup1, 7, DIGITAL_COLLECT_PATTERN, m_details, testResults_);
        }

        collectMode = DIGITAL_COLLECT_PIN_FAILS;
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_8:5 Testing Datalog DIGITAL_COLLECT_PIN_FAILS with passing DPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpmx2, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
        RunTime.Breakpoint("after_test_datalog_x2", StringS("TestPattern - DPMx2\n"));
 
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatDPMx2_cycles, m_details, testResults_, true);
            validateDatalog(TPins, setup1, 4, DIGITAL_COLLECT_PIN_FAILS, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_8:6 Testing Datalog DIGITAL_COLLECT_PIN_FAILS with passing CPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpmx2, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
        RunTime.Breakpoint("after_test_datalog_x2", StringS("TestPattern - CPMx2\n"));
 
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatCPMx2_cycles, m_details, testResults_, true);
            validateDatalog(TPins, setup1, 5, DIGITAL_COLLECT_PIN_FAILS, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_8:7 Testing Datalog DIGITAL_COLLECT_PIN_FAILS with failing DPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpm_failx2, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
        RunTime.Breakpoint("after_test_datalog_x2", StringS("TestPattern - DPMx2 fail\n"));
 
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatDPM_failx2_cycles, m_details, testResults_, true);
            validateDatalog(TPins, setup1, 6, DIGITAL_COLLECT_PIN_FAILS, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_8:8 Testing Datalog DIGITAL_COLLECT_PIN_FAILS with failing CPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpm_failx2, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
        RunTime.Breakpoint("after_test_datalog_x2", StringS("TestPattern - CPMx2 fail\n"));
 
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, Burst_cpm_failx2_cycles, m_details, testResults_, true);
            validateDatalog(TPins, setup1, 7, DIGITAL_COLLECT_PIN_FAILS, m_details, testResults_);
        }

        collectMode = DIGITAL_COLLECT_ALL_PINS;
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_8:9 Testing Datalog DIGITAL_COLLECT_ALL_PINS with passing DPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpmx2, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
        RunTime.Breakpoint("after_test_datalog_x2", StringS("TestPattern - DPMx2\n"));
 
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatDPMx2_cycles, m_details, testResults_, true);
            validateDatalog(TPins, setup1, 4, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_8:10 Testing Datalog DIGITAL_COLLECT_ALL_PINS with passing CPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpmx2, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
        RunTime.Breakpoint("after_test_datalog_x2", StringS("TestPattern - CPMx2\n"));
 
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatCPMx2_cycles, m_details, testResults_, true);
            validateDatalog(TPins, setup1, 5, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_8:11 Testing Datalog DIGITAL_COLLECT_ALL_PINS with failing DPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_dpm_failx2, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
        RunTime.Breakpoint("after_test_datalog_x2", StringS("TestPattern - DPMx2 fail\n"));
 
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, PatDPM_failx2_cycles, m_details, testResults_, true);
            validateDatalog(TPins, setup1, 6, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
        }

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_8:12 Testing Datalog DIGITAL_COLLECT_ALL_PINS with failing CPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpm_failx2, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
        RunTime.Breakpoint("after_test_datalog_x2", StringS("TestPattern - CPMx2 fail\n"));
 
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, Burst_cpm_failx2_cycles, m_details, testResults_, true);
            validateDatalog(TPins, setup1, 7, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
        }
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    std::cout << "- End of Datalog evX2 Tests -" << std::endl;
}

// ***************************************************************************** 

static void test_keep_alive(const char *burst_name, const char *ka_name, TM_RESULT expect, int cycles, const char *bptoken, const char *bpstr, bool ena1, bool ena2, bool ena3, 
                            const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_, bool is_evX2 = false)
{
    TMResultM ResultsM;
    bool connectedToTester = evc_RunTime::ConnectedToTester();
    std::string bpf(bpstr);
    bpf += " - no KAP";
    std::string bpt(bpstr);
    bpt += " - KAP";
    DigitalPatternStatusM run_status = DIGITAL_PATTERN_IDLE;
    PinML TPins("TPins");

    for (int ii = 0; ii < 3; ii++) {
        bool ena = (ii == 0) ? ena1 : (ii == 1) ? ena2 : ena3;
        if (connectedToTester)
            DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        if ((ena == false) && (run_status == DIGITAL_PATTERN_KAP)) {
            DIGITAL.AbortPattern();
            DIGITAL.ClearActiveKeepAlivePattern();
            DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
            CHECK(run_status == DIGITAL_PATTERN_IDLE);
        }
        else if ((ena == true) && (run_status != DIGITAL_PATTERN_KAP))
            DIGITAL.SetActiveKeepAlivePattern(Pattern(ka_name));
        ResultsM = DIGITAL.TestPattern(burst_name, false, expect);
        validateBurstResult(ResultsM, expect, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(TPins, cycles, m_details, testResults_, is_evX2);
            DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
            DigitalPatternStatusM expect = ena ? DIGITAL_PATTERN_KAP : DIGITAL_PATTERN_IDLE;
            CHECK(run_status == expect);
            if (run_status != expect)
                cout << "    run_status = " << run_status << ",  Expected = " << expect << endl;
            int reg_err_flag;
            int kal_busy = tr_read_int(0, TSSMODE, ~0, &reg_err_flag) & 0x02000000;
            int kal_expect = ena ? 0x02000000 : 0;
            CHECK(kal_busy == kal_expect);
            if (kal_busy != kal_expect)
                cout << "    KAL busy = " << kal_busy << ",  Expected = " << kal_expect << endl;
        }
        RunTime.Breakpoint(bptoken, StringS(ena ? bpt.c_str() : bpf.c_str()));
    }
}


TEST(XSWalkingFailTest_x1)
{
    if (((hut_debug_code & ENABLE_WALKING_FAIL_TEST_X1) == 0) || !DBDone ) {
        cout << endl << "Skipping XSWalkingFailTest_evX1 tests" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X1", "DCMask", "ACMask", "FmtLevels", "PatSetup_X1");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X1");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS Walking Fail Tests evX1- " << endl;
        else
            cout << "- Start of XS Walking Fail Tests evX1 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM run_status;
        TMResultM ResultsM;
        BoolM flags;
        BoolM status;
        BoolM1D pinFailFlags;
        UnsignedM count;
        UnsignedM cycleCounter;   
        UnsignedM inhibitCounter;
        UnsignedM1D pinFailCounts(TPins.GetNumPins(), UnsignedM(1));
        int NumPins = TPins.GetNumPins();
        int firstFailCycle = 1;
        int maxFails = 50;
        const int pinFailPos[] = {8,9,10,11,12,13,14,15,24,25,26,27,28,29,30,31,40,41,42,43,44,45,46,47,56,57,58,59,60,61,62,63,72,73,74,75,76,77,78,79,88,89,90,91,92,93,94,95 };

        DIGITAL.SetTimeout(2);
        DIGITAL.ClearActiveKeepAlivePattern();

        PinML logPins("HiPins"); // P08,09, 10,..
        cout << "------------------------------------------------------------------------------------" << endl;
        cout << "Test_9:1 Performing TestPattern(Burst_WalkingTest) start out with passing burst" << endl;
        cout << "------------------------------------------------------------------------------------" << endl;

        ResultsM = DIGITAL.TestPattern(Burst_WalkingTest, false, TM_PASS);       
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) 
            validateCycleCount(TPins, Burst_WalkingTest_cycles, m_details, testResults_);
        RunTime.Breakpoint("AfterBurstWalk", StringS("After TestPattern(Burst_WalkingTest) Pass"));

        Sites savedSites = ActiveSites;
        int testCount = 2;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "------------------------------------------------------------------------------------" << endl;
            cout << "Test_9:" << testCount++ << " Performing TestPattern(Burst_WalkingTest) walking fail test for site " << *siteItr << endl;
            cout << "------------------------------------------------------------------------------------" << endl;
            for (int i = 0; i < logPins.GetNumPins(); i++) {
                // cout << "logPins[" << i << "] = " << logPins[i].GetName() << " Type = " << logPins[i].GetPinType() << endl;
                if (logPins[i].GetPinType() != "NoPin") {
                    FloatM1D saveVohValue = DIGITAL.GetVoh(logPins);
                    // cout << "VOH = " << saveVohValue[i] << endl;
                    RunTime.SetActiveSites(*siteItr);
                    DIGITAL.SetVoh(logPins[i].GetName(), 6.5); // All CompareHigh will fail: setCOH to 6.5 to satisfy the FXHV
                    RunTime.SetActiveSites(savedSites);
                    // check datalog results per site; only one site should fail
                    ResultsM = DIGITAL.TestPattern(Burst_WalkingTest, DigitalBurstModes(
                            DIGITAL_COLLECT_PIN_FAILS, maxFails), true, TM_FAIL);

                    validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
                    IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
                    CHECK(numPatInfoRecs == 1);
                    if (numPatInfoRecs != 1)
                        cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1." << endl;
                    DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
                    CHECK(patternPinInfo.Pins != UTL_VOID);
                    for (SiteIter s2Itr = ActiveSites.Begin(); !s2Itr.End(); ++s2Itr) {
                        if (*s2Itr == *siteItr) {
                            CHECK(ResultsM[*s2Itr] == TM_FAIL);

                            CHECK_EQUAL(1, patternPinInfo.NumRecords[*s2Itr]);
                            if (patternPinInfo.NumRecords[*s2Itr] != 1) {
                                cout << "patternPinInfo.NumRecords[" << *s2Itr << "] = "
                                    << patternPinInfo.NumRecords[*s2Itr];
                                cout << ".  Expected = 1." << endl;
                            }

                            if (patternPinInfo.NumRecords[*s2Itr] == 1) {
                                CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[*s2Itr][0]);
                                for (int k = 0; k < logPins.GetNumPins(); k++) {
                                    int pos = pinFailPos[k];
                                    
                                    if ((k == i) && (*s2Itr == *siteItr)) {
                                        //cout << "site = " << *s2Itr << " pos = " << pos << endl;
                                        CHECK(patternPinInfo.PinStatus[*s2Itr][0][pos] == false); // true: pass
                                    } else
                                        CHECK(patternPinInfo.PinStatus[*s2Itr][0][pos] == true);
                                }
                            }
                        }
                    }

                    // check captureFailCycles with pack-by-pins format
                    DigitalPackedFailsStruct cycleData;
                    cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_WalkingTest, 1,
                            DIGITAL_PACK_BY_PINS, 1, 1000);
                    CHECK_EQUAL(cycleData.CycleCount[*siteItr], 1); 
                    CHECK_EQUAL(cycleData.DataWordSize[*siteItr], 1); 
                    CHECK_EQUAL(cycleData.FailCycles[*siteItr][0], (firstFailCycle + i));

                    for (int k = 0; k < logPins.GetNumPins(); k++) {
                        for (SiteIter s2Itr = ActiveSites.Begin(); !s2Itr.End(); ++s2Itr) {
                            if ((k == i) && (*s2Itr == *siteItr)) { // only one pin of that one active site would fail
                                CHECK_EQUAL(0x80000000, cycleData.Data[*siteItr][k]);
                            }
                        }
                    }
                    RunTime.Breakpoint("AfterBurstWalk", StringS("After SetVoh(), TestPattern(Burst_WalkingTest)"));
                    DIGITAL.SetVoh(logPins, saveVohValue);
                }
            }
        }
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    cout << endl << "End of XS Walking Fail tests in evX1 mode." << endl;
}

TEST(XSWalkingFailTest_x2)
{
    if (((hut_debug_code & ENABLE_WALKING_FAIL_TEST_X2) == 0) || !DBDone ) {
        cout << endl << "Skipping XSWalkingFailTest_evX2 tests" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X2", "DCMask", "ACMask", "FmtLevels", "PatSetup_X2");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X2");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS Walking Fail Tests evX2- " << endl;
        else
            cout << "- Start of XS Walking Fail Tests evX2 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM run_status;
        TMResultM ResultsM;
        BoolM flags;
        BoolM status;
        BoolM1D pinFailFlags;
        UnsignedM count;
        UnsignedM cycleCounter;   
        UnsignedM inhibitCounter;
        UnsignedM1D pinFailCounts(TPins.GetNumPins(), UnsignedM(1));
        int NumPins = TPins.GetNumPins();
        int firstFailCycle = 1;
        int maxFails = 50;
        const int pinFailPos[] = {8,9,10,11,12,13,14,15,24,25,26,27,28,29,30,31,40,41,42,43,44,45,46,47,56,57,58,59,60,61,62,63,72,73,74,75,76,77,78,79,88,89,90,91,92,93,94,95 };

        DIGITAL.SetTimeout(2);
        DIGITAL.ClearActiveKeepAlivePattern();

        PinML logPins("HiPins"); // P08,09, 10,..
        cout << "------------------------------------------------------------------------------------" << endl;
        cout << "Test_10:1 Performing TestPattern(Burst_WalkingTestx2) start out with passing burst" << endl;
        cout << "------------------------------------------------------------------------------------" << endl;

        ResultsM = DIGITAL.TestPattern(Burst_WalkingTestx2, false, TM_PASS);       
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) 
            validateCycleCount(TPins, Burst_WalkingTestx2_cycles, m_details, testResults_, true);

        RunTime.Breakpoint("AfterBurstWalk", StringS("After TestPattern(Burst_WalkingTestx2) Pass"));

        Sites savedSites = ActiveSites;
        int testCount = 2;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "------------------------------------------------------------------------------------" << endl;
            cout << "Test_10:" << testCount++ << " Performing TestPattern(Burst_WalkingTestx2) walking fail test for site " << *siteItr << endl;
            cout << "------------------------------------------------------------------------------------" << endl;
            for (int i = 0; i < logPins.GetNumPins(); i++) {
                // cout << "logPins[" << i << "] = " << logPins[i].GetName() << " Type = " << logPins[i].GetPinType() << endl;
                if (logPins[i].GetPinType() != "NoPin") {
                    FloatM1D saveVohValue = DIGITAL.GetVoh(logPins);
                    // cout << "VOH = " << saveVohValue[i] << endl;
                    RunTime.SetActiveSites(*siteItr);
                    DIGITAL.SetVoh(logPins[i].GetName(), 6.5); // All CompareHigh will fail
                    RunTime.SetActiveSites(savedSites);
                    // check datalog results per site; only one site should fail
                    ResultsM = DIGITAL.TestPattern(Burst_WalkingTestx2, DigitalBurstModes(
                            DIGITAL_COLLECT_PIN_FAILS, maxFails), true, TM_FAIL);

                    validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
                    IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
                    CHECK(numPatInfoRecs == 2);
                    if (numPatInfoRecs != 2)
                        cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;
                    DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
                    CHECK(patternPinInfo.Pins != UTL_VOID);
                    for (SiteIter s2Itr = ActiveSites.Begin(); !s2Itr.End(); ++s2Itr) {
                        if (*s2Itr == *siteItr) {
                            CHECK(ResultsM[*s2Itr] == TM_FAIL);

                            CHECK_EQUAL(2, patternPinInfo.NumRecords[*s2Itr]);
                            if (patternPinInfo.NumRecords[*s2Itr] != 2) {
                                cout << "patternPinInfo.NumRecords[" << *s2Itr << "] = "
                                    << patternPinInfo.NumRecords[*s2Itr];
                                cout << ".  Expected = 2." << endl;
                            }

                            if (patternPinInfo.NumRecords[*s2Itr] == 2) {
                                CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[*s2Itr][0]);
                                for (int k = 0; k < logPins.GetNumPins(); k++) {
                                    int pos = pinFailPos[k];
                                    if ((k == i) && (*s2Itr == *siteItr)) {
                                        //cout << "site = " << *s2Itr << " pos = " << pos << endl;
                                        CHECK(patternPinInfo.PinStatus[*s2Itr][0][pos] == false); // true: pass
                                    } else
                                        CHECK(patternPinInfo.PinStatus[*s2Itr][0][pos] == true);
                                }
                            }
                        }
                    }

                    // check captureFailCycles with pack-by-pins format
                    DigitalPackedFailsStruct cycleData;
                    cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_WalkingTestx2, 1,
                            DIGITAL_PACK_BY_PINS, 1, 1000);
                    CHECK_EQUAL(cycleData.CycleCount[*siteItr], 2); 
                    CHECK_EQUAL(cycleData.DataWordSize[*siteItr], 1); 
                    CHECK_EQUAL(cycleData.FailCycles[*siteItr][0], (firstFailCycle + i*2));// evx2 mode

                    for (int k = 0; k < logPins.GetNumPins(); k++) {
                        for (SiteIter s2Itr = ActiveSites.Begin(); !s2Itr.End(); ++s2Itr) {
                            if ((k == i) && (*s2Itr == *siteItr)) { // only one pin of that one active site would fail
                                CHECK_EQUAL(0xC0000000, cycleData.Data[*siteItr][k]);
                            }
                        }
                    }
                    RunTime.Breakpoint("AfterBurstWalk", StringS("After SetVoh(), TestPattern(Burst_WalkingTestx2)"));
                    DIGITAL.SetVoh(logPins, saveVohValue);
                }
            }
        }
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    cout << endl << "End of XS Walking Fail tests in evX2 mode." << endl;
}


// ***************************************************************************** 

TEST(XSKeepAliveTest)
{
    if (((hut_debug_code & ENABLE_KEEPALIVE_TEST_X1) == 0) || !DBDone ) {
        cout << endl << "Skipping XSKeepAlive_x1 tests" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X1", "DCMask", "ACMask", "FmtLevels", "PatSetup_X1");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X1");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        int ii = 0;
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS KeepAlive Tests evX1- " << endl;
        else
            cout << "- Start of XS KeepAlive Tests evX1 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM status;
        TMResultM ResultsM;
        DIGITAL.SetTimeout(1.0);

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_15:1 Testing Keep Alive with passing DPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        test_keep_alive(Patt_dpm, Patt_KAPUp, TM_PASS, PatDPM_cycles, "after_test_keep_alive", "TestPattern - DPM", false, true, true, m_details, testResults_);

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_15:2 Testing Keep Alive with passing CPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        test_keep_alive(Patt_cpm, Patt_KAPUp, TM_PASS, PatCPM_cycles, "after_test_keep_alive", "TestPattern - CPM", true, false, true, m_details, testResults_);

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_15:3 Testing Keep Alive with failing DPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        test_keep_alive(Patt_dpm_fail, Patt_KAPDn, TM_FAIL, Burst_dpm_fail_cycles, "after_test_keep_alive", "TestPattern - DPM fail", false, true, true, m_details, testResults_);

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_15:4 Testing Keep Alive with failing CPM pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        test_keep_alive(Patt_cpm_fail, Patt_KAPDn, TM_FAIL, Burst_cpm_fail_cycles, "after_test_keep_alive", "TestPattern - CPM fail", true, false, true, m_details, testResults_);

        DigitalPatternStatusM run_status = DIGITAL_PATTERN_IDLE;
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        if (run_status == DIGITAL_PATTERN_KAP) {
            DigitalCollectModeS collectMode = DIGITAL_COLLECT_ALL_PINS;
            IntS collectSize = 10;
            cout << "------------------------------------------------------------------" << endl;
            cout << "Test_15:5 Testing Datalog DIGITAL_COLLECT_ALL_PINS with passing DPM pattern in Keep Alive" << endl;
            cout << "------------------------------------------------------------------" << endl;
            ResultsM = DIGITAL.TestPattern(Patt_dpm, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
            validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
            if (connectedToTester) {
                validateCycleCount(TPins, PatDPM_cycles, m_details, testResults_);
                validateDatalog(TPins, setup1, 0, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
            }
            DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
            CHECK(run_status == DIGITAL_PATTERN_KAP);
            RunTime.Breakpoint("after_test_keep_alive", StringS("TestPattern - DPM - KAP\n"));

            cout << "------------------------------------------------------------------" << endl;
            cout << "Test_15:6 Testing Datalog DIGITAL_COLLECT_ALL_PINS with passing CPM pattern in Keep Alive" << endl;
            cout << "------------------------------------------------------------------" << endl;
            ResultsM = DIGITAL.TestPattern(Patt_cpm, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
            validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
            if (connectedToTester) {
                validateCycleCount(TPins, PatCPM_cycles, m_details, testResults_);
                validateDatalog(TPins, setup1, 1, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
            }
            DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
            CHECK(run_status == DIGITAL_PATTERN_KAP);
            RunTime.Breakpoint("after_test_keep_alive", StringS("TestPattern - CPM - KAP\n"));
    
            cout << "------------------------------------------------------------------" << endl;
            cout << "Test_15:7 Testing Datalog DIGITAL_COLLECT_ALL_PINS with failing DPM pattern in Keep Alive" << endl;
            cout << "------------------------------------------------------------------" << endl;
            ResultsM = DIGITAL.TestPattern(Patt_dpm_fail, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
            validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
            if (connectedToTester) {
                validateCycleCount(TPins, Burst_dpm_fail_cycles, m_details, testResults_);
                validateDatalog(TPins, setup1, 2, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
            }
            DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
            CHECK(run_status == DIGITAL_PATTERN_KAP);
            RunTime.Breakpoint("after_test_keep_alive", StringS("TestPattern - DPM fail - KAP\n"));
            if (hut_debug_code & ENABLE_FAIL_TESTS) {
                cout << "------------------------------------------------------------------" << endl;
                cout << "Test_15:8 Testing Datalog DIGITAL_COLLECT_ALL_PINS with failing CPM pattern in Keep Alive" << endl;
                cout << "------------------------------------------------------------------" << endl;
                ResultsM = DIGITAL.TestPattern(Patt_cpm_fail, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
                validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
                if (connectedToTester) {
                    validateCycleCount(TPins, Burst_cpm_fail_cycles, m_details, testResults_);
                    validateDatalog(TPins, setup1, 3, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
                }
                DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
                CHECK(run_status == DIGITAL_PATTERN_KAP);
                RunTime.Breakpoint("after_test_keep_alive", StringS("TestPattern - CPM fail - KAP\n"));
            }
#if 0
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_15:9 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_PINS with failing DPM pattern in Keep Alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        DigitalPackedFailsStruct fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpm_fail, 1, DIGITAL_PACK_BY_PINS, 1, Burst_dpm_fail_cycles);
        if (connectedToTester) {
            validateFailLog(TPins, fails, 2, DIGITAL_PACK_BY_PINS, m_details, testResults_);
            DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
            CHECK(run_status == DIGITAL_PATTERN_KAP);
        }
        RunTime.Breakpoint("after_test_keep_alive", StringS("CaptureFailCycles - DPM fail\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_15:10 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with failing DPM pattern in Keep Alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_dpm_fail, 1, DIGITAL_PACK_BY_CYCLE, 1, Burst_dpm_fail_cycles);
        if (connectedToTester) {
            validateFailLog(TPins, fails, 2, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);
            DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
            CHECK(run_status == DIGITAL_PATTERN_KAP);
        }
        RunTime.Breakpoint("after_test_keep_alive", StringS("CaptureFailCycles - DPM fail\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_15:11 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_PINS with failing CPM pattern in Keep Alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_cpm_fail, 1, DIGITAL_PACK_BY_PINS, 1, Burst_cpm_fail_cycles);
        if (connectedToTester) {
            validateFailLog(TPins, fails, 3, DIGITAL_PACK_BY_PINS, m_details, testResults_);
            DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
            CHECK(run_status == DIGITAL_PATTERN_KAP);
        }
        RunTime.Breakpoint("after_test_keep_alive", StringS("CaptureFailCycles - CPM fail\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_15:12 Testing FailLog CaptureFailCycles DIGITAL_PACK_BY_CYCLE with failing CPM pattern in Keep Alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        fails = DIGITAL.CaptureFailCycles(TPins, Patt_cpm_fail, 1, DIGITAL_PACK_BY_CYCLE, 1, Burst_cpm_fail_cycles);
        if (connectedToTester) {
            validateFailLog(TPins, fails, 3, DIGITAL_PACK_BY_CYCLE, m_details, testResults_);
            DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
            CHECK(run_status == DIGITAL_PATTERN_KAP);
        }
#endif
        RunTime.Breakpoint("after_test_keep_alive", StringS("CaptureFailCycles - CPM fail\n"));

            DIGITAL.AbortPattern();
        }
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    std::cout << "- End of Keep Alive evX1 Tests -" << std::endl;
}

TEST(XSKeepAliveTest_x2)
{
    if (((hut_debug_code & ENABLE_KEEPALIVE_TEST_X2) == 0) || !DBDone ) {
        cout << endl << "Skipping XSKeepAlive_x2 tests" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X2", "DCMask", "ACMask", "FmtLevels", "PatSetup_X2");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X2");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        int ii = 0;
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS KeepAlive Tests evX2- " << endl;
        else
            cout << "- Start of XS KeepAlive Tests evX2 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM status;
        TMResultM ResultsM;
        DIGITAL.SetTimeout(1.0);

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_16:1 Testing Keep Alive with passing DPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        test_keep_alive(Patt_dpmx2, Patt_KAPUpx2, TM_PASS, PatDPMx2_cycles, "after_test_keep_alivex2", "TestPattern - DPM", false, true, true, m_details, testResults_, true);

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_16:2 Testing Keep Alive with passing CPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        test_keep_alive(Patt_cpmx2, Patt_KAPUpx2, TM_PASS, PatCPMx2_cycles, "after_test_keep_alivex2", "TestPattern - CPM", true, false, true, m_details, testResults_, true);

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_16:3 Testing Keep Alive with failing DPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        test_keep_alive(Patt_dpm_failx2, Patt_KAPDnx2, TM_FAIL, Burst_dpm_failx2_cycles, "after_test_keep_alivex2", "TestPattern - DPM fail", false, true, true, m_details, testResults_, true);

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_16:4 Testing Keep Alive with failing CPMx2 pattern" << endl;
        cout << "------------------------------------------------------------------" << endl;
        test_keep_alive(Patt_cpm_failx2, Patt_KAPDnx2, TM_FAIL, Burst_cpm_failx2_cycles, "after_test_keep_alivex2", "TestPattern - CPM fail", true, false, true, m_details, testResults_, true);

        DigitalPatternStatusM run_status = DIGITAL_PATTERN_IDLE;
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        if (run_status == DIGITAL_PATTERN_KAP) {
            DigitalCollectModeS collectMode = DIGITAL_COLLECT_ALL_PINS;
            IntS collectSize = 10;
            cout << "------------------------------------------------------------------" << endl;
            cout << "Test_16:5 Testing Datalog DIGITAL_COLLECT_ALL_PINS with passing DPMx2 pattern in Keep Alive" << endl;
            cout << "------------------------------------------------------------------" << endl;
            ResultsM = DIGITAL.TestPattern(Patt_dpmx2, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
            validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
            if (connectedToTester) {
                validateCycleCount(TPins, PatDPMx2_cycles, m_details, testResults_, true);
                validateDatalog(TPins, setup1, 4, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
            }
            DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
            CHECK(run_status == DIGITAL_PATTERN_KAP);
            RunTime.Breakpoint("after_test_keep_alivex2", StringS("TestPattern - DPMx2 - KAP\n"));

            cout << "------------------------------------------------------------------" << endl;
            cout << "Test_16:6 Testing Datalog DIGITAL_COLLECT_ALL_PINS with passing CPMx2 pattern in Keep Alive" << endl;
            cout << "------------------------------------------------------------------" << endl;
            ResultsM = DIGITAL.TestPattern(Patt_cpmx2, DigitalBurstModes(collectMode, collectSize), true, TM_PASS);
            validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
            if (connectedToTester) {
                validateCycleCount(TPins, PatCPMx2_cycles, m_details, testResults_, true);
                validateDatalog(TPins, setup1, 5, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
            }
            DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
            CHECK(run_status == DIGITAL_PATTERN_KAP);
            RunTime.Breakpoint("after_test_keep_alivex2", StringS("TestPattern - CPM - KAP\n"));
    
            cout << "------------------------------------------------------------------" << endl;
            cout << "Test_16:7 Testing Datalog DIGITAL_COLLECT_ALL_PINS with failing DPMx2 pattern in Keep Alive" << endl;
            cout << "------------------------------------------------------------------" << endl;
            ResultsM = DIGITAL.TestPattern(Patt_dpm_failx2, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
            validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
            if (connectedToTester) {
                validateCycleCount(TPins, Burst_dpm_failx2_cycles, m_details, testResults_, true);
                validateDatalog(TPins, setup1, 6, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
            }
            DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
            CHECK(run_status == DIGITAL_PATTERN_KAP);
            RunTime.Breakpoint("after_test_keep_alivex2", StringS("TestPattern - DPM fail - KAP\n"));
    
            cout << "------------------------------------------------------------------" << endl;
            cout << "Test_16:8 Testing Datalog DIGITAL_COLLECT_ALL_PINS with failing CPMx2 pattern in Keep Alive" << endl;
            cout << "------------------------------------------------------------------" << endl;
            ResultsM = DIGITAL.TestPattern(Patt_cpm_failx2, DigitalBurstModes(collectMode, collectSize), true, TM_FAIL);
            validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
            if (connectedToTester) {
                validateCycleCount(TPins, Burst_cpm_failx2_cycles, m_details, testResults_, true);
                validateDatalog(TPins, setup1, 7, DIGITAL_COLLECT_ALL_PINS, m_details, testResults_);
            }
            DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
            CHECK(run_status == DIGITAL_PATTERN_KAP);
            RunTime.Breakpoint("after_test_keep_alivex2", StringS("TestPattern - CPM fail - KAP\n"));
            DIGITAL.AbortPattern();
            DIGITAL.ClearActiveKeepAlivePattern();
        }
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    std::cout << "- End of Keep Alive evX2 Tests -" << std::endl;
}

TEST(XSStopTest)
{
    if (((hut_debug_code & ENABLE_STOP_TEST_X1) == 0) || !DBDone ) {
        cout << endl << "Skipping XSStop_x1 tests" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X1", "DCMask", "ACMask", "FmtLevels", "PatSetup_X1");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X1");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        int ii = 0;
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS Stop Tests evX1- " << endl;
        else
            cout << "- Start of XS Stop Tests evX1 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM status;
        TMResultM ResultsM;
        DIGITAL.SetTimeout(1.0);
        DigitalPatternStatusM run_status = DIGITAL_PATTERN_IDLE;
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_17:1 Testing Stop Fail from idle" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_fail, false, TM_PASS);
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_fail_cycles, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        RunTime.Breakpoint("after_test_stop", StringS("TestPattern - STOP_FAIL - from IDLE\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_17:2 Testing Stop idle from idle" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_idle, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_idle_cycles, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);

        DIGITAL.SetActiveKeepAlivePattern(Patt_KAPUp);
        DIGITAL.ExecutePattern(Patt_dpm);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stop", StringS("TestPattern - STOP_IDLE - from IDLE\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_17:3 Testing Stop Fail from keep alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_fail, false, TM_PASS);
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_fail_cycles, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        RunTime.Breakpoint("after_test_stop", StringS("TestPattern - STOP_FAIL - from KAP\n"));

        DIGITAL.ExecutePattern(Patt_dpm);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_17:4 Testing Stop idle from keep alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_idle, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_idle_cycles, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        RunTime.Breakpoint("after_test_stop", StringS("TestPattern - STOP_IDLE - from KAP\n"));

        DIGITAL.AbortPattern();		// just in case something above doesn't work
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_17:5 Testing Stop Keep Alive from idle" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_ka, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_ka_cycles, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stop", StringS("TestPattern - STOP_KAP - from IDLE\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_17:6 Testing Stop Keep Alive from keep alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_ka, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_ka_cycles, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stop", StringS("TestPattern - STOP_KAP - from KAP\n"));

        DIGITAL.AbortPattern();		// just in case something above doesn't work
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_17:7 Testing Continue to Keep Alive from idle" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cont_ka, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_cont_ka_cycles, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stop", StringS("TestPattern - Continue to KAP - from IDLE\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_17:8 Testing Continue to Keep Alive from keep alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cont_ka, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_cont_ka_cycles, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stop", StringS("TestPattern - Continue to KAP - from KAP\n"));

        DIGITAL.ClearActiveKeepAlivePattern();
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_17:9 Testing Stop Keep Alive (no keep alive) from keep alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_ka, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_no_ka_cycles, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        RunTime.Breakpoint("after_test_stop", StringS("TestPattern - STOP_KAP (no KAP) - from KAP\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_17:10 Testing Stop Keep Alive (no keep alive) from idle" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_ka, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_no_ka_cycles, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        RunTime.Breakpoint("after_test_stop", StringS("TestPattern - STOP_KAP (no KAP) - from IDLE\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_17:11 Testing Continue to Keep Alive (no keep alive) from idle" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cont_ka, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_cont_no_ka_cycles, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        RunTime.Breakpoint("after_test_stop", StringS("TestPattern - Continue to KAP - from KAP\n"));

        DIGITAL.SetActiveKeepAlivePattern(Patt_KAPUp);
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_17:12 Testing Stop Keep Alive from idle" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_ka, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_ka_cycles, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stop", StringS("TestPattern - STOP_KAP - from IDLE\n"));
        DIGITAL.AbortPattern();


        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_17:13 Testing Stop Keep Alive CPM reload" << endl;
        cout << "------------------------------------------------------------------" << endl;

        ResultsM = DIGITAL.TestPattern("PatWithKA", false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stop", StringS("TestPattern - STOP_KAP - TestReload"));

        

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_17:14 Testing Stop Keep Alive from keep alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        DIGITAL.ExecutePattern(Patt_cpm);	// Insure CPM reload does everything correct

        ResultsM = DIGITAL.TestPattern(Patt_stop_ka, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_ka_cycles, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stop", StringS("TestPattern - STOP_KAP - from KAP\n"));

        DIGITAL.AbortPattern();
        DIGITAL.ClearActiveKeepAlivePattern();
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    std::cout << "- End of Stop evX1 Tests -" << std::endl;
}

TEST(XSStopTest_x2)
{
    if (((hut_debug_code & ENABLE_STOP_TEST_X2) == 0) || !DBDone ) {
        cout << endl << "Skipping XSStop_x2 tests" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X2", "DCMask", "ACMask", "FmtLevels", "PatSetup_X2");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X2");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        int ii = 0;
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS Stop Tests evX2- " << endl;
        else
            cout << "- Start of XS Stop Tests evX2 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM status;
        TMResultM ResultsM;
        DIGITAL.SetTimeout(1.0);
        DigitalPatternStatusM run_status = DIGITAL_PATTERN_IDLE;
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        DIGITAL.ClearActiveKeepAlivePattern();

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_18:1 Testing Stop Fail from idle" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_failx2, false, TM_PASS);
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_fail_cyclesx2, m_details, testResults_, true);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        RunTime.Breakpoint("after_test_stopx2", StringS("TestPattern - STOP_FAIL - from IDLE\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_18:2 Testing Stop idle from idle" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_idlex2, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_idle_cyclesx2, m_details, testResults_, true);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        RunTime.Breakpoint("after_test_stopx2", StringS("TestPattern - STOP_IDLE - from IDLE\n"));

        DIGITAL.SetActiveKeepAlivePattern(Patt_KAPUpx2);
        DIGITAL.ExecutePattern(Patt_dpmx2);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_18:3 Testing Stop Fail from keep alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_failx2, false, TM_PASS);
        validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_fail_cyclesx2, m_details, testResults_, true);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        RunTime.Breakpoint("after_test_stopx2", StringS("TestPattern - STOP_FAIL - from KAP\n"));

        DIGITAL.ExecutePattern(Patt_dpmx2);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_18:4 Testing Stop idle from keep alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_idlex2, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_idle_cyclesx2, m_details, testResults_, true);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        RunTime.Breakpoint("after_test_stopx2", StringS("TestPattern - STOP_IDLE - from KAP\n"));

        DIGITAL.AbortPattern();		// just in case something above doesn't work
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_18:5 Testing Stop Keep Alive from idle" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_kax2, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_ka_cyclesx2, m_details, testResults_, true);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stopx2", StringS("TestPattern - STOP_KAP - from IDLE\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_18:6 Testing Stop Keep Alive from keep alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_kax2, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_ka_cyclesx2, m_details, testResults_, true);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stopx2", StringS("TestPattern - STOP_KAP - from KAP\n"));

        DIGITAL.AbortPattern();		// just in case something above doesn't work
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_18:7 Testing Continue to Keep Alive from idle" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cont_kax2, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_cont_ka_cyclesx2, m_details, testResults_, true);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stopx2", StringS("TestPattern - Continue to KAP - from IDLE\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_18:8 Testing Continue to Keep Alive from keep alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cont_kax2, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_cont_ka_cyclesx2, m_details, testResults_, true);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stopx2", StringS("TestPattern - Continue to KAP - from KAP\n"));

        DIGITAL.ClearActiveKeepAlivePattern();
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_18:9 Testing Stop Keep Alive (no keep alive) from keep alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_kax2, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_no_ka_cyclesx2, m_details, testResults_, true);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        RunTime.Breakpoint("after_test_stopx2", StringS("TestPattern - STOP_KAP (no KAP) - from KAP\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_18:10 Testing Stop Keep Alive (no keep alive) from idle" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_kax2, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_no_ka_cyclesx2, m_details, testResults_, true);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        RunTime.Breakpoint("after_test_stopx2", StringS("TestPattern - STOP_KAP (no KAP) - from IDLE\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_18:11 Testing Continue to Keep Alive (no keep alive) from idle" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cont_kax2, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_cont_no_ka_cyclesx2, m_details, testResults_, true);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_IDLE);
        RunTime.Breakpoint("after_test_stopx2", StringS("TestPattern - Continue to KAP - from KAP\n"));

        DIGITAL.SetActiveKeepAlivePattern(Patt_KAPUpx2);
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_18:12 Testing Stop Keep Alive from idle" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_stop_kax2, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_ka_cyclesx2, m_details, testResults_, true);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stopx2", StringS("TestPattern - STOP_KAP - from IDLE\n"));


        DIGITAL.AbortPattern();

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_18:13 Testing Stop Keep Alive from idle, CPM Reload" << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern("PatWithKAx2", false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stopx2", StringS("TestPattern - STOP_KAP - from IDLE, CPM Reload\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_18:14 Testing Stop Keep Alive from keep alive" << endl;
        cout << "------------------------------------------------------------------" << endl;
        DIGITAL.ExecutePattern(Patt_cpmx2);	// Insure CPM reload does everything correct

        ResultsM = DIGITAL.TestPattern(Patt_stop_kax2, false, TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Pat_stop_ka_cyclesx2, m_details, testResults_, true);
        DIGITAL.ReadPatternStatus(run_status, UTL_VOID);
        CHECK(run_status == DIGITAL_PATTERN_KAP);
        RunTime.Breakpoint("after_test_stopx2", StringS("TestPattern - STOP_KAP - from KAP\n"));

        DIGITAL.AbortPattern();
        DIGITAL.ClearActiveKeepAlivePattern();
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    std::cout << "- End of Stop evX1 Tests -" << std::endl;
}


TEST(XSJumpJSRITest_x1) 
{
    if (((hut_debug_code & ENABLE_JUMPJSR_TEST_X1) == 0) || !DBDone ) {
        cout << endl << "Skipping XSJumpJSRITest evX1 tests" << endl;
        return;
    }
    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X1", "DCMask", "ACMask", "FmtLevels", "PatSetup_X1");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X1");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS JMP/JSI and JSRI Tests evX1- " << endl;
        else
            cout << "- Start of XS JMP/JSR and JSRI Tests evX1 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM patstatus;
        DIGITAL.SetTimeout(2);
        BoolM flags;
        BoolM status;
        TMResultM ResultsM;
        int32 JSRICycles;
        const unsigned int maxLoop = 13;  
        StringM jsriLabel[maxLoop] = {"PatCPM_JSRI.Sub3", 
                                 "PatCPM_JSRI.Sub2", 
                                 "PatCPM_JSRI.Sub5", 
                                 "PatCPM_JSRI.Sub6",
                                 "PatCPM_JSRI.Sub4", 
                                 "PatCPM_JSRI.Sub8", 
                                 "PatCPM_JSRI.Sub1",
                                 "PatCPM_JSRI.Sub7", 
                                 "PatCPM_JSRI.Sub2", 
                                 "PatCPM_JSRI.Sub9",
                                 "PatCPM_JMPJSR.Sub2_1", 
                                 "PatCPM_JSRI.Sub10",
                                 "PatCPM_JMPJSR.Sub1_1"};
        unsigned int expectedCounts[maxLoop] = {186, 164, 127, 558, 456, 204, 144, 551, 164, 7062, 608, 139, 506};        

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_19:1 Testing StartPattern(Burst_JMPJSR) with JMP, CJMP, JSR instruction " << endl;
        cout << "------------------------------------------------------------------" << endl;
        DIGITAL.StartPattern(Burst_JMPJSR);
        ResultsM = DIGITAL.WaitForPatternResult(TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) 
            validateCycleCount(TPins, Burst_JMPJSR_cycles, m_details, testResults_);
        RunTime.Breakpoint("AfterJumpJSRITest", StringS("After StartPattern(Burst_JMPJSR)\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_19:2 Testing ExecutePattern(Burst_JMPJSR)  with JMP, CJMP, JSR instruction " << endl;
        cout << "          using Set/GetJSRIAddress(): delay job till next run" << endl;
        cout << "------------------------------------------------------------------" << endl;
        DIGITAL.SetTimeout(1);
        StringM LabelSet("PatCPM_JMPJSR.JsrLabel2");
        DIGITAL.SetJSRIAddress(LabelSet);     
        StringM LabelGet = DIGITAL.GetJSRIAddress();
        CHECK(LabelGet.Valid());
        CHECK_EQUAL(LabelSet, LabelGet);    

        TIME.Wait(1.0);
        DIGITAL.ExecutePattern(Burst_JMPJSR);
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
        if (connectedToTester) 
            validateCycleCount(TPins, Burst_JMPJSR_cycles, m_details, testResults_);
        RunTime.Breakpoint("AfterJumpJSRITest", StringS("After ExecutePattern(Burst_JMPJSR)\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_19:3 Testing StartPattern(Burst_JSRICaseA) with Loop on CPU flag"   << endl;
        cout << "------------------------------------------------------------------" << endl;
        DIGITAL.SetTimeout(5); 


        DIGITAL.StartPattern(Burst_JSRICaseA);
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
        RunTime.Breakpoint("AfterJumpJSRITest", StringS("After StartPattern(Burst_JSRICaseA)\n"));

        // ensure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);  // in CPU loop
        if (connectedToTester) CHECK(status == false);
        RunTime.Breakpoint("AfterJumpJSRITest", StringS("After WaitForFlag(CPUFLAG, true)\n"));
        JSRICycles = 7;
        if (connectedToTester) 
            validateCycleCount(TPins, JSRICycles, m_details, testResults_);

        for (int i = 0; i < maxLoop; i++)
        {
            // Set JSRI address
            DIGITAL.SetJSRIAddress(jsriLabel[i]);     

            // advance past LOOP_CPU pattern loop so JSRI is used
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);   // clear CPU flag                 
            RunTime.Breakpoint("AfterJumpJSRITest", StringS("After SetJSRIAddress(), SetFlag(CPU, false)\n"));

            // race condition between letting CPU go and reading CPU, time for wait should be updated
            // when SPR161136 is completed.
            TIME.Wait (0.000080);  

            // Ensure we are back in CPU loop again
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);  
            if (connectedToTester) CHECK(status == false);  

            if (connectedToTester) {

#ifdef FLAGS_BROKEN
                // Because of problems with the IGEN and the CycleCount being off when using flags this test
                // is temporarily being changed to used the LCD counter value to determine which subroutine
                // is being called, so instead of looking at the cycle count, we are reading the D Counter value
                UnsignedM DCounterValue;
                DIGITAL.ReadCounter(DIGITAL_COUNTER_CD, DCounterValue, expectedCounts[i]);
                CHECK_EQUAL(expectedCounts[i], DCounterValue);
#else                
                JSRICycles += expectedCounts[i];
                validateCycleCount(TPins, JSRICycles, m_details, testResults_);
#endif
            }
            RunTime.Breakpoint("AfterJumpJSRITest", StringS("After WaitForFlag(CPUFLAG, true)\n"));
        }
        // Abort the CPU_LOOP pattern, as we are done testing JSRI under CPU_LOOP
        DIGITAL.AbortPattern();
        RunTime.Breakpoint("AfterJumpJSRITest", StringS("After AbortPattern(JSRIBurst_CaseA)()\n"));

 
        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_19:4 Testing TestPattern(Patt_cpm) for transition testing"   << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpm, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                ResultsM, UTL_VOID, UTL_VOID, UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) 
            validateCycleCount(TPins, PatCPM_cycles, m_details, testResults_);
        RunTime.Breakpoint("AfterJumpJSRITest", StringS("After TestPattern(Patt_cpm)\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_19:5 Testing StartPattern(Burst_JSRICaseB) to test JSRI before start pattern"   << endl;
        cout << "------------------------------------------------------------------" << endl;

        DIGITAL.SetTimeout(3); 
        for (int i = 0; i < maxLoop; i++)
        {
            DIGITAL.ReadPatternStatus(patstatus, DIGITAL_PATTERN_IDLE);
            CHECK(patstatus == DIGITAL_PATTERN_IDLE);
            DIGITAL.SetJSRIAddress(jsriLabel[i]);                     
            RunTime.Breakpoint("AfterJumpJSRITest", StringS("After SetJSRIAddress()\n"));

            DIGITAL.StartPattern(Burst_JSRICaseB);
            ResultsM = DIGITAL.WaitForPatternResult(TM_PASS);
            validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
            if (connectedToTester)  {
                JSRICycles = expectedCounts[i] + 101; // TC_OFF effect the next cycle so +1
                validateCycleCount(TPins, JSRICycles, m_details, testResults_);
            }

            RunTime.Breakpoint("AfterJumpJSRITest", StringS("After StartPattern(Burst_JSRICaseB)()\n"));
        }
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    cout << endl << "End of XS JMP/JSRI evX1 tests." << endl;
}


TEST(XSJumpJSRITest_x2) 
{
    if (((hut_debug_code & ENABLE_JUMPJSR_TEST_X2) == 0) || !DBDone ) {
        cout << endl << "Skipping XSJumpJSRITest evX2 tests" << endl;
        return;
    }
    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X2", "DCMask", "ACMask", "FmtLevels", "PatSetup_X2");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X2");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();
        cout << endl << endl;
        if (connectedToTester)
            cout << "- Start of XS JMP/JSI and JSRI Tests evX2- " << endl;
        else
            cout << "- Start of XS JMP/JSR and JSRI Tests evX2 - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM patstatus;
        DIGITAL.SetTimeout(2);
        BoolM flags;
        BoolM status;
        TMResultM ResultsM;
        int32 JSRICycles;
        const unsigned int maxLoop = 13;  
        StringM jsriLabel[maxLoop] = {"PatCPM_JSRIx2.Sub3x2", 
                                 "PatCPM_JSRIx2.Sub2x2", 
                                 "PatCPM_JSRIx2.Sub5x2", 
                                 "PatCPM_JSRIx2.Sub6x2",
                                 "PatCPM_JSRIx2.Sub4x2", 
                                 "PatCPM_JSRIx2.Sub8x2", 
                                 "PatCPM_JSRIx2.Sub1x2",
                                 "PatCPM_JSRIx2.Sub7x2", 
                                 "PatCPM_JSRIx2.Sub2x2", 
                                 "PatCPM_JSRIx2.Sub9x2",
                                 "PatCPM_JMPJSRx2.Sub2_1x2", 
                                 "PatCPM_JSRIx2.Sub10x2",
                                 "PatCPM_JMPJSRx2.Sub1_1x2"};
        unsigned int expectedCounts[maxLoop] = {186*2, 164*2, 127*2, 558*2, 456*2, 204*2, 144*2, 551*2, 164*2, 7062*2, 608*2, 139*2, 506*2};        

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_20:1 Testing StartPattern(Burst_JMPJSRx2) with JMP, CJMP, JSR instruction " << endl;
        cout << "------------------------------------------------------------------" << endl;
        DIGITAL.StartPattern(Burst_JMPJSRx2);
        ResultsM = DIGITAL.WaitForPatternResult(TM_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester) 
            validateCycleCount(TPins, Burst_JMPJSRx2_cycles, m_details, testResults_, true);
        RunTime.Breakpoint("AfterJumpJSRITest", StringS("After StartPattern(Burst_JMPJSRx2)\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_20:2 Testing ExecutePattern(Burst_JMPJSRx2)  with JMP, CJMP, JSR instruction " << endl;
        cout << "          using Set/GetJSRIAddress(): delay job till next run" << endl;
        cout << "------------------------------------------------------------------" << endl;
        DIGITAL.SetTimeout(1);
        StringM LabelSet("PatCPM_JMPJSRx2.JsrLabel2x2");
        DIGITAL.SetJSRIAddress(LabelSet);     
        StringM LabelGet = DIGITAL.GetJSRIAddress();
        if (!LabelGet.Valid()) {
            cout << "No JSRI label in context" << endl;
        } else {
            CHECK_EQUAL(LabelSet, LabelGet);    
        }

        TIME.Wait(1.0);
        DIGITAL.ExecutePattern(Burst_JMPJSRx2);
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
        if (connectedToTester) 
            validateCycleCount(TPins, Burst_JMPJSRx2_cycles, m_details, testResults_, true);
        RunTime.Breakpoint("AfterJumpJSRITest", StringS("After ExecutePattern(Burst_JMPJSRx2)\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_20:3 Testing StartPattern(Burst_JSRICaseAx2) with Loop on CPU flag"   << endl;
        cout << "------------------------------------------------------------------" << endl;
        DIGITAL.SetTimeout(5); 
        DIGITAL.StartPattern(Burst_JSRICaseAx2);
        ResultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        validateBurstResult(ResultsM, TM_NOTEST, m_details, testResults_);
        RunTime.Breakpoint("AfterJumpJSRITest", StringS("After StartPattern(Burst_JSRICaseAx2)\n"));

        // ensure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);  // in CPU loop
        if (connectedToTester) CHECK(status == false);
        RunTime.Breakpoint("AfterJumpJSRITest", StringS("After WaitForFlag(CPUFLAG, true)\n"));
        JSRICycles = 14; // x2 mode
        if (connectedToTester) 
            validateCycleCount(TPins, JSRICycles, m_details, testResults_, true);
        for (int i = 0; i < maxLoop; i++)
        {
            // Set JSRI address
            DIGITAL.SetJSRIAddress(jsriLabel[i]);     

            // advance past LOOP_CPU pattern loop so JSRI is used
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);   // clear CPU flag                 
            RunTime.Breakpoint("AfterJumpJSRITest", StringS("After SetJSRIAddress(), SetFlag(CPUFLAG, false)\n"));
            TIME.Wait(0.2);

            // Ensure we are back in CPU loop again
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);  
            if (connectedToTester) CHECK(status == false);  
            
            if (connectedToTester) {
                JSRICycles += expectedCounts[i];
                validateCycleCount(TPins, JSRICycles, m_details, testResults_, true);
            }
            RunTime.Breakpoint("AfterJumpJSRITest", StringS("After WaitForFlag(CPUFLAG, true)\n"));
        }
        // Abort the CPU_LOOP pattern, as we are done testing JSRI under CPU_LOOP
        DIGITAL.AbortPattern();
        RunTime.Breakpoint("AfterJumpJSRITest", StringS("After AbortPattern(JSRIBurst_CaseAx2)()\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_20:4 Testing TestPattern(Patt_cpmx2) for transition testing"   << endl;
        cout << "------------------------------------------------------------------" << endl;
        ResultsM = DIGITAL.TestPattern(Patt_cpmx2, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                ResultsM, UTL_VOID, UTL_VOID, UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
        if (connectedToTester)
            validateCycleCount(TPins, Burst_one_cpmx2_cycles, m_details, testResults_, true);
        RunTime.Breakpoint("AfterJumpJSRITest", StringS("After TestPattern(Patt_cpmx2)\n"));

        cout << "------------------------------------------------------------------" << endl;
        cout << "Test_20:5 Testing StartPattern(Burst_JSRICaseBx2) to test JSRI before start pattern "   << endl;
        cout << "------------------------------------------------------------------" << endl;

        DIGITAL.SetTimeout(3); 
        for (int i = 0; i < maxLoop; i++)
        {
            DIGITAL.ReadPatternStatus(patstatus, DIGITAL_PATTERN_IDLE);
            CHECK(patstatus == DIGITAL_PATTERN_IDLE);
            DIGITAL.SetJSRIAddress(jsriLabel[i]); 
            RunTime.Breakpoint("AfterJumpJSRITest", StringS("After SetJSRIAddress()\n"));
            DIGITAL.StartPattern(Burst_JSRICaseBx2);
            ResultsM = DIGITAL.WaitForPatternResult(TM_PASS);
            validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
            if (connectedToTester)  {
                JSRICycles = expectedCounts[i] + 101*2; // TC_OFF effect the next cycle so +1
                validateCycleCount(TPins, JSRICycles, m_details, testResults_, true);
            }
            RunTime.Breakpoint("AfterJumpJSRITest", StringS("After StartPattern(Burst_JSRICaseBx2)()\n"));
        }
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    cout << endl << "End of XS JMP/JSRI evX2 tests." << endl;
}

TEST(XSTestStopInfo)
{
    if (((hut_debug_code & (ENABLE_STOP_TEST_X1 | ENABLE_FAIL_TESTS)) != (ENABLE_STOP_TEST_X1 | ENABLE_FAIL_TESTS)) || !DBDone) {
        cout << endl << "Skipping XSTestStopInfo tests" << endl;
        return;
    }
    cout << endl << "Start of XS Stop Info tests" << endl << endl;

    UnitTestSetupObjects setupObjects("BurstControlTest_X1", "DCMask", "ACMask", "FmtLevels", "PatSetup_X1");
    CHECK(setupObjects.Valid());

    // connect
    PinML pins("TPins");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(1);
    const int maxFails = 10;
    const bool enableDlog = true;

    TMResultM resultM;
    DigitalPatternStatusM status;

    // Burst name format: Th_<TestedMicroInstr>_<1=MicroInstrOnLastVector><1=HasFail>_<NumPatsInBurst>

    std::vector<XS_StopInfoStruct> stopInfoStructs = {
        //                                                                                                      cyc    vec    src num fail
        // Burst                                              Pat                           Res       enaKA     cnt    off   line rec  cnt
        // -------------------------------------------------  ----------------------------  -------   -----  ------  -----   ---- --- ----
        { "Th_StopFail_NotLastNoFail_1",                      "PatCPM_StopNotOnLastVector",  TM_FAIL, false,     33,     2,    15,  1,   0 },
        { "Th_StopFail_NotLastFail_1",                        "PatCPM_StopNotOnLastVector",  TM_FAIL, false,     33,     6,    22,  1,   1 },
        { "PatCPM_StopIsOnLastVector.ST_STOP_FAIL_NO_FAIL",   "PatCPM_StopIsOnLastVector",   TM_FAIL, false,    263,     7,    21,  1,   0 },
        { "PatCPM_StopIsOnLastVector.ST_STOP_FAIL_HAS_FAIL",  "PatCPM_StopIsOnLastVector",   TM_FAIL, false,    263,    15,    31,  1,   1 },
        { "Th_StopFail_NotLastNoFail_2",                      "PatCPM_StopIsOnLastVector",   TM_FAIL, false,    263,     7,    21,  1,   0 },
        { "Th_StopFail_NotLastFail_2",                        "PatCPM_StopIsOnLastVector",   TM_FAIL, false,    263,    15,    31,  1,   1 },
        { "Th_StopFail_NotLastNoFail_3",                      "PatCPM_StopNotOnLastVector",  TM_FAIL, false,     29,    22,    47,  1,   0 },
        { "Th_StopFail_NotLastFail_3",                        "PatCPM_StopNotOnLastVector",  TM_FAIL, false,     33,    30,    58,  1,   1 },
        { "Th_StopFail_LastNoFail_3",                         "PatCPM_StopIsOnLastVector",   TM_FAIL, false,     41,    40,    62,  1,   0 },
        { "Th_StopFail_LastFail_3",                           "PatCPM_StopIsOnLastVector",   TM_FAIL, false,     46,    49,    73,  1,   1 },

        { "PatCPM_StopNotOnLastVector.ST_STOP_IDLE_NO_FAIL",  "PatCPM_StopNotOnLastVector",  TM_PASS, false,     43,    10,    29,  1,   0 },
        { "PatCPM_StopNotOnLastVector.ST_STOP_IDLE_HAS_FAIL", "PatCPM_StopNotOnLastVector",  TM_FAIL, false,     43,    14,    36,  1,   1 },
        { "Th_StopIdle_LastNoFail_1",                         "PatCPM_StopIsOnLastVector",   TM_PASS, false,    263,    23,    41,  1,   0 },
        { "Th_StopIdle_LastFail_1",                           "PatCPM_StopIsOnLastVector",   TM_FAIL, false,    263,    31,    51,  1,   1 },
        { "Th_StopIdle_NotLastNoFail_2",                      "PatCPM_StopIsOnLastVector",   TM_PASS, false,    263,    23,    41,  1,   0 },
        { "Th_StopIdle_NotLastFail_2",                        "PatCPM_StopIsOnLastVector",   TM_FAIL, false,    263,    31,    51,  1,   1 },
        { "Th_StopIdle_NotLastNoFail_3",                      "PatCPM_StopNotOnLastVector",  TM_PASS, false,     37,    38,    69,  1,   0 },
        { "Th_StopIdle_NotLastFail_3",                        "PatCPM_StopNotOnLastVector",  TM_FAIL, false,     41,    46,    80,  1,   1 },
        { "Th_StopIdle_LastNoFail_3",                         "PatCPM_StopIsOnLastVector",   TM_PASS, false,     51,    58,    84,  1,   0 },
        { "Th_StopIdle_LastFail_3",                           "PatCPM_StopIsOnLastVector",   TM_FAIL, false,     56,    67,    95,  1,   1 },

        { "Th_StopKA_NotLastNoFail_1",                        "PatCPM_WithKA",               TM_PASS, false,    258,   313,   334,  1,   0 },
        { "Th_StopKA_NotLastFail_1",                          "PatCPM_WithKA",               TM_FAIL, false,    258,   373,   397,  1,   1 },
        { "Th_StopKA_LastNoFail_1",                           "PatCPM_StopKANoFail",         TM_PASS, false,    263,     7,    20,  1,   0 },
        { "Th_StopKA_LastFail_1",                             "PatCPM_StopKAHasFail",        TM_FAIL, false,    263,     7,    20,  1,   1 },
        { "Th_StopKA_NotLastNoFail_3",                        "PatCPM_WithKA",               TM_PASS, false,     46,   438,   464,  1,   0 },

        { "Th_StopKA_NotLastNoFail_1",                        "PatCPM_WithKA",               TM_PASS, true,     330,   313,   334,  1,   0 },
        { "Th_StopKA_NotLastFail_1",                          "PatCPM_WithKA",               TM_FAIL, true,     330,   373,   397,  1,   1 },
        { "Th_StopKA_LastNoFail_1",                           "PatCPM_StopKANoFail",         TM_PASS, true,     335,     7,    20,  1,   0 },
        { "Th_StopKA_LastFail_1",                             "PatCPM_StopKAHasFail",        TM_FAIL, true,     335,     7,    20,  1,   1 },
        { "Th_StopKA_NotLastNoFail_3",                        "PatCPM_WithKA",               TM_PASS, true,     118,   438,   464,  1,   0 },
    };
    int test = 1, ii;    
    int npins_multi = 0;
    for (ii = 0; ii < 4; ii++)
        if (DBInstalled & (1 << ii))
            npins_multi++;
    for(auto itr(stopInfoStructs.begin()), etr(stopInfoStructs.end()); itr != etr; ++itr) {
        XS_StopInfoStruct stopInfoStruct(*itr);
        StringS burst(stopInfoStruct.Burst);

        StringS expSourceFile(stopInfoStruct.expSourceFile);
        TMResultS expResult(stopInfoStruct.expResult);
        int expCycCnt(stopInfoStruct.expCycCnt);
        int expVecOffset(stopInfoStruct.expVecOffset);
        int expSourceLine(stopInfoStruct.expSourceLine);
        int expNumRecords(stopInfoStruct.expNumRecords);
        int expFailingPinsCount(stopInfoStruct.expFailingPinsCount);
        bool connectedToTester = evc_RunTime::ConnectedToTester();

        cout << "--------------------------------------------------------------"   << endl;
        cout << "Test_21:" << test++ << ":  Execute " << burst << endl;
        cout << "--------------------------------------------------------------"   << endl;

        if (stopInfoStruct.enaKA)
            DIGITAL.SetActiveKeepAlivePattern(Patt_KAPUp);
        else
            DIGITAL.ClearActiveKeepAlivePattern();
        resultM = DIGITAL.TestPattern(burst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog, expResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                        resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        validateBurstResult(resultM, expResult, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(pins, expCycCnt, m_details, testResults_, false);

            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            DumpPatternPinInfo(patternPinInfo);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

                CHECK(patternPinInfo.NumRecords[*siteItr] == expNumRecords);
                if (patternPinInfo.NumRecords[*siteItr] != expNumRecords) { 
                    cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << expNumRecords << endl;
                }
                else {
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == (expFailingPinsCount * npins_multi));
                    if (patternPinInfo.FailingPinsCount[*siteItr][0] != (expFailingPinsCount * npins_multi)) {
                        cout << "patternPinInfo.FailingPinsCount[" << *siteItr << "][0] = " << patternPinInfo.FailingPinsCount[*siteItr][0];
                        cout << ".  Expected = " << expFailingPinsCount * npins_multi << endl;
                    }
                    else {
                        bool expect = expFailingPinsCount ? false : true;
                        if (DBInstalled & FX1Mask)
                            CHECK(patternPinInfo.PinStatus[*siteItr][0][8] == expect);
                        if (DBInstalled & FX2Mask)
                            CHECK(patternPinInfo.PinStatus[*siteItr][0][24] == expect);
                        if (DBInstalled & FXHVMask)
                            CHECK(patternPinInfo.PinStatus[*siteItr][0][72] == expect);
                        if (DBInstalled & FXHSMask)
                            CHECK(patternPinInfo.PinStatus[*siteItr][0][88] == expect);
                    }
                }
            }

            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
            DumpPatternInfo(patternInfo);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == expResult);
                if(patternInfo.Result[*siteItr] != expResult) {
                    cout << "patternInfo.Result[" << *siteItr << "] = " << patternInfo.Result[*siteItr];
                    cout << ".  Expected = " << expResult << "." << endl;
                }

                CHECK(patternInfo.VecOffset[*siteItr] == expVecOffset);
                if(patternInfo.VecOffset[*siteItr] != expVecOffset) {
                    cout << "patternInfo.VecOffset[" << *siteItr << "] = " << patternInfo.VecOffset[*siteItr];
                    cout << ".  Expected = " << expVecOffset << "." << endl;
                }

                CHECK(patternInfo.SourceFile[*siteItr] == expSourceFile);
                if (patternInfo.SourceFile[*siteItr] != expSourceFile) { 
                    cout << "patternInfo.SourceFile[" << *siteItr << "] = " << patternInfo.SourceFile[*siteItr];
                    cout << ".  Expected = " << expSourceFile << endl;
                }

                CHECK(patternInfo.SourceLine[*siteItr] == expSourceLine);
                if(patternInfo.SourceLine[*siteItr] != expSourceLine) {
                    cout << "patternInfo.SourceLine[" << *siteItr << "] = " << patternInfo.SourceLine[*siteItr];
                    cout << ".  Expected = " << expSourceLine << "." << endl;
                }
            }

            if (RunTime.BreakpointActive("AfterBurstStopInfo"))
                RunTime.Breakpoint("AfterBurstStopInfo", burst);
        }
    }
    DIGITAL.AbortPattern();
    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    cout << endl << "End of XS Stop Info tests" << endl << endl;
}


TEST(XSTestStopInfo_x2)
{
    if (((hut_debug_code & (ENABLE_STOP_TEST_X2 | ENABLE_FAIL_TESTS)) != (ENABLE_STOP_TEST_X2 | ENABLE_FAIL_TESTS)) || !DBDone) {
        cout << endl << "Skipping XSTestStopInfo_x2 tests" << endl;
        return;
    }
    cout << endl << "Start of XS Stop Info tests in evX2 Mode" << endl << endl;

    UnitTestSetupObjects setupObjects("BurstControlTest_X2", "DCMask", "ACMask", "FmtLevels", "PatSetup_X2");
    CHECK(setupObjects.Valid());

    // connect
    PinML pins("TPins");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(1);
    const int maxFails = 10;
    const bool enableDlog = true;

    TMResultM resultM;
    DigitalPatternStatusM status;

    // Burst name format: Th_<TestedMicroInstr>_<1=MicroInstrOnLastVector><1=HasFail>_<NumPatsInBurst>

    std::vector<XS_StopInfoStruct> stopInfoStructs = {
        //                                                                                                            cyc    vec    src num fail
        // Burst                                                 Pat                              Res       enaKA     cnt    off   line rec  cnt
        // ----------------------------------------------------  -------------------------------  -------   -----  ------  -----   ---- --- ----
        { "Th_StopFail_NotLastNoFail_1x2",                       "PatCPM_StopNotOnLastVectorx2",  TM_FAIL,  false,      6,     2,    19,  1,   0 },
        { "Th_StopFail_NotLastFail_1x2",                         "PatCPM_StopNotOnLastVectorx2",  TM_FAIL,  false,      6,     6,    26,  1,   1 },
        { "PatCPM_StopIsOnLastVectorx2.ST_STOP_FAIL_NO_FAIL",    "PatCPM_StopIsOnLastVectorx2",   TM_FAIL,  false,    526,     7,    24,  1,   0 },
        { "PatCPM_StopIsOnLastVectorx2.ST_STOP_FAIL_HAS_FAIL",   "PatCPM_StopIsOnLastVectorx2",   TM_FAIL,  false,    526,    15,    35,  1,   1 },
        { "Th_StopFail_NotLastNoFail_2x2",                       "PatCPM_StopIsOnLastVectorx2",   TM_FAIL,  false,    526,     7,    24,  1,   0 },
        { "Th_StopFail_NotLastFail_2x2",                         "PatCPM_StopIsOnLastVectorx2",   TM_FAIL,  false,    526,    15,    35,  1,   1 },

        { "PatCPM_StopNotOnLastVectorx2.ST_STOP_IDLE_NO_FAIL",   "PatCPM_StopNotOnLastVectorx2",  TM_PASS,  false,      6,    10,    33,  1,   0 },
        { "PatCPM_StopNotOnLastVectorx2.ST_STOP_IDLE_HAS_FAIL",  "PatCPM_StopNotOnLastVectorx2",  TM_FAIL,  false,      6,    14,    40,  1,   1 },
        { "Th_StopIdle_LastNoFail_1x2",                          "PatCPM_StopIsOnLastVectorx2",   TM_PASS,  false,    526,    23,    46,  1,   0 },
        { "Th_StopIdle_LastFail_1x2",                            "PatCPM_StopIsOnLastVectorx2",   TM_FAIL,  false,    526,    31,    57,  1,   1 },
        { "Th_StopIdle_NotLastNoFail_2x2",                       "PatCPM_StopIsOnLastVectorx2",   TM_PASS,  false,    526,    23,    46,  1,   0 },
        { "Th_StopIdle_NotLastFail_2x2",                         "PatCPM_StopIsOnLastVectorx2",   TM_FAIL,  false,    526,    31,    57,  1,   1 },

        { "Th_StopKA_NotLastNoFail_1x2",                         "PatCPM_WithKAx2",               TM_PASS,  false,     12,    28,    50,  1,   0 },
        { "Th_StopKA_NotLastFail_1x2",                           "PatCPM_WithKAx2",               TM_FAIL,  false,     12,    32,    56,  1,   1 },
        { "Th_StopKA_LastNoFail_1x2",                            "PatCPM_StopKANoFailx2",         TM_PASS,  false,    526,     7,    23,  1,   0 },
        { "Th_StopKA_LastFail_1x2",                              "PatCPM_StopKAHasFailx2",        TM_FAIL,  false,    526,     7,    23,  1,   1 },

        { "Th_StopKA_NotLastNoFail_1x2",                         "PatCPM_WithKAx2",               TM_PASS,  true,     172,    28,    50,  1,   0 },
        { "Th_StopKA_NotLastFail_1x2",                           "PatCPM_WithKAx2",               TM_FAIL,  true,     172,    32,    56,  1,   1 },
        { "Th_StopKA_LastNoFail_1x2",                            "PatCPM_StopKANoFailx2",         TM_PASS,  true,     686,     7,    23,  1,   0 },
        { "Th_StopKA_LastFail_1x2",                              "PatCPM_StopKAHasFailx2",        TM_FAIL,  true,     686,     7,    23,  1,   1 },
    };
    int test = 1, ii;    
    int npins_multi = 0;
    for (ii = 0; ii < 4; ii++)
        if (DBInstalled & (1 << ii))
            npins_multi++;
    for(auto itr(stopInfoStructs.begin()), etr(stopInfoStructs.end()); itr != etr; ++itr) {
        XS_StopInfoStruct stopInfoStruct(*itr);
        StringS burst(stopInfoStruct.Burst);

        StringS expSourceFile(stopInfoStruct.expSourceFile);
        TMResultS expResult(stopInfoStruct.expResult);
        int expCycCnt(stopInfoStruct.expCycCnt);
        int expVecOffset(stopInfoStruct.expVecOffset);
        int expSourceLine(stopInfoStruct.expSourceLine);
        int expNumRecords(stopInfoStruct.expNumRecords);
        int expFailingPinsCount(stopInfoStruct.expFailingPinsCount);
        bool connectedToTester = evc_RunTime::ConnectedToTester();

        cout << "--------------------------------------------------------------"   << endl;
        cout << "Test_22:" << test++ << ":  Execute " << burst << endl;
        cout << "--------------------------------------------------------------"   << endl;

        if (stopInfoStruct.enaKA)
            DIGITAL.SetActiveKeepAlivePattern(Patt_KAPUpx2);
        else
            DIGITAL.ClearActiveKeepAlivePattern();
        resultM = DIGITAL.TestPattern(burst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog, expResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                        resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        validateBurstResult(resultM, expResult, m_details, testResults_);
        if (connectedToTester) {
            validateCycleCount(pins, expCycCnt, m_details, testResults_, true);
            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            DumpPatternPinInfo(patternPinInfo);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

                CHECK(patternPinInfo.NumRecords[*siteItr] == expNumRecords);
                if (patternPinInfo.NumRecords[*siteItr] != expNumRecords) { 
                    cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << expNumRecords << endl;
                }
                else {
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == (expFailingPinsCount * npins_multi));
                    if (patternPinInfo.FailingPinsCount[*siteItr][0] != (expFailingPinsCount * npins_multi)) {
                        cout << "patternPinInfo.FailingPinsCount[" << *siteItr << "][0] = " << patternPinInfo.FailingPinsCount[*siteItr][0];
                        cout << ".  Expected = " << expFailingPinsCount * npins_multi << endl;
                    }
                    else {
                        bool expect = expFailingPinsCount ? false : true;
                        if (DBInstalled & FX1Mask)
                            CHECK(patternPinInfo.PinStatus[*siteItr][0][8] == expect);
                        if (DBInstalled & FX2Mask)
                            CHECK(patternPinInfo.PinStatus[*siteItr][0][24] == expect);
                        if (DBInstalled & FXHVMask)
                            CHECK(patternPinInfo.PinStatus[*siteItr][0][72] == expect);
                        if (DBInstalled & FXHSMask)
                            CHECK(patternPinInfo.PinStatus[*siteItr][0][88] == expect);
                    }
                }
            }

            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
            DumpPatternInfo(patternInfo);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == expResult);
                if(patternInfo.Result[*siteItr] != expResult) {
                    cout << "patternInfo.Result[" << *siteItr << "] = " << patternInfo.Result[*siteItr];
                    cout << ".  Expected = " << expResult << "." << endl;
                }

                CHECK(patternInfo.VecOffset[*siteItr] == expVecOffset);
                if(patternInfo.VecOffset[*siteItr] != expVecOffset) {
                    cout << "patternInfo.VecOffset[" << *siteItr << "] = " << patternInfo.VecOffset[*siteItr];
                    cout << ".  Expected = " << expVecOffset << "." << endl;
                }

                CHECK(patternInfo.SourceFile[*siteItr] == expSourceFile);
                if (patternInfo.SourceFile[*siteItr] != expSourceFile) { 
                    cout << "patternInfo.SourceFile[" << *siteItr << "] = " << patternInfo.SourceFile[*siteItr];
                    cout << ".  Expected = " << expSourceFile << endl;
                }

                CHECK(patternInfo.SourceLine[*siteItr] == expSourceLine);
                if(patternInfo.SourceLine[*siteItr] != expSourceLine) {
                    cout << "patternInfo.SourceLine[" << *siteItr << "] = " << patternInfo.SourceLine[*siteItr];
                    cout << ".  Expected = " << expSourceLine << "." << endl;
                }
            }

            if (RunTime.BreakpointActive("AfterBurstStopInfo"))
                RunTime.Breakpoint("AfterBurstStopInfo", burst);
        }
    }
    DIGITAL.AbortPattern();
    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    cout << endl << "End of XS Stop Info tests in evX2 mode" << endl << endl;
}



void ModifyCompareMask(int row, EVO_PatSetup* patSetup, bool maskStrobes)

{
    EVM_PinModesRow* pinModeRow = patSetup->GetPinModesRow (row);
    if (pinModeRow != NULL) {
        if (maskStrobes)
            pinModeRow->SetCompare("Cmp:Mask");
        else
            pinModeRow->SetCompare("Cmp:Pattern");
    }
}

TEST(XSIncPinModeCompareChange)
{
    if (((hut_debug_code & ENABLE_BURST_CONTROL_X1) == 0)  || !DBDone ) {
        cout << endl << "Skipping XSIncPinModeCompareChange tests" << endl;
        return;
    }

    PinML TPins("TPins");
    DIGITAL.Connect(TPins, DIGITAL_DCL_TO_DUT);
    UnitTestSetupObjects setupObjects("BurstControlTest_X1", "DCMask", "ACMask", "FmtLevels", "PatSetup_X1");
    CHECK(setupObjects.Valid());
    {
        UTL::PatternSetup setup1("PatSetup_X1");
        int patsetup_id = setup1.GetIdentifier();
        bool connectedToTester = evc_RunTime::ConnectedToTester();

        if (connectedToTester)
            cout << "- Start of XSIncPinModeCompareChange - " << endl;
        else
            cout << "- Start of XSIncPinModeCompareChange - NO burst length validation if in simulation mode " << endl;

        DigitalPatternStatusM status;
        TMResultM ResultsM;

        EVO_PatSetup* symb = (EVO_PatSetup*)TR_FindSymbol("PatSetup_X1");
        

         cout << "------------------------------------------------------------------" << endl;
         cout << "Test_23:1 Running TestPattern() with failing burst one DPM pattern" << endl;        
         cout << "------------------------------------------------------------------" << endl;
         ResultsM = DIGITAL.TestPattern(Burst_dpm_fail, false, TM_FAIL);
         RunTime.Breakpoint("After_Test_DPM_fail", StringS("TestPattern - DPM fail\n"));

         validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_fail_cycles, m_details, testResults_);

         // Modify PinMode to set Compare to Mask instead of Pattern, Pattern should now pass
         cout << "Mask the strobes to cause PASS" << std::endl;
 
         bool MaskStrobes = true;
         ModifyCompareMask(4, symb, MaskStrobes);
         ModifyCompareMask(5, symb, MaskStrobes);
         ModifyCompareMask(6, symb, MaskStrobes);
         ModifyCompareMask(7, symb, MaskStrobes);
 

         ResultsM = DIGITAL.TestPattern(Burst_dpm_fail, false, TM_PASS);
         RunTime.Breakpoint("After_Test_DPM_pinMode Pass", StringS("TestPattern - DPM pass\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_fail_cycles, m_details, testResults_);


         cout << "Enable the strobes to cause FAIL" << std::endl;

         // Modify PinMode to set Compare Pattern, Pattern should now fail
         MaskStrobes = false;
         ModifyCompareMask(4, symb, MaskStrobes);
         ModifyCompareMask(5, symb, MaskStrobes);
         ModifyCompareMask(6, symb, MaskStrobes);
         ModifyCompareMask(7, symb, MaskStrobes);

         ResultsM = DIGITAL.TestPattern(Burst_dpm_fail, false, TM_FAIL);
         RunTime.Breakpoint("After_Test_DPM_fail", StringS("TestPattern - DPM fail\n"));


         validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_fail_cycles, m_details, testResults_);


         // Modify PinMode to set Compare to Mask instead of Pattern, Pattern should now pass

         cout << "Mask the strobes to cause PASS" << std::endl;
         MaskStrobes = true;
         ModifyCompareMask(4, symb, MaskStrobes);
         ModifyCompareMask(5, symb, MaskStrobes);
         ModifyCompareMask(6, symb, MaskStrobes);
         ModifyCompareMask(7, symb, MaskStrobes);

         ResultsM = DIGITAL.TestPattern(Burst_dpm_fail, false, TM_PASS);
         RunTime.Breakpoint("After_Test_DPM_pinMode Pass", StringS("TestPattern - DPM pass\n"));

         validateBurstResult(ResultsM, TM_PASS, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_fail_cycles, m_details, testResults_);


         // Modify PinMode to set Compare Pattern, Pattern should now fail
         cout << "Enable the strobes to cause FAIL" << std::endl;
         MaskStrobes = false;
         ModifyCompareMask(4, symb, MaskStrobes);
         ModifyCompareMask(5, symb, MaskStrobes);
         ModifyCompareMask(6, symb, MaskStrobes);
         ModifyCompareMask(7, symb, MaskStrobes);

         ResultsM = DIGITAL.TestPattern(Burst_dpm_fail, false, TM_FAIL);
         RunTime.Breakpoint("After_Test_DPM_fail", StringS("TestPattern - DPM fail\n"));


         validateBurstResult(ResultsM, TM_FAIL, m_details, testResults_);
         if (connectedToTester)
             validateCycleCount(TPins, Burst_dpm_fail_cycles, m_details, testResults_);


         cout << "------------------------------------------------------------------" << endl;
    }
    DIGITAL.Disconnect(TPins, DIGITAL_DCL_TO_DUT);
    cout << "- End of XSBurstControl evX1 Tests -" << endl;
}





