/************************************************************************* \
* (c) Copyright 2024-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// viVi100DmmEUTLIB.cpp
//-----------------------------------------------------------------------------

#include "../../viVi100UT.h" 
#include "BaseObjSupport.h" // to enable utl_sites in the measure test block - site loop tests
#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "cosmlib/numeric/EngValue.h" // for SecondsValue

#undef PrintTestName // use local newer one taking in bool
#define PrintTestName(doNotSkipFlag) \
    LTXC::UT_DEBUG::PrologueEpilogue prologueEpilogue(__FILE__, __LINE__, __CLASS_NAME__, doNotSkipFlag); \
    if (!prologueEpilogue.mEnabled) return;

using namespace LTXC::VI100_SUP_LIB;
using namespace VI100_VI_UT;

//#define DEBUG_FOCUSCALIBRATION
namespace {
    /* verbose levels:
       0 - test names
       1 - fail + all of above
       2 - subtest names + all of above
       3 - subtest3 names + cout objects + all of above
       4 - all calls + P/F + all of above
       5 - expected vs actual + all of above
    */

    // false = skip test      true = run test
    bool DEF_TEST_OPTION(true);
    bool IsTestAdapterboard(true); // do not disable
    bool IsTestDefaultPostLoad(DEF_TEST_OPTION);
    bool IsTestNegative(DEF_TEST_OPTION);
    bool IsTestNegativeSeqRecording(DEF_TEST_OPTION);
    bool IsTestNoOp(DEF_TEST_OPTION);
    bool IsTestSysConnectBasic(DEF_TEST_OPTION);
    bool IsTestSysConnectComplex(DEF_TEST_OPTION);
    bool IsTestSysSmartConnect(DEF_TEST_OPTION);
    bool IsTestNegativeFocusCalDefinition(DEF_TEST_OPTION);
    bool IsTestFocusCalValidationAgainstUserPreSetup(DEF_TEST_OPTION);
    bool IsTestFocusCalSetActiveCalCheck(DEF_TEST_OPTION);
    bool IsTestFocusCalibration(DEF_TEST_OPTION);
    bool IsTestFocusCalSetActiveCalExec(DEF_TEST_OPTION);
    bool IsTestFocusCalSetActiveCalCheckAndExec(DEF_TEST_OPTION); // Not Ready Yet

    // MVD ranges: unipolar 3V, bipolar 3V, 6V
    double constexpr mvdRange[] = {3.0, 3.0, 6.0};
    // FV ranges: 2.5V, 5V, 10V, 25V, 50V, 100V
    double constexpr fvRange[] = {2.5, 5.0, 10.0, 25.0, 50.0, 100.0};
    // MV ranges: 1.25V, 2.5V, 5V, 10V, 25V, 50V, 100V
    double constexpr mvRange[] = {1.25, 2.5, 5.0, 10.0, 25.0, 50.0, 100.0};

#ifdef DEBUG_FOCUSCALIBRATION
    UTL_CalibrationManager const &calMgr(*UTL_CalibrationManager::GetVIInstance());
#endif
}

//------------------------------------------------------------------------------
// Check Adapterboard
//------------------------------------------------------------------------------
TEST(Adapterboard)
{
    PrintTestName(IsTestAdapterboard);

    // Check if the current active adapterboard is the one needed and set it active if necessary
    const StringS needAdapterboard(isDxV()? "AdapterBoard_vi100DxVConnectToDmm" : "AdapterBoard_vi100DMDxConnectToDmm");
    if(isDxV()) SetActiveAdapterboard("AdapterBoard_vi100DxVConnectToDmm");
    StringS activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
    const Adapterboard desiredAdapterboard = Adapterboard::Find(needAdapterboard);
    CHECK(desiredAdapterboard.Valid());
    if ( !desiredAdapterboard.Valid() ) {
        VERBOSE_TEXT(std::cout << "Aborting - Can't find valid required Adapterboard " << needAdapterboard << std::endl);
        return;
    }
    if ( activeAdapterboard != needAdapterboard ) {
        SetActiveAdapterboard(needAdapterboard);
        activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
        if ( activeAdapterboard != desiredAdapterboard.GetName() ) {
            VERBOSE_TEXT(std::cout << "Aborting - Failed to activate required Adapterboard " << needAdapterboard << std::endl);
            return;
        }
    }

    // FIXME: InitInstanceMap(); // Do not by-pass this call (calls UTL_DRIVER_EVENT_PROGRAM_PINMAP)

    // FCM_CSR.CAL_BYPASS default is 0, set it to 1, keep the same behavior as HUT,
    // no need to set FCM_CSR.CAL_BYPASS back to 0 after running EUT, because simulator restarts every time.
    LTXC::VI100_SUP_LIB::enableCalBypass();
}

//------------------------------------------------------------------------------
//  Sanity tests of SYSTEM Connect related API 
//------------------------------------------------------------------------------
TEST(DefaultPostLoad)
{
    PrintTestName(IsTestDefaultPostLoad);

    const PinML all_vi100_pins_A     ("All_vi100_pins_A");
    const PinML All_vi100_shared_pins("All_vi100_shared_pins");
    const PinML dmm_Pin("dmm_pin1");
    VERBOSE_CHECK(checkEqual(all_vi100_pins_A,      CONNECT_OFF, SYS.GetConnectState(all_vi100_pins_A)));
    VERBOSE_CHECK(checkEqual(All_vi100_shared_pins, CONNECT_OFF, SYS.GetConnectState(All_vi100_shared_pins)));
    VERBOSE_CHECK(checkEqual(dmm_Pin,               CONNECT_OFF, SYS.GetConnectState(dmm_Pin)));
}

//------------------------------------------------------------------------------
// Negative test of DMM routines
//------------------------------------------------------------------------------
TEST(Negative)
{
    PrintTestName(IsTestNegative);

    const PinML vi100_pin1_A("vi100_pin1_A");
    const PinML vi100_pin2_A("vi100_pin2_A");
    const PinML vi100_pin3_A("vi100_pin3_A");
    const PinML vi100_pin4_A("vi100_pin4_A");
    const PinML vi100_pin9_A("vi100_pin9_A");
    const PinML vi100_pin10_A("vi100_pin10_A");
    const PinML vi100_pin16_A("vi100_pin16_A");
    const PinML vi100_pin17_A("vi100_pin17_A");
    const PinML vi100_different_slot_pin11_A("vi100_different_slot_pin11_A");
    const PinML vi100_different_slot_pin12_A("vi100_different_slot_pin12_A");
    const PinML vis16_pin1("vis16_pin1");
    const PinML vis16_pin2("vis16_pin2");
    const PinML dmmPin("dmm_pin1");
    const Sites savedSites(ActiveSites);

    PinML const& vi100_32_testPin(vi100_pin1_A);
    PinML const& vi100_32_refPin(vi100_pin2_A);
    PinML const& vi100_32_multiTestPins(vi100_pin1_A + vi100_pin3_A);
    PinML const& vi100_32_multiRefPins (vi100_pin2_A + vi100_pin4_A);

    SiteSetRestore siteSetRestore(*savedSites.Begin());
    NEGATIVE(SYS.Connect(vi100_32_multiTestPins, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH,     dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_32_refPin));
    RunTime.SetActiveSites(savedSites);
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH,     dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_32_refPin));
    RunTime.SetActiveSites(*savedSites.Begin());
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH,     vis16_pin1,       SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_32_refPin));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH,     vi100_pin2_A,     SYS_PATH_INSTRUMENT_REPLACE, SYS_DMM_MODE_MEASURE_V,   vi100_32_refPin));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT,         SYS_VI_MODE_DIFF_HIGH,     dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_32_refPin));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_DUT,                SYS_VI_MODE_DIFF_HIGH,     dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_32_refPin));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_RIPPLE,             SYS_VI_MODE_DIFF_HIGH,     dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_32_refPin));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_LOCAL,              SYS_VI_MODE_DIFF_HIGH,     dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_32_refPin));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_LOCAL,         dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_32_refPin));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_REMOTE,        dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_32_refPin));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_REMOTE_HIZ,    dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_32_refPin));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_VM,            dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_32_refPin));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF,          dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_32_refPin));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH,     dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_I,   vi100_32_refPin));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH,     dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_R2W, vi100_32_refPin));
    // Regarding SYS_DMM_MODE_MEASURE_R4W: Currently, the driver cannot report an error, but we'll provide clarification in the online help that VI100 only supports 
    // NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH,     dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_R4W,    vi100_32_refPin));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH,     dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vis16_pin2));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH,     dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_32_multiRefPins));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE,            dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_32_refPin));
    NEGATIVE(SYS.Connect(vi100_32_testPin,       SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH,     dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   UTL_VOID));
    NEGATIVE(SYS.Connect(vi100_pin1_A,           SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH,     dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_pin3_A));
    NEGATIVE(SYS.Connect(vi100_pin16_A,          SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH,     dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_pin17_A));
    NEGATIVE(SYS.Connect(vi100_pin1_A,           SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_CME_HIGH, dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   vi100_pin2_A));
    NEGATIVE(SYS.Connect(vi100_pin1_A,           SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_CME_HIGH, dmmPin,           SYS_PATH_INSTRUMENT,         SYS_DMM_MODE_MEASURE_V,   UTL_VOID));

    subTestHeader("Calling VI.Initialize on a system connected slot");
    {
        VERBOSE(SYS.Connect(vi100_pin1_A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, vi100_pin2_A));
        NEGATIVE(VI.Initialize(vi100_pin1_A));
        VERBOSE_CHECK(checkEqual(dmmPin,          CONNECT_ON,  SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_pin1_A, CONNECT_ON,  SYS.GetConnectState(vi100_pin1_A)));
        VERBOSE_CHECK(checkEqual(vi100_pin2_A, CONNECT_ON,  SYS.GetConnectState(vi100_pin2_A)));
        NEGATIVE(VI.Initialize(vi100_pin2_A));
        VERBOSE_CHECK(checkEqual(dmmPin,          CONNECT_ON,  SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_pin1_A, CONNECT_ON,  SYS.GetConnectState(vi100_pin1_A)));
        VERBOSE_CHECK(checkEqual(vi100_pin2_A, CONNECT_ON,  SYS.GetConnectState(vi100_pin2_A)));
        NEGATIVE(VI.Initialize(vi100_pin3_A));
        VERBOSE_CHECK(checkEqual(dmmPin,          CONNECT_ON,  SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_pin1_A, CONNECT_ON,  SYS.GetConnectState(vi100_pin1_A)));
        VERBOSE_CHECK(checkEqual(vi100_pin2_A, CONNECT_ON,  SYS.GetConnectState(vi100_pin2_A)));
        VERBOSE(SYS.DisconnectAll());
    }

    subTestHeader("Negative tests of the smart connection");
    {
        VERBOSE (SYS.Connect(vi100_pin1_A,                 SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE, dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V));
        NEGATIVE(SYS.Connect(vi100_different_slot_pin11_A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE, dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V));
        VERBOSE(SYS.DisconnectAll());
    }

    RunTime.SetActiveSites(savedSites);
}

//------------------------------------------------------------------------------
// Negative sequence recording
//------------------------------------------------------------------------------
TEST(NegativeSeqRecording)
{
    PrintTestName(IsTestNegativeSeqRecording);

    const PinML vi100_pin1_A("vi100_pin1_A");
    const PinML dmmPin("dmm_pin1");
    subTestHeader("SEQ recording incompatible API's");
    VERBOSE(SEQ.DeleteAll());
    VERBOSE(SEQ.BeginRecording("VI100_VI_Negative_Seq_Test"));
    NEGATIVE(SYS.Connect(vi100_pin1_A, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE, dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V));
    VERBOSE(SEQ.EndRecording());
    VERBOSE(SEQ.DeleteAll());
}

//------------------------------------------------------------------------------
// Test SYS API's which are no operation in certain specific conditions. Calling these API's in those conditions will not change values and will not report error.
//------------------------------------------------------------------------------
TEST(NoOp)
{
    PrintTestName(IsTestNoOp);

    const PinML all_vi100_pins_A("All_vi100_pins_A");
    const PinM dmm_Pin("dmm_pin1");
    
    subTestHeader("SYS.Disconnect");
    SYS.Disconnect(dmm_Pin, all_vi100_pins_A);
    subTestHeader("SYS.DisconnectAll");
    SYS.DisconnectAll(); // This call to SYS.DisconnectAll() should behave like a NO-OP

    subTestHeader("ExtendedValidation Warning Test");
    {
        RestoreExtendedValidation restoreExtendedValidation;
        setExtendedValidation(true);
        // Wrapped in NEGATIVE to assist in debugging where the warning is issued.
        subTestHeader("SYS.Disconnect");
        NEGATIVE(SYS.Disconnect(dmm_Pin, all_vi100_pins_A));
        subTestHeader("SYS.DisconnectAll");
        NEGATIVE(SYS.DisconnectAll(););
    }
    subTestHeader("ExtendedValidation Warning Test--END");

    subTestHeader("Redefine a fully defined cal context");
    {
        const PinML pin2_A("vi100_pin2_A");
        StringS const fullyDefinedCalCxt("FullyDefinedCalCxt");
        PinML const testPin("vi100_pin2_A+vi100_pin18_B");
        PinML const refPin("vi100_pin3_B+vi100_pin17_A");
        VERBOSE(VI.DefineCalibration(fullyDefinedCalCxt, dmm_Pin));
        VERBOSE(VI.AddCalibrationRow(fullyDefinedCalCxt, testPin, VI_CALIBRATION_MODE_FV, 0.99, 1.01));
        VERBOSE(VI.AddCalibrationRow(fullyDefinedCalCxt, testPin, VI_CALIBRATION_MODE_MV, 0.99, 1.01));
        VERBOSE(VI.AddCalibrationRow(fullyDefinedCalCxt, testPin, refPin, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
        VERBOSE(VI.EndCalibration(fullyDefinedCalCxt));
        VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(fullyDefinedCalCxt)));
        NEGATIVE(VI.EndCalibration(fullyDefinedCalCxt)); // redefine fully defined cal context
        VERBOSE(VI.DeleteCalibration(fullyDefinedCalCxt));
    }
}

