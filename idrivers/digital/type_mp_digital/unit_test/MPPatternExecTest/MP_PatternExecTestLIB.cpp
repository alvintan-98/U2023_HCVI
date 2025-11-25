////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013e
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Bob Turner
// Module:      MP_PatternExecTestLIB.cpp
//
// Description:
//      EUT for testing Tornado PatternExec operation.
//
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include <unit_test/LtxUtso.h>

#include "burst_support/MP_PatternExec.h"
#include "burst_support/MP_PatHwAccess.h"

#include "MP1Globals.h"
#include "PHX_MP1.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"

#define TEST_BURST                   1
#define TEST_API                     1
#define TEST_FAIL_LOG                1
#define TEST_MISC_HARDWARE_ACCESS    1
#define TEST_NEGATIVE                1

using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;

// *****************************************************************************

static unsigned int hut_debug_code = 0;
// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; MP_PatternExecLIB.ut)
// BIT_0  = 0x00000001 - To enable the BreakPoint after the test in ...
// BIT_8  = 0x00000100 - To enable the BreakPoint after the test in ...
// BIT_16 = 0x00010000 - To enable the BreakPoint after the test in ...
// BIT_24 = 0x01000000 - To enable the BreakPoint after the test in ...

// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
} // htoi ()

// ---------------------------------------------------------------------------

// This should be the 1st TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << std::hex << hut_debug_code << std::dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
} // TEST (SetGlobalDebugEnvironment)

bool IsBreakpointSet(const char* BPName, unsigned int hut_debug)
{
    bool brk = FALSE;
    if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName))) brk = TRUE;
    return (brk);
}

void Breakpoint(const char* BPName)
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

int hwType = -1;
int getHwType()
{
    if (hwType < 0)
        hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_MP1);
    return hwType;
}

struct ExpRegVals {
    unsigned int                expSegOrderPtr;
    unsigned int                expSegOrderLen;

    unsigned int                expRepDecRate;
    unsigned int                expJtcKapSegLen;

    unsigned int                expIgnoreCnt;
    unsigned int                expStopCnt;
    unsigned int                expTrigCnt;
    unsigned int                expTrigFlgEn;

    unsigned int                expCaptStartAddr;
    unsigned int                expCaptTrigCnt;
    unsigned int                expCaptMaxCnt;
    unsigned int                expCaptArmAddr;

    unsigned int                expKapPtr;

    unsigned int                expVgenCsr;
    unsigned int                expFccCsr;
    unsigned int                expCgenCsr;
    unsigned int                expInFiltCsr;
    unsigned int                expClcCsr;
    unsigned int                expClcPtr;
    unsigned int                expCscCsr;

    std::vector<unsigned int>   expSegOrderTable;
    std::vector<unsigned int>   expGotoPtrs;
};

const unsigned int parFlg = 0x01000000;
const unsigned int scanFlg = 0x05000000;
const unsigned int endFlg = 0x0e000000;
const unsigned int onSR   = 0x00c00000;
const unsigned int nopSR  = 0x00000000;
const unsigned int offIF  = 0x00200000;
const unsigned int nopIF  = 0x00000000;
const unsigned int offDC  = 0x00080000;
const unsigned int nopDC  = 0x00000000;
const unsigned int onFC   = 0x00030000;
const unsigned int nopFC  = 0x00000000;
const unsigned int jtoVal = 0x00000000;
const unsigned int rptVal = 0x00000100;

const int expCgenFailLen = 0x40000; // See SPR155425 0x1fffffff;

