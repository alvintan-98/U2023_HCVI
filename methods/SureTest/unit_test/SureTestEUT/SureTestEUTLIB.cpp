//-----------------------------------------------------------------------------
// SureTestEUTLIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "unit_test/UnitTestDebug.h"
#include "../../SureTestSupport.h"
using namespace std;
using namespace LTXC;
using namespace UT_DEBUG;

#define TEST_SETUPINFO                                     1
#define TEST_FUNCTEST_METHOD_PARAM_CHECK                   1
#define TEST_STATIC_IDD_PARAM_CHECK                        1
#define TEST_STATIC_IDD_PARAM_CHECK_NEGATIVE               1
#define TEST_PATTERN_BURST_PARAM_CHECK                     1
#define TEST_PATTERN_BURST_PARAM_CHECK_NEGATIVE            1
#define TEST_LEAKAGE_PARAM_CHECK                           1
#define TEST_LEAKAGE_PARAM_CHECK_NEGATIVE                  1
#define TEST_DC_MEASURE_PARAM_CHECK                        1
#define TEST_DC_MEASURE_PARAM_CHECK_NEGATIVE               1
#define TEST_OPENS_SHORTS_PARAM_CHECK                      1
#define TEST_OPENS_SHORTS_PARAM_CHECK_NEGATIVE             1
#define TEST_MV_DIFF_PARAM_CHECK                           1
#define TEST_MV_DIFF_PARAM_CHECK_NEGATIVE                  1
#define TEST_FREQUENCY_MEASURE_ASYNC_PARAM_CHECK           1
#define TEST_FREQUENCY_MEASURE_ASYNC_PARAM_CHECK_NEGATIVE  1
#define TEST_SURETEST_RESULTS_FUNC_CHECK                   1
#define TEST_SURETEST_RESULTS_FUNC_CHECK_NEGATIVE          1

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
    //     UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    // ---------------------------------------------------------------------------

    //     UTL_PROPERTY_MANAGER* GetDigitalPropertyManager()
    //     {
    //         static UTL_PROPERTY_MANAGER* DigitalPropMgr = NULL;
    //         if (DigitalPropMgr == NULL) {
    //             DigitalPropMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("digital");
    //         }
    //         return (DigitalPropMgr);
    //     }

    // ---------------------------------------------------------------------------

    void ExecuteTestGroup(const char* testGroupName)
    {
        BaseSymbol* BaseSymbolPtr = static_cast<BaseSymbol *>(TR_FindSymbol(testGroupName, EV_TESTGROUP));
        if (BaseSymbolPtr) {
            std::set<BaseStatusObj*> ancSet = BaseSymbolPtr -> GetUniqueAncestors();
            for (std::set<BaseStatusObj*>::iterator it = ancSet.begin(); it != ancSet.end(); ++it) {
                if ((*it)->GetType() == EV_FLOWNODE) {
                    EVO_FlowNode* fnPtr = (EVO_FlowNode*)(*it);
                    fnPtr->Execute();
                    break; // out of for loop
                }
            }
        }
        else {
            std::cout << "Failed to execute TestGroup object named: " << testGroupName << std::endl;
        }
    }

    // ---------------------------------------------------------------------------

#ifdef UNUSED_CODE
    void Breakpoint (const char* BPName)
    {
        if (RunTime.BreakpointActive(BPName)) {
            StringS UserStr = "At Breakpoint: ";
            UserStr += BPName;
            RunTime.Breakpoint(BPName, UserStr);
        }
    }
