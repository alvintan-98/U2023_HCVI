//////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      PDWFCompilerTestLIB.cpp
//
// Description:
//      Hardware unit test(HUT) for testing PD WFCompiler operation.
//
////////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "PD_Opcode.h"
#include "PD_WFCompiler.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include <RunTimeData.hxx>
#include "UTL_TimingResolver.h"
#include <UTL_ModelInterface.h>
#include <dev/UTLDigitalSupport.h>
#include <unit_test/LtxUtso.h>
#include <UTLErrorHandlerSA.hxx>
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include <Unison.h>

static bool DBDone(false);

// setenv PD3x_HUT_MULTI_SLOT_TEST 1
bool isMultiSlotTest() {
    static bool multiSlotTest = !!::getenv("PD3x_HUT_MULTI_SLOT_TEST");
    return multiSlotTest;
}

utl_HWAttr &GetPDDigitalFilter();
static StringS ActiveBurst;
//----------------------------------------------------------------------------

static TMResultM ExecBurst ()
{
    return DIGITAL.TestPattern (ActiveBurst);
}

//----------------------------------------------------------------------------

bool IsOnTester() {
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

//----------------------------------------------------------------------------

static const char *GetDriveModeName(DigitalDrvModeS mode) {
    switch(mode) {
        case DIGITAL_DRV_MODE_PATTERN: return "DIGITAL_DRV_MODE_PATTERN";
        case DIGITAL_DRV_MODE_HIGH:    return "DIGITAL_DRV_MODE_HIGH";
        case DIGITAL_DRV_MODE_LOW:     return "DIGITAL_DRV_MODE_LOW";
        case DIGITAL_DRV_MODE_ON:      return "DIGITAL_DRV_MODE_ON";
        case DIGITAL_DRV_MODE_OFF:     return "DIGITAL_DRV_MODE_OFF";
        default:                       return "ERROR_DRV_MODE_UNKNOWN";
    }
}

//----------------------------------------------------------------------------

static const char *GetCompareModeName(DigitalCmpModeS mode) {
    switch(mode) {
        case DIGITAL_CMP_MODE_PATTERN: return "DIGITAL_CMP_MODE_PATTERN";
        case DIGITAL_CMP_MODE_MASK:    return "DIGITAL_CMP_MODE_MASK";
        case DIGITAL_CMP_MODE_ACTIVE:  return "DIGITAL_CMP_MODE_ACTIVE";
        case DIGITAL_CMP_MODE_FLOAT:   return "DIGITAL_CMP_MODE_FLOAT";
        default:                       return "ERROR_CMP_MODE_UNKNOWN";
    }
}

//----------------------------------------------------------------------------

static const char *GetLoadModeName(DigitalLoadModeS mode) {
    switch(mode) {
        case DIGITAL_LD_MODE_OFF:         return "DIGITAL_LD_MODE_OFF";
        case DIGITAL_LD_MODE_ACTIVE_LOAD: return "DIGITAL_LD_MODE_ACTIVE_LOAD";
        case DIGITAL_LD_MODE_RLOAD:       return "DIGITAL_LD_MODE_RLOAD";
        default:                          return "ERROR_LD_MODE_UNKNOWN";
    }   
}

//----------------------------------------------------------------------------

bool CheckDriveMode (PinML pins, StringS message, DigitalDrvModeS expected_value) {
    bool ret = true;
    DigitalDrvModeM1D value = DIGITAL.GetDriveMode (pins);
    //cout << "CheckDriveMode: " << " Value: " << value << " Expected_Value: " << expected_value << endl;
    if (value != expected_value) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_value)
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");
                printf ("%s %s DriveMode pin:     %10s, site: %d, expected mode: %s, actual mode: %s\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        GetDriveModeName (expected_value),
                        GetDriveModeName (value[ii][site_iter.GetValue()]));
            }
        }
    }
    return ret;
}

//----------------------------------------------------------------------------

bool CheckCompareMode (PinML pins, StringS message, DigitalCmpModeS expected_value) {
    bool ret = true;
    DigitalCmpModeM1D value = DIGITAL.GetCompareMode (pins);
    //cout << "CheckCompareMode: " << " Value: " << value << " Expected_Value: " << expected_value << endl;
    if (value != expected_value) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_value)
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");
                printf ("%s %s CompareMode pin:   %10s, site: %d, expected mode: %s, actual mode: %s\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        GetCompareModeName (expected_value),
                        GetCompareModeName (value[ii][site_iter.GetValue()]));
            }
        }
    }
    return ret;
}

//----------------------------------------------------------------------------

bool CheckLoadMode (PinML pins, StringS message, DigitalLoadModeS expected_value) {
    bool ret = true;
    DigitalLoadModeM1D value = DIGITAL.GetLoadMode (pins);
    //cout << "CheckLoadMode: " << " Value: " << value << " Expected_Value: " << expected_value << endl;
    if (value != expected_value) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_value)
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");
                printf ("%s %sLoadMode pin:      %10s, site: %d, expected mode: %s, actual mode: %s\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        GetLoadModeName (expected_value),
                        GetLoadModeName (value[ii][site_iter.GetValue()]));
            }
        }
    }
    return ret;
}

//----------------------------------------------------------------------------

static bool CheckFailCounter (PinML pins, StringS message, UnsignedS expected_value) {
    bool ret = true;
    UnsignedM1D value (pins.GetNumPins(), 0);
    DIGITAL.ReadCounter (pins, DIGITAL_FAIL_COUNTER, value, expected_value);
    //cout << "CheckFailCounter: " << " Value: " << value << " Expected_Value: " << expected_value << endl;
    if (value != expected_value) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_value)
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");

                std::cout << message << " " << buff << " FailCounter pin: " << pins[ii].GetName() << ", site: " << site_iter.GetValue() << ", expected: " << expected_value << ", actual: "<< value[ii][site_iter.GetValue()] << std::endl;
            }
        }
    }
    return ret;
}