void checkRegs(const struct ExpRegVals& expVals, const char *burstName)
{
    IMPORT_UT_CONTEXT();

    UTL::PatternSetup patternSetup = RunTime.GetActivePatternSetup();
    PinML pins = patternSetup.GetPatternPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter(utl_HWAttr(getHwType()));
    const LTXC::Core::Resource mpRsrcs(iPins.GetFilteredTesterBusResource());

    Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);

        //
        // check parallel segment order table pointer/length and values
        //
        unsigned int segOrderPtr = reg.read(SEG_ORDER_PTR);
        CHECK_EQUAL (expVals.expSegOrderPtr, segOrderPtr);
        if (segOrderPtr != expVals.expSegOrderPtr)
            printf("SEG_ORDER_PTR wrong for burst \"%s\". Expected: 0x%x, Actual: 0x%x (%u)\n", 
                   burstName, expVals.expSegOrderPtr,
                   segOrderPtr, segOrderPtr);

        unsigned int segOrderLen = reg.read(SEG_ORDER_LEN);
        CHECK_EQUAL (expVals.expSegOrderLen, segOrderLen);
        if (segOrderLen != expVals.expSegOrderLen)
            printf("SEG_ORDER_LEN wrong for burst \"%s\". Expected: 0x%x, Actual: 0x%x (%u)\n", 
                   burstName, expVals.expSegOrderLen,
                   segOrderLen, segOrderLen);

        int segOrderSize = expVals.expSegOrderTable.size();
        reg.write(TXR_DIR_ADR, segOrderPtr);
        int segWrd = 0;
        for (int i = 0; i < segOrderSize/4; i++) {
            unsigned int word0 = reg.read(TXR_DIR_DAT);
            unsigned int word1 = reg.read(TXR_DIR_DAT);
            unsigned int word2 = reg.read(TXR_DIR_DAT);
            unsigned int word3 = reg.read(TXR_DIR_DAT);
            CHECK_EQUAL(expVals.expSegOrderTable[segWrd], word0);
            CHECK_EQUAL(expVals.expSegOrderTable[segWrd+1], word1);
            CHECK_EQUAL(expVals.expSegOrderTable[segWrd+2], word2);
            CHECK_EQUAL(expVals.expSegOrderTable[segWrd+3], word3);
            if (word0 != expVals.expSegOrderTable[segWrd+0] || word1 != expVals.expSegOrderTable[segWrd+1]
            ||  word2 != expVals.expSegOrderTable[segWrd+2] || word3 != expVals.expSegOrderTable[segWrd+3]) {
                printf("Parallel Segment %d wrong for burst \"%s\". Expect: 0x%x, 0x%x, 0x%x, 0x%x, Actual: 0x%x, 0x%x, 0x%x, 0x%x\n",
                    i, burstName, expVals.expSegOrderTable[segWrd+0], expVals.expSegOrderTable[segWrd+1],
                    expVals.expSegOrderTable[segWrd+2], expVals.expSegOrderTable[segWrd+3],
                    word0, word1, word2, word3);
            }
            segWrd += 4;
        }

        //
        // check assorted register values
        //
        unsigned int repDecRate = reg.read(REPDEC_RATE);
        CHECK_EQUAL (expVals.expRepDecRate, repDecRate);
        if (repDecRate != expVals.expRepDecRate)
            printf("REPDEC_RATE wrong for burst \"%s\". Expected: 0x%x, Actual: 0x%x\n", burstName, expVals.expRepDecRate, repDecRate);

        unsigned int jtcKapSegLen = reg.read(JTC_KAP_SEG_LEN);
        CHECK_EQUAL (expVals.expJtcKapSegLen, jtcKapSegLen);
        if (jtcKapSegLen != expVals.expJtcKapSegLen)
            printf("JTC_KAP_SEG_LEN wrong for burst \"%s\". Expected: 0x%x, Actual: 0x%x\n", burstName, expVals.expJtcKapSegLen, jtcKapSegLen);

        //
        // check jump cache pointer values
        //
        int gotoSize = expVals.expGotoPtrs.size();
        if (gotoSize > 12) gotoSize = 12;
        for (int i = 4; i < gotoSize + 4; i++) {
            unsigned int expGotoPtr = expVals.expGotoPtrs[i - 4];
            reg.write(SEQ_GOTO_PTR_P, i);
            unsigned int gotoPtr = reg.read(SEQ_GOTO_PTR);
            CHECK_EQUAL (expGotoPtr, gotoPtr);
            if (gotoPtr != expGotoPtr)
                printf("SEQ_GOTO_PTR %d wrong for burst \"%s\". Expected: 0x%x Actual: 0x%x (%u)\n", i, burstName, expGotoPtr, gotoPtr, gotoPtr);
        }
        if (expVals.expKapPtr != -1) {
            reg.write(SEQ_GOTO_PTR_P, 16);
            unsigned int kapPtr = reg.read(SEQ_GOTO_PTR);
            CHECK_EQUAL(expVals.expKapPtr, kapPtr);
            if (kapPtr != expVals.expKapPtr) {
                printf("SEQ_GOTO_PTR 16 wrong for burst \"%s\". Expected: 0x%x Actual: 0x%x (%u)\n", burstName, expVals.expKapPtr, kapPtr, kapPtr);
            }
        }

        //
        // check ignore/stop/trig counter values
        //
        unsigned int ignoreCnt = reg.read(FCC_IFC);
        CHECK_EQUAL (expVals.expIgnoreCnt, ignoreCnt);
        if (ignoreCnt != expVals.expIgnoreCnt)
            printf("FCC_IFC wrong for burst \"%s\". Expected: %u, Actual: %u\n", burstName, expVals.expIgnoreCnt, ignoreCnt);

        unsigned int stopCnt = reg.read(FCC_SOC);
        CHECK_EQUAL (expVals.expStopCnt, stopCnt);
        if (stopCnt != expVals.expStopCnt)
            printf("FCC_SOC wrong for burst \"%s\". Expected: %u, Actual: %u\n", burstName, expVals.expStopCnt, stopCnt);

        unsigned int trigCnt = reg.read(FCC_TRC);
        CHECK_EQUAL (expVals.expTrigCnt, trigCnt);
        if (trigCnt != expVals.expTrigCnt)
            printf("FCC_TRC wrong for burst \"%s\". Expected: %u, Actual: %u\n", burstName, expVals.expTrigCnt, trigCnt);

        unsigned int trigFlgEn = reg.read(TRIG_FLG_EN);
        CHECK_EQUAL (expVals.expTrigFlgEn, trigFlgEn);
        if (trigFlgEn != expVals.expTrigFlgEn)
            printf("TRIG_FLG_EN wrong for burst \"%s\". Expected: 0x%x, Actual: 0x%x\n", burstName, expVals.expTrigFlgEn, trigFlgEn);

        //
        // check fail capture setup values
        //
        unsigned int captStartAddr = reg.read(CSC_FAIL_PTR);
        CHECK_EQUAL (expVals.expCaptStartAddr, captStartAddr);
        if (captStartAddr != expVals.expCaptStartAddr)
            printf("CSC_FAIL_PTR wrong for burst \"%s\". Expected: 0x%x, Actual: 0x%x (%u)\n", burstName, expVals.expCaptStartAddr,
                captStartAddr, captStartAddr);

        unsigned int captTrigCnt = reg.read(CGEN_TRIG_CNT);
        CHECK_EQUAL (expVals.expCaptTrigCnt, captTrigCnt);
        if (captTrigCnt != expVals.expCaptTrigCnt)
            printf("CGEN_TRIG_CNT wrong for burst \"%s\". Expected: %u, Actual: %u\n", burstName, expVals.expCaptTrigCnt, captTrigCnt);

        unsigned int captMaxCnt = reg.read(CGEN_FAIL_LEN);
        CHECK_EQUAL (expVals.expCaptMaxCnt, captMaxCnt);
        if (captMaxCnt != expVals.expCaptMaxCnt)
            printf("CGEN_FAIL_LEN wrong for burst \"%s\". Expected: %u, Actual: %u\n", burstName, expVals.expCaptMaxCnt, captMaxCnt);

        unsigned int captArmAddr = reg.read(CGEN_ARM_ADR);
        CHECK_EQUAL (expVals.expCaptArmAddr, captArmAddr);
        if (captArmAddr != expVals.expCaptArmAddr)
            printf("CGEN_ARM_ADR wrong for burst \"%s\". Expected: 0x%x, Actual: 0x%x (%u)\n", burstName, expVals.expCaptArmAddr,
                captArmAddr, captArmAddr);

        //
        // check CSR register setttings
        //
        unsigned int vgenCsr = reg.read(VGEN_CSR);
        CHECK_EQUAL (expVals.expVgenCsr, vgenCsr);
        if (vgenCsr != expVals.expVgenCsr)
            printf("VGEN_CSR wrong for burst \"%s\". Expected: 0x%x, Actual: 0x%x\n", burstName, expVals.expVgenCsr, vgenCsr);

        unsigned int fccCsr = reg.read(FCC_CSR);
        CHECK_EQUAL (expVals.expFccCsr, fccCsr);
        if (fccCsr != expVals.expFccCsr)
            printf("FCC_CSR wrong for burst \"%s\". Expected: 0x%x, Actual: 0x%x\n", burstName, expVals.expFccCsr, fccCsr);

        unsigned int cgenCsr = reg.read(CGEN_CSR);
        CHECK_EQUAL (expVals.expCgenCsr, cgenCsr);
        if (cgenCsr != expVals.expCgenCsr)
            printf("CGEN_CSR wrong for burst \"%s\". Expected: 0x%x, Actual: 0x%x\n", burstName, expVals.expCgenCsr, cgenCsr);

        unsigned int inFiltCsr = reg.read(CGEN_INPUT_FILT_CSR);
        CHECK_EQUAL (expVals.expInFiltCsr, inFiltCsr);
        if (inFiltCsr != expVals.expInFiltCsr)
            printf("CGEN_INPUT_FILT_CSR wrong for burst \"%s\". Expected: 0x%x, Actual: 0x%x\n", burstName, expVals.expInFiltCsr, inFiltCsr);

        unsigned int clcCsr = reg.read(CLC_CSR) & ~CLC_CSR_CLCTL_SM;
        CHECK_EQUAL (expVals.expClcCsr, clcCsr);
        if (clcCsr != expVals.expClcCsr)
            printf("CLC_CSR wrong for burst \"%s\". Expected: 0x%x, Actual: 0x%x\n", burstName, expVals.expClcCsr, clcCsr);

        unsigned int clcPtr = reg.read(CLC_PTR);
        CHECK_EQUAL (expVals.expClcPtr, clcPtr);
        if (clcPtr != expVals.expClcPtr)
            printf("CLC_PTR wrong for burst \"%s\". Expected: 0x%x, Actual: 0x%x\n", burstName, expVals.expClcPtr, clcPtr);

        unsigned int cscCsr = reg.read(CSC_CSR) & ~CSC_CSR_CSCTL_SM;
        CHECK_EQUAL (expVals.expCscCsr, cscCsr);
        if (cscCsr != expVals.expCscCsr)
            printf("CSC_CSR wrong for burst \"%s\". Expected: 0x%x, Actual: 0x%x\n", burstName, expVals.expCscCsr, cscCsr);
    }
}

void DumpCaptureByPinNames(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (int) *siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
            printf("    Cycle %d, Pins:", cycle);
            int sigCnt = 0;
            for (int pin = 0; pin < nPins; pin++) {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                if (CycleData.Data[*siteItr][word] & bit) {
                    StringS signalName = Pins[pin].GetName();
                    printf(((sigCnt++ % 16) == 0 ? "\n      %s" : ", %s"), (const char *) signalName);
                }
            }
            printf("\n");
        }
    }
}

void DumpCaptureAsTable(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (int) *siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
            printf("    Cycle %-4d: ", cycle);
            for (int pin = 0; pin < nPins; pin++) {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                printf("%d", (CycleData.Data[*siteItr][word] & bit) ? 1 : 0);
            }
            printf("\n");
        }
    }
}