#endif

    // ---------------------------------------------------------------------------

    bool TestGroupResult(const StringS &testgroup, const TMResultM &expected_result)
    {
        TestGroup tg = TestGroup::Find(testgroup);
        if (!tg.Valid()) {
            std::cout << "TestGroup " << testgroup << " not found." << std::endl;
            return false;
        }
        bool res_val_ok = (tg.GetTestResult() == expected_result);

        if (!res_val_ok) {
            std::cout << testgroup << tg << " TestGroup result comparison" << std::endl;
            std::cout << "    Result: value: " << tg.GetTestResult() << std::endl;
            std::cout << "           expect: " << expected_result << std::endl;
            std::cout << "      result test: " << res_val_ok << std::endl;
        }

        return res_val_ok;
    }

    // ---------------------------------------------------------------------------

    bool BlockResultAndValue(const StringS &testgroup, const StringS &block, const TMResultM &expected_result, const BasicVar &expected_value)
    {
        Expression blockres(testgroup + "." + block + ".Result");
        bool res_val_ok = (blockres.GetValue() == expected_result);

        if (!res_val_ok) {
            std::cout << testgroup << "." << block << " Block result comparison" << std::endl;
            std::cout << "            value: " << blockres.GetValue() << std::endl;
            std::cout << "           expect: " << expected_result << std::endl;
            std::cout << "      result test: " << res_val_ok << std::endl;
        }

        Expression blockval(testgroup + "." + block + ".Value");

        bool val_typ_ok = true;
        bool val_val_ok = true;

        if (expected_value != UTL_VOID) {
            val_typ_ok = (blockval.GetType() == expected_value.GetType());
            if (!val_typ_ok) {
                std::cout << testgroup << "." << block << " Block value type comparison" << std::endl;
                std::cout << "             type: " << blockval.GetType() << std::endl;
                std::cout << "           expect: " << expected_value.GetType() << std::endl;
                std::cout << "        type test: " << val_typ_ok << std::endl;
            }

            val_val_ok = (blockval.GetValue() == expected_value);
            if (!val_val_ok) {
                std::cout << testgroup << "." << block << " Block value comparison" << std::endl;
                std::cout << "            value: " << blockval.GetValue() << std::endl;
                std::cout << "           expect: " << expected_value << std::endl;
                std::cout << "       value test: " << val_val_ok << std::endl;
            }
        }
        return res_val_ok && val_typ_ok && val_val_ok;
    }

    // ---------------------------------------------------------------------------

    bool RowResultAndValue(const StringS &testgroup, const StringS &block, const StringS &row, const TMResultM &expected_result, const BasicVar &expected_value)
    {
        Expression rowres(testgroup + "." + block + ".Result." + row);
        bool res_val_ok = (rowres.GetValue() == expected_result);

        if (!res_val_ok) {
            std::cout << testgroup << "." << block << "." << row << " Row result comparison" << std::endl;
            std::cout << "            value: " << rowres.GetValue() << std::endl;
            std::cout << "           expect: " << expected_result << std::endl;
            std::cout << "      result test: " << res_val_ok << std::endl;
        }

        bool val_typ_ok = true;
        bool val_val_ok = true;

        if (expected_value != UTL_VOID) {
            Expression rowval(testgroup + "." + block + ".Value." + row);

            val_typ_ok = (rowval.GetType() == expected_value.GetType());
            if (!val_typ_ok) {
                std::cout << testgroup << "." << block << "." << row << " Row value type comparison" << std::endl;
                std::cout << "             type: " << rowval.GetType() << std::endl;
                std::cout << "           expect: " << expected_value.GetType() << std::endl;
                std::cout << "        type test: " << val_typ_ok << std::endl;
            }

            val_val_ok = (rowval.GetValue() == expected_value);
            if (!val_val_ok) {
                std::cout << testgroup << "." << block << "." << row << " Row value comparison" << std::endl;
                std::cout << "            value: " << rowval.GetValue() << std::endl;
                std::cout << "           expect: " << expected_value << std::endl;
                std::cout << "       value test: " << val_val_ok << std::endl;
            }
        }

        return res_val_ok && val_typ_ok && val_val_ok;
    }

    // ---------------------------------------------------------------------------
    // This routine will find the specified PropertyManager and then check if it has SelfSufficient
    // physical drivers connected to it. If not, the routine will return a NULL pointer.
    //     UTL_PROPERTY_MANAGER *UTL_GetSelfSufficientPropertyManager(const char *generic_driver_name, UTL_DRIVER::UTL_DRIVER_MODEL model)
    //     {
    //         if (generic_driver_name != NULL) {
    //             static UTL_DRIVER_MANAGER *DM = NULL;
    //             if (DM == NULL)
    //                 DM = UTL_DRIVER_MANAGER::GetDriverManager();
    //             if (DM != NULL) {
    //                 UTL_PROPERTY_MANAGER *PM = DM -> GetPropertyManager(generic_driver_name);
    //                 if (PM != NULL) {                                   // check that there are valid self sufficient physical drivers
    //                     int ndrivers = DM -> GetDriversNum();
    //                     for (int ii = 0; ii < ndrivers; ii++) {
    //                         UTL_DRIVER *drv = DM -> GetDriver(ii);
    //                         if ((drv != NULL) && ((drv -> GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL) || 
    //                                               (drv -> GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL))) {
    //                             const char *drv_gen = drv -> GetGenericName();
    //                             if ((drv_gen != NULL) && (strcmp(drv_gen, generic_driver_name) == 0)) {
    //                                 if (drv -> ModelSupported(model))
    //                                     return PM;
    //                             }
    //                         }
    //                     }
    //                 }
    //             }
    //         }
    //         return NULL;
    //     }

    // ---------------------------------------------------------------------------

    // Global pin declaration (GX1x pins)
    PinML GX1_P000("GX1_P000"), GX1_P001("GX1_P001"), GX1_P002("GX1_P002"), GX1_P003("GX1_P003"), GX1_P004("GX1_P004"), GX1_P005("GX1_P005"), GX1_P006("GX1_P006"), GX1_P007("GX1_P007");
    PinML GX1_P008("GX1_P008"), GX1_P009("GX1_P009"), GX1_P010("GX1_P010"), GX1_P011("GX1_P011"), GX1_P012("GX1_P012"), GX1_P013("GX1_P013"), GX1_P014("GX1_P014"), GX1_P015("GX1_P015");
    PinML GX1_P016("GX1_P016"), GX1_P017("GX1_P017"), GX1_P018("GX1_P018"), GX1_P019("GX1_P019"), GX1_P020("GX1_P020"), GX1_P021("GX1_P021"), GX1_P022("GX1_P022"), GX1_P023("GX1_P023");
    PinML GX1_P024("GX1_P024"), GX1_P025("GX1_P025"), GX1_P026("GX1_P026"), GX1_P027("GX1_P027"), GX1_P028("GX1_P028"), GX1_P029("GX1_P029"), GX1_P030("GX1_P030"), GX1_P031("GX1_P031");
    PinML GX1_P032("GX1_P032"), GX1_P033("GX1_P033"), GX1_P034("GX1_P034"), GX1_P035("GX1_P035"), GX1_P036("GX1_P036"), GX1_P037("GX1_P037"), GX1_P038("GX1_P038"), GX1_P039("GX1_P039");
    PinML GX1_P040("GX1_P040"), GX1_P041("GX1_P041"), GX1_P042("GX1_P042"), GX1_P043("GX1_P043"), GX1_P044("GX1_P044"), GX1_P045("GX1_P045"), GX1_P046("GX1_P046"), GX1_P047("GX1_P047");
    PinML GX1_P048("GX1_P048"), GX1_P049("GX1_P049"), GX1_P050("GX1_P050"), GX1_P051("GX1_P051"), GX1_P052("GX1_P052"), GX1_P053("GX1_P053"), GX1_P054("GX1_P054"), GX1_P055("GX1_P055");
    PinML GX1_P056("GX1_P056"), GX1_P057("GX1_P057"), GX1_P058("GX1_P058"), GX1_P059("GX1_P059"), GX1_P060("GX1_P060"), GX1_P061("GX1_P061"), GX1_P062("GX1_P062"), GX1_P063("GX1_P063");
    PinML GX1_PG1("GX1_PG1");
    PinML GX1_PG2("GX1_PG2");
    PinML GX1_PG3("GX1_PG3");
    PinML GX1_PG4("GX1_PG4");
    PinML GX1_PG5("GX1_PG5");
    PinML GX1_PG6("GX1_PG6");
    PinML GX1_PG7("GX1_PG7");
    PinML GX1_PG8("GX1_PG8");
    PinML GX1_AllPG("GX1_AllPG");
    PinML GX1_AllPins("GX1_AllPins");
    PinML GX1_InPins1("GX1_InPins1");
    PinML GX1_OutPins1("GX1_OutPins1");
    PinML GX1_InPins2("GX1_InPins2");
    PinML GX1_OutPins2("GX1_OutPins2");
    PinML GX1_BidPins("GX1_BidPins");
    PinML GX1_Clks("GX1_Clks");
    PinML GX1_DIG1Pins("GX1_DIG1Pins");

    // Global pin declaration (SDU pins)
    PinML SDU_P001("SDU_P001");
    PinML SDU_AllPins("SDU_AllPins");

    // Global pin declaration (HDVI pins)
    PinML HDVI_PG1("HDVI_PG1");
    PinML HDVI_PG2("HDVI_PG2");
    PinML HDVI_PG3("HDVI_PG3");
    PinML HDVI_AllPins("HDVI_AllPins");

    // Global pin declaration (DPS1x pins)
    PinML DPS1_AllPins("DPS1_AllPins");

    // Global pin declaration (DPS16 pins)
    PinML DPS16_AllPins("DPS16_AllPins");

    // Global pin declaration (VI1x pins)
    PinML VI1_AllPins("VI1_AllPins");

    // Global pin declaration (VIS16 pins)
    PinML VIS16_AllPins("VIS16_AllPins");

    // Global pin declaration (PD3x pins)
    PinML PD3x_PG1("PD3x_PG1");
    PinML PD3x_PG2("PD3x_PG2");
    PinML PD3x_AllPG("PD3x_AllPG");
    PinML PD3x_AllPins("PD3x_AllPins");

    // Global pin declaration (AllPins)
    PinML AllPins("GX1_AllPins+SDU_AllPins+HDVI_AllPins+DPS1_AllPins+DPS16_AllPins+VI1_AllPins+VIS16_AllPins+PD3x_AllPins");
} // namespace

// ---------------------------------------------------------------------------

#if TEST_SETUPINFO
// SetupInfo: AdapterBoard, Loadboard and other common setup information
TEST(SetupInfo)
{
    using namespace UT_DEBUG;
    PrintTestName();

    displayPins(AllPins);
}
#endif // TEST_SETUPINFO

// ---------------------------------------------------------------------------

#if TEST_FUNCTEST_METHOD_PARAM_CHECK
TEST(FuncTestMethodParamCheck)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");
    // Note: One can have Single TestGroup with single TestMethod/ParamCheck, or
    //                    Single TestGroup with multiple TestMethod/ParamCheck or
    //                    Multiple TestGroup with different TestMethod/ParamCheck validation
    //       The example below is single ParamCheck error per TestGroup instance.
    NEGATIVE(ExecuteTestGroup("FuncTest_ParamCheck_SETUP_AND_EXECUTE"));
    NEGATIVE(ExecuteTestGroup("FuncTest_ParamCheck_GetPins"));
    NEGATIVE(ExecuteTestGroup("FuncTest_ParamCheck_DIGITAL_PINS"));
    // ...
    // NEGATIVE(ExecuteTestGroup("FuncTest_ParamCheck_LOCAL_INVALID_FAIL_BIN_NAME"));
    // NEGATIVE(ExecuteTestGroup("FuncTest_ParamCheck_LIMIT_INVALID_LIMIT_STRUCT"));
    // NEGATIVE(ExecuteTestGroup("FuncTest_ParamCheck_INVALID_LIMIT_SOURCE"));
    // NEGATIVE(ExecuteTestGroup("FuncTest_ParamCheck_INVALID_LEVEL_SETUP"));
    // NEGATIVE(ExecuteTestGroup("FuncTest_ParamCheck_INVALID_CALL_AFTER_SETUP"));
    // ...
}
#endif // TEST_FUNCTEST_METHOD_PARAM_CHECK

// ---------------------------------------------------------------------------