//----------------------------------------------------------------------------

static bool CheckFailFlag (PinML pins, StringS message, BoolS expected_value) {
    bool ret = true;
    BoolM1D value (pins.GetNumPins(), false);
    DIGITAL.ReadFlag (pins, DIGITAL_FLAG_FAIL, value, expected_value);
    //cout << "CheckFailFlag: " << " Value: " << value << " Expected_Value: " << expected_value << endl;
    if (value != expected_value) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_value)
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");

                std::cout << message << " " << buff << " FailFlag pin: " << pins[ii].GetName() << ", site: " << site_iter.GetValue() << ", expected: " << expected_value << ", actual: "<< value[ii][site_iter.GetValue()] << std::endl;
            }
        }
    }
    return ret;
}

static void checkSearchResults (const PinML& pins, double expectedVal, double measGB, StringS msg, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_) 
{

    int nPins = pins.GetNumPins();
    FloatM LLimitM(expectedVal - measGB), ULimitM(expectedVal + measGB);
    FloatM1D expectedVals(nPins, expectedVal), TransitionValues(nPins);
    FloatM1D LLimit1D(nPins, expectedVal - measGB), ULimit1D(nPins, expectedVal + measGB);
    FloatM allPass, lastPass;
 
    DIGITAL.ReadSearchResult(TransitionValues, expectedVals);
    TMResultM resultM = DLOG.Value(pins, TransitionValues, LLimit1D, ULimit1D, "S", msg);
    CHECK(resultM == TM_PASS);
    
    DIGITAL.ReadSearchAllPass(allPass, FloatM(expectedVal));
    resultM = DLOG.Value(pins, allPass, LLimitM, ULimitM, "S", msg);
    CHECK(resultM == TM_PASS);
    
    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expectedVal));
    resultM = DLOG.Value(pins, lastPass, LLimitM, ULimitM, "S", msg);
    CHECK(resultM == TM_PASS);


}

//----------------------------------------------------------------------------

static void ClearPDTiming(const UTL::PinML &pins)
{
    using namespace LTXC;
    using namespace LTXC::Core;
    using namespace LTXC::PHX_PD3x;
    using namespace LTXC::PHX_PD3x::SEG1::PD3;
    
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(PD::WFCompilerManager::GetHardwareTypes());
    LTXC::Core::Resource res(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    bool status = true;
    for (LTXC::Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        for (int ts = 0; ts < 64; ts++) {
            reg.write(TG_CSTB_P, ts & TG_CSTB_P_ADR);
            reg.write(TG_CSTB0, 0);
            reg.write(TG_CSTB_P, ts & TG_CSTB_P_ADR);
            reg.write(TG_CSTB1, 0);
            reg.write(TG_CSTB_P, ts & TG_CSTB_P_ADR);
            reg.write(TG_CSTB2, 0);
            reg.write(TG_CSTB_P, ts & TG_CSTB_P_ADR);
            reg.write(TG_CSTB3, 0);
            reg.write(TG_PERIOD_P, ts);
            reg.write(TG_PERIOD, 2048); // Min 0x800(20nS)
        }
    }
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        reg.setResource((*it1).GetTesterBusResourceItem());
        for (int ts = 0; ts < 64; ts++) {
            reg.write(TG_TIMESET_P, ts | TG_TIMESET_P_ADR_WE);
            reg.write(TG_STB, 0);
        }
    }
}

void EnableLookbackFails()
{
    LTXC::Core::Register &reg = LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister();
    PinML AllPins("AllPins");                              
    
    utl_IPinML iPins = UTL_GetInternalPinML(AllPins);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetPDDigitalFilter());
    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
    
    int numPins = iPins.GetNumPins();
    for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
        for (int pindex = 0; pindex < numPins; pindex++) {
            const utl_PinSRec pinRec = iPins.GetFilteredPinRec(*si, pindex);
            int tchannel = pinRec.GetBoardChannel();
            const LTXC::Core::ResourceItem &rsrc(pinRec.GetTesterBusResourceItem());
            reg.setResource(rsrc);
            
            reg.write(LTXC::PHX_PD3x::SEG1::PD3::PSR_MODE_STB, 0x2);  // normal mode 
            
            if ((tchannel % 2) == 0) {
                // make even channels drive - disable the loopback mode, mask stobe
                reg.write(LTXC::PHX_PD3x::SEG1::PD3::TG_MODE_STB, 0x47);  // even channel drive - disable lookback mode, mask strobe
            }
            else {
                // odd channels compare - enable loopback
                reg.write(LTXC::PHX_PD3x::SEG1::PD3::TG_MODE_STB, 0x64);  // odd channel compare - enable lookback mode 
            }
            
        }
    }
    
}