// ***************************************************************************** *************************
#if TEST_BURST
TEST(MP_PatternExecTest)
{
    std::cout << std::endl << std::endl << "Start of MP_PatternExec EUT tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    IntS ignoreCount = 32;
    int maxFails1 = 5;
    int maxFails2 = 10;
    int maxFails3 = 15;

    DIGITAL.SetTimeout(2);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing ExecutePattern(Burst1)" << endl;
            cout << "-------------------------------" << endl;

            // IgnoreCount, StopCount, no StopOnFail, no DataLog/Collect
            struct ExpRegVals regVals = {
                0x39c0,     // expSegOrderPtr
                0x1003,     // expSegOrderLen
            
                1,          // expRepDecRate
                0,          // expJtcKapSegLen
            
                8/8,        // expIgnoreCnt
                16/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                0,          // expCaptMaxCnt
                0,          // expCaptArmAddr

                0,          // expKapPtr
            
                0x8,        // expVgenCsr
                0x22,       // expFccCsr
                0,          // expCgenCsr
                0,          // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(12);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = rptVal /*stopOffset*/;

            regVals.expSegOrderTable[4] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[5] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[6] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[7] = rptVal + 3 /*stopOffset*/;

            regVals.expSegOrderTable[8] = 0x3720 /*startPageAddr*/;
            regVals.expSegOrderTable[9] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[10] = 0x3720 /*stopPageAddr*/;
            regVals.expSegOrderTable[11] = 0xe000104/*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            DIGITAL.ExecutePattern("Burst1");
            checkRegs(regVals, "Burst1");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After ExecutePattern(Burst1)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing ExecutePattern(Burst2)" << endl;
            cout << "-------------------------------" << endl;

            // No IgnoreCount, no StopCount, no StopOnFail, no Datalog/Collect
            struct ExpRegVals regVals = {
                0x3b10,     // expSegOrderPtr
                0x1003,     // expSegOrderLen
            
                1,          // expRepDecRate
                0,          // expJtcKapSegLen
            
                8/8,        // expIgnoreCnt
                16/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                0,          // expCaptMaxCnt
                0,          // expCaptArmAddr

                0,          // expKapPtr
            
                0x8,        // expVgenCsr
                0x0,        // expFccCsr
                0,          // expCgenCsr
                0,          // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(12);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 1 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = rptVal /*stopOffset*/;

            regVals.expSegOrderTable[4] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[5] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 2 /*startOffet*/;
            regVals.expSegOrderTable[6] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[7] = rptVal + 1 /*stopOffset*/;

            regVals.expSegOrderTable[8] = 0x3720 /*startPageAddr*/;
            regVals.expSegOrderTable[9] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[10] = 0x3720 /*stopPageAddr*/;
            regVals.expSegOrderTable[11] = endFlg + rptVal + 3 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            DIGITAL.ExecutePattern("Burst2");
            checkRegs(regVals, "Burst2");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After ExecutePattern(Burst2)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing ExecutePattern(Burst3)" << endl;
            cout << "-------------------------------" << endl;

            // IgnoreCount, StopCount, but no StopOnFail or Datalog/Collect
            struct ExpRegVals regVals = {
                0x3c60,     // expSegOrderPtr
                0x1001,     // expSegOrderLen
            
                1,          // expRepDecRate
                0,          // expJtcKapSegLen
            
                16/8,       // expIgnoreCnt
                24/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                0,          // expCaptMaxCnt
                0,          // expCaptArmAddr

                0,          // expKapPtr
            
                0x8,        // expVgenCsr
                0x22,       // expFccCsr
                0,          // expCgenCsr
                0,          // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(4);
            regVals.expSegOrderTable[0] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = endFlg + rptVal + 3 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            DIGITAL.ExecutePattern("Burst3");
            checkRegs(regVals, "Burst3");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After ExecutePattern(Burst3)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing ExecutePattern(Pat1)" << endl;
            cout << "-------------------------------" << endl;

            // no IgnoreCount, no StopCount, no StopOnFail, no datalog/collect
            struct ExpRegVals regVals = {
                0x42f0,     // expSegOrderPtr
                0x1001,     // expSegOrderLen
            
                1,          // expRepDecRate
                0,          // expJtcKapSegLen
            
                16/8,       // expIgnoreCnt
                24/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                0,          // expCaptMaxCnt
                0,          // expCaptArmAddr

                0,          // expKapPtr
            
                0x8,        // expVgenCsr
                0x0,        // expFccCsr
                0,          // expCgenCsr
                0,          // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(4);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = endFlg + rptVal /*stopOffset*/;

            DIGITAL.ExecutePattern("Pat1");
            checkRegs(regVals, "Pat1");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After ExecutePattern(Pat1)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing ExecutePattern(Pat2.Pat2_Start)" << endl;
            cout << "-------------------------------" << endl;

            // no IgnoreCount, no StopCount, no StopOnFail or datalog/collect
            struct ExpRegVals regVals = {
                0x4440,     // expSegOrderPtr
                0x1001,     // expSegOrderLen
            
                1,          // expRepDecRate
                0,          // expJtcKapSegLen
            
                16/8,       // expIgnoreCnt
                24/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                0,          // expCaptMaxCnt
                0,          // expCaptArmAddr

                0,          // expKapPtr
            
                0x8,        // expVgenCsr
                0x0,        // expFccCsr
                0,          // expCgenCsr
                0,          // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(4);
            regVals.expSegOrderTable[0] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 2 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = endFlg + rptVal + 3 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            DIGITAL.ExecutePattern("Pat2.Pat2_Start");
            checkRegs(regVals, "Pat2.Pat2_Start");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After ExecutePattern(Pat2.Pat2_Start)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing ExecutePattern(Burst1+KAP)" << endl;
            cout << "-------------------------------" << endl;

            // IgnoreCount, StopCount, but no StopOnFail, and no datalog/collect
            struct ExpRegVals regVals = {
                0x39c0,     // expSegOrderPtr
                0x1003,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                8/8,        // expIgnoreCnt
                16/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                0,          // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x48,       // expVgenCsr
                0x22,       // expFccCsr
                0,          // expCgenCsr
                0,          // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(12);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = rptVal /*stopOffset*/;

            regVals.expSegOrderTable[4] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[5] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[6] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[7] = rptVal + 3 /*stopOffset*/;

            regVals.expSegOrderTable[8] = 0x3720 /*startPageAddr*/;
            regVals.expSegOrderTable[9] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[10] = 0x3720 /*stopPageAddr*/;
            regVals.expSegOrderTable[11] = endFlg + rptVal + 4 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            DIGITAL.SetActiveKeepAlivePattern("KAP");
            DIGITAL.ExecutePattern("Burst1");
            checkRegs(regVals, "Burst1");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After ExecutePattern(Burst1+KAP)\n");
            DIGITAL.ClearActiveKeepAlivePattern();
        }

        {
            cout << "-------------------------------" << endl;
            cout << "  Performing TestPattern(Burst1)" << endl;
            cout << "-------------------------------" << endl;

            // IgnoreCount, StopCount, StopOnFail, no DataLog/Collect
            struct ExpRegVals regVals = {
                0x39c0,     // expSegOrderPtr
                0x1003,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                8/8,        // expIgnoreCnt
                16/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                0,          // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x22,       // expFccCsr
                0,          // expCgenCsr
                0,          // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(12);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = rptVal /*stopOffset*/;

            regVals.expSegOrderTable[4] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[5] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[6] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[7] = rptVal + 3 /*stopOffset*/;

            regVals.expSegOrderTable[8] = 0x3720 /*startPageAddr*/;
            regVals.expSegOrderTable[9] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[10] = 0x3720 /*stopPageAddr*/;
            regVals.expSegOrderTable[11] = endFlg + rptVal + 4 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            TMResultM result = DIGITAL.TestPattern("Burst1", DigitalBurstModes(), false, TM_PASS);
            checkRegs(regVals, "Burst1");
            CHECK_EQUAL(TM_PASS, result);

            // Following TestPattern, ReadPatternStatus are for mp_digital_burst code coverage in EUT
            TMResultM resultM = DIGITAL.TestPattern("Burst1", DigitalBurstModes(), false, UTL_VOID);
            DigitalPatternStatusM status;
            DIGITAL.ReadPatternStatus(status);
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After TestPattern(Burst1)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing TestPattern(Burst2)" << endl;
            cout << "-------------------------------" << endl;

            // No IgnoreCount, no StopCount, no StopOnFail, but with Datalog/Collect
            struct ExpRegVals regVals = {
                0x3b10,     // expSegOrderPtr
                0x1003,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                8/8,        // expIgnoreCnt
                16/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x0,        // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(12);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 1 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = rptVal /*stopOffset*/;

            regVals.expSegOrderTable[4] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[5] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 2 /*startOffet*/;
            regVals.expSegOrderTable[6] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[7] = rptVal + 1 /*stopOffset*/;

            regVals.expSegOrderTable[8] = 0x3720 /*startPageAddr*/;
            regVals.expSegOrderTable[9] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[10] = 0x3720 /*stopPageAddr*/;
            regVals.expSegOrderTable[11] = endFlg + rptVal + 3 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            TMResultM result = DIGITAL.TestPattern("Burst2", DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails1), true, TM_PASS);
            checkRegs(regVals, "Burst2");
            CHECK_EQUAL(TM_PASS, result);
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After TestPattern(Burst2)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing TestPattern(Burst1+IgnoreCount)" << endl;
            cout << "-------------------------------" << endl;

            // IgnoreCount, StopCount, but no StopOnFail or Datalog/Collect
            struct ExpRegVals regVals = {
                0x39c0,     // expSegOrderPtr
                0x1003,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                32/8,       // expIgnoreCnt
                16/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                // the following registers are not changed from previous values if datalogging is not enabled
                0,          // expCaptStartAddr     
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x22,       // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(12);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = rptVal /*stopOffset*/;

            regVals.expSegOrderTable[4] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[5] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[6] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[7] = rptVal + 3 /*stopOffset*/;

            regVals.expSegOrderTable[8] = 0x3720 /*startPageAddr*/;
            regVals.expSegOrderTable[9] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[10] = 0x3720 /*stopPageAddr*/;
            regVals.expSegOrderTable[11] = endFlg + rptVal + 4 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            TMResultM result = DIGITAL.TestPattern("Burst1", DigitalBurstModes(ignoreCount), false, TM_PASS);
            checkRegs(regVals, "Burst1");
            CHECK_EQUAL(TM_PASS, result);
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After TestPattern(Burst1+IgnoreCount)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing TestPattern(Burst3)" << endl;
            cout << "-------------------------------" << endl;

            // IgnoreCount, StopCount, but no StopOnFail, and Datalog/Collect
            struct ExpRegVals regVals = {
                0x3c60,     // expSegOrderPtr
                0x1001,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                16/8,       // expIgnoreCnt
                24/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x22,       // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(4);
            regVals.expSegOrderTable[0] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = endFlg + rptVal + 3 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            TMResultM result =  DIGITAL.TestPattern("Burst3", DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails2), true, TM_PASS);
            checkRegs(regVals, "Burst3");
            CHECK_EQUAL(TM_PASS, result);
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After TestPattern(Burst3)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing TestPattern(Pat1)" << endl;
            cout << "-------------------------------" << endl;

            // no IgnoreCount, no StopCount, no StopOnFail, no datalog/collect
            struct ExpRegVals regVals = {
                0x42f0,     // expSegOrderPtr
                0x1001,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                16/8,       // expIgnoreCnt
                24/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                // the following registers are not changed from previous values if datalogging is not enabled
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x0,        // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(4);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = endFlg + rptVal /*stopOffset*/;

            TMResultM result = DIGITAL.TestPattern("Pat1", false, TM_PASS);
            checkRegs(regVals, "Pat1");
            CHECK_EQUAL(TM_PASS, result);
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After TestPattern(Pat1)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing TestPattern(Pat2.Pat2_Start)" << endl;
            cout << "-------------------------------" << endl;

            // no IgnoreCount, no StopCount, no StopOnFail, but with datalog/collect
            struct ExpRegVals regVals = {
                0x4440,     // expSegOrderPtr
                0x1001,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                16/8,       // expIgnoreCnt
                24/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x0,        // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(4);
            regVals.expSegOrderTable[0] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 2 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = endFlg + rptVal + 3 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            // define simulated capture data for this burst
            std::vector<unsigned int> captData(20);
            captData[0] = 0x1650 | 0x40000000;    // vector address of first cycle
            captData[1] = 1;                    // cycle of first cycle
            captData[2] = 0xaaaaaaaa;           // vector data for pins 0-31 of first cycle
            captData[3] = 0xaaaaaaaa;           // vector data for pins 32-63 of first cycle
            captData[4] = 0xaaaaaaaa;           // vector data for pins 64-72 of first cycle
            captData[5] = 0x1650 | 0x40000000;    // vector address of third cycle
            captData[6] = 3;                    // cycle of third cycle
            captData[7] = 0x55555555;           // vector data for pins 0-31 of third cycle
            captData[8] = 0x55555555;           // vector data for pins 32-63 of third cycle
            captData[9] = 0x55555555;           // vector data for pins 64-72 of third cycle
            captData[10] = 0x1650+21 | 0x40000000;        // vector address of seventeenth cycle
            captData[11] = 17;                  // cycle of seventeenth cycle
            captData[12] = 0x33333333;          // vector data for pins 0-31 of seventeenth cycle
            captData[13] = 0x33333333;          // vector data for pins 32-63 of seventeenth cycle
            captData[14] = 0x33333333;          // vector data for pins 64-72 of seventeenth cycle
            captData[15] = 0x1650+21 | 0x40000000;        // vector address of nineteenth cycle
            captData[16] = 19;                  // cycle of nineteenth cycle
            captData[17] = 0xcccccccc;          // vector data for pins 0-31 of nineteenth cycle
            captData[18] = 0xcccccccc;          // vector data for pins 32-63 of nineteenth cycle
            captData[19] = 0xcccccccc;          // vector data for pins 64-72 of nineteenth cycle
            MP_PatCaptHwAccess().setSimCaptData(&captData);

            TMResultM result = DIGITAL.TestPattern("Pat2.Pat2_Start", DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails3), true, TM_FAIL);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                TM_FAIL, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);
            checkRegs(regVals, "Pat2.Pat2_Start");
	    CHECK_EQUAL(TM_FAIL, result);

            // check that simulated fail data was delivered correctly to the global Datalog Cache
            {
                IntM numDatalogRecs = DIGITAL.GetNumPatternInfoRecs();
                CHECK_EQUAL(IntM(4), numDatalogRecs);
                if (numDatalogRecs != IntM(4)) {
                    printf("Pat2: Expected number of datalog records: %d, Actual: %d\n", 4, (int) numDatalogRecs[SITE_1]);
                }

                DigitalPatternInfoStruct patInfo = DIGITAL.GetPatternInfo();
                CHECK_EQUAL(DIGITAL_COLLECT_PIN_FAILS, patInfo.Mode);
                CHECK_EQUAL(TM_FAIL, patInfo.Result);
                CHECK_EQUAL(4,  patInfo.NumRecords);
                CHECK_EQUAL(1,  patInfo.Count[SITE_1][0]);
                CHECK_EQUAL(3,  patInfo.Count[SITE_1][1]);
                CHECK_EQUAL(17, patInfo.Count[SITE_1][2]);
                CHECK_EQUAL(19, patInfo.Count[SITE_1][3]);
                CHECK_EQUAL(0,  patInfo.VecOffset[SITE_1][0]);
                CHECK_EQUAL(0,  patInfo.VecOffset[SITE_1][1]);
                CHECK_EQUAL(1,  patInfo.VecOffset[SITE_1][2]);
                CHECK_EQUAL(1,  patInfo.VecOffset[SITE_1][3]);
                CHECK_EQUAL("Pat2", patInfo.SourceFile[SITE_1][0]);
                CHECK_EQUAL("Pat2", patInfo.SourceFile[SITE_1][1]);
                CHECK_EQUAL("Pat2", patInfo.SourceFile[SITE_1][2]);
                CHECK_EQUAL("Pat2", patInfo.SourceFile[SITE_1][3]);
                CHECK_EQUAL(15, patInfo.SourceLine[SITE_1][0]);
                CHECK_EQUAL(15, patInfo.SourceLine[SITE_1][1]);
                CHECK_EQUAL(16, patInfo.SourceLine[SITE_1][2]);
                CHECK_EQUAL(16, patInfo.SourceLine[SITE_1][3]);
                CHECK_EQUAL(-1, patInfo.ScanRegister);
                CHECK_EQUAL(-1, patInfo.ScanBit);

                DigitalPatternPinStruct pinInfo = DIGITAL.GetPatternPinInfo();

                // check pinlist order and pin names
                char buf[20];
                int nPins = pinInfo.Pins.GetNumPins();
                for (int i = 0; i < nPins; i++) {
                    sprintf(buf, "Data%d", i);
                    CHECK_EQUAL(buf, pinInfo.Pins[i].GetName());
                }

                // check number of cycle records
                CHECK_EQUAL(4, pinInfo.NumRecords);

                // check failing pin counts and failing vector data
                int nCycles = pinInfo.NumRecords[SITE_1];
                for (int i = 0; i < nCycles; i++)
                    CHECK_EQUAL(8, pinInfo.FailingPinsCount[SITE_1][i]);
                CHECK_EQUAL(".F.F.F.F.F.F.F.F", pinInfo.DatalogChar[SITE_1][0]);
                CHECK_EQUAL("F.F.F.F.F.F.F.F.", pinInfo.DatalogChar[SITE_1][1]);
                CHECK_EQUAL("FF..FF....FF..FF", pinInfo.DatalogChar[SITE_1][2]);
                CHECK_EQUAL("..FF..FFFF..FF..", pinInfo.DatalogChar[SITE_1][3]);
            }

            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After TestPattern(Pat2_256.Pat2_256_Start)\n");
            MP_PatCaptHwAccess().setSimCaptData(NULL);          // clear simulated capture data
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing TestPattern(Burst1+KAP)" << endl;
            cout << "-------------------------------" << endl;

            // IgnoreCount, StopCount, but no StopOnFail, and no datalog/collect
            struct ExpRegVals regVals = {
                0x39c0,     // expSegOrderPtr
                0x1003,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                8/8,        // expIgnoreCnt
                16/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                // the following registers are not changed from previous values if datalogging is not enabled
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x48,       // expVgenCsr
                0x22,       // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(12);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = rptVal /*stopOffset*/;

            regVals.expSegOrderTable[4] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[5] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[6] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[7] = rptVal + 3 /*stopOffset*/;

            regVals.expSegOrderTable[8] = 0x3720 /*startPageAddr*/;
            regVals.expSegOrderTable[9] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[10] = 0x3720 /*stopPageAddr*/;
            regVals.expSegOrderTable[11] = endFlg + rptVal + 4 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            DIGITAL.SetActiveKeepAlivePattern("KAP");
            TMResultM result = DIGITAL.TestPattern("Burst1", false, TM_PASS);
            checkRegs(regVals, "Burst1");
            CHECK_EQUAL(TM_PASS, result);
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After TestPattern(Burst1+KAP)\n");
            DIGITAL.ClearActiveKeepAlivePattern();
        }

        {
            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(Burst1)" << endl;
            cout << "-------------------------------" << endl;

            // IgnoreCount, StopCount, StopOnFail, no DataLog/Collect
            struct ExpRegVals regVals = {
                0x39c0,     // expSegOrderPtr
                0x1003,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                8/8,        // expIgnoreCnt
                16/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                // the following registers are not changed from previous values if datalogging is not enabled
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x22,       // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(12);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = rptVal /*stopOffset*/;

            regVals.expSegOrderTable[4] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[5] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[6] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[7] = rptVal + 3 /*stopOffset*/;

            regVals.expSegOrderTable[8] = 0x3720 /*startPageAddr*/;
            regVals.expSegOrderTable[9] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[10] = 0x3720 /*stopPageAddr*/;
            regVals.expSegOrderTable[11] = endFlg + rptVal + 4 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            DIGITAL.StartPattern("Burst1", DigitalBurstModes(), false);
            DIGITAL.WaitForPattern();
            checkRegs(regVals, "Burst1");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After StartPattern(Burst1)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(Burst2)" << endl;
            cout << "-------------------------------" << endl;

            // No IgnoreCount, no StopCount, no StopOnFail, but with Datalog/Collect
            struct ExpRegVals regVals = {
                0x3b10,     // expSegOrderPtr
                0x1003,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                8/8,        // expIgnoreCnt
                16/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x0,        // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(12);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 1 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = rptVal /*stopOffset*/;

            regVals.expSegOrderTable[4] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[5] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 2 /*startOffet*/;
            regVals.expSegOrderTable[6] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[7] = rptVal + 1 /*stopOffset*/;

            regVals.expSegOrderTable[8] = 0x3720 /*startPageAddr*/;
            regVals.expSegOrderTable[9] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[10] = 0x3720 /*stopPageAddr*/;
            regVals.expSegOrderTable[11] = endFlg + rptVal + 3 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            DIGITAL.StartPattern("Burst2", DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails1), true);
            DIGITAL.WaitForPattern();
            checkRegs(regVals, "Burst2");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After StartPattern(Burst2)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(Burst1+IgnoreCount)" << endl;
            cout << "-------------------------------" << endl;

            // IgnoreCount, StopCount, but no StopOnFail or Datalog/Collect
            struct ExpRegVals regVals = {
                0x39c0,     // expSegOrderPtr
                0x1003,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                32/8,       // expIgnoreCnt
                16/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                // the following registers are not changed from previous values if datalogging is not enabled
                0,          // expCaptStartAddr     
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x22,       // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(12);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = rptVal /*stopOffset*/;

            regVals.expSegOrderTable[4] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[5] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[6] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[7] = rptVal + 3 /*stopOffset*/;

            regVals.expSegOrderTable[8] = 0x3720 /*startPageAddr*/;
            regVals.expSegOrderTable[9] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[10] = 0x3720 /*stopPageAddr*/;
            regVals.expSegOrderTable[11] = endFlg + rptVal + 4 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            DIGITAL.StartPattern("Burst1", DigitalBurstModes(ignoreCount), false);
            DIGITAL.WaitForPattern();
            checkRegs(regVals, "Burst1");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After StartPattern(Burst1+IgnoreCount)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(Burst3)" << endl;
            cout << "-------------------------------" << endl;

            // IgnoreCount, StopCount, but no StopOnFail, and Datalog/Collect
            struct ExpRegVals regVals = {
                0x3c60,     // expSegOrderPtr
                0x1001,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                16/8,       // expIgnoreCnt
                24/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x22,       // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(4);
            regVals.expSegOrderTable[0] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = endFlg + rptVal + 3 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            DIGITAL.StartPattern("Burst3", DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails2), true);
            DIGITAL.WaitForPattern();
            checkRegs(regVals, "Burst3");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After StartPattern(Burst3)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(Pat1)" << endl;
            cout << "-------------------------------" << endl;

            // no IgnoreCount, no StopCount, no StopOnFail, no datalog/collect
            struct ExpRegVals regVals = {
                0x42f0,     // expSegOrderPtr
                0x1001,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                16/8,       // expIgnoreCnt
                24/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                // the following registers are not changed from previous values if datalogging is not enabled
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x0,        // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(4);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = endFlg + rptVal /*stopOffset*/;

            DIGITAL.StartPattern("Pat1", false);
            DIGITAL.WaitForPattern();
            checkRegs(regVals, "Pat1");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After StartPattern(Pat1)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(Pat2.Pat2_Start)" << endl;
            cout << "-------------------------------" << endl;

            // no IgnoreCount, no StopCount, no StopOnFail, but with datalog/collect
            struct ExpRegVals regVals = {
                0x4440,     // expSegOrderPtr
                0x1001,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                16/8,       // expIgnoreCnt
                24/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x0,        // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(4);
            regVals.expSegOrderTable[0] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 2 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = endFlg + rptVal + 3 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            DIGITAL.StartPattern("Pat2.Pat2_Start", DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails3), true);
            DIGITAL.WaitForPattern();
            checkRegs(regVals, "Pat2.Pat2_Start");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After StartPattern(Pat2_256.Pat2_256_Start)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(Burst1+KAP)" << endl;
            cout << "-------------------------------" << endl;

            // IgnoreCount, StopCount, but no StopOnFail, and no datalog/collect
            struct ExpRegVals regVals = {
                0x39c0,     // expSegOrderPtr
                0x1003,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                8/8,        // expIgnoreCnt
                16/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                // the following registers are not changed from previous values if datalogging is not enabled
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x48,       // expVgenCsr
                0x22,       // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(12);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = rptVal /*stopOffset*/;

            regVals.expSegOrderTable[4] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[5] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[6] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[7] = rptVal + 3 /*stopOffset*/;

            regVals.expSegOrderTable[8] = 0x3720 /*startPageAddr*/;
            regVals.expSegOrderTable[9] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[10] = 0x3720 /*stopPageAddr*/;
            regVals.expSegOrderTable[11] = endFlg + rptVal + 4 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            DIGITAL.SetActiveKeepAlivePattern("KAP");
            DIGITAL.StartPattern("Burst1", false);
            DIGITAL.WaitForPattern();
            checkRegs(regVals, "Burst1");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After StartPattern(Burst1+KAP)\n");
            DIGITAL.ClearActiveKeepAlivePattern();
        }

        //
        // Testing effects of Incremental Editing
        //
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing Edited ExecutePattern(Burst1)" << endl;
            cout << "-------------------------------" << endl;

            // IgnoreCount, StopCount, no StopOnFail, no DataLog/Collect
            struct ExpRegVals regVals = {
                0x39c0,     // expSegOrderPtr
                0x1003,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                48/8,       // expIgnoreCnt
                56/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x22,       // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(12);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = rptVal /*stopOffset*/;

            regVals.expSegOrderTable[4] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[5] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[6] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[7] = rptVal + 3 /*stopOffset*/;

            regVals.expSegOrderTable[8] = 0x3720 /*startPageAddr*/;
            regVals.expSegOrderTable[9] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[10] = 0x3720 /*stopPageAddr*/;
            regVals.expSegOrderTable[11] = endFlg + rptVal + 4 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            PatternBurst("DigSetup.Burst1").SetIgnoreCount(48);
            PatternBurst("DigSetup.Burst1").SetStopCount(56);
            DIGITAL.ExecutePattern("Burst1");
            checkRegs(regVals, "Burst1");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After Edited ExecutePattern(Burst1)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing Edited ExecutePattern(Burst2)" << endl;
            cout << "-------------------------------" << endl;

            // No IgnoreCount, no StopCount, no StopOnFail, no Datalog/Collect
            struct ExpRegVals regVals = {
                0x3b10,     // expSegOrderPtr
                0x1003,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                64/8,       // expIgnoreCnt
                72/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x22,       // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(12);
            regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 1 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = rptVal /*stopOffset*/;

            regVals.expSegOrderTable[4] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[5] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 2 /*startOffet*/;
            regVals.expSegOrderTable[6] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[7] = rptVal + 1 /*stopOffset*/;

            regVals.expSegOrderTable[8] = 0x3720 /*startPageAddr*/;
            regVals.expSegOrderTable[9] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[10] = 0x3720 /*stopPageAddr*/;
            regVals.expSegOrderTable[11] = endFlg + rptVal + 3 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            PatternBurst("DigSetup.Burst2").SetIgnoreCount(64);
            PatternBurst("DigSetup.Burst2").SetStopCount(72);
            DIGITAL.ExecutePattern("Burst2");
            checkRegs(regVals, "Burst2");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After Edited ExecutePattern(Burst2)\n");
        }
        {
            cout << "-------------------------------" << endl;
            cout << "  Performing Edited ExecutePattern(Burst3)" << endl;
            cout << "-------------------------------" << endl;

            // IgnoreCount, StopCount, but no StopOnFail or Datalog/Collect
            struct ExpRegVals regVals = {
                0x3c60,     // expSegOrderPtr
                0x1001,     // expSegOrderLen
            
                1,          // expRepDecRate
                4,          // expJtcKapSegLen
            
                80/8,       // expIgnoreCnt
                88/8,       // expStopCnt
                0,          // expTrigCnt
                0,          // expTrigFlgEn
            
                0,          // expCaptStartAddr
                0,          // expCaptTrigCnt
                expCgenFailLen, // expCaptMaxCnt
                0,          // expCaptArmAddr

                0x80000000 | 0x3870,  // expKapPtr
            
                0x8,        // expVgenCsr
                0x22,       // expFccCsr
                0x1000,     // expCgenCsr
                0xa21,      // expInFiltCsr
                0,          // expClcCsr
                0,          // expClcPtr
                0,          // expCscCsr

            };

            regVals.expSegOrderTable.resize(4);
            regVals.expSegOrderTable[0] = 0x1650 /*startPageAddr*/;
            regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
            regVals.expSegOrderTable[2] = 0x35d0 /*stopPageAddr*/;
            regVals.expSegOrderTable[3] = endFlg + rptVal + 3 /*stopOffset*/;

            regVals.expGotoPtrs.resize(2);
            regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
            regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

            PatternBurst("DigSetup.Burst3").SetIgnoreCount(80);
            PatternBurst("DigSetup.Burst3").SetStopCount(88);
            DIGITAL.ExecutePattern("Burst3");
            checkRegs(regVals, "Burst3");
            if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After Edited ExecutePattern(Burst3)\n");
        }

        // put edited values back to the original so the test can run twice is loaded in Optool
        PatternBurst("DigSetup.Burst1").SetIgnoreCount(8);
        PatternBurst("DigSetup.Burst1").SetStopCount(16);
        PatternBurst("DigSetup.Burst2").SetIgnoreCount(0);
        PatternBurst("DigSetup.Burst2").SetStopCount(0);
        PatternBurst("DigSetup.Burst3").SetIgnoreCount(16);
        PatternBurst("DigSetup.Burst3").SetStopCount(24);
    }
    std::cout << "End of MP_PatternExec EUT tests" << std::endl;
}
#endif

// ***************************************************************************** *************************
#if TEST_API
TEST(MP_APITest)
{
    std::cout << std::endl << std::endl << "Start of DIGITAL Burst API EUT tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.SetTimeout(2);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        //
        // Execute burst control APIs, mostly for fatal error (crash) checking in simulation
        //
        DIGITAL.SetActiveKeepAlivePattern("KAP");
        CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern("Burst1", TM_PASS));
        CHECK_EQUAL("KAP", (const char *) DIGITAL.GetActiveKeepAlivePattern().GetName());
        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.ExecutePattern("Burst1");
        CHECK_EQUAL(UTL_VOID, DIGITAL.GetActiveKeepAlivePattern());
        DIGITAL.StartPattern("Burst1");
        DIGITAL.WaitForPattern();
        CHECK_EQUAL(TM_PASS, DIGITAL.WaitForPatternResult(TM_PASS));
        DIGITAL.AbortPattern();
        DigitalPatternStatusM status;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);
        CHECK_EQUAL(0, DIGITAL.GetNumPatternInfoRecs());
        (void) DIGITAL.GetPatternInfo();
        (void) DIGITAL.GetPatternPinInfo();
        CHECK_EQUAL("", DIGITAL.GetJSRIAddress());

        //
        // Check flags APIs
        //
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, true);
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, true);
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);

        PinML pins("AllPins");
        int numPins = pins.GetNumPins();
        BoolM flagState;
        BoolM1D flagVals(numPins, false);
        UnsignedM count;
        UnsignedM1D countVals(numPins, 0);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flagState, false);
        CHECK_EQUAL(false, flagState);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flagState, false);
        CHECK_EQUAL(false, flagState);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flagState, false);
        CHECK_EQUAL(false, flagState);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flagState, false);
        CHECK_EQUAL(false, flagState);
        DIGITAL.ReadFlag(pins, DIGITAL_FLAG_FAIL, flagVals, BoolM(false));
        CHECK_EQUAL(false, flagVals);
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 0);
        CHECK_EQUAL(0, count);
        DIGITAL.ReadCounter(pins, DIGITAL_FAIL_COUNTER, countVals, 0);
        CHECK_EQUAL(0, countVals);

        CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false));
        CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, false));
        CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false));
        CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false));
    }
    delete MP_PatternExecMgr::getInstance();    // run destructors for code coverage test in EUT
    std::cout << "End of DIGITAL Burst API EUT tests" << std::endl;
}
#endif