//------------------------------------------------------------------------------
//  Sanity tests of SYSTEM Connect related API 
//------------------------------------------------------------------------------
TEST(SysConnectBasic)
{
    PrintTestName(IsTestSysConnectBasic);

    const PinML vi100_32_testPin("vi100_pin1_A");
    const PinML vi100_32_refPin("vi100_pin2_A");
    const PinML vi100_32_unused_testPin("vi100_pin3_A");
    const PinML vi100_32_unused_refPin("vi100_pin4_A");
    const PinML dmmPin("dmm_pin1");
    const PinML emptyPin("");
    const Sites savedSites(ActiveSites);

    SiteSetRestore siteSetRestore(*savedSites.Begin());
    subTestHeader("Something is connected and request is for something different that is not connected");
    {
        VERBOSE(SYS.Connect(vi100_32_testPin, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dmmPin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, vi100_32_refPin));
        VERBOSE_CHECK(checkEqual(dmmPin,                  CONNECT_ON,  SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin,        CONNECT_ON,  SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,         CONNECT_ON,  SYS.GetConnectState(vi100_32_refPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_unused_testPin, CONNECT_OFF, SYS.GetConnectState(vi100_32_unused_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_unused_refPin,  CONNECT_OFF, SYS.GetConnectState(vi100_32_unused_refPin)));

        VERBOSE(SYS.Disconnect(vi100_32_unused_testPin, vi100_32_unused_refPin));
        VERBOSE_CHECK(checkEqual(dmmPin,                  CONNECT_ON,  SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin,        CONNECT_ON,  SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,         CONNECT_ON,  SYS.GetConnectState(vi100_32_refPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_unused_testPin, CONNECT_OFF, SYS.GetConnectState(vi100_32_unused_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_unused_refPin,  CONNECT_OFF, SYS.GetConnectState(vi100_32_unused_refPin)));
    }

    subTestHeader("Disconnection of a connection");
    {
        VERBOSE(SYS.Disconnect(vi100_32_testPin, dmmPin));
        VERBOSE_CHECK(checkEqual(dmmPin,                  CONNECT_OFF, SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin,        CONNECT_OFF, SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,         CONNECT_OFF, SYS.GetConnectState(vi100_32_refPin)));

        VERBOSE(SYS.Connect(vi100_32_testPin, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dmmPin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, vi100_32_refPin));
        VERBOSE_CHECK(checkEqual(dmmPin,                  CONNECT_ON,  SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin,        CONNECT_ON,  SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,         CONNECT_ON,  SYS.GetConnectState(vi100_32_refPin)));

        VERBOSE(SYS.Disconnect(dmmPin, vi100_32_testPin));
        VERBOSE_CHECK(checkEqual(dmmPin,                  CONNECT_OFF, SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin,        CONNECT_OFF, SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,         CONNECT_OFF, SYS.GetConnectState(vi100_32_refPin)));

        VERBOSE(SYS.Connect(vi100_32_testPin, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dmmPin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, vi100_32_refPin));
        VERBOSE_CHECK(checkEqual(dmmPin,                  CONNECT_ON,  SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin,        CONNECT_ON,  SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,         CONNECT_ON,  SYS.GetConnectState(vi100_32_refPin)));

        VERBOSE(SYS.Disconnect(vi100_32_refPin, dmmPin));
        VERBOSE_CHECK(checkEqual(dmmPin,                  CONNECT_OFF, SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin,        CONNECT_OFF, SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,         CONNECT_OFF, SYS.GetConnectState(vi100_32_refPin)));

        VERBOSE(SYS.Connect(vi100_32_testPin, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dmmPin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, vi100_32_refPin));
        VERBOSE_CHECK(checkEqual(dmmPin,                  CONNECT_ON,  SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin,        CONNECT_ON,  SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,         CONNECT_ON,  SYS.GetConnectState(vi100_32_refPin)));

        VERBOSE(SYS.Disconnect(dmmPin, vi100_32_refPin));
        VERBOSE_CHECK(checkEqual(dmmPin,                  CONNECT_OFF, SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin,        CONNECT_OFF, SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,         CONNECT_OFF, SYS.GetConnectState(vi100_32_refPin)));

        VERBOSE(SYS.Connect(vi100_32_testPin, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dmmPin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, vi100_32_refPin));
        VERBOSE_CHECK(checkEqual(dmmPin,                  CONNECT_ON,  SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin,        CONNECT_ON,  SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,         CONNECT_ON,  SYS.GetConnectState(vi100_32_refPin)));

        VERBOSE(SYS.Disconnect(vi100_32_testPin, vi100_32_refPin)); // No-op
        VERBOSE_CHECK(checkEqual(dmmPin,                  CONNECT_ON,  SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin,        CONNECT_ON,  SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,         CONNECT_ON,  SYS.GetConnectState(vi100_32_refPin)));

        VERBOSE(SYS.Disconnect(vi100_32_refPin, vi100_32_testPin)); // No-op
        VERBOSE_CHECK(checkEqual(dmmPin,                  CONNECT_ON,  SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin,        CONNECT_ON,  SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,         CONNECT_ON,  SYS.GetConnectState(vi100_32_refPin)));

        VERBOSE(SYS.DisconnectAll());
        VERBOSE_CHECK(checkEqual(dmmPin,                  CONNECT_OFF, SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin,        CONNECT_OFF, SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,         CONNECT_OFF, SYS.GetConnectState(vi100_32_refPin)));
    }

    subTestHeader("Extended validation tests of SYS.Disconnect()");
    {
        RestoreExtendedValidation restoreExtendedValidation;
        setExtendedValidation(true);

        VERBOSE(SYS.Connect(vi100_32_testPin, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dmmPin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, vi100_32_refPin));
        VERBOSE_CHECK(checkEqual(dmmPin,           CONNECT_ON,  SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin, CONNECT_ON,  SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,  CONNECT_ON,  SYS.GetConnectState(vi100_32_refPin)));
        
        NEGATIVE(SYS.Disconnect(vi100_32_testPin,        vi100_32_refPin));
        NEGATIVE(SYS.Disconnect(vi100_32_refPin,         vi100_32_testPin)); 
        NEGATIVE(SYS.Disconnect(vi100_32_unused_testPin, vi100_32_unused_refPin));
        NEGATIVE(SYS.Disconnect(dmmPin,                  vi100_32_testPin+vi100_32_refPin));
        RunTime.SetActiveSites(savedSites);
        NEGATIVE(SYS.Disconnect(dmmPin,                  emptyPin));
        // VERBOSE (SYS.Disconnect(dmmPin,                  vi100_32_testPin));
        // The connect state should be CONNECT_OFF, but the registers are still in connected state. (It will be fixed in a further sustaining SPR.)

        VERBOSE(SYS.DisconnectAll());
        VERBOSE_CHECK(checkEqual(dmmPin,           CONNECT_OFF, SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin, CONNECT_OFF, SYS.GetConnectState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_refPin,  CONNECT_OFF, SYS.GetConnectState(vi100_32_refPin)));
    }

    subTestHeader("Check the disconnection with no effect to VI.Connect()");
    {
        VERBOSE(VI.Connect(vi100_32_testPin, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE(VI.Gate(vi100_32_testPin, VI_GATE_ON));

        VERBOSE(SYS.Connect(vi100_32_testPin, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dmmPin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, vi100_32_refPin));
        VERBOSE(SYS.Disconnect(dmmPin, vi100_32_testPin));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin, VI_GATE_ON,     VI.GetGateState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin, VI_MODE_REMOTE, VI.GetConnectMode(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin, VI_TO_DUT,      VI.GetConnectPath(vi100_32_testPin)));

        VERBOSE(SYS.Connect(vi100_32_testPin, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH, dmmPin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, vi100_32_refPin));
        VERBOSE(SYS.DisconnectAll());
        VERBOSE_CHECK(checkEqual(vi100_32_testPin, VI_GATE_ON,     VI.GetGateState(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin, VI_MODE_REMOTE, VI.GetConnectMode(vi100_32_testPin)));
        VERBOSE_CHECK(checkEqual(vi100_32_testPin, VI_TO_DUT,      VI.GetConnectPath(vi100_32_testPin)));

        VERBOSE(VI.Gate(vi100_32_testPin, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Disconnect(vi100_32_testPin));
    }
    RunTime.SetActiveSites(savedSites);
}

//------------------------------------------------------------------------------
// Tests SYSTEM API and registers related to connecting to DMM.
//------------------------------------------------------------------------------
TEST(SysConnectComplex)
{
    PrintTestName(IsTestSysConnectComplex);

    using namespace LTXC::THCTL::SEG2::THC;
    using namespace SEG0::CPIN;
    using namespace SEG1::VIC;
    const unsigned int thcSegment(2);

    const PinML vi100_pin1_A("vi100_pin1_A");
    const PinML vi100_pin2_A("vi100_pin2_A");
    const PinML vi100_shared_pin20_A("vi100_shared_pin20_A");
    const PinML vi100_shared_pin21_A("vi100_shared_pin21_A");
    const PinML dmmPin("dmm_pin1");
    const Sites savedSites(ActiveSites);

    struct SysConnectTestStruct {
        const PinML&          testPin;
        const PinML&          refPin;
        const bool            isSharedPin;
        const SYSConnectModeS sysConnectMode;
        const unsigned        regTestPinHSCAL;
        const unsigned        regTestPinLSCAL;
        const unsigned        regTestPinHSCLS;
        const unsigned        regRefPinHSCAL;
        const unsigned        regRefPinLSCAL;
        const unsigned        regRefPinHSCLS;        

        SysConnectTestStruct(const PinML& testPin, const PinML& refPin, const bool isSharedPin, const SYSConnectModeS sysConnectMode, const unsigned regTestPinHSCAL, const unsigned regTestPinLSCAL, const unsigned regTestPinHSCLS, const unsigned regRefPinHSCAL, const unsigned regRefPinLSCAL, const unsigned regRefPinHSCLS) :
            testPin(testPin), refPin(refPin), isSharedPin(isSharedPin), sysConnectMode(sysConnectMode), regTestPinHSCAL(regTestPinHSCAL), regTestPinLSCAL(regTestPinLSCAL), regTestPinHSCLS(regTestPinHSCLS), regRefPinHSCAL(regRefPinHSCAL), regRefPinLSCAL(regRefPinLSCAL), regRefPinHSCLS(regRefPinHSCLS) {}

        std::string print() const {
            static std::stringstream strs;
            strs.str(""); strs.clear();
            strs << " SYSConnectMode " << sysConnectMode <<
                " TestPin "  << testPin  <<
                " RefPin "   << refPin;
            return strs.str();
        };
    };

    std::vector<SysConnectTestStruct> sysConnectTestStructs = {
        // testPin             refPin                isSharedPin  SYSConnectMode            regTestPinHSCAL regTestPinLSCAL regTestPinHSCLS regRefPinHSCAL regRefPinLSCAL regRefPinHSCLS
        {vi100_pin1_A,         vi100_pin2_A,         false,       SYS_VI_MODE_DIFF_HIGH,                 0,              1,              1,             1,             1,             0},
        {vi100_shared_pin20_A, vi100_shared_pin21_A, true,        SYS_VI_MODE_DIFF_HIGH,                 0,              1,              1,             1,             1,             0},
        {vi100_pin1_A,         vi100_pin2_A,         false,       SYS_VI_MODE_DIFF_CME_HIGH,             0,              1,              0,             1,             1,             1},
        {vi100_shared_pin20_A, vi100_shared_pin21_A, true,        SYS_VI_MODE_DIFF_CME_HIGH,             0,              1,              0,             1,             1,             1},
        {vi100_pin1_A,         vi100_pin2_A,         false,       SYS_VI_MODE_SE,                        0,              0,              1,             1,             1,             1},
        {vi100_shared_pin20_A, vi100_shared_pin21_A, true,        SYS_VI_MODE_SE,                        0,              0,              1,             1,             1,             1},
    };

    for (SysConnectTestStruct test : sysConnectTestStructs) {
        
        subTestHeader(test.print());

        PinML const& testPin(test.testPin);
        PinML const& refPin(test.refPin);
        PinML const& pinsAll(testPin + refPin);
        int slot(0);
        int thctlSlot(0);
        utl_IPinML iPinML (UTL_GetInternalPinML(testPin));
        Core::Resource   pinRsrc(iPinML.GetFilteredTesterBusResource());
        SlotRsrcIter     slotItr(pinRsrc);
        
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            SiteSetRestore siteSetRestore(site);

            iPinML = UTL_GetInternalPinML(testPin);
            pinRsrc = iPinML.GetFilteredTesterBusResource();
            slotItr = SlotRsrcIter(pinRsrc);
            slot      = (*slotItr).getSlotId();
            thctlSlot = slot / 32 * 32 + 30;

            VERBOSE(VI.Connect(pinsAll, VI_TO_DUT, VI_MODE_REMOTE));
            VERBOSE(VI.Gate(pinsAll, VI_GATE_ON));

            VERBOSE_CHECK(checkRegister(slot, SegmentInfo::CPIN_SEG_INDEX, "CALBUS", CALBUS, {
                { CALBUS_HS, CALBUS_HS_OFFSET, 0 },
                { CALBUS_LS, CALBUS_LS_OFFSET, 0 },
            }));
            VERBOSE_CHECK(checkRegister(thctlSlot, thcSegment, "TH_DC_DMM", TH_DC_DMM, {
                { TH_DC_DMM_O_BHS_DHF, TH_DC_DMM_O_BHS_DHF_OFFSET, 0 },
                { TH_DC_DMM_O_BLS_DLF, TH_DC_DMM_O_BLS_DLF_OFFSET, 0 },
            }));
            VERBOSE_CHECK(checkRegister(testPin, "SW_CAL", SW_CAL, {
                { SW_CAL_HS_LS_CAL_L, SW_CAL_HS_LS_CAL_L_OFFSET, 1 },
                { SW_CAL_HS_LS_MUX_0, SW_CAL_HS_LS_MUX_0_OFFSET, 0 },
            }));
            VERBOSE_CHECK(checkRegister(testPin, "IORLY_SE", IORLY_SE, {
                { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, 1 },
                { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, 1 },
                { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, 1 },
            }));
            VERBOSE_CHECK(checkRegister(refPin, "IORLY_SE", IORLY_SE, {
                { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, 1 },
                { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, 1 },
                { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, 1 },
            }));
        }
        // Pin1 = testPin, Pin2 = DMMPin
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            SiteSetRestore siteSetRestore(site);

            iPinML = UTL_GetInternalPinML(testPin);
            pinRsrc = iPinML.GetFilteredTesterBusResource();
            slotItr = SlotRsrcIter(pinRsrc);
            slot      = (*slotItr).getSlotId();
            thctlSlot = slot / 32 * 32 + 30;

            if (test.sysConnectMode == SYS_VI_MODE_DIFF_HIGH) 
                VERBOSE(SYS.Connect(testPin, SYS_PATH_INSTRUMENT_REPLACE, test.sysConnectMode, dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, refPin));
            else if (test.sysConnectMode == SYS_VI_MODE_DIFF_CME_HIGH) 
                VERBOSE(SYS.Connect(testPin, SYS_PATH_INSTRUMENT_REPLACE, test.sysConnectMode, dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, testPin));
            else if (test.sysConnectMode == SYS_VI_MODE_SE) 
                VERBOSE(SYS.Connect(testPin, SYS_PATH_INSTRUMENT_REPLACE, test.sysConnectMode, dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, UTL_VOID));
            else VERBOSE_TEXT(std::cout << "An unexpected SYSConnectMode value was encountered." << std::endl);

            VERBOSE_CHECK(checkEqual(pinsAll, VI_GATE_ON,     VI.GetGateState(pinsAll)));
            VERBOSE_CHECK(checkEqual(pinsAll, VI_MODE_REMOTE, VI.GetConnectMode(pinsAll)));
            VERBOSE_CHECK(checkEqual(pinsAll, VI_TO_DUT,      VI.GetConnectPath(pinsAll)));
            VERBOSE_CHECK(checkEqual(dmmPin,  CONNECT_ON,     SYS.GetConnectState(dmmPin)));
            VERBOSE_CHECK(checkEqual(testPin, CONNECT_ON,     SYS.GetConnectState(testPin)));
            if (test.sysConnectMode == SYS_VI_MODE_DIFF_HIGH) 
                VERBOSE_CHECK(checkEqual(refPin,  CONNECT_ON,     SYS.GetConnectState(refPin)));
            VERBOSE_CHECK(checkRegister(slot, SegmentInfo::CPIN_SEG_INDEX, "CALBUS", CALBUS, {
                { CALBUS_HS, CALBUS_HS_OFFSET, 1 },
                { CALBUS_LS, CALBUS_LS_OFFSET, 1 },
            }));
            VERBOSE_CHECK(checkRegister(thctlSlot, thcSegment, "TH_DC_DMM", TH_DC_DMM, {
                { TH_DC_DMM_O_BHS_DHF, TH_DC_DMM_O_BHS_DHF_OFFSET, 1 },
                { TH_DC_DMM_O_BLS_DLF, TH_DC_DMM_O_BLS_DLF_OFFSET, 1 },
            }));
            VERBOSE_CHECK(checkRegister(testPin, "SW_CAL", SW_CAL, {
                { SW_CAL_HS_LS_CAL_L, SW_CAL_HS_LS_CAL_L_OFFSET, 0 },
                { SW_CAL_HS_LS_MUX_0, SW_CAL_HS_LS_MUX_0_OFFSET, 1 },
            }));
            VERBOSE_CHECK(checkRegister(testPin, "IORLY_SE", IORLY_SE, {
                { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, test.regTestPinHSCAL },
                { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, test.regTestPinLSCAL },
                { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, test.regTestPinHSCLS },
            }));
            VERBOSE_CHECK(checkRegister(refPin, "IORLY_SE", IORLY_SE, {
                { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, test.regRefPinHSCAL },
                { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, test.regRefPinLSCAL },
                { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, test.regRefPinHSCLS },
            }));

            if (!test.isSharedPin) {
                Sites unselectedSites(savedSites);
                unselectedSites -= site;
                RunTime.SetActiveSites(unselectedSites);
                iPinML = UTL_GetInternalPinML(testPin);
                pinRsrc = iPinML.GetFilteredTesterBusResource();
                slotItr = SlotRsrcIter(pinRsrc);
                slot      = (*slotItr).getSlotId();
                thctlSlot = slot / 32 * 32 + 30;

                VERBOSE_CHECK(checkEqual(pinsAll, VI_GATE_ON,     VI.GetGateState(pinsAll)));
                VERBOSE_CHECK(checkEqual(pinsAll, VI_MODE_REMOTE, VI.GetConnectMode(pinsAll)));
                VERBOSE_CHECK(checkEqual(pinsAll, VI_TO_DUT,      VI.GetConnectPath(pinsAll)));
                VERBOSE_CHECK(checkEqual(dmmPin,  CONNECT_OFF, SYS.GetConnectState(dmmPin)));
                VERBOSE_CHECK(checkEqual(testPin, CONNECT_OFF, SYS.GetConnectState(testPin)));
                VERBOSE_CHECK(checkEqual(refPin,  CONNECT_OFF, SYS.GetConnectState(refPin)));
                VERBOSE_CHECK(checkRegister(slot, SegmentInfo::CPIN_SEG_INDEX, "CALBUS", CALBUS, {
                    { CALBUS_HS, CALBUS_HS_OFFSET, 0 },
                    { CALBUS_LS, CALBUS_LS_OFFSET, 0 },
                }));
                if (!isDxV()) {
                    VERBOSE_CHECK(checkRegister(thctlSlot, thcSegment, "TH_DC_DMM", TH_DC_DMM, {
                        { TH_DC_DMM_O_BHS_DHF, TH_DC_DMM_O_BHS_DHF_OFFSET, 0 },
                        { TH_DC_DMM_O_BLS_DLF, TH_DC_DMM_O_BLS_DLF_OFFSET, 0 },
                    }));
                }
                VERBOSE_CHECK(checkRegister(testPin, "SW_CAL", SW_CAL, {
                    { SW_CAL_HS_LS_CAL_L, SW_CAL_HS_LS_CAL_L_OFFSET, 1 },
                    { SW_CAL_HS_LS_MUX_0, SW_CAL_HS_LS_MUX_0_OFFSET, 0 },
                }));
                VERBOSE_CHECK(checkRegister(testPin, "IORLY_SE", IORLY_SE, {
                    { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, 1 },
                    { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, 1 },
                    { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, 1 },
                }));
                VERBOSE_CHECK(checkRegister(refPin, "IORLY_SE", IORLY_SE, {
                    { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, 1 },
                    { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, 1 },
                    { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, 1 },
                }));
                RunTime.SetActiveSites(site);
            }
            iPinML = UTL_GetInternalPinML(testPin);
            pinRsrc = iPinML.GetFilteredTesterBusResource();
            slotItr = SlotRsrcIter(pinRsrc);
            slot      = (*slotItr).getSlotId();
            thctlSlot = slot / 32 * 32 + 30;

            VERBOSE(SYS.Disconnect(testPin, dmmPin));
            VERBOSE_CHECK(checkEqual(pinsAll, VI_GATE_ON,     VI.GetGateState(pinsAll)));
            VERBOSE_CHECK(checkEqual(pinsAll, VI_MODE_REMOTE, VI.GetConnectMode(pinsAll)));
            VERBOSE_CHECK(checkEqual(pinsAll, VI_TO_DUT,      VI.GetConnectPath(pinsAll)));
            VERBOSE_CHECK(checkEqual(dmmPin,  CONNECT_OFF,    SYS.GetConnectState(dmmPin)));
            VERBOSE_CHECK(checkEqual(testPin, CONNECT_OFF,    SYS.GetConnectState(testPin)));
            VERBOSE_CHECK(checkEqual(refPin,  CONNECT_OFF,    SYS.GetConnectState(refPin)));
            VERBOSE_CHECK(checkRegister(slot, SegmentInfo::CPIN_SEG_INDEX, "CALBUS", CALBUS, {
                { CALBUS_HS, CALBUS_HS_OFFSET, 0 },
                { CALBUS_LS, CALBUS_LS_OFFSET, 0 },
            }));
            VERBOSE_CHECK(checkRegister(thctlSlot, thcSegment, "TH_DC_DMM", TH_DC_DMM, {
                { TH_DC_DMM_O_BHS_DHF, TH_DC_DMM_O_BHS_DHF_OFFSET, 0 },
                { TH_DC_DMM_O_BLS_DLF, TH_DC_DMM_O_BLS_DLF_OFFSET, 0 },
            }));
            VERBOSE_CHECK(checkRegister(testPin, "SW_CAL", SW_CAL, {
                { SW_CAL_HS_LS_CAL_L, SW_CAL_HS_LS_CAL_L_OFFSET, 1 },
                { SW_CAL_HS_LS_MUX_0, SW_CAL_HS_LS_MUX_0_OFFSET, 0 },
            }));
            VERBOSE_CHECK(checkRegister(testPin, "IORLY_SE", IORLY_SE, {
                { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, 1 },
                { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, 1 },
                { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, 1 },
            }));
            VERBOSE_CHECK(checkRegister(refPin, "IORLY_SE", IORLY_SE, {
                { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, 1 },
                { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, 1 },
                { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, 1 },
            }));
        }  

        // Pin1 = DMMPin, Pin2 = testPin
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            SiteSetRestore siteSetRestore(site);

            iPinML = UTL_GetInternalPinML(testPin);
            pinRsrc = iPinML.GetFilteredTesterBusResource();
            slotItr = SlotRsrcIter(pinRsrc);
            slot      = (*slotItr).getSlotId();
            thctlSlot = slot / 32 * 32 + 30;

            if (test.sysConnectMode == SYS_VI_MODE_DIFF_HIGH) 
                VERBOSE(SYS.Connect(dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, testPin, SYS_PATH_INSTRUMENT_REPLACE, test.sysConnectMode, refPin));
            else if (test.sysConnectMode == SYS_VI_MODE_DIFF_CME_HIGH) 
                VERBOSE(SYS.Connect(dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, testPin, SYS_PATH_INSTRUMENT_REPLACE, test.sysConnectMode, testPin));
            else if (test.sysConnectMode == SYS_VI_MODE_SE) 
                VERBOSE(SYS.Connect(dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, testPin, SYS_PATH_INSTRUMENT_REPLACE, test.sysConnectMode, UTL_VOID));
            else VERBOSE_TEXT(std::cout << "An unexpected SYSConnectMode value was encountered." << std::endl);


            VERBOSE_CHECK(checkEqual(pinsAll, VI_GATE_ON,     VI.GetGateState(pinsAll)));
            VERBOSE_CHECK(checkEqual(pinsAll, VI_MODE_REMOTE, VI.GetConnectMode(pinsAll)));
            VERBOSE_CHECK(checkEqual(pinsAll, VI_TO_DUT,      VI.GetConnectPath(pinsAll)));
            VERBOSE_CHECK(checkEqual(dmmPin,  CONNECT_ON,     SYS.GetConnectState(dmmPin)));
            VERBOSE_CHECK(checkEqual(testPin, CONNECT_ON,     SYS.GetConnectState(testPin)));
            if (test.sysConnectMode == SYS_VI_MODE_DIFF_HIGH) 
                VERBOSE_CHECK(checkEqual(refPin,  CONNECT_ON,     SYS.GetConnectState(refPin)));
            VERBOSE_CHECK(checkRegister(slot, SegmentInfo::CPIN_SEG_INDEX, "CALBUS", CALBUS, {
                { CALBUS_HS, CALBUS_HS_OFFSET, 1 },
                { CALBUS_LS, CALBUS_LS_OFFSET, 1 },
            }));
            VERBOSE_CHECK(checkRegister(thctlSlot, thcSegment, "TH_DC_DMM", TH_DC_DMM, {
                { TH_DC_DMM_O_BHS_DHF, TH_DC_DMM_O_BHS_DHF_OFFSET, 1 },
                { TH_DC_DMM_O_BLS_DLF, TH_DC_DMM_O_BLS_DLF_OFFSET, 1 },
            }));
            VERBOSE_CHECK(checkRegister(testPin, "SW_CAL", SW_CAL, {
                { SW_CAL_HS_LS_CAL_L, SW_CAL_HS_LS_CAL_L_OFFSET, 0 },
                { SW_CAL_HS_LS_MUX_0, SW_CAL_HS_LS_MUX_0_OFFSET, 1 },
            }));
            VERBOSE_CHECK(checkRegister(testPin, "IORLY_SE", IORLY_SE, {
                { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, test.regTestPinHSCAL },
                { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, test.regTestPinLSCAL },
                { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, test.regTestPinHSCLS },
            }));
            VERBOSE_CHECK(checkRegister(refPin, "IORLY_SE", IORLY_SE, {
                { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, test.regRefPinHSCAL },
                { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, test.regRefPinLSCAL },
                { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, test.regRefPinHSCLS },
            }));

            if (!test.isSharedPin) {
                Sites unselectedSites(savedSites);
                unselectedSites -= site;
                RunTime.SetActiveSites(unselectedSites);

                iPinML = UTL_GetInternalPinML(testPin);
                pinRsrc = iPinML.GetFilteredTesterBusResource();
                slotItr = SlotRsrcIter(pinRsrc);
                slot      = (*slotItr).getSlotId();
                thctlSlot = slot / 32 * 32 + 30;

                VERBOSE_CHECK(checkEqual(pinsAll, VI_GATE_ON,     VI.GetGateState(pinsAll)));
                VERBOSE_CHECK(checkEqual(pinsAll, VI_MODE_REMOTE, VI.GetConnectMode(pinsAll)));
                VERBOSE_CHECK(checkEqual(pinsAll, VI_TO_DUT,      VI.GetConnectPath(pinsAll)));
                VERBOSE_CHECK(checkEqual(dmmPin,  CONNECT_OFF,    SYS.GetConnectState(dmmPin)));
                VERBOSE_CHECK(checkEqual(testPin, CONNECT_OFF,    SYS.GetConnectState(testPin)));
                VERBOSE_CHECK(checkEqual(refPin,  CONNECT_OFF,    SYS.GetConnectState(refPin)));
                VERBOSE_CHECK(checkRegister(slot, SegmentInfo::CPIN_SEG_INDEX, "CALBUS", CALBUS, {
                    { CALBUS_HS, CALBUS_HS_OFFSET, 0 },
                    { CALBUS_LS, CALBUS_LS_OFFSET, 0 },
                }));
                if (!isDxV()) {
                    VERBOSE_CHECK(checkRegister(thctlSlot, thcSegment, "TH_DC_DMM", TH_DC_DMM, {
                        { TH_DC_DMM_O_BHS_DHF, TH_DC_DMM_O_BHS_DHF_OFFSET, 0 },
                        { TH_DC_DMM_O_BLS_DLF, TH_DC_DMM_O_BLS_DLF_OFFSET, 0 },
                    }));
                }
                VERBOSE_CHECK(checkRegister(testPin, "SW_CAL", SW_CAL, {
                    { SW_CAL_HS_LS_CAL_L, SW_CAL_HS_LS_CAL_L_OFFSET, 1 },
                    { SW_CAL_HS_LS_MUX_0, SW_CAL_HS_LS_MUX_0_OFFSET, 0 },
                }));
                VERBOSE_CHECK(checkRegister(testPin, "IORLY_SE", IORLY_SE, {
                    { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, 1 },
                    { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, 1 },
                    { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, 1 },
                }));
                VERBOSE_CHECK(checkRegister(refPin, "IORLY_SE", IORLY_SE, {
                    { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, 1 },
                    { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, 1 },
                    { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, 1 },
                }));
                RunTime.SetActiveSites(site);
            }
            iPinML = UTL_GetInternalPinML(testPin);
            pinRsrc = iPinML.GetFilteredTesterBusResource();
            slotItr = SlotRsrcIter(pinRsrc);
            slot      = (*slotItr).getSlotId();
            thctlSlot = slot / 32 * 32 + 30;

            VERBOSE(SYS.DisconnectAll());
            VERBOSE_CHECK(checkEqual(pinsAll, VI_GATE_ON,     VI.GetGateState(pinsAll)));
            VERBOSE_CHECK(checkEqual(pinsAll, VI_MODE_REMOTE, VI.GetConnectMode(pinsAll)));
            VERBOSE_CHECK(checkEqual(pinsAll, VI_TO_DUT,      VI.GetConnectPath(pinsAll)));
            VERBOSE_CHECK(checkEqual(dmmPin,  CONNECT_OFF,    SYS.GetConnectState(dmmPin)));
            VERBOSE_CHECK(checkEqual(testPin, CONNECT_OFF,    SYS.GetConnectState(testPin)));
            VERBOSE_CHECK(checkEqual(refPin,  CONNECT_OFF,    SYS.GetConnectState(refPin)));
            VERBOSE_CHECK(checkRegister(slot, SegmentInfo::CPIN_SEG_INDEX, "CALBUS", CALBUS, {
                { CALBUS_HS, CALBUS_HS_OFFSET, 0 },
                { CALBUS_LS, CALBUS_LS_OFFSET, 0 },
            }));
            VERBOSE_CHECK(checkRegister(thctlSlot, thcSegment, "TH_DC_DMM", TH_DC_DMM, {
                { TH_DC_DMM_O_BHS_DHF, TH_DC_DMM_O_BHS_DHF_OFFSET, 0 },
                { TH_DC_DMM_O_BLS_DLF, TH_DC_DMM_O_BLS_DLF_OFFSET, 0 },
            }));
            VERBOSE_CHECK(checkRegister(testPin, "SW_CAL", SW_CAL, {
                { SW_CAL_HS_LS_CAL_L, SW_CAL_HS_LS_CAL_L_OFFSET, 1 },
                { SW_CAL_HS_LS_MUX_0, SW_CAL_HS_LS_MUX_0_OFFSET, 0 },
            }));
            VERBOSE_CHECK(checkRegister(testPin, "IORLY_SE", IORLY_SE, {
                { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, 1 },
                { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, 1 },
                { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, 1 },
            }));
            VERBOSE_CHECK(checkRegister(refPin, "IORLY_SE", IORLY_SE, {
                { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, 1 },
                { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, 1 },
                { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, 1 },
            }));
        }  
        VERBOSE(VI.Gate(pinsAll, VI_GATE_OFF_LOZ));    
        VERBOSE(VERBOSE(VI.Disconnect(pinsAll, false)));
        RunTime.SetActiveSites(savedSites);
    }
}

//------------------------------------------------------------------------------
// Tests SYSTEM API and registers related to smart connection
//------------------------------------------------------------------------------
TEST(SysSmartConnect)
{
    PrintTestName(IsTestSysSmartConnect);

    using namespace LTXC::THCTL::SEG2::THC;
    using namespace SEG0::CPIN;
    using namespace SEG1::VIC;
    const unsigned int thcSegment(2);

    const PinML vi100_pin1_A("vi100_pin1_A");
    const PinML vi100_pin2_A("vi100_pin2_A");
    const PinML vi100_pin3_A("vi100_pin3_A");
    const PinML vi100_pin4_A("vi100_pin4_A");
    const PinML vi100_shared_pin5_A("vi100_shared_pin5_A");
    const PinML vi100_shared_pin6_A("vi100_shared_pin6_A");
    const PinML vi100_pin7_A("vi100_pin7_A");
    const PinML vi100_pin8_A("vi100_pin8_A");
    const PinML vi100_pin9_A("vi100_pin9_A");
    const PinML vi100_pin10_A("vi100_pin10_A");
    const PinML vi100_pin13_A("vi100_pin13_A");
    const PinML vi100_pin14_A("vi100_pin14_A");
    const PinML vi100_pin15_A("vi100_pin15_A");
    const PinML vi100_pin16_A("vi100_pin16_A");
    const PinML vi100_pin17_A("vi100_pin17_A");
    const PinML vi100_pin18_A("vi100_pin18_A");
    const PinML vi100_pin19_A("vi100_pin19_A");
    const PinML vi100_shared_pin20_A("vi100_shared_pin20_A");
    const PinML vi100_shared_pin21_A("vi100_shared_pin21_A");
    const PinML vi100_shared_pin22_A("vi100_shared_pin22_A");
    const PinML vi100_shared_pin23_A("vi100_shared_pin23_A");
    const PinML vi100_shared_pin24_A("vi100_shared_pin24_A");
    const PinML vi100_shared_pin25_A("vi100_shared_pin25_A");
    const PinML vi100_shared_pin26_A("vi100_shared_pin26_A");
    const PinML vi100_shared_pin27_A("vi100_shared_pin27_A");
    const PinML vi100_shared_pin28_A("vi100_shared_pin28_A");
    const PinML vi100_shared_pin29_A("vi100_shared_pin29_A");
    const PinML vi100_pin30_A("vi100_pin30_A");
    const PinML vi100_pin31_A("vi100_pin31_A");
    const PinML vi100_pin32_A("vi100_pin32_A");
    const PinML all_vi100_pins_A("All_vi100_pins_A");
    const PinML seg1_vi100_pins_A("Seg1_vi100_pins_A");
    const PinML seg2_vi100_pins_A("Seg2_vi100_pins_A");
    const PinML dmmPin("dmm_pin1");
    const Sites savedSites(ActiveSites);

    struct SysConnectTestStruct {
        const PinML&          testPin;
        const PinML&          refPin;
        const bool            isSharedPin;
        const SYSConnectModeS sysConnectMode;
        const unsigned        segment;
        const unsigned        regTestPinHSCAL;
        const unsigned        regTestPinLSCAL;
        const unsigned        regTestPinHSCLS;
        const unsigned        regRefPinHSCAL;
        const unsigned        regRefPinLSCAL;
        const unsigned        regRefPinHSCLS;        

        SysConnectTestStruct(const PinML& testPin, const PinML& refPin, const bool isSharedPin, const SYSConnectModeS sysConnectMode, const unsigned segment, const unsigned regTestPinHSCAL, const unsigned regTestPinLSCAL, const unsigned regTestPinHSCLS, const unsigned regRefPinHSCAL, const unsigned regRefPinLSCAL, const unsigned regRefPinHSCLS) :
            testPin(testPin), refPin(refPin), isSharedPin(isSharedPin), sysConnectMode(sysConnectMode), segment(segment), regTestPinHSCAL(regTestPinHSCAL), regTestPinLSCAL(regTestPinLSCAL), regTestPinHSCLS(regTestPinHSCLS), regRefPinHSCAL(regRefPinHSCAL), regRefPinLSCAL(regRefPinLSCAL), regRefPinHSCLS(regRefPinHSCLS) {}

        std::string print() const {
            static std::stringstream strs;
            strs.str(""); strs.clear();
            strs << " SYSConnectMode " << sysConnectMode <<
                " TestPin "  << testPin  <<
                " RefPin "   << refPin;
            return strs.str();
        };
    };

    std::vector<SysConnectTestStruct> sysConnectTestStructs = {
        // testPin             refPin                isSharedPin  SYSConnectMode             segment regTestPinHSCAL regTestPinLSCAL regTestPinHSCLS regRefPinHSCAL regRefPinLSCAL regRefPinHSCLS
        {vi100_pin1_A,         vi100_pin2_A,         false,       SYS_VI_MODE_DIFF_HIGH,          1,             0,              1,              1,             1,             1,             0},
        {vi100_pin2_A,         vi100_pin3_A,         false,       SYS_VI_MODE_DIFF_CME_HIGH,      1,             0,              1,              0,             1,             1,             1},
        {vi100_pin3_A,         vi100_pin4_A,         false,       SYS_VI_MODE_SE,                 1,             0,              0,              1,             1,             1,             1},
        {vi100_shared_pin5_A,  vi100_shared_pin6_A,  true,        SYS_VI_MODE_DIFF_CME_HIGH,      1,             0,              1,              0,             1,             1,             1},
        {vi100_shared_pin20_A, vi100_shared_pin21_A, true,        SYS_VI_MODE_DIFF_CME_HIGH,      2,             0,              1,              0,             1,             1,             1},
        {vi100_pin7_A,         vi100_pin8_A,         false,       SYS_VI_MODE_DIFF_HIGH,          1,             0,              1,              1,             1,             1,             0},
        {vi100_pin8_A,         vi100_pin9_A,         false,       SYS_VI_MODE_DIFF_CME_HIGH,      1,             0,              1,              0,             1,             1,             1},
        {vi100_pin9_A,         vi100_pin10_A,        false,       SYS_VI_MODE_DIFF_HIGH,          1,             0,              1,              1,             1,             1,             0},
        {vi100_pin13_A,        vi100_pin14_A,        false,       SYS_VI_MODE_DIFF_CME_HIGH,      1,             0,              1,              0,             1,             1,             1},
        {vi100_shared_pin21_A, vi100_shared_pin22_A, true,        SYS_VI_MODE_SE,                 2,             0,              0,              1,             1,             1,             1},
        {vi100_shared_pin22_A, vi100_shared_pin23_A, true,        SYS_VI_MODE_DIFF_CME_HIGH,      2,             0,              1,              0,             1,             1,             1},
        {vi100_shared_pin23_A, vi100_shared_pin24_A, true,        SYS_VI_MODE_DIFF_CME_HIGH,      2,             0,              1,              0,             1,             1,             1},
        {vi100_pin15_A,        vi100_pin16_A,        false,       SYS_VI_MODE_DIFF_HIGH,          1,             0,              1,              1,             1,             1,             0},
        {vi100_pin17_A,        vi100_pin18_A,        false,       SYS_VI_MODE_DIFF_CME_HIGH,      2,             0,              1,              0,             1,             1,             1},
        {vi100_pin18_A,        vi100_pin19_A,        false,       SYS_VI_MODE_DIFF_CME_HIGH,      2,             0,              1,              0,             1,             1,             1},
        {vi100_shared_pin24_A, vi100_shared_pin25_A, true,        SYS_VI_MODE_SE,                 2,             0,              0,              1,             1,             1,             1},
        {vi100_shared_pin25_A, vi100_shared_pin26_A, true,        SYS_VI_MODE_SE,                 2,             0,              0,              1,             1,             1,             1},
        {vi100_shared_pin26_A, vi100_shared_pin27_A, true,        SYS_VI_MODE_DIFF_HIGH,          2,             0,              1,              1,             1,             1,             0},
        {vi100_shared_pin27_A, vi100_shared_pin28_A, true,        SYS_VI_MODE_DIFF_CME_HIGH,      2,             0,              1,              0,             1,             1,             1},
        {vi100_shared_pin28_A, vi100_shared_pin29_A, true,        SYS_VI_MODE_DIFF_HIGH,          2,             0,              1,              1,             1,             1,             0},
        {vi100_pin30_A,        vi100_pin31_A,        false,       SYS_VI_MODE_DIFF_HIGH,          2,             0,              1,              1,             1,             1,             0},
        {vi100_pin31_A,        vi100_pin32_A,        false,       SYS_VI_MODE_SE,                 2,             0,              0,              1,             1,             1,             1},
    };
    for (SysConnectTestStruct test : sysConnectTestStructs) {
        
        subTestHeader(test.print());

        if (!test.isSharedPin) RunTime.SetActiveSites(*savedSites.Begin());
        else RunTime.SetActiveSites(savedSites);
        PinML const& testPin(test.testPin);
        PinML const& refPin(test.refPin);
        PinML const& unConnectedPin(all_vi100_pins_A - (testPin + refPin));
        PinML const& unConnectedSegPin(test.segment == 1 ? seg2_vi100_pins_A : seg1_vi100_pins_A);
        int slot(0);
        int thctlSlot(0);
        utl_IPinML iPinML (UTL_GetInternalPinML(testPin));
        Core::Resource   pinRsrc(iPinML.GetFilteredTesterBusResource());
        SlotRsrcIter     slotItr(pinRsrc);
        slot      = (*slotItr).getSlotId();
        thctlSlot = slot / 32 * 32 + 30;

        if (test.sysConnectMode == SYS_VI_MODE_DIFF_HIGH) 
            VERBOSE(SYS.Connect(dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, testPin, SYS_PATH_INSTRUMENT_REPLACE, test.sysConnectMode, refPin));
        else if (test.sysConnectMode == SYS_VI_MODE_DIFF_CME_HIGH) 
            VERBOSE(SYS.Connect(dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, testPin, SYS_PATH_INSTRUMENT_REPLACE, test.sysConnectMode, testPin));
        else if (test.sysConnectMode == SYS_VI_MODE_SE) 
            VERBOSE(SYS.Connect(dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, testPin, SYS_PATH_INSTRUMENT_REPLACE, test.sysConnectMode, UTL_VOID));
        else VERBOSE_TEXT(std::cout << "An unexpected SYSConnectMode value was encountered." << std::endl);

        VERBOSE_CHECK(checkEqual(dmmPin,  CONNECT_ON, SYS.GetConnectState(dmmPin)));
        VERBOSE_CHECK(checkEqual(testPin, CONNECT_ON, SYS.GetConnectState(testPin)));
        if (test.sysConnectMode == SYS_VI_MODE_DIFF_HIGH) 
            VERBOSE_CHECK(checkEqual(refPin,  CONNECT_ON, SYS.GetConnectState(refPin)));
        VERBOSE_CHECK(checkRegister(slot, SegmentInfo::CPIN_SEG_INDEX, "CALBUS", CALBUS, {
            { CALBUS_HS, CALBUS_HS_OFFSET, 1 },
            { CALBUS_LS, CALBUS_LS_OFFSET, 1 },
        }));
        VERBOSE_CHECK(checkRegister(thctlSlot, thcSegment, "TH_DC_DMM", TH_DC_DMM, {
            { TH_DC_DMM_O_BHS_DHF, TH_DC_DMM_O_BHS_DHF_OFFSET, 1 },
            { TH_DC_DMM_O_BLS_DLF, TH_DC_DMM_O_BLS_DLF_OFFSET, 1 },
        }));
        VERBOSE_CHECK(checkRegister(testPin, "SW_CAL", SW_CAL, {
            { SW_CAL_HS_LS_CAL_L, SW_CAL_HS_LS_CAL_L_OFFSET, 0 },
            { SW_CAL_HS_LS_MUX_0, SW_CAL_HS_LS_MUX_0_OFFSET, 1 },
        }));
        VERBOSE_CHECK(checkRegister(testPin, "IORLY_SE", IORLY_SE, {
            { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, test.regTestPinHSCAL },
            { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, test.regTestPinLSCAL },
            { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, test.regTestPinHSCLS },
        }));
        VERBOSE_CHECK(checkRegister(refPin, "IORLY_SE", IORLY_SE, {
            { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, test.regRefPinHSCAL },
            { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, test.regRefPinLSCAL },
            { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, test.regRefPinHSCLS }, 
        }));

        iPinML = UTL_GetInternalPinML(unConnectedPin);
        pinRsrc = iPinML.GetFilteredTesterBusResource();
        slotItr = SlotRsrcIter(pinRsrc);
        slot      = (*slotItr).getSlotId();
        thctlSlot = slot / 32 * 32 + 30;

        VERBOSE_CHECK(checkEqual(unConnectedPin, CONNECT_OFF, SYS.GetConnectState(unConnectedPin)));
        VERBOSE_CHECK(checkEqual(unConnectedPin, CONNECT_OFF, SYS.GetConnectState(unConnectedPin)));
        VERBOSE_CHECK(checkRegister(unConnectedSegPin, "SW_CAL", SW_CAL, {
            { SW_CAL_HS_LS_CAL_L, SW_CAL_HS_LS_CAL_L_OFFSET, 1 },
            { SW_CAL_HS_LS_MUX_0, SW_CAL_HS_LS_MUX_0_OFFSET, 0 },
        }));
        VERBOSE_CHECK(checkRegister(unConnectedPin, "IORLY_SE", IORLY_SE, {
            { IORLY_SE_HS_CAL_L, IORLY_SE_HS_CAL_L_OFFSET, 1 },
            { IORLY_SE_LS_CAL_L, IORLY_SE_LS_CAL_L_OFFSET, 1 },
            { IORLY_SE_HS_CLS_L, IORLY_SE_HS_CLS_L_OFFSET, 1 },
        }));
    }
    VERBOSE(SYS.DisconnectAll());
    RunTime.SetActiveSites(savedSites);
}

//------------------------------------------------------------------------------
// Tests VI100 API EndCalibration()
//------------------------------------------------------------------------------
TEST(NegativeFocusCalDefinition)
{
    PrintTestName(IsTestNegativeFocusCalDefinition);

    const PinML pin1_A("vi100_pin1_A");
    const PinML pin2_A("vi100_pin2_A");
    const PinML pin3_A("vi100_pin3_A");
    const PinML pin4_A("vi100_pin4_A");
    const PinML pin7_A("vi100_pin7_A");
    const PinML pin8_A("vi100_pin8_A");
    const PinML pin9_A("vi100_pin9_A");
    const PinML pin10_A("vi100_pin10_A");
    const PinML different_slot_pin11_A("vi100_different_slot_pin11_A");
    const PinML different_slot_pin12_A("vi100_different_slot_pin12_A");
    const PinML pin13_A("vi100_pin13_A");
    const PinML pin14_A("vi100_pin14_A");
    const PinML pin15_A("vi100_pin15_A");
    const PinML pin16_A("vi100_pin16_A");
    const PinML pin17_A("vi100_pin17_A");
    const PinML pin18_A("vi100_pin18_A");
    const PinML pin19_A("vi100_pin19_A");
    const PinML pin30_A("vi100_pin30_A");
    const PinML pin31_A("vi100_pin31_A");
    const PinML pin32_A("vi100_pin32_A");
    const PinML pin1_B("vi100_pin1_B");
    const PinML pin2_B("vi100_pin2_B");
    const PinML pin3_B("vi100_pin3_B");
    const PinML pin4_B("vi100_pin4_B");
    const PinML pin7_B("vi100_pin7_B");
    const PinML pin8_B("vi100_pin8_B");
    const PinML pin9_B("vi100_pin9_B");
    const PinML pin10_B("vi100_pin10_B");
    const PinML different_slot_pin11_B("vi100_different_slot_pin11_B");
    const PinML different_slot_pin12_B("vi100_different_slot_pin12_B");
    const PinML pin13_B("vi100_pin13_B");
    const PinML pin14_B("vi100_pin14_B");
    const PinML pin15_B("vi100_pin15_B");
    const PinML pin16_B("vi100_pin16_B");
    const PinML pin17_B("vi100_pin17_B");
    const PinML pin18_B("vi100_pin18_B");
    const PinML pin19_B("vi100_pin19_B");
    const PinML pin30_B("vi100_pin30_B");
    const PinML pin31_B("vi100_pin31_B");
    const PinML pin32_B("vi100_pin32_B");
    const PinM dmmPin("dmm_pin1");

    { subTestHeader("Focus Cal with Ganging is not supported");
        StringS const ctxName1("CtxGangingTestPins");
        StringS const ctxName2("CtxGangingRefPins");
        PinML const testPin(pin1_A + pin17_B);
        PinML const refPin(pin3_B + pin19_A);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());

        VERBOSE(VI.SetConfig(testPin, VI_CONFIG_CONTINUOUS, 1.0, 2.5));
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // only enable 1st site and define the calibration, though the 2nd site should also be in the definition
        VERBOSE(VI.DefineCalibration(ctxName1, dmmPin));
        VERBOSE(VI.AddCalibrationRow(ctxName1, testPin, VI_CALIBRATION_MODE_FV, 0.99, 1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName1, testPin, VI_CALIBRATION_MODE_MV, 0.99, 1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName1, testPin, refPin, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
        NEGATIVE(VI.EndCalibration(ctxName1)); // should report errors on all loaded sites
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName1)));
        VERBOSE(VI.DeleteCalibration(ctxName1));
        VERBOSE(RunTime.SetActiveSites(savedSites));
        VERBOSE(VI.SetConfigIndependent(testPin));

        VERBOSE(VI.SetConfig(refPin, VI_CONFIG_CONTINUOUS, 1.0, 2.5));
        VERBOSE(++sItr);
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // only enable 2nd site and define the calibration, though the 1st site should also be in the definition
        VERBOSE(VI.DefineCalibration(ctxName2, dmmPin));
        VERBOSE(VI.AddCalibrationRow(ctxName2, testPin, VI_CALIBRATION_MODE_FV, 0.99, 1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName2, testPin, VI_CALIBRATION_MODE_MV, 0.99, 1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName2, testPin, refPin, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
        NEGATIVE(VI.EndCalibration(ctxName2)); // should report errors on all loaded sites
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName2)));
        VERBOSE(VI.DeleteCalibration(ctxName2));
        VERBOSE(RunTime.SetActiveSites(savedSites));
        VERBOSE(VI.SetConfigIndependent(refPin));
    }

    { subTestHeader("Redundant reference pins for FV and MV calibrations; Lack of reference pins for MVD calibrations");
        StringS const ctxName("CtxRefPinsRequirement");
        PinML const testPin(pin1_A + pin2_A + pin19_A + pin18_A);
        PinML const refPin(pin2_A + pin3_A + pin18_A + pin17_A);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // only enable 1st site and define the calibration, though the 2nd site should also be in the definition
        VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, refPin, VI_CALIBRATION_MODE_FV, 0.99, 1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, refPin, VI_CALIBRATION_MODE_MV, 0.99, 1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
        NEGATIVE(VI.EndCalibration(ctxName)); // should report errors on all loaded sites
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.DeleteCalibration(ctxName));
        VERBOSE(RunTime.SetActiveSites(savedSites));
    }

    { subTestHeader("Duplicate rows of the same mode with the same pin and the same port");
        StringS const ctxName("CtxDuplicate");
        PinML const testPin(pin2_A + pin18_A + pin3_A + pin17_A);
        PinML const refPin(pin3_A + pin17_A + pin2_A + pin18_A);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // only enable 1st site and define the calibration, though the 2nd site should also be in the definition
        VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_FV,  0.99,  1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_FV, -0.99, -1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_MV,  0.99,  1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_MV, -0.99, -1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, refPin, VI_CALIBRATION_MODE_MVD,  0.99,  1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, refPin, VI_CALIBRATION_MODE_MVD, -0.99, -1.01));
        NEGATIVE(VI.EndCalibration(ctxName)); // should report errors on all loaded sites
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.DeleteCalibration(ctxName));
        VERBOSE(RunTime.SetActiveSites(savedSites));
    }

    { subTestHeader("Duplicate rows of the same mode with the same pin but different port");
        StringS const ctxName("CtxDuplicateWithDifferentPort");
        PinML const testPinA(pin2_A + pin19_A + pin1_A);
        PinML const refPinA(pin1_A + pin18_A + pin2_A);
        PinML const testPinB(pin2_B + pin19_B + pin1_B);
        PinML const refPinB(pin1_B + pin18_B + pin2_B);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // only enable 1st site and define the calibration, though the 2nd site should also be in the definition
        VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPinA, VI_CALIBRATION_MODE_FV,  0.99,  1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPinB, VI_CALIBRATION_MODE_FV, -0.99, -1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPinB, VI_CALIBRATION_MODE_MV,  0.99,  1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPinA, VI_CALIBRATION_MODE_MV, -0.99, -1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPinA, refPinB, VI_CALIBRATION_MODE_MVD,  0.99,  1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPinB, refPinA, VI_CALIBRATION_MODE_MVD, -0.99, -1.01));
        NEGATIVE(VI.EndCalibration(ctxName)); // should report errors on all loaded sites
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.DeleteCalibration(ctxName));
        VERBOSE(RunTime.SetActiveSites(savedSites));
    }

    { subTestHeader("MVD row which pins and refPins are the same pin list");
        StringS const ctxName("CtxIdenticalTestAndRefPins");
        PinML const testPin(pin2_B + pin3_A + pin18_A + pin17_B);
        PinML const refPin(pin2_A + pin3_A + pin18_B + pin17_B);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // only enable 1st site and define the calibration, though the 2nd site should also be in the definition
        VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, refPin, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
        NEGATIVE(VI.EndCalibration(ctxName)); // should report errors on all loaded sites
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.DeleteCalibration(ctxName));
        VERBOSE(RunTime.SetActiveSites(savedSites));
    }

    { subTestHeader("MVD row which the number of pins of pins and refPins lists are not matched");
        StringS const ctxName("CtxUnmatckedMVDPairNumbers");
        PinML const testPin(pin1_B + pin19_A + pin18_B);
        PinML const refPin(pin2_A + pin3_A + pin18_B + pin17_A);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // only enable 1st site and define the calibration, though the 2nd site should also be in the definition
        VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, refPin, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
        NEGATIVE(VI.EndCalibration(ctxName)); // should report errors on all loaded sites
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.DeleteCalibration(ctxName));
        VERBOSE(RunTime.SetActiveSites(savedSites));
    }

    { subTestHeader("MVD row which paired pins of pins and refPins are not in a same slot");
        StringS const ctxName("CtxMVDPairBetweenSlots");
        PinML const testPin(different_slot_pin11_B + pin13_A + different_slot_pin12_B);
        PinML const refPin(pin10_A + different_slot_pin12_A + different_slot_pin11_A);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // only enable 1st site and define the calibration, though the 2nd site should also be in the definition
        VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, refPin, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
        NEGATIVE(VI.EndCalibration(ctxName)); // should report errors on all loaded sites
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.DeleteCalibration(ctxName));
        VERBOSE(RunTime.SetActiveSites(savedSites));
    }

    { subTestHeader("MVD row which paired pins of pins and refPins are not in a same segment");
        StringS const ctxName("CtxMVDPairBetweenSegs");
        PinML const testPin(pin16_A + pin17_A);
        PinML const refPin(pin17_B + pin16_B);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // only enable 1st site and define the calibration, though the 2nd site should also be in the definition
        VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, refPin, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
        NEGATIVE(VI.EndCalibration(ctxName)); // should report errors on all loaded sites
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.DeleteCalibration(ctxName));
        VERBOSE(RunTime.SetActiveSites(savedSites));
    }

    { subTestHeader("MVD row which paired pins of pins and refPins are not adjacent");
        StringS const ctxName("CtxMVDPairNotAdjacent");
        PinML const testPin(pin8_A + pin30_B);
        PinML const refPin(pin3_B + pin19_A);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // only enable 1st site and define the calibration, though the 2nd site should also be in the definition
        VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, refPin, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
        NEGATIVE(VI.EndCalibration(ctxName)); // should report errors on all loaded sites
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.DeleteCalibration(ctxName));
        VERBOSE(RunTime.SetActiveSites(savedSites));
    }

    { subTestHeader("valueMin >= valueMax");
        StringS const ctxName("CtxValueMin>=ValueMax");
        PinML const testPin(pin1_A + pin17_A);
        PinML const refPin(pin2_A + pin18_A);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // only enable 1st site and define the calibration, though the 2nd site should also be in the definition
        VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_FV,  100.01, 99.99));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_MV, -25.01, -25.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, refPin, VI_CALIBRATION_MODE_MVD, 5.99, -6.01));
        NEGATIVE(VI.EndCalibration(ctxName)); // should report errors on all loaded sites
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.DeleteCalibration(ctxName));
        VERBOSE(RunTime.SetActiveSites(savedSites));
    }

    { subTestHeader("valueMin and/or valueMax are out of the full scale ranges");
        StringS const ctxName("CtxValueOutOfRange");
        PinML const testPin(pin2_A + pin18_A);
        PinML const refPin(pin3_A + pin17_A);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // only enable 1st site and define the calibration, though the 2nd site should also be in the definition
        VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_FV,  104.0, 104.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_MV, -127.36, -127.35));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, refPin, VI_CALIBRATION_MODE_MVD, -6.4, 6.4));
        NEGATIVE(VI.EndCalibration(ctxName)); // should report errors on all loaded sites
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.DeleteCalibration(ctxName));
        VERBOSE(RunTime.SetActiveSites(savedSites));
    }
}