TEST(AdapterBoardSetup)
{
    cout << endl << endl << "Start of TEST(AdapterBoardSetup)" << endl;

    StringS AdapterObjectName = "";
    int numOfPd3xBoards(0);
    BoardInfoStruct slotInfo;
    BoolS isSoltValid(false);
    IntS imaMod(SYS.GetIMAModuleNumber());
    int slot((imaMod == 0) ? 1 : 33);
    int numOfBoards(20 + slot);
    for ( ; slot < numOfBoards; ++slot){
        slotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, isSoltValid);
        if ((isSoltValid) && ((strcmp(slotInfo.PartName, "PHX_PD3x") == 0)))
            ++numOfPd3xBoards;
    }
    if (numOfPd3xBoards == 0) {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "No PD3x board in the tester" << endl;
        DBDone = false;
        CHECK(DBDone == true);
        cout << "End of TEST(AdapterBoardSetup)" << endl;
        return;
    }

    if (!isMultiSlotTest()) { // single PD3x slot used for the SQA testing
        AdapterObjectName = "PD3x_16Sites_AdapterBoard";
    } else { // multiple PD3x slots used for integration testing
        switch (numOfPd3xBoards) {
        case 1:
            AdapterObjectName = "PD3x_16Sites_AdapterBoard";
            break;
        case 2:
            AdapterObjectName = "PD3x_32Sites_AdapterBoard";
            break;
        case 3:
            AdapterObjectName = "PD3x_48Sites_AdapterBoard";
            break;
        case 4:
        default:
            AdapterObjectName = "PD3x_64Sites_AdapterBoard";
            break;
        }
    }
    
    Adapterboard AdapterObject = Adapterboard::Find(AdapterObjectName);
    if (AdapterObject.Valid()) {
       BaseSymbol *symb = TR_FindSymbol((const char *)AdapterObjectName);
       if (symb != NULL) {
           EV_CURTP -> SetActiveLoadboard(symb);
           std::cout << "Setting Adapterboard to " << AdapterObjectName << std::endl;
           DBDone = true;
       }
    }
    else {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "The Adapter Board Object name \"" << AdapterObjectName << "\" is not valid or does not exist!!!" << endl;
        DBDone = false;
    }

    CHECK(DBDone == true);
    cout << "End of TEST(AdapterBoardSetup)" << endl;    
}

//----------------------------------------------------------------------------

TEST(BasicFunctional)
{
    OpVar op_var = OpVar::Find("En_BasicFunctional");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping BasicFunctional Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(BasicFunctional)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setup_objects ("TestGroup_BasicFunctional", "ACMask" , "DCMask", "PatSetup_BasicFunctional", "BasicLevels");
    CHECK(setup_objects.Valid());

    EnableLookbackFails();
    PinML DrivePins("AllDrivePins"), ComparePins("AllComparePins"), AllPins("AllPins");                               

    CHECK (CheckDriveMode   (ComparePins,  "", DIGITAL_DRV_MODE_OFF)     == true);
    CHECK (CheckCompareMode (ComparePins,  "", DIGITAL_CMP_MODE_PATTERN) == true);    
    
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing BasicFunctional Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    BoolS EnableDatalog = true;  
    CallbackFunction CB(ExecBurst);
    ActiveBurst = "BasicFuncBurst";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    UnsignedM ExpectedCycleCount = 8230;
    UnsignedM ActualCycleCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if (RunTime.BreakpointActive("AfterBasicFunctional"))
        RunTime.Breakpoint("AfterBasicFunctional", StringS("Expect Pass\n"));

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing BasicFunctional  - ExpectFail Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "BasicFuncBurst_ForcedFail";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);
    if (RunTime.BreakpointActive("AfterBasicFunctional"))
        RunTime.Breakpoint("AfterBasicFunctional", StringS("Expect Fail\n"));
 
    ExpectedCycleCount = 40;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);
    
    CHECK (CheckFailCounter ("C01","", 3)  == true); 
    CHECK (CheckFailCounter ("C06","", 2)  == true);
    CHECK (CheckFailCounter ("C10","", 1)  == true);
    CHECK (CheckFailCounter ("AllComparePins-C01-C06-C10","", 0)  == true);
    
    CHECK (CheckFailFlag ("C01+C06+C10","", true)  == true); 
    CHECK (CheckFailFlag ("AllComparePins-C01-C06-C10","", false)  == true);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Mask the failing pins via the pin-mode driver and validate that the pattern with known fails produces a pass

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing BasicFunctional  - MaskFail Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;
    
    DIGITAL.SetCompareMode ("C01+C06+C10", DIGITAL_CMP_MODE_MASK);
    CHECK (CheckCompareMode ("C01+C06+C10", "", DIGITAL_CMP_MODE_MASK)    == true);
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    ExpectedCycleCount = 40;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);
    
    CHECK (CheckFailCounter ("AllComparePins","", 0)  == true);    
    CHECK (CheckFailFlag ("AllComparePins","", false)  == true);
    
    if (RunTime.BreakpointActive("AfterBasicFunctional"))
        RunTime.Breakpoint("AfterBasicFunctional", StringS("Mask Fail\n"));

    DIGITAL.SetCompareMode ("C01+C06+C10", DIGITAL_CMP_MODE_PATTERN); // restore Compare mode back to Pattern
    CHECK (CheckCompareMode (ComparePins,  "", DIGITAL_CMP_MODE_PATTERN) == true);
    // Disconnect the DIGITAL
    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);
    
    cout << "End of TEST(BasicFunctional)" << endl;

}
//----------------------------------------------------------------------------