#if TEST_STATIC_IDD_PARAM_CHECK
TEST(StaticIDDParamCheck)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");

    subTestHeader("Valid StaticIDD ParamCheck");
    ExecuteTestGroup("StaticIDD_PositiveTest");

    subTestHeader("Valid StaticIDD Result Check");
    CHECK(checkEqual(TestGroupResult(    "StaticIDD_PositiveTest", EnumM<TM_RESULT>(TM_FAIL)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_RowEnableFalse",         TM_NOTEST, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_RowEnableFalse", "Row1", TM_NOTEST, UTL_VOID), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_SingleRow",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_SingleRow", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 1_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_SingleRowAutoRange_1mA",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_SingleRowAutoRange_1mA", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 1_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_SingleRowAutoRange_100uA",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_SingleRowAutoRange_100uA", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 100_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_MultipleRow",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRow", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(),   1_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRow", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRow", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(),  10_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_MultipleRowWithDisabledRows",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithDisabledRows", "Row1", TM_PASS,   FloatM1D(GX1_PG1.GetNumPins(),   1_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithDisabledRows", "Row2", TM_NOTEST, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithDisabledRows", "Row3", TM_PASS,   FloatM1D(GX1_PG3.GetNumPins(),  10_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_MultipleRowWithLimitIdAndName",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithLimitIdAndName", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(),   1_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithLimitIdAndName", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithLimitIdAndName", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(),  10_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_MultipleRowWithSomeNoLimits",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithSomeNoLimits", "Row1", TM_NOTEST, FloatM1D(GX1_PG1.GetNumPins(),   0)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithSomeNoLimits", "Row2", TM_PASS,   FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithSomeNoLimits", "Row3", TM_NOTEST, FloatM1D(GX1_PG3.GetNumPins(),   0)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_MultipleRowWithFailingLimits",         TM_FAIL, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithFailingLimits", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(),   1_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithFailingLimits", "Row2", TM_FAIL, FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithFailingLimits", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(),  10_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_MultipleRowWithDifferentNumAverages",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithDifferentNumAverages", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(),   1_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithDifferentNumAverages", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRowWithDifferentNumAverages", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(),  10_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_LastRowAutoRange_10uA",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_LastRowAutoRange_10uA", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(),   1_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_LastRowAutoRange_10uA", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_LastRowAutoRange_10uA", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(),  10_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_LastRowAutoRange_1mA",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_LastRowAutoRange_1mA", "Row1", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(),  10_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_LastRowAutoRange_1mA", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_LastRowAutoRange_1mA", "Row3", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(),   1_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_SingleRow_With_NullPins",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_SingleRow_With_NullPins", "Row1", TM_PASS, FloatM1D(5,  1_mA)), true));          // GX1_P000+GX1_P001+NULL_P001+GX1_P002+GX1_P003

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_SingleRow_SamePinsMultipleTimes",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_SingleRow_SamePinsMultipleTimes", "Row1", TM_PASS, FloatM1D(16,  1_mA)), true)); // 16:GX1_P000+GX1_P001+GX1_PG1+GX1_InPins1

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_SingleRow_WithDelay_0s",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_SingleRow_WithDelay_0s", "Row1", TM_PASS, FloatM1D(GX1_P000.GetNumPins(), 1_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_SingleRow_WithDelay_10ms",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_SingleRow_WithDelay_10ms", "Row1", TM_PASS, FloatM1D(GX1_P000.GetNumPins(), 100_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_SingleRow_HDVI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_SingleRow_HDVI", "Row1", TM_PASS, FloatM1D(HDVI_PG1.GetNumPins(), 0.7_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_SingleRow_DPS1",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_SingleRow_DPS1", "Row1", TM_PASS, FloatM1D(DPS1_AllPins.GetNumPins(), 0.8_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_SingleRow_DPS16",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_SingleRow_DPS16", "Row1", TM_PASS, FloatM1D(DPS16_AllPins.GetNumPins(), 0.7_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_SingleRow_VI1",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_SingleRow_VI1", "Row1", TM_PASS, FloatM1D(VI1_AllPins.GetNumPins(), 0.7_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_SingleRow_VIS16",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_SingleRow_VIS16", "Row1", TM_PASS, FloatM1D(VIS16_AllPins.GetNumPins(), 0.8_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_SingleRow_PD3x",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_SingleRow_PD3x", "Row1", TM_PASS, FloatM1D(PD3x_AllPins.GetNumPins(), 0.7_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("StaticIDD_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(),       1.0_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row2", TM_PASS, FloatM1D(HDVI_PG1.GetNumPins(),      0.7_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row3", TM_PASS, FloatM1D(DPS1_AllPins.GetNumPins(),  0.8_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row4", TM_PASS, FloatM1D(DPS16_AllPins.GetNumPins(), 0.7_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row5", TM_PASS, FloatM1D(VI1_AllPins.GetNumPins(),   0.8_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row6", TM_PASS, FloatM1D(VIS16_AllPins.GetNumPins(), 0.7_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "StaticIDD_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row7", TM_PASS, FloatM1D(PD3x_PG1.GetNumPins(),      1.0_mA)), true));
}
#endif // TEST_STATIC_IDD_PARAM_CHECK

// ---------------------------------------------------------------------------

#if TEST_STATIC_IDD_PARAM_CHECK_NEGATIVE
TEST(StaticIDDParamCheckNegative)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");
    // Note: One can have Single TestGroup with single TestMethod/ParamCheck, or
    //                    Single TestGroup with multiple TestMethod/ParamCheck or
    //                    Multiple TestGroup with different TestMethod/ParamCheck validation
    //       The example below is single ParamCheck error per TestGroup instance.
    NEGATIVE(ExecuteTestGroup("StaticIDD_ParamCheck_1"));
}
#endif // TEST_STATIC_IDD_PARAM_CHECK_NEGATIVE

// ---------------------------------------------------------------------------

#if TEST_PATTERN_BURST_PARAM_CHECK
TEST(PatternBurstParamCheck)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");
    subTestHeader("Valid PatternBurst ParamCheck");
    ExecuteTestGroup("PatternBurst_PositiveTest");
    subTestHeader("Valid PatternBurst Result Check");
    CHECK(checkEqual(TestGroupResult(    "PatternBurst_PositiveTest", EnumM<TM_RESULT>(TM_FAIL)),true));
    CHECK(checkEqual(BlockResultAndValue("PatternBurst_PositiveTest", "EnableFalseNoPinsNoPatNoLim",           TM_NOTEST, UTL_VOID                   ),true));
    CHECK(checkEqual(RowResultAndValue(  "PatternBurst_PositiveTest", "EnableFalseNoPinsNoPatNoLim",   "Row1", TM_NOTEST, EnumM<TM_RESULT>(TM_NOTEST)),true));
//  CHECK(checkEqual(BlockResultAndValue("PatternBurst_PositiveTest", "EnablePinsPatNoLim",                    TM_NOTEST, EnumM<TM_RESULT>(TM_NOTEST)),true));
    CHECK(checkEqual(BlockResultAndValue("PatternBurst_PositiveTest", "EnablePinsPatNoLim",                    TM_NOTEST, UTL_VOID                   ),true));
    CHECK(checkEqual(RowResultAndValue(  "PatternBurst_PositiveTest", "EnablePinsPatNoLim",            "Row1", TM_NOTEST, EnumM<TM_RESULT>(TM_PASS  )),true));
//  CHECK(checkEqual(BlockResultAndValue("PatternBurst_PositiveTest", "EnablePinsPatLim",                      TM_PASS,   EnumM<TM_RESULT>(TM_PASS  )),true));
    CHECK(checkEqual(BlockResultAndValue("PatternBurst_PositiveTest", "EnablePinsPatLim",                      TM_PASS,   UTL_VOID                   ),true));
    CHECK(checkEqual(RowResultAndValue(  "PatternBurst_PositiveTest", "EnablePinsPatLim",              "Row1", TM_PASS,   EnumM<TM_RESULT>(TM_PASS  )),true));
//  CHECK(checkEqual(BlockResultAndValue("PatternBurst_PositiveTest", "EnableNullPinPatLim",                   TM_PASS,   EnumM<TM_RESULT>(TM_PASS  )),true));
    CHECK(checkEqual(BlockResultAndValue("PatternBurst_PositiveTest", "EnableNullPinPatLim",                   TM_PASS,   UTL_VOID                   ),true));
    CHECK(checkEqual(RowResultAndValue(  "PatternBurst_PositiveTest", "EnableNullPinPatLim",           "Row1", TM_PASS,   EnumM<TM_RESULT>(TM_PASS  )),true));
//  CHECK(checkEqual(BlockResultAndValue("PatternBurst_PositiveTest", "EnableOnePassOneNoTestOneFail",         TM_FAIL,   EnumM<TM_RESULT>(TM_FAIL  )),true));
    CHECK(checkEqual(BlockResultAndValue("PatternBurst_PositiveTest", "EnableOnePassOneNoTestOneFail",         TM_FAIL,   UTL_VOID                   ),true));
    CHECK(checkEqual(RowResultAndValue(  "PatternBurst_PositiveTest", "EnableOnePassOneNoTestOneFail", "Row1", TM_PASS,   EnumM<TM_RESULT>(TM_PASS  )),true));
    CHECK(checkEqual(RowResultAndValue(  "PatternBurst_PositiveTest", "EnableOnePassOneNoTestOneFail", "Row2", TM_NOTEST, EnumM<TM_RESULT>(TM_PASS  )),true));
    CHECK(checkEqual(RowResultAndValue(  "PatternBurst_PositiveTest", "EnableOnePassOneNoTestOneFail", "Row3", TM_FAIL,   EnumM<TM_RESULT>(TM_FAIL  )),true));
//  CHECK(checkEqual(BlockResultAndValue("PatternBurst_PositiveTest", "EnableOnePassOneNoTestOneFail",         TM_FAIL,   EnumM<TM_RESULT>(TM_FAIL  )),true));
    CHECK(checkEqual(BlockResultAndValue("PatternBurst_PositiveTest", "EnableOnePassOneNoTestOneFailOneDisable",         TM_FAIL,   UTL_VOID                   ),true));
    CHECK(checkEqual(RowResultAndValue(  "PatternBurst_PositiveTest", "EnableOnePassOneNoTestOneFailOneDisable", "Row1", TM_PASS,   EnumM<TM_RESULT>(TM_PASS  )),true));
    CHECK(checkEqual(RowResultAndValue(  "PatternBurst_PositiveTest", "EnableOnePassOneNoTestOneFailOneDisable", "Row2", TM_NOTEST, EnumM<TM_RESULT>(TM_PASS  )),true));
    CHECK(checkEqual(RowResultAndValue(  "PatternBurst_PositiveTest", "EnableOnePassOneNoTestOneFailOneDisable", "Row3", TM_NOTEST, EnumM<TM_RESULT>(TM_NOTEST)),true));
    CHECK(checkEqual(RowResultAndValue(  "PatternBurst_PositiveTest", "EnableOnePassOneNoTestOneFailOneDisable", "Row4", TM_FAIL,   EnumM<TM_RESULT>(TM_FAIL  )),true));
}

TEST(PatternBurstGXPDTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "gxpd_diag_levels", "GXPD_DIGSetup1");
    subTestHeader("Valid PatternBurst GXPD Test");
    ExecuteTestGroup("PatternBurst_GXPD_Test");
    subTestHeader("Valid PatternBurst GXPD Result Check");
    CHECK(checkEqual(TestGroupResult(    "PatternBurst_GXPD_Test", EnumM<TM_RESULT>(TM_PASS)),true));
    CHECK(checkEqual(BlockResultAndValue("PatternBurst_GXPD_Test", "GXPD_PatternBurst_Pat1", TM_PASS, UTL_VOID),true));
    CHECK(checkEqual(RowResultAndValue(  "PatternBurst_GXPD_Test", "GXPD_PatternBurst_Pat1", "ER0", TM_PASS, EnumM<TM_RESULT>(TM_PASS)),true));
}
#endif // TEST_PATTERN_BURST_PARAM_CHECK