//------------------------------------------------------------------------------
// Tests VI100 API EndCalibration()
//------------------------------------------------------------------------------
TEST(FocusCalDefinition)
{
    PrintTestName(IsTestNegativeFocusCalDefinition);

    const PinML pin8_A("vi100_pin8_A");
    const PinML pin9_A("vi100_pin9_A");
    const PinML pin10_A("vi100_pin10_A");
    const PinML pin8_B("vi100_pin8_B");
    const PinML pin9_B("vi100_pin9_B");
    const PinML pin10_B("vi100_pin10_B");
    const PinM dmmPin("dmm_pin1");

    { subTestHeader("Rows which have equivalent settings");
        StringS const ctxName("CtxEquivalentRows");
        PinML const testPin(pin8_A + pin10_B);
        PinML const refPin(pin9_A + pin9_B);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // only enable 1st site and define the calibration, though the 2nd site should also be in the definition
        VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_FV, -1.01, -0.99));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_FV, -1.01 - 1e-12, -0.99 - 1e-12));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_MV,  0.99,  1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_MV,  0.99 + 1e-12,  1.01 + 1e-12));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, refPin, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, refPin, VI_CALIBRATION_MODE_MVD, 0.99 - 1e-12, 1.01 - 1e-12));
        VERBOSE(VI.AddCalibrationRow(ctxName, refPin, testPin, VI_CALIBRATION_MODE_MVD, -1.01 + 1e-12, -0.99 + 1e-12));
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.EndCalibration(ctxName));
        VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.DeleteCalibration(ctxName));
        VERBOSE(RunTime.SetActiveSites(savedSites));
    }

    { subTestHeader("Rows whose min and max values are around 0");
        StringS const ctxValueAround0("CtxValueAround0");
        PinML const testPin(pin8_A + pin10_B);
        PinML const refPin(pin9_A + pin9_B);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // only enable 1st site and define the calibration, though the 2nd site should also be in the definition
        VERBOSE(VI.DefineCalibration(ctxValueAround0, dmmPin));
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxValueAround0)));
        VERBOSE(VI.AddCalibrationRow(ctxValueAround0, testPin, VI_CALIBRATION_MODE_FV, -0.01, 0.01));
        VERBOSE(VI.AddCalibrationRow(ctxValueAround0, testPin, VI_CALIBRATION_MODE_FV, -0.01 - 1e-12, 0.01 + 1e-12));
        VERBOSE(VI.AddCalibrationRow(ctxValueAround0, testPin, VI_CALIBRATION_MODE_MV, -0.01, 0.01));
        VERBOSE(VI.AddCalibrationRow(ctxValueAround0, testPin, VI_CALIBRATION_MODE_MV, -0.01 + 1e-12, 0.01 - 1e-12));
        VERBOSE(VI.AddCalibrationRow(ctxValueAround0, testPin, refPin, VI_CALIBRATION_MODE_MVD, -0.01, 0.01));
        VERBOSE(VI.AddCalibrationRow(ctxValueAround0, testPin, refPin, VI_CALIBRATION_MODE_MVD, -0.01 - 1e-12, 0.01 - 1e-12));
        VERBOSE(VI.AddCalibrationRow(ctxValueAround0, refPin, testPin, VI_CALIBRATION_MODE_MVD, -0.01 + 1e-12, 0.01 + 1e-12));
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxValueAround0)));
        VERBOSE(VI.EndCalibration(ctxValueAround0));
        VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(ctxValueAround0)));
        VERBOSE(VI.DeleteCalibration(ctxValueAround0));
        VERBOSE(RunTime.SetActiveSites(savedSites));
    }
}