TEST(CmpMask)
{
    OpVar op_var = OpVar::Find("En_CmpMask");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping CmpMask Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(CmpMask)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setup_objects ("TestGroup_CmpMask", "ACMask" , "DCMask", "PatSetup_CmpMask", "BasicLevels");
    CHECK(setup_objects.Valid());

    EnableLookbackFails();
    PinML DrivePins("AllDrivePins"), ComparePins("AllComparePins"), AllPins("AllPins");                            
    
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);
    
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CmpMask  - All Masked Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    BoolS EnableDatalog = true;  
    ActiveBurst = "Burst_CmpMask_All";

    DIGITAL.SetCompareMode (ComparePins, DIGITAL_CMP_MODE_MASK);
    CHECK (CheckCompareMode (ComparePins, "", DIGITAL_CMP_MODE_MASK)    == true);
    
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    
    UnsignedM ExpectedCycleCount = 16;
    UnsignedM ActualCycleCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);
    CHECK (CheckFailCounter (ComparePins,"", 0)  == true);    
    CHECK (CheckFailFlag (ComparePins,"", false)  == true);
    
    if (RunTime.BreakpointActive("AfterCmpMask"))
        RunTime.Breakpoint("AfterCmpMask", StringS("All mask\n"));

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CmpMask  - Incremental Masked Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;
    
    ActiveBurst = "Burst_CmpMask_Incremental";
    PinML PDPins("ScrambledPins");
    unsigned int numfails[] = { 1, 3, 6, 2, 7, 10, 4, 9, 5, 8 }; 
    
    
    PinMLIter pin_iter = PDPins.Begin();
    for (int index = 0; !pin_iter.End(); ++pin_iter, ++index) {
        DIGITAL.SetCompareMode ((*pin_iter), DIGITAL_CMP_MODE_PATTERN);
        CHECK (CheckCompareMode ((*pin_iter), "", DIGITAL_CMP_MODE_PATTERN) == true);
        //readReg(PinML(*pin_iter), "Incremental Mask Test:");
        resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK (CheckFailCounter ((*pin_iter),"", numfails[index])  == true); 
        CHECK (CheckFailFlag ((*pin_iter),"", true)  == true); 
        if (RunTime.BreakpointActive("AfterCmpMask"))
            RunTime.Breakpoint("AfterCmpMask", StringS("Incremental Mask\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CmpMask  - Restore Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;
    
    // ------------------------------------------------------------------------------------------------------------------
    // Restore the Enable/Mask setup from the the PatternSetup by calling SetActivePins (UTL_VOID)
    // ------------------------------------------------------------------------------------------------------------------
    
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins (UTL_VOID);
    CHECK (CheckCompareMode (ComparePins,  "", DIGITAL_CMP_MODE_MASK) == true);
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterCmpMask"))
       RunTime.Breakpoint("AfterCmpMask", StringS("Restore Mask\n"));
    
    // Disconnect the DIGITAL
    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);
    
    cout << "End of TEST(CmpMask)" << endl;   
 
}
//----------------------------------------------------------------------------

TEST(CmpSearch)
{
    OpVar op_var = OpVar::Find("En_CmpSearch");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping CmpSearch Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(CmpSearch)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setup_objects ("TestGroup_CmpSearch", "ACMask" , "DCMask", "PatSetup_CmpSearch", "BasicLevels");
    CHECK(setup_objects.Valid());

    EnableLookbackFails();
    PinML AllPins("AllPins");                            
    
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);
    
    CallbackFunction CB(ExecBurst);
    ActiveBurst = "Burst_CmpSearch";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Move the drive edge to ensure the compare is programmed correctly 

    if (resultM == TM_PASS) {       
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing CmpSearch Test" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        Search modify_drive_1; 
        Axis axis = Axis::Find("Axis_Drv_100nS_300nS");
        CHECK(axis.Valid());  
        modify_drive_1.SetAxis(axis);    
        int num_steps = modify_drive_1.GetNumberOfSteps();      
        CHECK (num_steps = 20);
        SearchErrorsS execute_result = modify_drive_1.ExecuteStep(11);  //210nS (Move the drive edge to make fail)
        CHECK(execute_result == SEARCH_NO_ERRORS);
        resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_FAIL);
        StringS DlogMsg = ActiveBurst;
        DlogMsg += ActiveBurst + "Expect Fail";
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (RunTime.BreakpointActive("AfterCmpSearch"))
            RunTime.Breakpoint("AfterCmpSearch", StringS("CmpSearch Fail"));
     
        Search modify_cmp_1; 
        axis = Axis::Find("Axis_Cmp_100nS_300nS");
        CHECK(axis.Valid());  
        modify_cmp_1.SetAxis(axis);    
        num_steps = modify_cmp_1.GetNumberOfSteps();      
        CHECK (num_steps = 20);
        execute_result = modify_cmp_1.ExecuteStep(12); // Move the compare edge to 220nS make pass
        CHECK(execute_result == SEARCH_NO_ERRORS);
        resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
        DlogMsg = ActiveBurst;
        DlogMsg += ActiveBurst + "Expect Pass";
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterCmpSearch"))
            RunTime.Breakpoint("AfterCmpSearch", StringS("CmpSearch Pass"));

        // ---------------------------------------------------------------------------
        // Restore all the timing exceptions
        // ---------------------------------------------------------------------------
        modify_drive_1.Restore(false);
        modify_cmp_1.Restore(false);
        DlogMsg = ActiveBurst;
        DlogMsg += " Restored Timing";
        resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", ActiveBurst);
    }
    
    // Disconnect the DIGITAL
    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);

    cout << "End of TEST(CmpSearch)" << endl;  
    
}
//----------------------------------------------------------------------------