// ***************************************************************************** *************************
#if TEST_FAIL_LOG
TEST(MP_FailLogTest)
{
    std::cout << std::endl << std::endl << "Start of Digital FailLog EUT tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.SetTimeout(2);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        // no IgnoreCount, no StopCount, no StopOnFail, but with datalog/collect
        struct ExpRegVals regVals = {
            0x39c0,     // expSegOrderPtr
            0x1003,     // expSegOrderLen

            1,          // expRepDecRate
            4,          // expJtcKapSegLen

            8/8,        // expIgnoreCnt
            16/8,       // expStopCnt
            0,          // expTrigCnt
            0,          // expTrigFlgEn

            0,          // expCaptStartAddr
            9,          // expCaptTrigCnt
            10,         // expCaptMaxCnt  - max 10 fails
            0,          // expCaptArmAddr

            0x80000000 | 0x3870,  // expKapPtr

            0x8,        // expVgenCsr
            0x22,       // expFccCsr
            0x1000,     // expCgenCsr
            0x41,       // expInFiltCsr
            0,          // expClcCsr
            0,          // expClcPtr
            0,          // expCscCsr

        };

        regVals.expSegOrderTable.resize(12);
        regVals.expSegOrderTable[0] = 0 /*startPageAddr*/;
        regVals.expSegOrderTable[1] = parFlg + onSR + offIF + offDC + onFC + jtoVal + 0 /*startOffet*/;
        regVals.expSegOrderTable[2] = 0x1500 /*stopPageAddr*/;
        regVals.expSegOrderTable[3] = rptVal /*stopOffset*/;

        regVals.expSegOrderTable[4] = 0x1650 /*startPageAddr*/;
        regVals.expSegOrderTable[5] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
        regVals.expSegOrderTable[6] = 0x35d0 /*stopPageAddr*/;
        regVals.expSegOrderTable[7] = rptVal + 3 /*stopOffset*/;

        regVals.expSegOrderTable[8] = 0x3720 /*startPageAddr*/;
        regVals.expSegOrderTable[9] = parFlg + nopSR + nopIF + nopDC + nopFC + jtoVal + 0 /*startOffet*/;
        regVals.expSegOrderTable[10] = 0x3720 /*stopPageAddr*/;
        regVals.expSegOrderTable[11] = endFlg + rptVal + 4 /*stopOffset*/;

        regVals.expGotoPtrs.resize(2);
        regVals.expGotoPtrs[0] = 0x80000000 | 0x1650;
        regVals.expGotoPtrs[1] = 0x80000000 | 0x2b50;

        DigitalPackedFailsStruct cycleData;
        // define simulated capture data started at cycle 9 for 10 cycles of data for following burst
        std::vector<unsigned int> captData(10);
        captData[0] = 0x1650+21 | 0x40000000;        // vector address of seventeenth cycle
        captData[1] = 17;                  // cycle of seventeenth cycle
        captData[2] = 0x33333333;          // vector data for pins 0-31 of seventeenth cycle
        captData[3] = 0x33333333;          // vector data for pins 32-63 of seventeenth cycle
        captData[4] = 0x33333333;          // vector data for pins 64-72 of seventeenth cycle
        captData[5] = 0x1650+21 | 0x40000000;        // vector address of nineteenth cycle
        captData[6] = 19;                  // cycle of nineteenth cycle
        captData[7] = 0xcccccccc;          // vector data for pins 0-31 of nineteenth cycle
        captData[8] = 0xcccccccc;          // vector data for pins 32-63 of nineteenth cycle
        captData[9] = 0xcccccccc;          // vector data for pins 64-72 of nineteenth cycle
        MP_PatCaptHwAccess().setSimCaptData(&captData);

        cout << "-------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(Burst1,DIGITAL_PACK_BY_PINS)" << endl;
        cout << "-------------------------------" << endl;
        cycleData = DIGITAL.CaptureFailCycles("AllPins", "Burst1", 1, DIGITAL_PACK_BY_PINS, 9, 10);
        checkRegs(regVals, "Burst1");
//        DumpCaptureByPinNames(cycleData, "AllPins", DIGITAL_PACK_BY_CYCLE);
//        DumpCaptureAsTable(cycleData, "AllPins", DIGITAL_PACK_BY_PINS);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(2, cycleData.CycleCount[*siteItr]);
            CHECK_EQUAL(1, cycleData.DataWordSize[*siteItr]);
        }

        cout << "-------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(Pat1,DIGITAL_PACK_BY_PINS)" << endl;
        cout << "-------------------------------" << endl;
        cycleData = DIGITAL.CaptureFailCycles("AllPins", "Pat1.Pat1_Start", 1, DIGITAL_PACK_BY_PINS,  9, 10);

        cout << "-------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(Burst1,DIGITAL_PACK_BY_CYCLE)" << endl;
        cout << "-------------------------------" << endl;
        cycleData = DIGITAL.CaptureFailCycles("AllPins", "Burst1", 1, DIGITAL_PACK_BY_CYCLE, 9, 10);