//------------------------------------------------------------------------------
// Tests VI100 FocusCal validation against user pre-setup
//------------------------------------------------------------------------------
TEST(FocusCalValidationAgainstUserPreSetup)
{
    PrintTestName(IsTestFocusCalValidationAgainstUserPreSetup);

    const PinML pin1_A("vi100_pin1_A");
    const PinML pin13_A("vi100_pin13_A");
    const PinML pin14_A("vi100_pin14_A");
    const PinML pin17_A("vi100_pin17_A");
    const PinML pin18_A("vi100_pin18_A");
    const PinML pin19_A("vi100_pin19_A");
    const PinML pin1_B("vi100_pin1_B");
    const PinML pin13_B("vi100_pin13_B");
    const PinML pin14_B("vi100_pin14_B");
    const PinML pin17_B("vi100_pin17_B");
    const PinML pin18_B("vi100_pin18_B");
    const PinML pin19_B("vi100_pin19_B");
    const PinM dmmPin("dmm_pin1");
    StringS const StandardCal("StandardCal");

    { subTestHeader("FV calibration requires the force type configured as VI_FORCE_V and VI_GATE_ON");
        StringS const ctxName("CtxFvCals");
        PinML const testPin(pin1_A + pin17_B);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());

        VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_FV, 0.99, 1.01));
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.EndCalibration(ctxName));
        VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(ctxName)));

        VERBOSE(VI.ForceV(testPin, 1.0, VI100_DEF_FORCE_VRANGE));
        VERBOSE(VI.SetMeasureVRange(testPin, VI100_DEF_MEASURE_VRANGE));
        VERBOSE_CHECK(checkEqual(TM_NOTEST, VI.SetActiveCalibration(ctxName))); // FV-cal requires gate on but it is Gate Off LoZ
        VERBOSE_CHECK(checkEqual(StandardCal, VI.GetActiveCalibration()));

        VERBOSE(VI.ForceI(testPin, 0));
        VERBOSE(VI.Gate(testPin, VI_GATE_OFF_HIZ));
        VERBOSE_CHECK(checkEqual(TM_NOTEST, VI.SetActiveCalibration(ctxName))); // FV-cal requires gate on and ForceV type, but it is Gate Off Hi-Z and ForceI type
        VERBOSE_CHECK(checkEqual(StandardCal, VI.GetActiveCalibration()));

        // test site-awareness
        StringM activeCals(StandardCal);
        VERBOSE(VI.Gate(testPin, VI_GATE_ON)); // all sites: gate on
        VERBOSE(VI.ForceV(testPin, 1.0, VI100_DEF_FORCE_VRANGE)); // all sites: ForceV
        VERBOSE(VI.SetMeasureVRange(testPin, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // 1st site
        VERBOSE(VI.ForceI(testPin, 0)); // 1st site: ForceI
        VERBOSE(VI.Gate(testPin, VI_GATE_OFF_HIZ)); // 1st site: gate off
        VERBOSE_CHECK(checkEqual(TM_NOTEST, VI.SetActiveCalibration(ctxName))); // 1st site: FV-cal requires gate on and ForceV type
        VERBOSE(activeCals[sItr.GetValue()] = StandardCal);
        VERBOSE(++sItr);
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // 2nd (last) site
        VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(ctxName, VI_CALIBRATION_CHECK_AND_EXECUTE))); // 2nd site: should not report an error on pre-setup since 2nd site still gate on and ForceV, but will report errors about no prior passing calfactors
        VERBOSE(activeCals[sItr.GetValue()] = ctxName);
        VERBOSE(RunTime.SetActiveSites(savedSites));
        VERBOSE_CHECK(checkEqual(activeCals, VI.GetActiveCalibration())); // check both sites' context names

        // restore
        VERBOSE(VI.Gate(testPin, VI_GATE_OFF_LOZ));
        VERBOSE(VI.ForceV(testPin, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
        VERBOSE(VI.SetMeasureVRange(testPin, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.DeleteCalibration(ctxName));
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE_CHECK(checkEqual(StandardCal, VI.GetActiveCalibration()));
    }

    { subTestHeader("Calibration requires the ValueMin/ValueMax be within the fullscale value range");
        StringS const ctxName("CtxValueOutOfRange");
        PinML const testPin(pin14_A + pin18_B);
        PinML const refPin(pin13_B + pin19_A);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());
        double const preSetupFVRange(5);
        double const preSetupMVRange(-10);
        double const preSetupMVDRange(3);
        double const preSetupGreaterFVRange(25);
        double const preSetupGreaterMVRange(-25);
        double const preSetupGreaterMVDRange(6);
        VI_ACCURACY_MODE const accuracy(VI_ACCURACY_LOW);
        LTXC::VI100_SUP_LIB::HwFVRangeInfo hwFVRangeInfo(preSetupFVRange);
        LTXC::VI100_SUP_LIB::HwMVRangeInfo hwMVRangeInfo(preSetupMVRange);
        LTXC::VI100_SUP_LIB::HwMVDRangeInfo hwMVDRangeInfo(preSetupMVDRange, accuracy);
    
        VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_FV, -hwFVRangeInfo.GetFullScaleValue() - hwFVRangeInfo.GetLSB(), hwFVRangeInfo.GetFullScaleValue() + hwFVRangeInfo.GetLSB()));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_MV, -hwMVRangeInfo.GetFullScaleValue() - hwMVRangeInfo.GetLSB(), hwMVRangeInfo.GetFullScaleValue() + hwMVRangeInfo.GetLSB()));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, refPin, VI_CALIBRATION_MODE_MVD, -hwMVDRangeInfo.GetFullScaleValue() - hwMVDRangeInfo.GetLSB(), hwMVDRangeInfo.GetFullScaleValue() + hwMVDRangeInfo.GetLSB()));
        VERBOSE(VI.EndCalibration(ctxName));
        VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(ctxName)));

        VERBOSE(VI.ForceV(testPin, 0, preSetupFVRange));
        VERBOSE(VI.SetMeasureVRange(testPin, preSetupMVRange));
        VERBOSE(VI.SetMeasureVRange(testPin, refPin, preSetupMVDRange));
        VERBOSE(VI.Gate(testPin, VI_GATE_ON));
        VERBOSE_CHECK(checkEqual(TM_NOTEST, VI.SetActiveCalibration(ctxName)));  // min values and max values are out of the full scale value ranges
        VERBOSE_CHECK(checkEqual(StandardCal, VI.GetActiveCalibration()));

        // test site-awareness
        StringM activeCals;
        VERBOSE(VI.ForceV(testPin, 0, preSetupGreaterFVRange)); // all sites: FV range 25V
        VERBOSE(VI.SetMeasureVRange(testPin, preSetupGreaterMVRange)); // all sites: MV range -25V
        VERBOSE(VI.SetMeasureVRange(testPin, refPin, preSetupGreaterMVDRange)); // all sites: MVD range 6V
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // 1st site
        VERBOSE(VI.ForceV(testPin, 0, preSetupFVRange)); // 1st site: FV range 5V
        VERBOSE(VI.SetMeasureVRange(testPin, preSetupMVRange)); // 1st site: MV range -10V
        VERBOSE(VI.SetMeasureVRange(testPin, refPin, preSetupMVDRange)); // 1st site: MVD range 3V
        VERBOSE_CHECK(checkEqual(TM_NOTEST, VI.SetActiveCalibration(ctxName))); // 1st site: min values and max values are out of the full scale value ranges
        VERBOSE(activeCals[sItr.GetValue()] = StandardCal);
        VERBOSE(++sItr);
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // 2nd (last) site
        VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(ctxName))); // 2nd site: should not report an error on pre-setup since 2nd site's values are still within the full scale value of the greater ranges, but will report errors about no prior passing calfactors
        VERBOSE(activeCals[sItr.GetValue()] = ctxName);
        VERBOSE(RunTime.SetActiveSites(savedSites));
        VERBOSE_CHECK(checkEqual(activeCals, VI.GetActiveCalibration())); // check both sites' context names

        // restore
        VERBOSE(VI.Gate(testPin, VI_GATE_OFF_LOZ));
        VERBOSE(VI.ForceV(testPin, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
        VERBOSE(VI.SetAccuracy(testPin, VI100_DEF_ACCURACY_MODE));
        VERBOSE(VI.SetMeasureVRange(testPin, refPin, VI100_DEF_MEASURE_DIFF_VRANGE));
        VERBOSE(VI.SetMeasureVRange(testPin, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.DeleteCalibration(ctxName));
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE_CHECK(checkEqual(StandardCal, VI.GetActiveCalibration()));
    }

    { subTestHeader("FV Calibration requires ValueMin <= ForceValue <= ValueMax");
        StringS const ctxName("CtxForceValueOutOfValueMinAndMax");
        PinML const testPin(pin14_A + pin18_B);
        PinML const refPin(pin13_B + pin19_A);
        Sites const savedSites(ActiveSites);
        SiteIter sItr(savedSites.Begin());
        double const preSetupForce4V(4);
        double const preSetupForce5V(5);
        double const preSetupF5VRange(5);
    
        // Define FV cal at 5V
        VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE(VI.AddCalibrationRow(ctxName, testPin, VI_CALIBRATION_MODE_FV, preSetupForce5V - 0.01, preSetupForce5V + 0.01));
        VERBOSE(VI.EndCalibration(ctxName));
        VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(ctxName)));

        VERBOSE(VI.ForceV(testPin, preSetupForce4V, preSetupF5VRange)); // all sites: FV=4V
        VERBOSE(VI.Gate(testPin, VI_GATE_ON));
        VERBOSE_CHECK(checkEqual(TM_NOTEST, VI.SetActiveCalibration(ctxName)));  // ForceV is not between min value and max value
        VERBOSE_CHECK(checkEqual(StandardCal, VI.GetActiveCalibration()));

        // test site-awareness
        StringM activeCals;
        VERBOSE(VI.ForceV(testPin, preSetupForce5V, preSetupF5VRange)); // all sites: FV=5V
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // 1st site
        VERBOSE(VI.ForceV(testPin, preSetupForce4V, preSetupF5VRange)); // 1st site: FV=4V
        VERBOSE_CHECK(checkEqual(TM_NOTEST, VI.SetActiveCalibration(ctxName))); // 1st site: ForceV is not between min value and max value
        VERBOSE(activeCals[sItr.GetValue()] = StandardCal);
        VERBOSE(++sItr);
        VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // 2nd (last) site
        VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(ctxName))); // 2nd site: should not report an error on pre-setup since 2nd site's still in FV=5V
        VERBOSE(activeCals[sItr.GetValue()] = ctxName);
        VERBOSE(RunTime.SetActiveSites(savedSites));
        VERBOSE_CHECK(checkEqual(activeCals, VI.GetActiveCalibration())); // check both sites' context names

        // restore
        VERBOSE(VI.Gate(testPin, VI_GATE_OFF_LOZ));
        VERBOSE(VI.ForceV(testPin, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
        VERBOSE(VI.SetMeasureVRange(testPin, VI100_DEF_MEASURE_VRANGE));
        VERBOSE(VI.DeleteCalibration(ctxName));
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(ctxName)));
        VERBOSE_CHECK(checkEqual(StandardCal, VI.GetActiveCalibration()));
    }
}