TEST(SearchAPI)
{
    OpVar op_var = OpVar::Find("En_SearchAPI");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping SearchAPI Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(SearchAPI)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setup_objects ("TestGroup_CmpSearch", "ACMask" , "DCMask", "PatSetup_CmpSearch", "BasicLevels");
    CHECK(setup_objects.Valid());

    EnableLookbackFails();
    PinML AllPins("AllPins");                            
    
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "Burst_CmpSearch";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    double invalidFloat = -1;
    DIGITAL.SetInvalidFloatValue(invalidFloat);
    CHECK(DIGITAL.GetInvalidFloatValue() == invalidFloat);

    cout << "-------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Linear)" << endl;
    cout << "-------------------------------------" << endl;

    PinML searchPins("AllComparePins");
    int nPins = searchPins.GetNumPins();
    double measGB = 5e-9;
    double expectedVal = 100e-9;

    DigitalSearchStatusM status = DIGITAL.ExecuteSearch(searchPins, Axis("Search_FullRange"), ActiveBurst, DIGITAL_SEARCH_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    
    checkSearchResults(searchPins, expectedVal, measGB, "Search Linear" , m_details, testResults_);

    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Linear)\n"));

    cout << "-------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Binary)" << endl;
    cout << "-------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(searchPins, Axis("Search_FullRange"), ActiveBurst, DIGITAL_SEARCH_BINARY);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    
    expectedVal = 100e-9;
    checkSearchResults(searchPins, expectedVal, measGB, "Search Binary" ,m_details, testResults_);

    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Binary)\n"));

    cout << "-------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(BinaryLinear)" << endl;
    cout << "-------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(searchPins, Axis("Search_FullRange"), ActiveBurst, DIGITAL_SEARCH_BINARY_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    
    expectedVal = 100e-9;
    checkSearchResults(searchPins, expectedVal, measGB, "Search BinaryLinear", m_details, testResults_);

    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(BinaryLinear)\n"));

    cout << "-------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearLinear)" << endl;
    cout << "-------------------------------------" << endl;

    status = DIGITAL.ExecuteSearch(searchPins, Axis("Search_FullRange"), ActiveBurst, DIGITAL_SEARCH_LINEAR_LINEAR);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    
    expectedVal = 100e-9;
    checkSearchResults(searchPins, expectedVal, measGB, "Search LinearLinear", m_details, testResults_);

    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearLinear)\n"));
    

    cout << "----------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearFailToPass)" << endl;
    cout << "----------------------------------------------" << endl;
   
    status = DIGITAL.ExecuteSearch(searchPins, Axis("Search_FullRange"), ActiveBurst, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    
    expectedVal = 100e-9;
    checkSearchResults(searchPins, expectedVal, measGB, "Search LinearFailToPass", m_details, testResults_);

    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearFailToPass)\n"));
    

    cout << "----------------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(LinearPassToFail)" << endl;
    cout << "----------------------------------------------" << endl;
   
    status = DIGITAL.ExecuteSearch(searchPins, Axis("Search_FullRangeReverse"), ActiveBurst, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
    
    expectedVal = 95e-9;
    checkSearchResults(searchPins, expectedVal, measGB, "Search LinearPassToFail", m_details, testResults_);

    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(LinearPassToFail)\n"));

    cout << "-------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Linear/NoTransitionFail)" << endl;
    cout << "-------------------------------------" << endl;
                                                                            
    status = DIGITAL.ExecuteSearch(searchPins, Axis("Search_5Percent"), ActiveBurst, DIGITAL_SEARCH_LINEAR);
    CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
    
    expectedVal = invalidFloat;
    measGB = 0;
    checkSearchResults(searchPins, expectedVal, measGB, "Search NoTransitionFail", m_details, testResults_);
    
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Linear/NoTransitionFail)\n"));


    cout << "-------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Linear/NoTransitionPass)" << endl;
    cout << "-------------------------------------" << endl;
                                                                            
    status = DIGITAL.ExecuteSearch(searchPins, Axis("Search_90Percent"), ActiveBurst, DIGITAL_SEARCH_LINEAR);
    CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_PASS : DIGITAL_SEARCH_SUCCESSFUL));

    expectedVal = invalidFloat;
    measGB = 0;
    checkSearchResults(searchPins, expectedVal, measGB, "Search NoTransitionPass", m_details, testResults_);
    
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Linear/NoTransitionPass)\n"));


    cout << "-------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Linear/NoTransitionFailToPass)" << endl;
    cout << "-------------------------------------" << endl;
                                                                            
    status = DIGITAL.ExecuteSearch(searchPins, Axis("Search_90Percent"), ActiveBurst, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
    CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS : DIGITAL_SEARCH_SUCCESSFUL));

    expectedVal = invalidFloat;
    measGB = 0;
    checkSearchResults(searchPins, expectedVal, measGB, "Search NoTransitionFailToPass", m_details, testResults_);
    
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Linear/NoTransitionFailToPass)\n"));


    cout << "-------------------------------------" << endl;
    cout << "  Performing ExecuteSearch(Linear/NoTransitionPassToFail)" << endl;
    cout << "-------------------------------------" << endl;
                                                                            
    status = DIGITAL.ExecuteSearch(searchPins, Axis("Search_90Percent"), ActiveBurst, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
    CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL : DIGITAL_SEARCH_SUCCESSFUL));

    expectedVal = invalidFloat;
    measGB = 0;
    checkSearchResults(searchPins, expectedVal, measGB, "Search NoTransitionPassToFail", m_details, testResults_);
    
    if (RunTime.BreakpointActive("AfterSearch"))
        RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Linear/NoTransitionPassToFail)\n"));

    cout << "-------------------------------------" << endl;
    cout << "  Performing SetupSearch/ExecuteSearchStep" << endl;
    cout << "-------------------------------------" << endl;

    ActiveBurst = "Burst_CmpSearch";
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    
    double w0_per = FloatS("t1_per");
    const FloatS minimum = 0;
    const FloatS maximum = w0_per;
    DIGITAL.SetupSearch(searchPins, Parameter("t1_cmp_edge"), minimum, maximum);
    int numSteps = 100;
    double stepSize = (maximum - minimum) / numSteps;
    UnsignedM1D failCounts(nPins, 0);
    FloatM1D values(nPins, (double) minimum);
    
    // do linear search for fail-to-pass transition
    for (int step = 0; step <= numSteps; step++) {
        failCounts = DIGITAL.ExecuteSearchStep(ActiveBurst, values);
        // if the fail counts are invalid, an error has occurred due to invalid values, so bail out on the algorithm
        if (failCounts[0] == UTL_VOID)
            break;
        bool continueSearch = false;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            for (int pin = 0; pin < nPins; pin++) {
                if (failCounts[*siteItr][pin] > 0) {
                    values[*siteItr][pin] += stepSize;
                    continueSearch = true;
                }   
           }
        }
        if (!continueSearch)
            break;
    }
    expectedVal = 100e-9;
    measGB = 5e-9;
    FloatM1D LLimitM1D(nPins, expectedVal - measGB), ULimitM1D(nPins, expectedVal + measGB);
    FloatM1D valuesSim(nPins, expectedVal); 
    if (!IsOnTester())
        values = valuesSim;   
    resultM = DLOG.Value(searchPins, values, LLimitM1D, ULimitM1D, "S", "ExecuteSearchStep");
    CHECK(resultM == TM_PASS);
    
    DIGITAL.RestoreSearchParam();    
    
    ActiveBurst = "Burst_CmpSearch";
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);


    // Disconnect the DIGITAL
    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);

    cout << "End of TEST(SearchAPI)" << endl;  
    
}
//----------------------------------------------------------------------------

