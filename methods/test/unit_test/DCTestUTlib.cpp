// *********************************************************************
// DCTestUTlib.cpp
// Unit test code for DCTest test method
// *********************************************************************

#include <unit_test/LtxUtso.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <ArrSupport.h>
#include <dlfcn.h>
#include <unistd.h>

// ***************************************************************************** 
#include "../DCTest.h"

class TestDCTest : public DCTest 
{
 public:
    void SetTestPins(PinML pins) { TestPins = pins; }
} LocalDCTest;

TEST(LocalParameters)
{
    int index;

    // TestPins
    index = LocalDCTest.GetParameterIndex("TestPins");
    CHECK_EQUAL("TestPins", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalDCTest.GetParameterValue(index).GetConfig());

    // LevelsSetup
    index = LocalDCTest.GetParameterIndex("LevelsSetup");
    CHECK_EQUAL("LevelsSetup", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalDCTest.GetParameterValue(index).GetConfig());    // CallAfterSetup

    // CallAfterSetup
    index = LocalDCTest.GetParameterIndex("CallAfterSetup");
    CHECK_EQUAL("CallAfterSetup", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig()); 

    // MeasurementDelay
    index = LocalDCTest.GetParameterIndex("MeasurementDelay");
    CHECK_EQUAL("MeasurementDelay", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterValue(index).GetConfig());

    // MethodOfTest
    index = LocalDCTest.GetParameterIndex("MethodOfTest");
    CHECK_EQUAL("MethodOfTest", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"MEASURE_METHOD:MEASURE_PARALLEL", LocalDCTest.GetParameterDefault(index).GetText());

    // MakeBeforeBreakRelays
    index = LocalDCTest.GetParameterIndex("MakeBeforeBreakRelays");
    CHECK_EQUAL("MakeBeforeBreakRelays", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"VI_CONNECT_SEQUENCE:VI_MAKE_BEFORE_BREAK", LocalDCTest.GetParameterDefault(index).GetText());

    // OverrideTestFails
    index = LocalDCTest.GetParameterIndex("OverrideTestFails");
    CHECK_EQUAL("OverrideTestFails", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalDCTest.GetParameterDefault(index).GetText());

    // PresetTestPins
    index = LocalDCTest.GetParameterIndex("PresetTestPins");
    CHECK_EQUAL("PresetTestPins", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalDCTest.GetParameterValue(index).GetConfig());

    // PresetPatternBurst
    index = LocalDCTest.GetParameterIndex("PresetPatternBurst");
    CHECK_EQUAL("PresetPatternBurst", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());

    // OverridePatternFails
    index = LocalDCTest.GetParameterIndex("OverridePatternFails");
    CHECK_EQUAL("OverridePatternFails", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalDCTest.GetParameterDefault(index).GetText());

    // PresetPinsHigh
    index = LocalDCTest.GetParameterIndex("PresetPinsHigh");
    CHECK_EQUAL("PresetPinsHigh", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalDCTest.GetParameterValue(index).GetConfig());

    // PresetPinsLow
    index = LocalDCTest.GetParameterIndex("PresetPinsLow");
    CHECK_EQUAL("PresetPinsLow", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalDCTest.GetParameterValue(index).GetConfig());

    // CallAfterPreset
    index = LocalDCTest.GetParameterIndex("CallAfterPreset");
    CHECK_EQUAL("CallAfterPreset", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());

    // LocalTestSetup
    index = LocalDCTest.GetParameterIndex("LocalTestSetup");
    CHECK_EQUAL("LocalTestSetup", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalDCTest.GetParameterDefault(index).GetText());

    // TestMode
    index = LocalDCTest.GetParameterIndex("TestMode");
    CHECK_EQUAL("TestMode", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"DC_TEST_MODE_ENUM:FORCE_I_MEAS_V", LocalDCTest.GetParameterDefault(index).GetText());

    // ForceValue
    index = LocalDCTest.GetParameterIndex("ForceValue");
    CHECK_EQUAL("ForceValue", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalDCTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalDCTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..LocalTestSetup", tmp_str);
    }

    // ForceRange
    index = LocalDCTest.GetParameterIndex("ForceRange");
    CHECK_EQUAL("ForceRange", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalDCTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalDCTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..LocalTestSetup", tmp_str);
    }

    // MeasureRange
    index = LocalDCTest.GetParameterIndex("MeasureRange");
    CHECK_EQUAL("MeasureRange", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalDCTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalDCTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..LocalTestSetup", tmp_str);
    }

    // LowLimit
    index = LocalDCTest.GetParameterIndex("LowLimit");
    CHECK_EQUAL("LowLimit", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalDCTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalDCTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..LocalTestSetup", tmp_str);
    }

    // HighLimit
    index = LocalDCTest.GetParameterIndex("HighLimit");
    CHECK_EQUAL("HighLimit", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalDCTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalDCTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..LocalTestSetup", tmp_str);
    }

    // LowClamp
    index = LocalDCTest.GetParameterIndex("LowClamp");
    CHECK_EQUAL("LowClamp", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalDCTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalDCTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..LocalTestSetup", tmp_str);
    }

    // HighClamp
    index = LocalDCTest.GetParameterIndex("HighClamp");
    CHECK_EQUAL("HighClamp", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalDCTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalDCTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..LocalTestSetup", tmp_str);
    }

    // CallAtEnd
    index = LocalDCTest.GetParameterIndex("CallAtEnd");
    CHECK_EQUAL("CallAtEnd", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());

    // ShowAdditionalArgs
    index = LocalDCTest.GetParameterIndex("ShowAdditionalArgs");
    CHECK_EQUAL("ShowAdditionalArgs", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalDCTest.GetParameterDefault(index).GetText());

   // MeasurementAverages
#if UNSIGNED_PARAMETERS_IMPLEMENTED
    index = LocalDCTest.GetParameterIndex("MeasurementAverages");
    CHECK_EQUAL("MeasurementAverages", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_INT, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_INT, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((UnsignedS)5, LocalDCTest.GetParameterDefault(index).GetUnsignedS());
#endif

   // SimulatedTestResult
    index = LocalDCTest.GetParameterIndex("SimulatedTestResult");
    CHECK_EQUAL("SimulatedTestResult", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TM_RESULT:TM_PASS", LocalDCTest.GetParameterDefault(index).GetText());

#if OBJECT_IMPLEMENTED
    // CustomDatalog
    index = LocalDCTest.GetParameterIndex("CustomDatalog");
    CHECK_EQUAL("CustomDatalog", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_OBJECT, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_OBJECT, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());
#endif

    // DisablePatternDatalog
    index = LocalDCTest.GetParameterIndex("DisablePatternDatalog");
    CHECK_EQUAL("DisablePatternDatalog", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalDCTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalDCTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // ExecuteSitesSerially
    index = LocalDCTest.GetParameterIndex("ExecuteSitesSerially");
    CHECK_EQUAL("ExecuteSitesSerially", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalDCTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalDCTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // OptimizationMethod
    index = LocalDCTest.GetParameterIndex("OptimizationMethod");
    CHECK_EQUAL("OptimizationMethod", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalDCTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalDCTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"OPTIMIZATION_METHOD:OPTIMIZE_FOR_SPEED", LocalDCTest.GetParameterDefault(index).GetText());

    // PerPinMeasurements
    index = LocalDCTest.GetParameterIndex("PerPinMeasurements");
    CHECK_EQUAL("PerPinMeasurements", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_OUTPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalDCTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalDCTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // SimulatedPerPinMeasurements
    index = LocalDCTest.GetParameterIndex("SimulatedPerPinMeasurements");
    CHECK_EQUAL("SimulatedPerPinMeasurements", LocalDCTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalDCTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalDCTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalDCTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalDCTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }
}

TEST(MemberFunctions)
{
    LocalDCTest.SetTestPins(PinML("InG"));
    CHECK_EQUAL(true, LocalDCTest.ParamCheck());
    CHECK_EQUAL(false, LocalDCTest.RuntimeParamCheck());
	CHECK_EQUAL("AT:","1.3");
    LocalDCTest.SetTestPins(PinML("InG"));
	CHECK_EQUAL("AT:","1.4");
    if (LocalDCTest.RuntimeParamCheck() == true) {
        CHECK_EQUAL(TM_HAS_RESULT, LocalDCTest.Execute());
	CHECK_EQUAL("AT:","2");
        CHECK_EQUAL(true, LocalDCTest.DCTestMeasure().AnyNotEqual(0.0));
	CHECK_EQUAL("AT:","3");
    }
}