// ---------------------------------------------------------------------------

#if TEST_PATTERN_BURST_PARAM_CHECK_NEGATIVE
TEST(PatternBurstParamCheckNegativeNoPatternSetup)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels");
    // Note: One can have Single TestGroup with single TestMethod/ParamCheck, or
    //                    Single TestGroup with multiple TestMethod/ParamCheck or
    //                    Multiple TestGroup with different TestMethod/ParamCheck validation
    //       The example below is single ParamCheck error per TestGroup instance.
    NEGATIVE(ExecuteTestGroup("PatternBurst_ParamCheck_1"));
}

TEST(PatternBurstParamCheckNegative)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");
    // Note: One can have Single TestGroup with single TestMethod/ParamCheck, or
    //                    Single TestGroup with multiple TestMethod/ParamCheck or
    //                    Multiple TestGroup with different TestMethod/ParamCheck validation
    //       The example below is single ParamCheck error per TestGroup instance.
    NEGATIVE(ExecuteTestGroup("PatternBurst_ParamCheck_2"));
}
#endif // TEST_PATTERN_BURST_PARAM_CHECK_NEGATIVE

// ---------------------------------------------------------------------------

#if TEST_LEAKAGE_PARAM_CHECK
TEST(LeakageParamCheck)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");

    subTestHeader("Valid Leakage ParamCheck");
    ExecuteTestGroup("Leakage_PositiveTest");

    subTestHeader("Valid Leakage Result Check");
    CHECK(checkEqual(TestGroupResult(    "Leakage_PositiveTest", EnumM<TM_RESULT>(TM_FAIL)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_RowEnableFalse",         TM_NOTEST, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_RowEnableFalse", "Row1", TM_NOTEST, UTL_VOID), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_SingleRow",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_SingleRow", "Row1", TM_PASS, FloatM1D(GX1_InPins1.GetNumPins(), 10_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_SingleRowAutoRange_InPins1_2mA",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_SingleRowAutoRange_InPins1_2mA", "Row1", TM_PASS, FloatM1D(GX1_InPins1.GetNumPins(), 1_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_SingleRowAutoRange_InPins1_200uA",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_SingleRowAutoRange_InPins1_200uA", "Row1", TM_PASS, FloatM1D(GX1_InPins1.GetNumPins(), 100_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_MultipleRow",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRow", "Row1", TM_PASS, FloatM1D(GX1_InPins1.GetNumPins(),  10_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRow", "Row2", TM_PASS, FloatM1D(GX1_InPins2.GetNumPins(),  20_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRow", "Row3", TM_PASS, FloatM1D(GX1_OutPins1.GetNumPins(), 30_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRow", "Row4", TM_PASS, FloatM1D(GX1_OutPins2.GetNumPins(), 40_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_MultipleRowWithDisabledRows",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithDisabledRows", "Row1", TM_PASS,   FloatM1D(GX1_InPins1.GetNumPins(),  10_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithDisabledRows", "Row2", TM_NOTEST, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithDisabledRows", "Row3", TM_NOTEST, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithDisabledRows", "Row4", TM_PASS,   FloatM1D(GX1_OutPins2.GetNumPins(), 40_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_MultipleRowWithLimitIdAndName",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithLimitIdAndName", "Row1", TM_PASS, FloatM1D(GX1_InPins1.GetNumPins(),  10_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithLimitIdAndName", "Row2", TM_PASS, FloatM1D(GX1_InPins2.GetNumPins(),  20_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithLimitIdAndName", "Row3", TM_PASS, FloatM1D(GX1_OutPins1.GetNumPins(), 30_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithLimitIdAndName", "Row4", TM_PASS, FloatM1D(GX1_OutPins2.GetNumPins(), 40_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_MultipleRowWithSomeNoLimits",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithSomeNoLimits", "Row1", TM_PASS,   FloatM1D(GX1_InPins1.GetNumPins(),  10_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithSomeNoLimits", "Row2", TM_NOTEST, FloatM1D(GX1_InPins2.GetNumPins(),     0)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithSomeNoLimits", "Row3", TM_PASS,   FloatM1D(GX1_OutPins1.GetNumPins(), 30_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithSomeNoLimits", "Row4", TM_NOTEST, FloatM1D(GX1_OutPins2.GetNumPins(),    0)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_MultipleRowWithFailingLimits",         TM_FAIL, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithFailingLimits", "Row1", TM_PASS, FloatM1D(GX1_InPins1.GetNumPins(),  10_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithFailingLimits", "Row2", TM_FAIL, FloatM1D(GX1_InPins2.GetNumPins(),  60_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithFailingLimits", "Row3", TM_PASS, FloatM1D(GX1_OutPins1.GetNumPins(), 30_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithFailingLimits", "Row4", TM_PASS, FloatM1D(GX1_OutPins2.GetNumPins(), 40_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_MultipleRowWithDifferentMaxAllowedCurrent",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithDifferentMaxAllowedCurrent", "Row1", TM_PASS, FloatM1D(GX1_InPins1.GetNumPins(),  10_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithDifferentMaxAllowedCurrent", "Row2", TM_PASS, FloatM1D(GX1_InPins2.GetNumPins(),  20_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithDifferentMaxAllowedCurrent", "Row3", TM_PASS, FloatM1D(GX1_OutPins1.GetNumPins(), 30_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithDifferentMaxAllowedCurrent", "Row4", TM_PASS, FloatM1D(GX1_OutPins2.GetNumPins(), 40_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_MultipleRowWithDifferentNumAverages",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithDifferentNumAverages", "Row1", TM_PASS, FloatM1D(GX1_InPins1.GetNumPins(),  10_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithDifferentNumAverages", "Row2", TM_PASS, FloatM1D(GX1_InPins2.GetNumPins(),  20_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithDifferentNumAverages", "Row3", TM_PASS, FloatM1D(GX1_OutPins1.GetNumPins(), 30_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRowWithDifferentNumAverages", "Row4", TM_PASS, FloatM1D(GX1_OutPins2.GetNumPins(), 40_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_LastRowAutoRange_20uA",              TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_LastRowAutoRange_20uA", "Row1",      TM_PASS, FloatM1D(GX1_InPins1.GetNumPins(),  10_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_LastRowAutoRange_20uA", "Row3",      TM_PASS, FloatM1D(GX1_OutPins1.GetNumPins(), 30_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_LastRowAutoRange_20uA", "Row4",      TM_PASS, FloatM1D(GX1_OutPins2.GetNumPins(), 40_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_LastRowAutoRange_20uA", "Row2_Auto", TM_PASS, FloatM1D(GX1_InPins2.GetNumPins(),   7_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_LastRowAutoRange_200uA",              TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_LastRowAutoRange_200uA", "Row1",      TM_PASS, FloatM1D(GX1_InPins1.GetNumPins(),  10_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_LastRowAutoRange_200uA", "Row2",      TM_PASS, FloatM1D(GX1_InPins2.GetNumPins(),  20_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_LastRowAutoRange_200uA", "Row3",      TM_PASS, FloatM1D(GX1_OutPins1.GetNumPins(), 30_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_LastRowAutoRange_200uA", "Row4_Auto", TM_PASS, FloatM1D(GX1_OutPins2.GetNumPins(), 40_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_SingleRow_With_NullPins",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_SingleRow_With_NullPins", "Row1", TM_PASS, FloatM1D(5, 1_mA)), true));   // 5: GX1_P000+GX1_P001+NULL_P001+GX1_P002+GX1_P003

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_SingleRow_SamePinsMultipleTimes",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_SingleRow_SamePinsMultipleTimes", "Row1", TM_PASS, FloatM1D(12, 1_mA)), true));  // 12: GX1_P000+GX1_P002+GX1_InPins1

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_SingleRow_WithDelay_0s",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_SingleRow_WithDelay_0s", "Row1", TM_PASS, FloatM1D(GX1_P000.GetNumPins(), 1_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_SingleRow_WithDelay_10ms",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_SingleRow_WithDelay_10ms", "Row1", TM_PASS, FloatM1D(GX1_P000.GetNumPins(), 100_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_SingleRow_HDVI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_SingleRow_HDVI", "Row1", TM_PASS, FloatM1D(HDVI_PG1.GetNumPins(), 11_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_SingleRow_DPS1",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_SingleRow_DPS1", "Row1", TM_PASS, FloatM1D(DPS1_AllPins.GetNumPins(), 12_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_SingleRow_DPS16",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_SingleRow_DPS16", "Row1", TM_PASS, FloatM1D(DPS16_AllPins.GetNumPins(), 13_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_SingleRow_VI1",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_SingleRow_VI1", "Row1", TM_PASS, FloatM1D(VI1_AllPins.GetNumPins(), 14_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_SingleRow_VIS16",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_SingleRow_VIS16", "Row1", TM_PASS, FloatM1D(VIS16_AllPins.GetNumPins(), 15_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_SingleRow_PD3x",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_SingleRow_PD3x", "Row1", TM_PASS, FloatM1D(PD3x_AllPins.GetNumPins(), 16_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("Leakage_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row1", TM_PASS, FloatM1D(GX1_InPins1.GetNumPins(),   10_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row2", TM_PASS, FloatM1D(HDVI_PG1.GetNumPins(),      11_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row3", TM_PASS, FloatM1D(DPS1_AllPins.GetNumPins(),  12_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row4", TM_PASS, FloatM1D(DPS16_AllPins.GetNumPins(), 13_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row5", TM_PASS, FloatM1D(VI1_AllPins.GetNumPins(),   14_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row6", TM_PASS, FloatM1D(VIS16_AllPins.GetNumPins(), 15_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Leakage_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row7", TM_PASS, FloatM1D(PD3x_AllPins.GetNumPins(),  16_uA)), true));
}
#endif // TEST_LEAKAGE_PARAM_CHECK

// ---------------------------------------------------------------------------

#if TEST_LEAKAGE_PARAM_CHECK_NEGATIVE
TEST(LeakageParamCheckNegative)
{
    using namespace UT_DEBUG;
    PrintTestName();

    subTestHeader("Leakage ParamCheck 1");
    {
        UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels" /* , "DIGSetup1" */);
        NEGATIVE(ExecuteTestGroup("Leakage_ParamCheck_1"));
    }

    subTestHeader("Leakage ParamCheck 2");
    {
        UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");
        NEGATIVE(ExecuteTestGroup("Leakage_ParamCheck_2"));
    }
}
#endif // TEST_LEAKAGE_PARAM_CHECK_NEGATIVE

// ---------------------------------------------------------------------------

#if TEST_DC_MEASURE_PARAM_CHECK
TEST(DCMeasureParamCheck)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");

    subTestHeader("Valid DCMeasure ParamCheck");
    ExecuteTestGroup("DCMeasure_PositiveTest");

    subTestHeader("Valid DCMeasure Result Check");
    CHECK(checkEqual(TestGroupResult(    "DCMeasure_PositiveTest", EnumM<TM_RESULT>(TM_PASS)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_RowEnableFalse",         TM_NOTEST, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_RowEnableFalse", "Row1", TM_NOTEST, UTL_VOID), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_MI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_MI", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 1_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_MV",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_MV", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRowAutoRange_MI_1mA",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRowAutoRange_MI_1mA", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 1_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRowAutoRange_MV_3V",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRowAutoRange_MV_3V", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_MultipleRow_MI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRow_MI", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 1_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRow_MI", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_MultipleRow_MV",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRow_MV", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRow_MV", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 5_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_MultipleRowWithDisabledRows_MI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithDisabledRows_MI", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 1_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithDisabledRows_MI", "Row2", TM_NOTEST, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithDisabledRows_MI", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 10_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_MultipleRowWithDisabledRows_MV",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithDisabledRows_MV", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithDisabledRows_MV", "Row2", TM_NOTEST, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithDisabledRows_MV", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 5_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_MultipleRowWithLimitIdAndName_MI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithLimitIdAndName_MI", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 1_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithLimitIdAndName_MI", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithLimitIdAndName_MI", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 10_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_MultipleRowWithLimitIdAndName_MV",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithLimitIdAndName_MV", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithLimitIdAndName_MV", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 4_V)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithLimitIdAndName_MV", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 5_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_MultipleRowWithSomeNoLimits_MI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithSomeNoLimits_MI", "Row1", TM_NOTEST, FloatM1D(GX1_PG1.GetNumPins(), 0)),     true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithSomeNoLimits_MI", "Row2", TM_PASS,   FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithSomeNoLimits_MI", "Row3", TM_NOTEST, FloatM1D(GX1_PG3.GetNumPins(), 0)),     true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_MultipleRowWithSomeNoLimits_MV",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithSomeNoLimits_MV", "Row1", TM_NOTEST, FloatM1D(GX1_PG1.GetNumPins(), 0)),  true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithSomeNoLimits_MV", "Row2", TM_PASS,   FloatM1D(GX1_PG2.GetNumPins(), 4_V)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithSomeNoLimits_MV", "Row3", TM_NOTEST, FloatM1D(GX1_PG3.GetNumPins(), 0)),  true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_MultipleRowWithFailingLimits_MI",         TM_PASS, UTL_VOID), true)); // (((..., TM_FAIL, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithFailingLimits_MI", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 1_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithFailingLimits_MI", "Row2", TM_NOTEST, UTL_VOID), true)); // (((..., TM_FAIL, FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithFailingLimits_MI", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 10_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_MultipleRowWithFailingLimits_MV",         TM_PASS, UTL_VOID), true)); // (((..., TM_FAIL, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithFailingLimits_MV", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithFailingLimits_MV", "Row2", TM_NOTEST, UTL_VOID), true)); // (((..., TM_FAIL, FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithFailingLimits_MV", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 5_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_MultipleRowWithDifferentNumAverages_MI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithDifferentNumAverages_MI", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 1_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithDifferentNumAverages_MI", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithDifferentNumAverages_MI", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 10_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_MultipleRowWithDifferentNumAverages_MV",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithDifferentNumAverages_MV", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithDifferentNumAverages_MV", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 4_V)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRowWithDifferentNumAverages_MV", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 5_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_LastRowAutoRange_MI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_LastRowAutoRange_MI", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 1_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_LastRowAutoRange_MI", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_LastRowAutoRange_MI", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 10_uA)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_LastRowAutoRange_MV",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_LastRowAutoRange_MV", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_LastRowAutoRange_MV", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 5_V)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_LastRowAutoRange_MV", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 4_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_With_NullPins_MI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_With_NullPins_MI", "Row1", TM_PASS, FloatM1D(5, 1_mA)), true));  // 5: GX1_P000+GX1_P001+NULL_P001+GX1_P002+GX1_P003

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_With_NullPins_MV",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_With_NullPins_MV", "Row1", TM_PASS, FloatM1D(5, 3_V)), true));   // 5: GX1_P000+GX1_P001+NULL_P001+GX1_P002+GX1_P003
    
    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_SamePinsMultipleTimes_MI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_SamePinsMultipleTimes_MI", "Row1", TM_PASS, FloatM1D(16, 1_mA)), true)); // 16: GX1_P000+GX1_P001+GX1_PG1+GX1_InPins1
    
    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_SamePinsMultipleTimes_MV",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_SamePinsMultipleTimes_MV", "Row1", TM_PASS, FloatM1D(16, 3_V)), true));  // 16: GX1_P000+GX1_P001+GX1_PG1+GX1_InPins1
    
    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_WithDelay_0s_MI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_WithDelay_0s_MI", "Row1", TM_PASS, FloatM1D(GX1_P000.GetNumPins(), 1_mA)), true));
    
    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_WithDelay_0s_MV",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_WithDelay_0s_MV", "Row1", TM_PASS, FloatM1D(GX1_P000.GetNumPins(), 3_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_WithDelay_10ms_MI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_WithDelay_10ms_MI", "Row1", TM_PASS, FloatM1D(GX1_P000.GetNumPins(), 1_mA)), true));
    
    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_WithDelay_10ms_MV",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_WithDelay_10ms_MV", "Row1", TM_PASS, FloatM1D(GX1_P000.GetNumPins(), 3_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_MI_HDVI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_MI_HDVI", "Row1", TM_PASS, FloatM1D(HDVI_PG1.GetNumPins(), 1_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_MV_HDVI",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_MV_HDVI", "Row1", TM_PASS, FloatM1D(HDVI_PG1.GetNumPins(), 3_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_MI_DPS1",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_MI_DPS1", "Row1", TM_PASS, FloatM1D(DPS1_AllPins.GetNumPins(), 1_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_MV_DPS1",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_MV_DPS1", "Row1", TM_PASS, FloatM1D(DPS1_AllPins.GetNumPins(), 3_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_MI_DPS16",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_MI_DPS16", "Row1", TM_PASS, FloatM1D(DPS16_AllPins.GetNumPins(), 1_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_MV_DPS16",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_MV_DPS16", "Row1", TM_PASS, FloatM1D(DPS16_AllPins.GetNumPins(), 3_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_MI_VI1",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_MI_VI1", "Row1", TM_PASS, FloatM1D(VI1_AllPins.GetNumPins(), 1_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_MV_VI1",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_MV_VI1", "Row1", TM_PASS, FloatM1D(VI1_AllPins.GetNumPins(), 3_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_MI_VIS16",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_MI_VIS16", "Row1", TM_PASS, FloatM1D(VIS16_AllPins.GetNumPins(), 1_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_MV_VIS16",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_MV_VIS16", "Row1", TM_PASS, FloatM1D(VIS16_AllPins.GetNumPins(), 3_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_MI_PD3x",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_MI_PD3x", "Row1", TM_PASS, FloatM1D(PD3x_AllPins.GetNumPins(), 1_mA)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_SingleRow_MV_PD3x",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_SingleRow_MV_PD3x", "Row1", TM_PASS, FloatM1D(PD3x_AllPins.GetNumPins(), 3_V)), true));

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_MultipleRow_MI_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRow_MI_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row1", TM_PASS, FloatM1D(GX1_InPins1.GetNumPins(), 1_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRow_MI_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row2", TM_PASS, FloatM1D(8+5+5+5+5+16, 1_mA)), true));   // 8+5+5+5+5+16: HDVI_PG1+DPS1_AllPins+DPS16_AllPins+VI1_AllPins+VIS16_AllPins+PD3x_AllPins

    CHECK(checkEqual(BlockResultAndValue("DCMeasure_PositiveTest", "Block_MultipleRow_MV_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x",         TM_PASS, UTL_VOID), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRow_MV_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row1", TM_PASS, FloatM1D(GX1_InPins1.GetNumPins(), 3_V)), true));
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRow_MV_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row2", TM_PASS, FloatM1D(8+5+5+5+5, 3_V)), true));       // 8+5+5+5+5: HDVI_PG1+DPS1_AllPins+DPS16_AllPins+VI1_AllPins+VIS16_AllPins
    CHECK(checkEqual(RowResultAndValue(  "DCMeasure_PositiveTest", "Block_MultipleRow_MV_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row3", TM_PASS, FloatM1D(PD3x_AllPins.GetNumPins(), 3_V)), true));
}
#endif // TEST_DC_MEASURE_PARAM_CHECK

// ---------------------------------------------------------------------------

#if TEST_DC_MEASURE_PARAM_CHECK_NEGATIVE
TEST(DCMeasureParamCheckNegative)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");
    NEGATIVE(ExecuteTestGroup("DCMeasure_ParamCheck_1"));
}
#endif // TEST_DC_MEASURE_PARAM_CHECK_NEGATIVE

// ---------------------------------------------------------------------------

#if TEST_OPENS_SHORTS_PARAM_CHECK
TEST(OpensShortsParamCheck)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");
    subTestHeader("Valid OpensShorts ParamCheck");
    ExecuteTestGroup("OpensShorts_PositiveTest");
    subTestHeader("Valid OpensShorts Result Check");
    CHECK(checkEqual(TestGroupResult(    "OpensShorts_PositiveTest",                                              EnumM<TM_RESULT>(TM_FAIL)),                              true));
    CHECK(checkEqual(BlockResultAndValue("OpensShorts_PositiveTest",  "EnableFalse",                              TM_NOTEST,  UTL_VOID),                                   true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableFalse",                      "Row1", TM_NOTEST,  UTL_VOID),                                   true));

    CHECK(checkEqual(BlockResultAndValue("OpensShorts_PositiveTest",  "EnableGoNoGo",                             TM_PASS,    UTL_VOID),                                   true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableGoNoGo",                     "Row1", TM_PASS,    EnumM<TM_RESULT>(TM_PASS)),                  true));

    CHECK(checkEqual(BlockResultAndValue("OpensShorts_PositiveTest",  "EnableParametricNoLim",                    TM_NOTEST,  UTL_VOID),                                   true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricNoLim",            "Row1", TM_NOTEST,  FloatM1D(GX1_AllPins.GetNumPins(),0_V)),      true));

    CHECK(checkEqual(BlockResultAndValue("OpensShorts_PositiveTest",  "EnableParametricLim",                      TM_PASS,    UTL_VOID),                                   true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricLim",              "Row1", TM_PASS,    FloatM1D(GX1_AllPins.GetNumPins(),1_V)),      true));

    CHECK(checkEqual(BlockResultAndValue("OpensShorts_PositiveTest",  "EnableGoNoGoFailOnFail",                   TM_FAIL,    UTL_VOID),                                   true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableGoNoGoFailOnFail",           "Row1", TM_FAIL,    EnumM<TM_RESULT>(TM_PASS)),                  true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableGoNoGoFailOnFail",           "Row2", TM_PASS,    FloatM1D(GX1_AllPins.GetNumPins(),1_V)),      true));

    CHECK(checkEqual(BlockResultAndValue("OpensShorts_PositiveTest",  "EnableGoNoGoPassOnFail",                   TM_PASS,    UTL_VOID),                                   true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableGoNoGoPassOnFail",           "Row1", TM_PASS,    EnumM<TM_RESULT>(TM_PASS)),                  true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableGoNoGoPassOnFail",           "Row2", TM_NOTEST,  UTL_VOID),                                   true));

    CHECK(checkEqual(BlockResultAndValue("OpensShorts_PositiveTest",  "EnableParametricGoNoGoFailOnFail",         TM_FAIL,    UTL_VOID),                                   true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricGoNoGoFailOnFail", "Row1", TM_PASS,    FloatM1D(HDVI_AllPins.GetNumPins(),1_V)),     true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricGoNoGoFailOnFail", "Row2", TM_FAIL,    EnumM<TM_RESULT>(TM_PASS)),                  true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricGoNoGoFailOnFail", "Row3", TM_PASS,    FloatM1D(GX1_AllPins.GetNumPins(),1_V)),      true));

    CHECK(checkEqual(BlockResultAndValue("OpensShorts_PositiveTest",  "EnableParametricGoNoGoOnFail",             TM_PASS,    UTL_VOID),                                   true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricGoNoGoOnFail",     "Row1", TM_PASS,    FloatM1D(HDVI_AllPins.GetNumPins(),1_V)),     true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricGoNoGoOnFail",     "Row2", TM_PASS,    EnumM<TM_RESULT>(TM_PASS)),                  true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricGoNoGoOnFail",     "Row3", TM_NOTEST,  UTL_VOID),                                   true));

    CHECK(checkEqual(BlockResultAndValue("OpensShorts_PositiveTest",  "EnableParametricAllVIsSeparate",           TM_PASS,    UTL_VOID),                                   true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricAllVIsSeparate",   "Row1", TM_PASS,    FloatM1D(DPS1_AllPins.GetNumPins(), 1.5_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricAllVIsSeparate",   "Row2", TM_PASS,    FloatM1D(DPS16_AllPins.GetNumPins(),1.5_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricAllVIsSeparate",   "Row3", TM_PASS,    FloatM1D(HDVI_AllPins.GetNumPins(), 1.0_V)),  true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricAllVIsSeparate",   "Row4", TM_PASS,    FloatM1D(GX1_AllPins.GetNumPins(),  1.0_V)),  true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricAllVIsSeparate",   "Row5", TM_PASS,    FloatM1D(VI1_AllPins.GetNumPins(),  1.5_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricAllVIsSeparate",   "Row6", TM_PASS,    FloatM1D(VIS16_AllPins.GetNumPins(),1.5_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricAllVIsSeparate",   "Row7", TM_PASS,    FloatM1D(PD3x_AllPins.GetNumPins(), 1.0_V)),  true));

    // TODO, Pending, Niraj: Enabling the following test (in una) gives unexpected warning/error message generation
    CHECK(checkEqual(BlockResultAndValue("OpensShorts_PositiveTest",  "EnableParametricVIsTogether",              TM_PASS,    UTL_VOID),                                   true));
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricVIsTogether",      "Row1", TM_PASS,    FloatM1D(5+5+24+5+5,1.5_mA)),                 true));   // 5+5+24+5+5: DPS1_AllPins+DPS16_AllPins+HDVI_AllPins+VI1_AllPins+VIS16_AllPins
    CHECK(checkEqual(RowResultAndValue(  "OpensShorts_PositiveTest",  "EnableParametricVIsTogether",      "Row2", TM_PASS,    FloatM1D(PD3x_AllPins.GetNumPins(),1.5_mA)),  true));
}
#endif // TEST_OPENS_SHORTS_PARAM_CHECK

// ---------------------------------------------------------------------------

#if TEST_OPENS_SHORTS_PARAM_CHECK_NEGATIVE
TEST(OpensShortsParamCheckNegativeNoPatternSetup)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels");
    // Note: One can have Single TestGroup with single TestMethod/ParamCheck, or
    //                    Single TestGroup with multiple TestMethod/ParamCheck or
    //                    Multiple TestGroup with different TestMethod/ParamCheck validation
    //       The example below is single ParamCheck error per TestGroup instance.
    NEGATIVE(ExecuteTestGroup("OpensShorts_ParamCheck_1"));
}

TEST(OpensShortsParamCheckNegative)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");
    // Note: One can have Single TestGroup with single TestMethod/ParamCheck, or
    //                    Single TestGroup with multiple TestMethod/ParamCheck or
    //                    Multiple TestGroup with different TestMethod/ParamCheck validation
    //       The example below is single ParamCheck error per TestGroup instance.
    NEGATIVE(ExecuteTestGroup("OpensShorts_ParamCheck_2"));
}
#endif // TEST_OPENS_SHORTS_PARAM_CHECK_NEGATIVE

// ---------------------------------------------------------------------------
#if TEST_MV_DIFF_PARAM_CHECK
TEST(VoltageMeasureDiffParamCheck)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");

    subTestHeader("Valid VoltageMeasureDiff ParamCheck");
    ExecuteTestGroup("VoltageMeasureDiff_PositiveTest");

    subTestHeader("Valid VoltageMeasureDiff Result Check");
    VERBOSE_CHECK_EQUAL(TestGroupResult( "VoltageMeasureDiff_PositiveTest", EnumM<TM_RESULT>(TM_FAIL)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_RowEnableFalse",         TM_NOTEST, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_RowEnableFalse", "Row1", TM_NOTEST, UTL_VOID), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_SingleRow",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_SingleRow", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_SingleRowAutoRange_3V",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_SingleRowAutoRange_3V", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_MultipleRow",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRow", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRow", "Row2", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 4_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRow", "Row3", TM_PASS, FloatM1D(GX1_PG5.GetNumPins(), 5_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithDisabledRows",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithDisabledRows", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithDisabledRows", "Row2", TM_NOTEST, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithDisabledRows", "Row3", TM_PASS, FloatM1D(GX1_PG5.GetNumPins(), 5_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithLimitIdAndName",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithLimitIdAndName", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithLimitIdAndName", "Row2", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 4_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithLimitIdAndName", "Row3", TM_PASS, FloatM1D(GX1_PG5.GetNumPins(), 5_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithSomeNoLimits",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithSomeNoLimits", "Row1", TM_NOTEST, FloatM1D(GX1_PG1.GetNumPins(), 0_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithSomeNoLimits", "Row2", TM_PASS,   FloatM1D(GX1_PG3.GetNumPins(), 4_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithSomeNoLimits", "Row3", TM_NOTEST, FloatM1D(GX1_PG5.GetNumPins(), 0_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithFailingLimits",         TM_FAIL, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithFailingLimits", "Row1", TM_FAIL, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithFailingLimits", "Row2", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 4_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithFailingLimits", "Row3", TM_PASS, FloatM1D(GX1_PG5.GetNumPins(), 5_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithDifferentNumAverages",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithDifferentNumAverages", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 3_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithDifferentNumAverages", "Row2", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 4_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRowWithDifferentNumAverages", "Row3", TM_PASS, FloatM1D(GX1_PG5.GetNumPins(), 5_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_SingleRow_With_NullPins",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_SingleRow_With_NullPins", "Row1", TM_PASS, FloatM1D(5, 4_V)), true);   // 5: GX1_P000+GX1_P001+NULL_P001+GX1_P002+GX1_P003

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_SingleRow_SamePinsMultipleTimes",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_SingleRow_SamePinsMultipleTimes", "Row1", TM_PASS, FloatM1D(16, 3_V)), true);  // 16: GX1_P000+GX1_P001+GX1_PG1+GX1_InPins1

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_SingleRow_MultipleMeasPins_SingleRefPin",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_SingleRow_MultipleMeasPins_SingleRefPin", "Row1", TM_PASS, FloatM1D(4, 4_V)), true);   // 4: GX1_P004+GX1_P005+GX1_P006+GX1_P007

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_SingleRow_WithDelay_0s",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_SingleRow_WithDelay_0s", "Row1", TM_PASS, FloatM1D(GX1_P000.GetNumPins(), 3_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_SingleRow_WithDelay_10ms",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_SingleRow_WithDelay_10ms", "Row1", TM_PASS, FloatM1D(GX1_P000.GetNumPins(), 3_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_SingleRow_HDVI",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_SingleRow_HDVI", "Row1", TM_PASS, FloatM1D(HDVI_PG1.GetNumPins(), 3_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_SingleRow_DPS1",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_SingleRow_DPS1", "Row1", TM_PASS, FloatM1D(DPS1_AllPins.GetNumPins()-1, 4_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_SingleRow_DPS16",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_SingleRow_DPS16", "Row1", TM_PASS, FloatM1D(DPS16_AllPins.GetNumPins()-1, 5_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_SingleRow_VI1",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_SingleRow_VI1", "Row1", TM_PASS, FloatM1D(VI1_AllPins.GetNumPins()-1, 5_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_SingleRow_VIS16",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_SingleRow_VIS16", "Row1", TM_PASS, FloatM1D(VIS16_AllPins.GetNumPins()-1, 5_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_SingleRow_PD3x",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_SingleRow_PD3x", "Row1", TM_PASS, FloatM1D(PD3x_PG1.GetNumPins(), 5_V)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("VoltageMeasureDiff_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(),         5_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row2", TM_PASS, FloatM1D(HDVI_PG1.GetNumPins(),        3_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row3", TM_PASS, FloatM1D(DPS1_AllPins.GetNumPins()-1,  4_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row4", TM_PASS, FloatM1D(DPS16_AllPins.GetNumPins()-1, 5_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row5", TM_PASS, FloatM1D(VI1_AllPins.GetNumPins()-1,   4_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row6", TM_PASS, FloatM1D(VIS16_AllPins.GetNumPins()-1, 5_V)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "VoltageMeasureDiff_PositiveTest", "Block_MultipleRow_GX1x_HDVI_DPS1_DPS16_VI1_VIS16_PD3x", "Row7", TM_PASS, FloatM1D(PD3x_PG1.GetNumPins(),        5_V)), true);
}
#endif // TEST_MV_DIF_PARAM_CHECK


#if TEST_MV_DIFF_PARAM_CHECK_NEGATIVE
TEST(VoltageMeasureDiffParamCheckNegative)
{
    using namespace UT_DEBUG;
    PrintTestName();

    subTestHeader("VoltageMeasureDiff ParamCheck");
    {
        UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels" /* , "DIGSetup1" */);
        NEGATIVE(ExecuteTestGroup("VoltageMeasureDiff_ParamCheck"));
    }

}
#endif // TEST_LEAKAGE_PARAM_CHECK_NEGATIVE


// ---------------------------------------------------------------------------

#if TEST_FREQUENCY_MEASURE_ASYNC_PARAM_CHECK
TEST(FrequencyMeasureAsyncParamCheck)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");

    subTestHeader("Valid FrequencyMeasureAsync ParamCheck");
    ExecuteTestGroup("FrequencyMeasureAsync_PositiveTest");

    subTestHeader("Valid FrequencyMeasureAsync Result Check");
    VERBOSE_CHECK_EQUAL(TestGroupResult( "FrequencyMeasureAsync_PositiveTest", EnumM<TM_RESULT>(TM_FAIL)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("FrequencyMeasureAsync_PositiveTest", "Block_RowEnableFalse",         TM_NOTEST, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_RowEnableFalse", "Row1", TM_NOTEST, UTL_VOID), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("FrequencyMeasureAsync_PositiveTest", "Block_SingleRow",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_SingleRow", "Row1", TM_PASS, FloatM1D(2, 1.5_MHz)), true);  // 2: GX1_P000+GX1_P001

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("FrequencyMeasureAsync_PositiveTest", "Block_SingleRowAutoExpectedValue",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_SingleRowAutoExpectedValue", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 1.5_MHz)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("FrequencyMeasureAsync_PositiveTest", "Block_MultipleRow",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRow", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 1.5_MHz)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRow", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 1.5_MHz)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRow", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 1.5_MHz)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithDisabledRows",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithDisabledRows", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 1.5_MHz)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithDisabledRows", "Row2", TM_NOTEST, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithDisabledRows", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 1.5_MHz)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithLimitIdAndName",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithLimitIdAndName", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 1.5_MHz)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithLimitIdAndName", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 1.5_MHz)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithLimitIdAndName", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 1.5_MHz)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithSomeNoLimits",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithSomeNoLimits", "Row1", TM_PASS,   FloatM1D(GX1_PG1.GetNumPins(), 1.5_MHz)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithSomeNoLimits", "Row2", TM_NOTEST, FloatM1D(GX1_PG2.GetNumPins(),   0_MHz)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithSomeNoLimits", "Row3", TM_PASS,   FloatM1D(GX1_PG3.GetNumPins(), 1.5_MHz)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithFailingLimits",         TM_FAIL, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithFailingLimits", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 2.0_MHz)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithFailingLimits", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 3.5_MHz)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithFailingLimits", "Row3", TM_FAIL, FloatM1D(GX1_PG3.GetNumPins(), 4.0_MHz)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithDifferentNumAverages",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithDifferentNumAverages", "Row1", TM_PASS, FloatM1D(GX1_PG1.GetNumPins(), 2.0_MHz)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithDifferentNumAverages", "Row2", TM_PASS, FloatM1D(GX1_PG2.GetNumPins(), 3.5_MHz)), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_MultipleRowWithDifferentNumAverages", "Row3", TM_PASS, FloatM1D(GX1_PG3.GetNumPins(), 2.0_MHz)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("FrequencyMeasureAsync_PositiveTest", "Block_SingleRow_With_NullPins",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_SingleRow_With_NullPins", "Row1", TM_PASS, FloatM1D(5, 2.0_MHz)), true);    // 5: GX1_P000+GX1_P001+NULL_P001+GX1_P002+GX1_P003

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("FrequencyMeasureAsync_PositiveTest", "Block_SingleRow_SamePinsMultipleTimes",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_SingleRow_SamePinsMultipleTimes", "Row1", TM_PASS, FloatM1D(16, 2.0_MHz)), true);   // 16: GX1_P000+GX1_P001+GX1_PG1+GX1_InPins1

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("FrequencyMeasureAsync_PositiveTest", "Block_SingleRow_WithDelay_0s",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_SingleRow_WithDelay_0s", "Row1", TM_PASS, FloatM1D(GX1_P000.GetNumPins(), 2.0_MHz)), true);

    VERBOSE_CHECK_EQUAL(BlockResultAndValue("FrequencyMeasureAsync_PositiveTest", "Block_SingleRow_WithDelay_10ms",         TM_PASS, UTL_VOID), true);
    VERBOSE_CHECK_EQUAL(RowResultAndValue(  "FrequencyMeasureAsync_PositiveTest", "Block_SingleRow_WithDelay_10ms", "Row1", TM_PASS, FloatM1D(3, 1.5_MHz)), true);   // 3: GX1_P000+GX1_P001+GX1_P002
}
#endif // TEST_FREQUENCY_MEASURE_ASYNC_PARAM_CHECK

// ---------------------------------------------------------------------------

#if TEST_FREQUENCY_MEASURE_ASYNC_PARAM_CHECK_NEGATIVE
TEST(FrequencyMeasureAsyncParamCheckNegative)
{
    using namespace UT_DEBUG;
    PrintTestName();

    subTestHeader("FrequencyMeasureAsync ParamCheck 1");
    {
        UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "gxpd_diag_levels", "GXPD_DIGSetup1");
        NEGATIVE(ExecuteTestGroup("FrequencyMeasureAsync_ParamCheck_1"));
    }

    subTestHeader("FrequencyMeasureAsync ParamCheck 2");
    {
        UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "gxpd_diag_levels" /* , "DIGSetup1" */);
        NEGATIVE(ExecuteTestGroup("FrequencyMeasureAsync_ParamCheck_2"));
    }
}
#endif // TTEST_FREQUENCY_MEASURE_ASYNC_PARAM_CHECK_NEGATIVE


// ---------------------------------------------------------------------------

#if TEST_SURETEST_RESULTS_FUNC_CHECK
TEST(SureTestResultsFuncCheck)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");
    subTestHeader("Valid Results_PositiveTest ParamCheck");
    ExecuteTestGroup("Results_PositiveTest");

    subTestHeader("Valid Results_PositiveTest Result Check");
    CHECK(checkEqual(TestGroupResult(    "Results_PositiveTest", EnumM<TM_RESULT>(TM_PASS)), true));

    CHECK(checkEqual(BlockResultAndValue("Results_PositiveTest",  "Block_MultipleRow_GX1",         TM_PASS,    UTL_VOID),                              true));
    CHECK(checkEqual(RowResultAndValue(  "Results_PositiveTest",  "Block_MultipleRow_GX1", "Row1", TM_PASS,    FloatM1D(GX1_PG1.GetNumPins(),   1_mA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Results_PositiveTest",  "Block_MultipleRow_GX1", "Row2", TM_PASS,    FloatM1D(GX1_PG2.GetNumPins(), 100_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Results_PositiveTest",  "Block_MultipleRow_GX1", "Row3", TM_PASS,    FloatM1D(GX1_PG3.GetNumPins(),  10_uA)), true));
    CHECK(checkEqual(RowResultAndValue(  "Results_PositiveTest",  "Block_MultipleRow_GX1", "RP0",  TM_PASS,    UTL_VOID),                              true));
}
#endif // TEST_SURETEST_RESULTS_FUNC_CHECK

// ---------------------------------------------------------------------------

#include <exception>

#if TEST_SURETEST_RESULTS_FUNC_CHECK_NEGATIVE
TEST(SureTestResultsFuncCheckNegative)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UnitTestSetupObjects setups("Flow1_OnStart_0_0__0", "ACMask", "diag_levels", "DIGSetup1");
    // Note: One can have Single TestGroup with single TestMethod/ParamCheck, or
    //                    Single TestGroup with multiple TestMethod/ParamCheck or
    //                    Multiple TestGroup with different TestMethod/ParamCheck validation
    //       The example below is single ParamCheck error per TestGroup instance.
    try {
        NEGATIVE(ExecuteTestGroup("Results_NegativeTest"));
    }
    catch (exception& e) {
        // std::cout << "Ignoring exception caught: " << e.what() << std::endl;
        CHECK_EQUAL(e.what(), "Access to tester hardware not permitted from a SureTest Results function");
    }
}
#endif // TEST_SURETEST_RESULTS_FUNC_CHECK_NEGATIVE

// ---------------------------------------------------------------------------