TEST(PeriodSearch)
{
    OpVar op_var = OpVar::Find("En_Periodsearch");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping PeriodSearch Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(PeriodSearch)" << endl;    

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setup_objects ("TestGroup_PerSearch", "ACMask" , "DCMask", "PatSetup_PerSearch", "BasicLevels");
    CHECK(setup_objects.Valid());

    EnableLookbackFails();
    PinML DrivePins("AllDrivePins"), ComparePins("AllComparePins"), AllPins("AllPins");                            
    
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);

    StringS DlogMsg; 
    CallbackFunction CB(ExecBurst);
    ActiveBurst = "Burst_PerSearch";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // To validate the period is programmed correctly, move the strobe on compare pins to next cycle past the drive edge

    if (resultM == TM_PASS) {       
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing PeriodSearch Test" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        Search modify_cmp_0; 
        Axis axis = Axis::Find("Axis_Cmp_800nS_1600nS");
        CHECK(axis.Valid());  
        modify_cmp_0.SetAxis(axis);    
        int num_steps = modify_cmp_0.GetNumberOfSteps();      
        CHECK (num_steps = 16);
        SearchErrorsS execute_result = modify_cmp_0.ExecuteStep(12); //1400nS (Move the compare edge past next cycle's drive edge) 
        CHECK(execute_result == SEARCH_NO_ERRORS);
        resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_FAIL);
        DlogMsg = ActiveBurst;
        DlogMsg += ActiveBurst + "Expect Fail Test";
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (RunTime.BreakpointActive("AfterPerSearch"))
            RunTime.Breakpoint("AfterPerSearch", StringS("Fail"));
    
        // ---------------------------------------------------------------------------
        // Restore all the timing exceptions
        // ---------------------------------------------------------------------------
        modify_cmp_0.Restore(false);
        DlogMsg = ActiveBurst;
        DlogMsg += " Restored Timing";
        resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", ActiveBurst);

    }

    // Disconnect the DIGITAL
    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);
    
    cout << "End of TEST(PeriodSearch)" << endl;  
    
}
//----------------------------------------------------------------------------