//------------------------------------------------------------------------------
// Tests VI100 Focus calibration SetActiveCalibration
//------------------------------------------------------------------------------
TEST(FocusCalSetActiveCalCheck)
{
    PrintTestName(IsTestFocusCalSetActiveCalCheck);
    PinM  const pinDmm("dmm_pin1");
    PinML const pin1A("vi100_pin1_A");
    PinML const pin2A("vi100_pin2_A");
    PinML const pin3A("vi100_pin3_A");
    PinML const pin4A("vi100_pin4_A");
    PinML const pin7A("vi100_pin7_A");
    PinML const pin8A("vi100_pin8_A");
    PinML const pin9A("vi100_pin9_A");
    Sites const savedSites(ActiveSites);

    PinML const &pinTest(pin1A);
    PinML const &pinRef(pin2A);
    PinML const pinsFVDeviation(pin4A + pin7A);
    PinML const pinsFV(pinTest + pinsFVDeviation);
    FloatM1D force(pinsFV.GetNumPins(), 3.5);
    force.SetValue(0, 1.0); // pin1A

    StringS const StandardCal("StandardCal"), cxtExist("Existence");
    // required pre-setup
    VERBOSE(VI.ForceV(pinsFV, force));
    VERBOSE(VI.Gate(pinsFV, VI_GATE_ON));

    subTestHeader("no prior passing calfactors");
    VERBOSE(VI.DefineCalibration(cxtExist, pinDmm));
    VERBOSE(VI.AddCalibrationRow(cxtExist, pinTest, VI_CALIBRATION_MODE_FV, 0.99, 1.01));
    VERBOSE(VI.AddCalibrationRow(cxtExist, pinTest, VI_CALIBRATION_MODE_MV, 0.99, 1.01));
    VERBOSE(VI.AddCalibrationRow(cxtExist, pinTest, pinRef, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
    VERBOSE(VI.EndCalibration(cxtExist));
    VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(cxtExist)));

    VERBOSE_CHECK(checkEqual(TM_FAIL, VI.SetActiveCalibration(cxtExist, VI_CALIBRATION_CHECK))); // 1st call as check: no prior passing calfactors
    VERBOSE_CHECK(checkEqual(StandardCal, VI.GetActiveCalibration()));
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtExist, VI_CALIBRATION_CHECK_AND_EXECUTE))); // no prior passing calfactors
    VERBOSE_CHECK(checkEqual(cxtExist, VI.GetActiveCalibration()));
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtExist)));
    VERBOSE_CHECK(checkEqual(cxtExist, VI.GetActiveCalibration()));
    VERBOSE(VI.DeleteCalibration(cxtExist)); // cleanup

    subTestHeader("no prior passing calfactors per site");
    VERBOSE(VI.DefineCalibration(cxtExist, pinDmm));
    VERBOSE(VI.AddCalibrationRow(cxtExist, pinTest, VI_CALIBRATION_MODE_FV, 0.99, 1.01));
    VERBOSE(VI.AddCalibrationRow(cxtExist, pinTest, VI_CALIBRATION_MODE_MV, 0.99, 1.01));
    VERBOSE(VI.AddCalibrationRow(cxtExist, pinTest, pinRef, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
    VERBOSE(VI.EndCalibration(cxtExist));
    VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(cxtExist)));

    SiteIter sItr(savedSites.Begin());
    VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // 1st site
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtExist, VI_CALIBRATION_CHECK_AND_EXECUTE))); // no prior passing calfactors
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtExist, VI_CALIBRATION_CHECK)));
    VERBOSE_CHECK(checkEqual(cxtExist, VI.GetActiveCalibration()));
    VERBOSE(RunTime.SetActiveSites(savedSites));
    VERBOSE_CHECK(checkEqual(TM_FAIL, VI.SetActiveCalibration(cxtExist, VI_CALIBRATION_CHECK))); // 2nd site not cal'ed: no prior passing calfactors for Xxx range
    VERBOSE(++sItr);
    VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // 2nd (last) site
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtExist, VI_CALIBRATION_CHECK_AND_EXECUTE))); // 2nd site not cal'ed: no prior passing calfactors for Xxx range
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtExist, VI_CALIBRATION_CHECK)));
    VERBOSE_CHECK(checkEqual(cxtExist, VI.GetActiveCalibration()));
    VERBOSE(RunTime.SetActiveSites(savedSites));
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtExist, VI_CALIBRATION_CHECK))); // both sites cal'ed
    VERBOSE_CHECK(checkEqual(cxtExist, VI.GetActiveCalibration()));
    VERBOSE(VI.DeleteCalibration(cxtExist)); // cleanup

    // testing TrigOnThermalDrift=0 always triggered on (check always fail).
    // passing case tested with cxtTrigg below because in EUT, SW reads non-modifiable 123.456 at first cal (no possible change)
    subTestHeader("TriggerOnThermalDrift");
    StringS const cxtTrigOnThermal("TriggerOnThermal");
    VERBOSE(VI.DefineCalibration(cxtTrigOnThermal, pinDmm));
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnThermal, pin1A, VI_CALIBRATION_MODE_MV, 0.49, 0.51, UTL_VOID, 0.0)); // TriggerOnThermalDrift
    VERBOSE(VI.EndCalibration(cxtTrigOnThermal));
    VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(cxtTrigOnThermal)));
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnThermal))); // no prior passing calfactors
    VERBOSE_CHECK(checkEqual(cxtTrigOnThermal, VI.GetActiveCalibration()));
    VERBOSE_CHECK(checkEqual(TM_FAIL, VI.SetActiveCalibration(cxtTrigOnThermal, VI_CALIBRATION_CHECK))); // actual temp deviates
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnThermal))); // actual temp deviates
    VERBOSE_CHECK(checkEqual(TM_FAIL, VI.SetActiveCalibration(cxtTrigOnThermal, VI_CALIBRATION_CHECK))); // actual temp deviates
    VERBOSE(VI.DeleteCalibration(cxtTrigOnThermal)); // cleanup

    subTestHeader("TriggerOnLotChange");
    StringS const cxtTrigOnLotCall("TriggerOnLotCall");
    VERBOSE(VI.DefineCalibration(cxtTrigOnLotCall, pinDmm));
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnLotCall, pin1A, VI_CALIBRATION_MODE_FV, 0.99, 1.01, true)); // TriggerOnLotChange
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnLotCall, pin1A, VI_CALIBRATION_MODE_MV, 0.99, 1.01, UTL_VOID, 2.0)); // TriggerOnThermalDrift
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnLotCall, pin2A, VI_CALIBRATION_MODE_MV, 0.49, 0.51, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, 3)); // TriggerOnCallCount
    VERBOSE(VI.EndCalibration(cxtTrigOnLotCall));
    VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(cxtTrigOnLotCall)));
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnLotCall))); // no prior passing calfactors, call1
    VERBOSE_CHECK(checkEqual(cxtTrigOnLotCall, VI.GetActiveCalibration()));

    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnLotCall))); // call2
    VERBOSE_CHECK(checkEqual(cxtTrigOnLotCall, VI.GetActiveCalibration()));
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnLotCall, VI_CALIBRATION_CHECK)));
    VERBOSE(TestProg.SetLotIdentifier("Lot1"));
    VERBOSE_CHECK(checkEqual(TM_FAIL, VI.SetActiveCalibration(cxtTrigOnLotCall, VI_CALIBRATION_CHECK))); // Lot Identifier is changed
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnLotCall))); // Lot Identifier is changed, back to call1

    subTestHeader("TriggerOnCallCount");
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnLotCall))); // call2
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnLotCall))); // call3
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnLotCall, VI_CALIBRATION_CHECK)));
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnLotCall))); // call4 CallCount of 3 exceeds the TriggerOnCallCount, back to call1
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnLotCall))); // call2
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnLotCall))); // call3
    //TODO test VI_CALIBRATION_CHECK returns TM_FAIL: callCount inc only *_EXECUTE which resets to back to call1 if pass, need HUT to fail calibration?
    VERBOSE(VI.DeleteCalibration(cxtTrigOnLotCall)); // cleanup

    subTestHeader("TriggerOnExpirationDuration");
    StringS const cxtTrigOnExpir("TriggerOnExpiration");
    // with cxtTrigOnExpir, approximate execution times for SetActCal(C&E) and SetActCal(C) on DMDx and DxV are <500ms (release build) but duration resolution is 1 second, thus test with duration >= 2 seconds should be ok
    VERBOSE(VI.DefineCalibration(cxtTrigOnExpir, pinDmm));
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnExpir, pin3A, pin2A, VI_CALIBRATION_MODE_MVD, 0.49, 0.51, UTL_VOID, UTL_VOID, 2)); // TriggerOnExpirationDuration
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnExpir, pin1A, VI_CALIBRATION_MODE_FV, 0.99, 1.01, UTL_VOID, UTL_VOID, 4)); // TriggerOnExpirationDuration
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnExpir, pin2A, VI_CALIBRATION_MODE_MV, 1.49, 1.51, UTL_VOID, UTL_VOID, 6)); // TriggerOnExpirationDuration
    VERBOSE(VI.EndCalibration(cxtTrigOnExpir));
    VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(cxtTrigOnExpir)));
    bool const isDebugTrigOnExpir(verboseLevel() >= 4); // set to true to help debug intermittent build failure
    Cosmos::CpuTickTime tsCE0, tsCE1, tsC1, ts3, tsW1a, tsC2, tsW1b, tsC3, tsW1c, tsC4, tsCE2, tsW3, tsCE3, tsW2, tsCE4, tsW1, tsCE5;
    Cosmos::CpuTickTime ts0;
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnExpir))); // no prior passing calfactors, cal
    if (isDebugTrigOnExpir) tsCE0.tag();
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnExpir))); // no need to recal
    if (isDebugTrigOnExpir) tsCE1.tag();
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnExpir, VI_CALIBRATION_CHECK)));
    if (isDebugTrigOnExpir) tsC1.tag();
    VERBOSE_CHECK(checkEqual(cxtTrigOnExpir, VI.GetActiveCalibration()));
    if (isDebugTrigOnExpir) ts3.tag();
    VERBOSE(TIME.Wait(2.0));
    if (isDebugTrigOnExpir) tsW1a.tag();
    VERBOSE_CHECK(checkEqual(TM_FAIL, VI.SetActiveCalibration(cxtTrigOnExpir, VI_CALIBRATION_CHECK))); // MVD expired
    if (isDebugTrigOnExpir) tsC2.tag();
    VERBOSE(TIME.Wait(2.0));
    if (isDebugTrigOnExpir) tsW1b.tag();
    VERBOSE_CHECK(checkEqual(TM_FAIL, VI.SetActiveCalibration(cxtTrigOnExpir, VI_CALIBRATION_CHECK))); // MVD,FV expired
    if (isDebugTrigOnExpir) tsC3.tag();
    VERBOSE(TIME.Wait(2.0));
    if (isDebugTrigOnExpir) tsW1c.tag();
    VERBOSE_CHECK(checkEqual(TM_FAIL, VI.SetActiveCalibration(cxtTrigOnExpir, VI_CALIBRATION_CHECK))); // MVD,FV,MV expired
    if (isDebugTrigOnExpir) tsC4.tag();
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnExpir))); // MVD,FV,MV expired, recal
    if (isDebugTrigOnExpir) tsCE2.tag();
    VERBOSE(TIME.Wait(6.0));
    if (isDebugTrigOnExpir) tsW3.tag();
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnExpir))); // MVD,FV,MV expired, recal
    if (isDebugTrigOnExpir) tsCE3.tag();
    VERBOSE(TIME.Wait(4.0));
    if (isDebugTrigOnExpir) tsW2.tag();
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnExpir))); // MVD,FV expired, recal
    if (isDebugTrigOnExpir) tsCE4.tag();
    VERBOSE(TIME.Wait(2.0));
    if (isDebugTrigOnExpir) tsW1.tag();
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnExpir))); // MVD expired, recal
    if (isDebugTrigOnExpir) tsCE5.tag();
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnExpir, VI_CALIBRATION_CHECK)));
    if (isDebugTrigOnExpir) {
        Cosmos::CpuTickTime tsC5;
        std::cout<<tsCE0.time(ts0)<<"s, tsCE0,"<<Cosmos::SecondsValue(tsCE0.time(ts0))<<"\n"
                 <<tsCE1.time(ts0)<<"s, tsCE1,"<<Cosmos::SecondsValue(tsCE1.time(tsCE0))<<"\n"
                 << tsC1.time(ts0)<<"s, tsC1," <<Cosmos::SecondsValue(tsC1.time(tsCE1))<<"\n"
                 <<  ts3.time(ts0)<<"s, ts3,"  <<Cosmos::SecondsValue(ts3.time(tsC1))<<"\n"
                 <<tsW1a.time(ts0)<<"s, tsW1a,"<<Cosmos::SecondsValue(tsW1a.time(ts3))<<"\n"
                 << tsC2.time(ts0)<<"s, tsC2," <<Cosmos::SecondsValue(tsC2.time(tsW1a))<<"\n"
                 <<tsW1b.time(ts0)<<"s, tsW1b,"<<Cosmos::SecondsValue(tsW1b.time(tsC2))<<"\n"
                 << tsC3.time(ts0)<<"s, tsC3," <<Cosmos::SecondsValue(tsC3.time(tsW1b))<<"\n"
                 <<tsW1c.time(ts0)<<"s, tsW1c,"<<Cosmos::SecondsValue(tsW1c.time(tsC3))<<"\n"
                 << tsC4.time(ts0)<<"s, tsC4," <<Cosmos::SecondsValue(tsC4.time(tsW1c))<<"\n"
                 <<tsCE2.time(ts0)<<"s, tsCE2,"<<Cosmos::SecondsValue(tsCE2.time(tsC4))<<"\n"
                 << tsW3.time(ts0)<<"s, tsW3," <<Cosmos::SecondsValue(tsW3.time(tsCE2))<<"\n"
                 <<tsCE3.time(ts0)<<"s, tsCE3,"<<Cosmos::SecondsValue(tsCE3.time(tsW3))<<"\n"
                 << tsW2.time(ts0)<<"s, tsW2," <<Cosmos::SecondsValue(tsW2.time(tsCE3))<<"\n"
                 <<tsCE4.time(ts0)<<"s, tsCE4,"<<Cosmos::SecondsValue(tsCE4.time(tsW2))<<"\n"
                 << tsW1.time(ts0)<<"s, tsW1," <<Cosmos::SecondsValue(tsW1.time(tsCE4))<<"\n"
                 <<tsCE5.time(ts0)<<"s, tsCE5,"<<Cosmos::SecondsValue(tsCE5.time(tsW1))<<"\n"
                 << tsC5.time(ts0)<<"s, tsC5," <<Cosmos::SecondsValue(tsC5.time(tsCE5))<<"\n"
                 <<std::endl;
    }
    VERBOSE(VI.DeleteCalibration(cxtTrigOnExpir)); // cleanup

    subTestHeader("TriggerOnDeviation");
    StringS const cxtTrigOnDeviation("TrigOnDeviation");
    VERBOSE(VI.ForceV(pinsFVDeviation, 3.5));
    VERBOSE(VI.Gate(pinsFVDeviation, VI_GATE_ON));
    VERBOSE(VI.DefineCalibration(cxtTrigOnDeviation, pinDmm));
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnDeviation, pin1A, pin2A, VI_CALIBRATION_MODE_MVD, 0.79, 0.81, UTL_VOID, UTL_VOID, UTL_VOID, 0.01));
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnDeviation, pin3A, pin2A, VI_CALIBRATION_MODE_MVD, 0.89, 0.91, UTL_VOID, UTL_VOID, UTL_VOID, 0.005));
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnDeviation, pin4A, VI_CALIBRATION_MODE_FV, 3.48, 3.52, UTL_VOID, UTL_VOID, UTL_VOID, 0.015));
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnDeviation, pin7A, VI_CALIBRATION_MODE_FV, 3.49, 3.51, UTL_VOID, UTL_VOID, UTL_VOID, 0.007));
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnDeviation, pin8A, VI_CALIBRATION_MODE_MV, 2.98, 3.02, UTL_VOID, UTL_VOID, UTL_VOID, 0.012));
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnDeviation, pin9A, VI_CALIBRATION_MODE_MV, 3.49, 3.51, UTL_VOID, UTL_VOID, UTL_VOID, 0.006));
    VERBOSE(VI.EndCalibration(cxtTrigOnDeviation));
    VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(cxtTrigOnDeviation)));
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnDeviation))); // no prior passing calfactors, cal
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnDeviation, VI_CALIBRATION_CHECK)));
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnDeviation, VI_CALIBRATION_EXECUTE)));
    VERBOSE(VI.DeleteCalibration(cxtTrigOnDeviation));

    subTestHeader("TriggerOnDeviation per site");
    StringS const cxtTrigOnDeviationPerSite("TrigOnDeviationPerSite");
    VERBOSE(VI.ForceV(pinsFVDeviation, 3.5));
    VERBOSE(VI.Gate(pinsFVDeviation, VI_GATE_ON));
    VERBOSE(VI.DefineCalibration(cxtTrigOnDeviationPerSite, pinDmm));
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnDeviationPerSite, pin1A, pin2A, VI_CALIBRATION_MODE_MVD, 0.79, 0.81, UTL_VOID, UTL_VOID, UTL_VOID, 0.01));
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnDeviationPerSite, pin4A, VI_CALIBRATION_MODE_FV, 3.48, 3.52, UTL_VOID, UTL_VOID, UTL_VOID, 0.015));
    VERBOSE(VI.AddCalibrationRow(cxtTrigOnDeviationPerSite, pin8A, VI_CALIBRATION_MODE_MV, 2.98, 3.02, UTL_VOID, UTL_VOID, UTL_VOID, 0.012));
    VERBOSE(VI.EndCalibration(cxtTrigOnDeviationPerSite));
    VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(cxtTrigOnDeviationPerSite)));

    sItr = savedSites.Begin();
    VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // 1st site
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnDeviationPerSite))); // no prior passing calfactors, cal
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnDeviationPerSite, VI_CALIBRATION_CHECK)));
    VERBOSE(RunTime.SetActiveSites(savedSites));
    VERBOSE_CHECK(checkEqual(TM_FAIL, VI.SetActiveCalibration(cxtTrigOnDeviationPerSite, VI_CALIBRATION_CHECK))); // 2nd site not cal'ed: no prior passing calfactors for Xxx range
    VERBOSE(++sItr);
    VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // 2nd (last) site
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnDeviationPerSite))); // 2nd site not cal'ed: no prior passing calfactors for Xxx range
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnDeviationPerSite, VI_CALIBRATION_CHECK)));
    VERBOSE(RunTime.SetActiveSites(savedSites));
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(cxtTrigOnDeviationPerSite, VI_CALIBRATION_CHECK))); // both sites cal'ed
    VERBOSE(VI.DeleteCalibration(cxtTrigOnDeviationPerSite));

    // restore and cleanup
    VERBOSE(VI.ForceV(pinsFV, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
    VERBOSE(VI.SetMeasureVRange(pinsFV, VI100_DEF_MEASURE_VRANGE)); // ForceV modified mvrange
    VERBOSE(VI.Gate(pinsFV, VI_GATE_OFF_LOZ));
}

//------------------------------------------------------------------------------
// Tests VI100 Focus calibration
//------------------------------------------------------------------------------
TEST(FocusCalibration)
{
    PrintTestName(IsTestFocusCalibration);

    const PinML pin1_A("vi100_pin1_A");
    const PinML pin2_A("vi100_pin2_A");
    const PinML pin3_A("vi100_pin3_A");
    const PinML pin4_A("vi100_pin4_A");
    const PinML pin7_A("vi100_pin7_A");
    const PinML pin8_A("vi100_pin8_A");
    const PinML pin9_A("vi100_pin9_A");
    const PinM dmmPin("dmm_pin1");

    PinML const &testPin(pin1_A);
    PinML const &refPin(pin2_A);
    PinML const pinsFV(pin3_A+pin4_A);

    StringS const MVD_1V("MVD_1V");
    { subTestHeader("Focus Calibration Definition");
        VERBOSE(VI.DefineCalibration(MVD_1V, dmmPin));
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(MVD_1V)));
#ifdef DEBUG_FOCUSCALIBRATION
std::cout<<"DefineCalibration "<<calMgr<<std::endl;
#endif
        VERBOSE(VI.AddCalibrationRow(MVD_1V, testPin, refPin, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(MVD_1V)));
#ifdef DEBUG_FOCUSCALIBRATION
std::cout<<"AddCalibrationRow "<<calMgr<<std::endl;
#endif
        VERBOSE(VI.EndCalibration(MVD_1V));
        VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(MVD_1V)));