//        DumpCaptureByPinNames(cycleData, "AllPins", DIGITAL_PACK_BY_CYCLE);
//        DumpCaptureAsTable(cycleData, "AllPins", DIGITAL_PACK_BY_CYCLE);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(2, cycleData.CycleCount[*siteItr]);
            CHECK_EQUAL(1, cycleData.DataWordSize[*siteItr]);
        }

        cout << "-------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(Pat1,DIGITAL_PACK_BY_CYCLE)" << endl;
        cout << "-------------------------------" << endl;
        cycleData = DIGITAL.CaptureFailCycles("AllPins", "Pat1.Pat1_Start", 1, DIGITAL_PACK_BY_CYCLE, 9, 10);

        cout << "-------------------------------" << endl;
        cout << "  Performing CaptureAllCycles(Burst1,DIGITAL_PACK_BY_PINS)" << endl;
        cout << "-------------------------------" << endl;
        cycleData = DIGITAL.CaptureAllCycles("AllPins", "Burst1", 1, DIGITAL_PACK_BY_PINS, 9, 10);
        checkRegs(regVals, "Burst1");
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(10, cycleData.CycleCount[*siteItr]);
            CHECK_EQUAL(1, cycleData.DataWordSize[*siteItr]);
        }

        cout << "-------------------------------" << endl;
        cout << "  Performing CaptureAllCycles(Pat1,DIGITAL_PACK_BY_PINS)" << endl;
        cout << "-------------------------------" << endl;
        cycleData = DIGITAL.CaptureAllCycles("AllPins", "Pat1.Pat1_Start", 1, DIGITAL_PACK_BY_PINS, 9, 10);

        cout << "-------------------------------" << endl;
        cout << "  Performing CaptureAllCycles(Burst1,DIGITAL_PACK_BY_CYCLE)" << endl;
        cout << "-------------------------------" << endl;
        cycleData = DIGITAL.CaptureAllCycles("AllPins", "Burst1", 1, DIGITAL_PACK_BY_CYCLE, 9, 10);
        checkRegs(regVals, "Burst1");
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(10, cycleData.CycleCount[*siteItr]);
            CHECK_EQUAL(1, cycleData.DataWordSize[*siteItr]);
        }

        cout << "-------------------------------" << endl;
        cout << "  Performing CaptureAllCycles(Pat1,DIGITAL_PACK_BY_CYCLE)" << endl;
        cout << "-------------------------------" << endl;
        cycleData = DIGITAL.CaptureAllCycles("AllPins", "Pat1.Pat1_Start", 1, DIGITAL_PACK_BY_CYCLE, 9, 10);

        //
        //  Exercise one more time with passing conditions
        //
        cout << "-------------------------------" << endl;
        cout << "  Performing Capture tests without fail pins/cycles" << endl;
        cout << "-------------------------------" << endl;
        MP_PatCaptHwAccess().setSimCaptData(NULL);
        cycleData = DIGITAL.CaptureFailCycles("AllPins", "Burst1", 1, DIGITAL_PACK_BY_PINS, 9, 10);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(0, cycleData.CycleCount[*siteItr]);      // zero fail cycle
            CHECK_EQUAL(0, cycleData.DataWordSize[*siteItr]);    // empty
        }
        cycleData = DIGITAL.CaptureFailCycles("AllPins", "Pat1.Pat1_Start", 1, DIGITAL_PACK_BY_PINS,  9, 10);
        cycleData = DIGITAL.CaptureFailCycles("AllPins", "Burst1", 1, DIGITAL_PACK_BY_CYCLE, 9, 10);
        cycleData = DIGITAL.CaptureFailCycles("AllPins", "Pat1.Pat1_Start", 1, DIGITAL_PACK_BY_CYCLE, 9, 10);

        cycleData = DIGITAL.CaptureAllCycles("AllPins",  "Burst1", 1, DIGITAL_PACK_BY_PINS, 9, 10);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(10, cycleData.CycleCount[*siteItr]);     // 10 passing cycles
            CHECK_EQUAL(1, cycleData.DataWordSize[*siteItr]);    // 1 word per cycle
        }
        cycleData = DIGITAL.CaptureAllCycles("AllPins",  "Pat1.Pat1_Start", 1, DIGITAL_PACK_BY_PINS, 9, 10);
        cycleData = DIGITAL.CaptureAllCycles("AllPins",  "Burst1", 1, DIGITAL_PACK_BY_CYCLE, 9, 10);
        cycleData = DIGITAL.CaptureAllCycles("AllPins",  "Pat1.Pat1_Start", 1, DIGITAL_PACK_BY_CYCLE, 9, 10);

    }
    std::cout << "End of Digital FailLog EUT tests" << std::endl;
}
#endif