TEST(TimingExceptions)
{
    OpVar op_var = OpVar::Find("En_TimingExceptions");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping TimingExceptions Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(TimingExceptions)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setup_objects ("TestGroup_CmpSearch", "ACMask" , "DCMask", "PatSetup_CmpSearch", "BasicLevels");
    CHECK(setup_objects.Valid());

    EnableLookbackFails();
    PinML AllPins("AllPins");                            
    
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);
    
    CallbackFunction CB(ExecBurst);
    ActiveBurst = "Burst_CmpSearch";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Move the drive edge to ensure the compare is programmed correctly 

    if (IsOnTester() && (resultM == TM_PASS)) { 
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing TimingExceptions Test" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
      
        // ---------------------------------------------------------------------------
        // Verify AdjustTiming/GetTiming. Move the drive Edge past Compare Edge
        // ---------------------------------------------------------------------------
        StringS driveEdge("WFTable1.WTR1.Compare.Data");
        PinML pins("AllDrivePins");
        DIGITAL.AdjustTiming (pins, driveEdge, FloatM(210e-9));

        int nPins = pins.GetNumPins();
        FloatM1D newTiming(nPins, 0.0);
        newTiming = DIGITAL.GetTiming (pins, driveEdge);
        CHECK_CLOSE (newTiming, UTL::FloatM1D(10, 210e-9), 1e-9); 
        double expectedVal = 210e-9;
        double measGB = 1e-9;
        FloatM1D LLimitM1D(nPins, expectedVal - measGB), ULimitM1D(nPins, expectedVal + measGB);
        resultM = DLOG.Value(pins, newTiming, LLimitM1D, ULimitM1D, "S", "AdjustTiming");
        CHECK(resultM == TM_PASS); 

        resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_FAIL);
        StringS DlogMsg = ActiveBurst;
        DlogMsg += " Adjust Timing";
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (RunTime.BreakpointActive("AfterAdjustTiming"))
            RunTime.Breakpoint("AfterAdjustTiming", StringS("AdjustTiming Expect Fail"));
    
        DIGITAL.AdjustTiming (pins, driveEdge, FloatM(200e-9));
        newTiming = DIGITAL.GetTiming (pins, driveEdge);
        CHECK_CLOSE (newTiming, UTL::FloatM1D(10, 200e-9), 1e-9); 
        resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterAdjustTiming"))
            RunTime.Breakpoint("AfterAdjustTiming", StringS("AdjustTiming Expect Pass"));
    
        // ---------------------------------------------------------------------------
        // Verify AdjustPeriod/GetPeriod. Program Period to fail value 
        // ---------------------------------------------------------------------------
       DIGITAL.AdjustPeriod ("WFTable1.T0", FloatM(90e-9));
       FloatM newPeriod = DIGITAL.GetPeriod("WFTable1.T0");
       CHECK_CLOSE (newPeriod, UTL::FloatM(90e-9), 1e-9);
       expectedVal = 90e-9;
       measGB = 1e-9;
       FloatM LLimitM(expectedVal - measGB), ULimitM(expectedVal + measGB);
       resultM = DLOG.Value(pins, newPeriod, LLimitM, ULimitM, "S", "AdjustPeriod"); 
       CHECK(resultM == TM_PASS);

        resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_FAIL);
        DlogMsg = ActiveBurst;
        DlogMsg += " Adjust Period";
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (RunTime.BreakpointActive("AfterAdjustPeriod"))
            RunTime.Breakpoint("AfterAdjustPeriod", StringS("AdjustPeriod Expect Fail"));
    
        DIGITAL.AdjustPeriod ("WFTable1.T0", FloatM(500e-9));
        newPeriod = DIGITAL.GetPeriod("WFTable1.T0");
        CHECK_CLOSE (newPeriod, UTL::FloatM(500e-9), 1e-9);
        resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterAdjustTiming"))
            RunTime.Breakpoint("AfterAdjustTiming", StringS("AdjustPeriod Expect Pass"));
    
        // ---------------------------------------------------------------------------
        // Verify AdjustFrequency. Program frequency to fail value
        // ---------------------------------------------------------------------------
        DIGITAL.AdjustFrequency ("WFTable1.T0", FloatM(1.0/50e-9));
        FloatM newFrequency = DIGITAL.GetFrequency("WFTable1.T0");
        CHECK_CLOSE (newFrequency, UTL::FloatM(1/50e-9), 1e3);
        expectedVal = 1/50e-9;
        measGB = 1e3;
        FloatM LLimitM2(expectedVal - measGB), ULimitM2(expectedVal + measGB);
        resultM = DLOG.Value(pins, newFrequency, LLimitM2, ULimitM2, "Hz", "AdjustFrequency"); 
        CHECK(resultM == TM_PASS);
 
        resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_FAIL);
        DlogMsg = ActiveBurst;
        DlogMsg += " Adjust Frequency";
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if (RunTime.BreakpointActive("AfterAdjustFrequency"))
            RunTime.Breakpoint("AfterAdjustFrequency", StringS("AdjustFrequency Expect Fail"));
    
        DIGITAL.AdjustFrequency ("WFTable1.T0", FloatM(1.0/500e-9));
        newFrequency = DIGITAL.GetFrequency("WFTable1.T0");
        CHECK_CLOSE (newFrequency, UTL::FloatM(1/500e-9), 1e3);
        resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterAdjustFrequency"))
            RunTime.Breakpoint("AfterAdjustFrequency", StringS("AdjustFrequency Expect Pass"));


    }
    
    // Disconnect the DIGITAL
    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);

    cout << "End of TEST(TimingExceptions)" << endl;  
    
}
//----------------------------------------------------------------------------

TEST(MidBand_Valid)
{
    OpVar op_var = OpVar::Find("En_MidBandValid");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping MidBand_Valid Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(MidBand_Valid)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setup_objects ("TestGroup_MV", "ACMask" , "DCMask", "PatSetup_MV", "BasicLevels");
    CHECK(setup_objects.Valid());

    EnableLookbackFails();
    PinML DrivePins("AllDrivePins"), ComparePins("AllComparePins"), AllPins("AllPins");                            
    
    
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);

    StringS DlogMsg;
    
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing MidBand_Valid Functional Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;


    ActiveBurst = "Burst_MV";
    TMResultM  resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterMidBandValid"))
        RunTime.Breakpoint("AfterMidBandValid", ActiveBurst);
    
    UnsignedM ExpectedCycleCount = 10;
    UnsignedM ActualCycleCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK (CheckFailCounter (ComparePins,"", 0)  == true);    
    CHECK (CheckFailFlag (ComparePins,"", false)  == true);
    
    //Do AdjustTiming on LHX and M edges to makes sure they don't get compressed together

    StringS EdgeLHX("WFTable0_MV.WTR0.Compare.Data");
    StringS EdgeM("WFTable0_MV.WTR1.Compare.Data");
    PinML pins("AllComparePins");
    DIGITAL.AdjustTiming (pins, EdgeLHX, FloatM(600e-9));
    DIGITAL.AdjustTiming (pins, EdgeM, FloatM(600e-9));
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterMidBandValid"))
        RunTime.Breakpoint("AfterMidBandValid", ActiveBurst);
    
    
    // Disconnect the DIGITAL
    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);

    cout << "End of TEST(MidBand_Valid)" << endl;    
 
}
//----------------------------------------------------------------------------