#ifdef DEBUG_FOCUSCALIBRATION
std::cout<<"EndCalibration "<<calMgr<<std::endl;
#endif
    }

    { subTestHeader("Focus Calibration Control");
        VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(MVD_1V)));
#ifdef DEBUG_FOCUSCALIBRATION
std::cout<<"SetActiveCalibration "<<calMgr<<std::endl;
#endif
        VERBOSE(VI.SetStandardCalibration());
        VERBOSE(VI.DeleteCalibration(MVD_1V));
        VERBOSE_CHECK(checkEqual(false, VI.IsCalibrationValid(MVD_1V)));
#ifdef DEBUG_FOCUSCALIBRATION
std::cout<<"SelectStandardCalibration "<<calMgr<<std::endl;
#endif
    }

    { subTestHeader("Focus Calibration Sort");
#ifdef DEBUG_FOCUSCALIBRATION
      std::cout << "Focus Calibration Sort\n";
#endif
      StringS const ctxName("Context1");
      VERBOSE(VI.DefineCalibration(ctxName, dmmPin));
      // Test Individual Rows
      VERBOSE(VI.AddCalibrationRow(ctxName, pin1_A, pin2_A, VI_CALIBRATION_MODE_MVD, 0.99, 1.01));
      VERBOSE(VI.AddCalibrationRow(ctxName, pin3_A, VI_CALIBRATION_MODE_FV, 0.99, 1.01));
      // Test Multiple Pins same API call
      VERBOSE(VI.AddCalibrationRow(ctxName, pin1_A+pin2_A, VI_CALIBRATION_MODE_MV, 0.99, 1.01));
      // Test Merged Rows
      VERBOSE(VI.AddCalibrationRow(ctxName, pin4_A, VI_CALIBRATION_MODE_MV, 0.95, 1.05));
      VERBOSE(VI.AddCalibrationRow(ctxName, pin4_A, VI_CALIBRATION_MODE_FV, 0.88, 1.12));
      VERBOSE(VI.AddCalibrationRow(ctxName, pin4_A, pin3_A, VI_CALIBRATION_MODE_MVD, 0.95, 1.05));
      // Test for Adjacent MVD rows
      VERBOSE(VI.AddCalibrationRow(ctxName, pin8_A, pin7_A, VI_CALIBRATION_MODE_MVD, 0.95, 1.05));
      VERBOSE(VI.AddCalibrationRow(ctxName, pin8_A, pin9_A, VI_CALIBRATION_MODE_MVD, 0.95, 1.05));
      VERBOSE(VI.EndCalibration(ctxName));
      VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(ctxName)));

      // required pre-setup
      VERBOSE(VI.ForceV(pinsFV, 1.0));
      VERBOSE(VI.Gate(pinsFV, VI_GATE_ON)); 

      VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(ctxName)));

      // clean-up
      VERBOSE(VI.SetStandardCalibration());
      VERBOSE(VI.DeleteCalibration(ctxName));
      VERBOSE(VI.ForceV(pinsFV, 0.0));
      VERBOSE(VI.Gate(pinsFV, VI_GATE_OFF_LOZ));
      VERBOSE(VI.SetMeasureVRange(pinsFV, VI100_DEF_MEASURE_VRANGE));
    }
}