#if TEST_NEGATIVE
TEST(MP_DigitalNegativeTest)
{
    std::cout << std::endl << std::endl << "Start of Digital Negative EUT tests" << std::endl;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        std::vector<unsigned int> captData(10);
        MP_PatCaptHwAccess().setSimCaptData(&captData);

        cout << "-------------------------------" << endl;
        cout << "  Performing PatternExec Related Negative Test" << endl;
        cout << "-------------------------------" << endl;
        //
        // Check invalid parameter handling
        //
        DIGITAL.TestPattern("BadName");
        DIGITAL.TestPattern("Pat1.BadLabel");
        DIGITAL.StartPattern("BadName");
        DIGITAL.StartPattern("Pat1.BadLabel");
        DIGITAL.ExecutePattern("BadName");
        DIGITAL.ExecutePattern("Pat1.BadLabel");
        DIGITAL.SetActiveKeepAlivePattern("BadName");
        DIGITAL.SetJSRIAddress("Pat2.Pat2_Start");
        DIGITAL.SetJSRIAddress("BadLabel");
        (void) DIGITAL.GetJSRIAddress();
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, true);
    
        UnsignedM count;
        UnsignedM1D counts;
        SiteIter siteItr = ActiveSites.Begin();
        BoolM    status;
        BoolM    flags = true;
        flags[*siteItr] = false;
    
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, flags);  // illegal to mix flag values per site
        DIGITAL.SetFlag(DIGITAL_FLAG_F1,  flags);  // ditto
        DIGITAL.SetFlag(DIGITAL_FLAG_F2,  flags);  // ...
        DIGITAL.SetFlag(DIGITAL_FLAG_F3,  flags);  // ...
        DIGITAL.SetFlag(DIGITAL_FLAG_FAIL, false); // FAIL flag is read-only
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU,   true); // illegal to set CPU flag true
        DIGITAL.SetFlag(DIGITAL_FLAG_GF,    true); // MP support no GF flag
    
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_FAIL, true); // illegal to wait for FAIL flag
    
        DIGITAL.ReadFlag(DIGITAL_FLAG_GF, flags, false);       // MP suppport no Flag
    
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, count, UnsignedM(0));             // TODO Bug: should report invalid counter type as UTL_VOID
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, count, UnsignedM(0));             // ...
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, count, UnsignedM(0));
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CD, count, UnsignedM(0));
        DIGITAL.ReadCounter("AllPins", DIGITAL_COUNTER_CA, counts, UnsignedM(0));
        DIGITAL.ReadCounter("AllPins", DIGITAL_COUNTER_CB, counts, UnsignedM(0));
        DIGITAL.ReadCounter("AllPins", DIGITAL_COUNTER_CC, counts, UnsignedM(0)); // ...
        DIGITAL.ReadCounter("AllPins", DIGITAL_COUNTER_CD, counts, UnsignedM(0)); // ditto
    
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, count, UTL_VOID);
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, count, UTL_VOID);
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, count, UTL_VOID);
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CD, count, UTL_VOID);
        DIGITAL.ReadCounter("AllPins", DIGITAL_COUNTER_CA, counts, UTL_VOID);
        DIGITAL.ReadCounter("AllPins", DIGITAL_COUNTER_CB, counts, UTL_VOID);
        DIGITAL.ReadCounter("AllPins", DIGITAL_COUNTER_CC, counts, UTL_VOID);
        DIGITAL.ReadCounter("AllPins", DIGITAL_COUNTER_CD, counts, UTL_VOID);
    
        unsigned int tooBigNum = CSC_FAIL_PTR_ADR + 1;
        DIGITAL.CaptureFailCycles("AllPins", "Pat1.Pat1_Start", 1, DIGITAL_PACK_BY_CYCLE, 8, 10); // 8 is not multiple of 8 + 1
        DIGITAL.CaptureFailCycles("AllPins", "Pat1.BadLabel", 1, DIGITAL_PACK_BY_CYCLE, 1, 8);
        DIGITAL.CaptureAllCycles ("AllPins", "Pat1.BadLabel", 1, DIGITAL_PACK_BY_CYCLE, 1, 8);
        DIGITAL.CaptureAllCycles ("AllPins", "Burst1", 1, DIGITAL_PACK_BY_PINS, 10, 11);          // 10 is not multiple of 8 +1

        if (!getenv("DO_VALGRIND")) {
            // This test causes valgrind to exit.
            DIGITAL.CaptureAllCycles ("AllPins", "Burst1", 1, DIGITAL_PACK_BY_PINS, 9, tooBigNum);    // is UnsignedS and too big for mp hardware
        }
        else {
            // Fake out the error log to keep it consistent even if we don't run the test.
            std::stringstream msg;
            msg << "MP_PatMemHwAccess::setFailCaptMaxSampleCount() invalid parameters. count of \"536870912\" > 536870911";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
        }

        utl_IPinML iPins = UTL_GetInternalPinML("AllPins");
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        UTL::SiteIter si = UTL::ActiveSites.Begin();
        utl_IPinMLIter iter = iPins.Begin(*si);
        reg.setResource((*iter).GetTesterBusResourceItem());
    
        MP_PatCaptHwAccess().setFailCaptStartAddress(reg, tooBigNum); // must be <= 1fffffff
    
        unsigned int buf[10];
        unsigned int numCycles = 1;
        unsigned int numWordsPerCycle = MP_PatCaptHwAccess().getCaptWordsPerCycle(reg);
        unsigned int dataSize  = numCycles * numWordsPerCycle;
        MP_PatCaptHwAccess().getFailCaptureData(reg, tooBigNum, numCycles, buf[0], dataSize, false); // startAddr:1 must be 0
        MP_PatCaptHwAccess().getFailCaptureData(reg, 0, numCycles, buf[0], dataSize/2, false); // dataSize/2 is too small
    
        MP_PatCaptHwAccess().setSimCaptData(NULL);          // clear simulated capture data
    }
    std::cout << "End of Digital Negative EUT tests" << std::endl;
}
#endif