TEST(StoredStates)
{
    OpVar op_var = OpVar::Find("En_StoredStates");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping StoredStates Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(StoredStates)" << endl;    
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setup_objects ("TestGroup_StoredStates", "ACMask" , "DCMask", "PatSetup_BasicFunctional", "BasicLevels");
    CHECK(setup_objects.Valid());

    EnableLookbackFails();
    PinML DrivePins("AllDrivePins"), ComparePins("AllComparePins"), AllPins("AllPins");                            
    
    
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.SetTimeout(2);

    StringS DlogMsg;

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing SSOffPass Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    PinML PDPins("AllComparePins");    
    EV_CURTP -> SetSSFlag(FALSE);                           // shut off stored states
    ClearPDTiming(PDPins);                                  // clear out the timing in the hardware
    ActiveBurst = "BasicFuncBurst";
    
    EVO_PatSetup* setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("PatSetup_BasicFunctional", EV_PAT_SETUP));    
    setup -> LoadTiming();                                  // reload timing with SS off
      
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID,UTL_VOID, ER_PASS);
    CHECK(resultM == TM_PASS);
    
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing SSOnPass1 Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    EV_CURTP -> SetSSFlag(TRUE);                           // turn on stored states
    ClearPDTiming(PDPins);                                  // clear out the timing in the hardware    
    ActiveBurst = "BasicFuncBurst";
    setup -> LoadTiming();  // reload timing with SS on  
                                        
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing SSOnPass2 Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ClearPDTiming(PDPins);                                  // clear out the timing in the hardware    
    ActiveBurst = "BasicFuncBurst";
    setup -> LoadTiming();                                  // reload timing      
                                        
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing SSOffFail Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    EV_CURTP -> SetSSFlag(FALSE);                           // shut off stored states
    ClearPDTiming(PDPins);                                  // clear out the timing in the hardware 
    setup -> LoadTiming();                                  // reload timing with SS off
      
    ActiveBurst = "BasicFuncBurst_ForcedFail";
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    CHECK (CheckFailCounter ("C01","", 3)  == true); 
    CHECK (CheckFailCounter ("C06","", 2)  == true);
    CHECK (CheckFailCounter ("C10","", 1)  == true);
    CHECK (CheckFailCounter ("AllComparePins-C01-C06-C10","", 0)  == true);
    
    CHECK (CheckFailFlag ("C01+C06+C10","", true)  == true); 
    CHECK (CheckFailFlag ("AllComparePins-C01-C06-C10","", false)  == true);


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing SSOnFail1 Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    EV_CURTP -> SetSSFlag(TRUE);                           // turn on stored states
    ClearPDTiming(PDPins);                                  // clear out the timing in the hardware   
    setup -> LoadTiming();                                  // reload timing with SS on
      
    ActiveBurst = "BasicFuncBurst_ForcedFail";
    
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    CHECK (CheckFailCounter ("C01","", 3)  == true); 
    CHECK (CheckFailCounter ("C06","", 2)  == true);
    CHECK (CheckFailCounter ("C10","", 1)  == true);
    CHECK (CheckFailCounter ("AllComparePins-C01-C06-C10","", 0)  == true);
    
    CHECK (CheckFailFlag ("C01+C06+C10","", true)  == true); 
    CHECK (CheckFailFlag ("AllComparePins-C01-C06-C10","", false)  == true);

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing SSOnFail2 Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ClearPDTiming(PDPins);                                  // clear out the timing in the hardware    
    setup -> LoadTiming();                                  // reload timing with SS on
      
    ActiveBurst = "BasicFuncBurst_ForcedFail";
    
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);
    CHECK (CheckFailCounter ("C01","", 3)  == true); 
    CHECK (CheckFailCounter ("C06","", 2)  == true);
    CHECK (CheckFailCounter ("C10","", 1)  == true);
    CHECK (CheckFailCounter ("AllComparePins-C01-C06-C10","", 0)  == true);
    
    CHECK (CheckFailFlag ("C01+C06+C10","", true)  == true); 
    CHECK (CheckFailFlag ("AllComparePins-C01-C06-C10","", false)  == true);
    
    
    // Disconnect the DIGITAL
    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);

    cout << "End of TEST(StoredStates)" << endl;  
 
}
//----------------------------------------------------------------------------

TEST(TerminationsCheck)
{
    OpVar op_var = OpVar::Find("En_Terminations");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping Terminations Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(TerminationsCheck)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setup_objects ("TestGroup_BasicFunctional", "ACMask" , "DCMask", "PatSetup_TermCheck", "BasicLevels");
    CHECK(setup_objects.Valid());
    
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing TerminationsCheck Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    CHECK (CheckLoadMode    ("C01+C03+C05+C07",  "", DIGITAL_LD_MODE_ACTIVE_LOAD)      == true);
    CHECK (CheckLoadMode    ("C02+C04+C06+C08",  "", DIGITAL_LD_MODE_RLOAD)      == true);
    CHECK (CheckLoadMode    ("C09+C10",  "", DIGITAL_LD_MODE_OFF)      == true);
    DIGITAL.SetLoadMode ("C09+C10", DIGITAL_LD_MODE_RLOAD);
    CHECK (CheckLoadMode    ("C09+C10",  "", DIGITAL_LD_MODE_RLOAD)      == true);
    DIGITAL.SetLoadMode ("C09+C10", DIGITAL_LD_MODE_ACTIVE_LOAD);
    CHECK (CheckLoadMode    ("C09+C10",  "", DIGITAL_LD_MODE_ACTIVE_LOAD)      == true);
    DIGITAL.SetLoadMode ("C09+C10", DIGITAL_LD_MODE_OFF);
    CHECK (CheckLoadMode    ("C09+C10",  "", DIGITAL_LD_MODE_OFF)      == true);
    cout << endl << "End of TEST(TerminationsCheck)" << endl;
}