//------------------------------------------------------------------------------
// Tests VI100 Focus calibration SetActiveCalibration
//------------------------------------------------------------------------------
TEST(FocusCalSetActiveCalExec)
{
    PrintTestName(IsTestFocusCalSetActiveCalExec);
    const PinML pin1_A("vi100_pin1_A");
    const PinML pin2_A("vi100_pin2_A");
    const PinML pin_A_All = pin1_A + pin2_A;
    const PinM dmmPin("dmm_pin1");

    struct FocusCalTestStruct {
        const PinML&                  testPin;
        const PinML&                  refPin;
        const StringS                 context;
        const VI_CALIBRATION_MODE     calibrationMode;
        const double                  forceV;
        const double                  minValue;
        const double                  maxValue;
        const TMResultM               result;
    };

    std::vector<FocusCalTestStruct> focusCalTestStructs = {
        //  testPin       refPin         context              calibrationMode   forceV   minValue   maxValue    result
        {   pin2_A,      pin1_A,  "MVD_Dmm_Pass",    VI_CALIBRATION_MODE_MVD,     1.0,      0.98,      1.02,   TM_PASS },
        {   pin2_A,    UTL_VOID,   "FV_Dmm_Pass",     VI_CALIBRATION_MODE_FV,     0.5,      0.49,      0.51,   TM_PASS },
        {   pin2_A,    UTL_VOID,   "FV_Dmm_Fail",     VI_CALIBRATION_MODE_FV,     0.63,     0.35,      0.65,   TM_FAIL },
        {   pin2_A,    UTL_VOID,   "MV_Dmm_Pass",     VI_CALIBRATION_MODE_MV,     1.0,      0.98,      1.02,   TM_PASS },
        {   pin2_A,    UTL_VOID, "FVMV_Dmm_Pass",     VI_CALIBRATION_MODE_FV,     0.5,      0.49,      0.51,   TM_PASS },
        {   pin2_A,    UTL_VOID, "FVMV_Dmm_Fail",     VI_CALIBRATION_MODE_FV,     0.36,     0.35,      0.65,   TM_FAIL },
    };

    for (FocusCalTestStruct test : focusCalTestStructs) {
        subTestHeader(test.context.operator const char *());

        if (test.context != "MVD_Dmm_Pass") { // FV, MV, and FVMV
            if(test.context != "MV_Dmm_Pass") { // FV and FVMV
                VERBOSE(VI.ForceV(test.testPin, test.forceV, 2.5));
                VERBOSE(VI.Gate(test.testPin, VI_GATE_ON));
            }
            VERBOSE(VI.SetMeasureVRange(test.testPin, 2.5));
        }
        else { // MVD
            VERBOSE(VI.SetMeasureVRange(test.testPin, test.refPin, 6.0));
            VERBOSE(VI.SetAccuracy(test.testPin + test.refPin, VI_ACCURACY_LOW));
        }
        VERBOSE(VI.DefineCalibration(test.context, dmmPin));
        if (test.context == "MVD_Dmm_Pass") // MVD
            VERBOSE(VI.AddCalibrationRow(test.context, test.testPin, test.refPin, test.calibrationMode, test.minValue, test.maxValue));
        else // FV, MV, FVMV
            VERBOSE(VI.AddCalibrationRow(test.context, test.testPin, test.calibrationMode, test.minValue, test.maxValue));
        if (test.context == "FVMV_Dmm_Pass" || test.context == "FVMV_Dmm_Fail") // FVMV
            VERBOSE(VI.AddCalibrationRow(test.context, test.testPin, VI_CALIBRATION_MODE_MV, test.minValue, test.maxValue));
        
        VERBOSE(VI.EndCalibration(test.context));
        VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(test.context)));
        VERBOSE_CHECK(checkEqual(test.result, VI.SetActiveCalibration(test.context)));
        VERBOSE(VI.SetStandardCalibration());
        VERBOSE(VI.DeleteCalibration(test.context));
        if (!(test.context == "MV_Dmm_Pass" || test.context == "MVD_Dmm_Pass")) { //FV and FVMV
            VERBOSE(VI.ForceV(test.testPin, VI100_DEF_FORCEV, 2.5));
            VERBOSE(VI.Gate(test.testPin, VI_GATE_OFF_LOZ));
        }
    }
    // restore Defaults
    VERBOSE(VI.ForceV(pin2_A, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
    VERBOSE(VI.SetAccuracy(pin_A_All,  VI_ACCURACY_HIGH));
    VERBOSE(VI.SetMeasureVRange(pin2_A, pin1_A,  VI100_DEF_MEASURE_DIFF_VRANGE));
    VERBOSE(VI.SetMeasureVRange(pin2_A, VI100_DEF_MEASURE_VRANGE));
}

//------------------------------------------------------------------------------
// Tests VI100 Focus calibration SetActiveCalibration Check And Execute
//------------------------------------------------------------------------------
TEST(FocusCalSetActiveCalCheckAndExecute)
{
    PrintTestName(IsTestFocusCalSetActiveCalCheckAndExec);
    PinM  const pinDmm("dmm_pin1");
    PinML const pin1A("vi100_pin1_A");
    PinML const pin2A("vi100_pin2_A");
    Sites const savedSites(ActiveSites);

    PinML const pinsAll(pin1A + pin2A);
    PinML const &pinTest(pin1A);
    PinML const &pinRef(pin2A);
    StringS const CtxCheckExecute("CtxCheckExecute");

    // Start with known Standard Cal
    VERBOSE(VI.SetStandardCalibration());
    VERBOSE(TestProg.SetLotIdentifier("Lot 0"));

    // Define MVD Row using TriggerOnCallCount as testcase (other triggers are tested in TEST(FocusCalSetActiveCalCheck)
    subTestHeader("Check and Execute Per Range");
    VERBOSE(VI.SetMeasureVRange(pinTest, pinRef, 3.0)); // Set to MVD 3V Range    
    VERBOSE(VI.DefineCalibration(CtxCheckExecute, pinDmm));
    VERBOSE(VI.AddCalibrationRow(CtxCheckExecute, pinTest, pinRef, VI_CALIBRATION_MODE_MVD, 0.99, 1.01, true /*LotChange*/));
    VERBOSE(VI.EndCalibration(CtxCheckExecute));
    VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(CtxCheckExecute)));
    
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(CtxCheckExecute, VI_CALIBRATION_CHECK_AND_EXECUTE))); // Should execute cal since no prior passing calfactors, (CallCount = -1)
    VERBOSE_CHECK(checkEqual(CtxCheckExecute, VI.GetActiveCalibration())); // Check ActiveCalibration = CtxCheckExecute
    VERBOSE(VI.SetStandardCalibration()); // Revert Back to Standard Cal
    
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(CtxCheckExecute, VI_CALIBRATION_CHECK_AND_EXECUTE))); // Should not execute cal (CallCount = 1, all trigger pass)
    VERBOSE_CHECK(checkEqual(CtxCheckExecute, VI.GetActiveCalibration())); // Check ActiveCalibration = CtxCheckExecute
    VERBOSE(VI.SetStandardCalibration()); // Revert Back to Standard Cal
    
    VERBOSE(TestProg.SetLotIdentifier("Lot 1"));
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(CtxCheckExecute, VI_CALIBRATION_CHECK_AND_EXECUTE))); // Should execute cal (CallCount = 2)
    VERBOSE_CHECK(checkEqual(CtxCheckExecute, VI.GetActiveCalibration())); // Check ActiveCalibration =  CtxCheckExecute
    VERBOSE(VI.SetStandardCalibration()); // Revert Back to Standard Cal

    VERBOSE(VI.SetMeasureVRange(pinTest, pinRef, 6.0)); // Set to MVD 6V Range    
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(CtxCheckExecute, VI_CALIBRATION_CHECK_AND_EXECUTE))); // Should execute cal since no prior passing calfactors, (CallCount = -1)
    VERBOSE_CHECK(checkEqual(CtxCheckExecute, VI.GetActiveCalibration())); // Check ActiveCalibration =  CtxCheckExecute
    VERBOSE(VI.SetStandardCalibration()); // Revert Back to Standard Cal
    VERBOSE(VI.DeleteCalibration(CtxCheckExecute));

    subTestHeader("Check and Execute per site");
    VERBOSE(VI.DefineCalibration(CtxCheckExecute, pinDmm));
    VERBOSE(VI.AddCalibrationRow(CtxCheckExecute, pinTest, pinRef, VI_CALIBRATION_MODE_MVD, 0.99, 1.01, true /*LotChange*/));
    VERBOSE(VI.EndCalibration(CtxCheckExecute));
    VERBOSE_CHECK(checkEqual(true, VI.IsCalibrationValid(CtxCheckExecute)));
    SiteIter sItr(savedSites.Begin());
    VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // 1st site
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(CtxCheckExecute, VI_CALIBRATION_CHECK_AND_EXECUTE))); // no prior passing calfactors
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(CtxCheckExecute, VI_CALIBRATION_CHECK_AND_EXECUTE))); // Should not execute cal 
    VERBOSE(TestProg.SetLotIdentifier("Lot 2"));
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(CtxCheckExecute, VI_CALIBRATION_CHECK_AND_EXECUTE))); // Should execute cal 
    VERBOSE_CHECK(checkEqual(CtxCheckExecute, VI.GetActiveCalibration()));
    VERBOSE(++sItr);
    VERBOSE(RunTime.SetActiveSites(sItr.GetValue())); // 2nd (last) site
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(CtxCheckExecute, VI_CALIBRATION_CHECK_AND_EXECUTE))); // 2nd site not cal'ed: no prior passing calfactors for Xxx range
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(CtxCheckExecute, VI_CALIBRATION_CHECK_AND_EXECUTE))); // Should not execute cal 
    VERBOSE(TestProg.SetLotIdentifier("Lot 3"));
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(CtxCheckExecute, VI_CALIBRATION_CHECK_AND_EXECUTE))); // Should execute cal 
    VERBOSE_CHECK(checkEqual(CtxCheckExecute, VI.GetActiveCalibration()));
    VERBOSE(RunTime.SetActiveSites(savedSites));
    VERBOSE_CHECK(checkEqual(TM_PASS, VI.SetActiveCalibration(CtxCheckExecute, VI_CALIBRATION_CHECK_AND_EXECUTE))); // Should execute cal because of Lot Change on first site
    VERBOSE_CHECK(checkEqual(CtxCheckExecute, VI.GetActiveCalibration()));
    VERBOSE(VI.DeleteCalibration(CtxCheckExecute)); // cleanup
  }