//
//  Perform low level capture hardware access calls for test coverage
//
#if TEST_MISC_HARDWARE_ACCESS
TEST(MP_MISC_PAT_HW_Access_Test)
{
    std::cout << std::endl << std::endl << "Start of PatHwAccess EUT tests" << std::endl;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    cout << "-------------------------------" << endl;
    cout << "  Performing Misc Pat HW Access Test" << endl;
    cout << "-------------------------------" << endl;

    std::vector<unsigned int> captData(20);
    MP_PatCaptHwAccess().setSimCaptData(&captData);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        DigitalPackedFailsStruct cycleData = DIGITAL.CaptureFailCycles("AllPins", "Burst1", 1, DIGITAL_PACK_BY_PINS, 9, 10);

        unsigned int val;
        utl_IPinML iPins = UTL_GetInternalPinML("AllPins");
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());

        UTL::SiteIter si = UTL::ActiveSites.Begin();
        utl_IPinMLIter iter = iPins.Begin(*si);
        reg.setResource((*iter).GetTesterBusResourceItem());

        MP_PatCaptHwAccess().setCaptArmMode(reg, CGEN_INPUT_FILT_CSR_ARM_MD);
        val = MP_PatCaptHwAccess().getCaptArmMode(reg);
        CHECK_EQUAL(CGEN_INPUT_FILT_CSR_ARM_MD, val);

        MP_PatCaptHwAccess().setCaptArmAddress(reg, CGEN_ARM_ADR_ADR);
        val = MP_PatCaptHwAccess().getCaptArmAddress(reg);
        CHECK_EQUAL(CGEN_ARM_ADR_ADR, val);

        MP_PatCaptHwAccess().setCaptTrigMode(reg, 0);
        val = MP_PatCaptHwAccess().getCaptTrigMode(reg);
        CHECK_EQUAL(0, val);

        MP_PatCaptHwAccess().setCaptStartCycle(reg, 25);
        val = MP_PatCaptHwAccess().getCaptStartCycle(reg);
        CHECK_EQUAL(25, val);

        MP_PatCaptHwAccess().setFailCaptMaxSampleCount(reg, 100);
        val = MP_PatCaptHwAccess().getFailCaptMaxSampleCount(reg);
        CHECK_EQUAL(100, val);

        MP_PatCaptHwAccess().setFailCaptStartAddress(reg,7);
        val = MP_PatCaptHwAccess().getFailCaptStartAddress(reg);
        CHECK_EQUAL(7, val);

        std::cout << "End of PatHwAccess EUT tests" << std::endl;
    }
    MP_PatCaptHwAccess().setSimCaptData(NULL);          // clear simulated capture data

}
#endif
