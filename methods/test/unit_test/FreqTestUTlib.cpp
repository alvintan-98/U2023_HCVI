// *********************************************************************
// FreqTestUTlib.cpp
// Unit test code for FreqTest test method
// *********************************************************************

#include <unit_test/LtxUtso.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <ArrSupport.h>
#include <dlfcn.h>
#include <unistd.h>

// ***************************************************************************** 
#include "../FreqTest.h"

class TestFreqTest : public FreqTest 
{
 public:
    void SetTestPins(PinML pins) { TestPins = pins; }
} LocalFreqTest;

TEST(LocalParameters)
{
    int index;

    // TestPins
    index = LocalFreqTest.GetParameterIndex("TestPins");
    CHECK_EQUAL("TestPins", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalFreqTest.GetParameterValue(index).GetConfig());

    // LevelsSetup
    index = LocalFreqTest.GetParameterIndex("LevelsSetup");
    CHECK_EQUAL("LevelsSetup", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalFreqTest.GetParameterValue(index).GetConfig());

    // CallAfterSetup
    index = LocalFreqTest.GetParameterIndex("CallAfterSetup");
    CHECK_EQUAL("CallAfterSetup", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalFreqTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFreqTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterDefault(index).GetConfig()); 

    // MaxExpectedFrequency
    index = LocalFreqTest.GetParameterIndex("MaxExpectedFrequency");
    CHECK_EQUAL("MaxExpectedFrequency", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalFreqTest.GetParameterValue(index).GetConfig());

    // SampleSize
    index = LocalFreqTest.GetParameterIndex("SampleSize");
    CHECK_EQUAL("SampleSize", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_INT, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalFreqTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFreqTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterDefault(index).GetConfig());

    // MethodOfTest
    index = LocalFreqTest.GetParameterIndex("MethodOfTest");
    CHECK_EQUAL("MethodOfTest", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFreqTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FREQ_TEST_METHOD_ENUM:ASYNCHRONOUS", LocalFreqTest.GetParameterDefault(index).GetText());

    // PresetTestPins
    index = LocalFreqTest.GetParameterIndex("PresetTestPins");
    CHECK_EQUAL("PresetTestPins", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalFreqTest.GetParameterValue(index).GetConfig());

#if OBJECT_IMPLEMENTED
    // PresetPatternBurst
    index = LocalFreqTest.GetParameterIndex("PresetPatternBurst");
    CHECK_EQUAL("PresetPatternBurst", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_OBJECT, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_OBJECT, LocalFreqTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterDefault(index).GetConfig());
#endif

    // OverridePatternFails
    index = LocalFreqTest.GetParameterIndex("OverridePatternFails");
    CHECK_EQUAL("OverridePatternFails", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFreqTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalFreqTest.GetParameterDefault(index).GetText());

    // PresetPinsHigh
    index = LocalFreqTest.GetParameterIndex("PresetPinsHigh");
    CHECK_EQUAL("PresetPinsHigh", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalFreqTest.GetParameterValue(index).GetConfig());

    // PresetPinsLow
    index = LocalFreqTest.GetParameterIndex("PresetPinsLow");
    CHECK_EQUAL("PresetPinsLow", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalFreqTest.GetParameterValue(index).GetConfig());

    // CallAfterPreset
    index = LocalFreqTest.GetParameterIndex("CallAfterPreset");
    CHECK_EQUAL("CallAfterPreset", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalFreqTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFreqTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterDefault(index).GetConfig()); 

    // LowLimits
    index = LocalFreqTest.GetParameterIndex("LowLimits");
    CHECK_EQUAL("LowLimits", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalFreqTest.GetParameterValue(index).GetType());
#if VARIABLE_CONFIG_PARAMS_IMPLEMENTED
    CHECK_EQUAL(SV_ARRAY_M1D, LocalFreqTest.GetParameterValue(index).GetConfig());
#else
    CHECK_EQUAL(SV_SCALAR_M, LocalFreqTest.GetParameterValue(index).GetConfig());
#endif

    // HighLimits
    index = LocalFreqTest.GetParameterIndex("HighLimits");
    CHECK_EQUAL("HighLimits", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalFreqTest.GetParameterValue(index).GetType());
#if VARIABLE_CONFIG_PARAMS_IMPLEMENTED
    CHECK_EQUAL(SV_ARRAY_M1D, LocalFreqTest.GetParameterValue(index).GetConfig());
#else
    CHECK_EQUAL(SV_SCALAR_M, LocalFreqTest.GetParameterValue(index).GetConfig());
#endif

    // CallAtEnd
    index = LocalFreqTest.GetParameterIndex("CallAtEnd");
    CHECK_EQUAL("CallAtEnd", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalFreqTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFreqTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterDefault(index).GetConfig());

    // ShowAdditionalArgs
    index = LocalFreqTest.GetParameterIndex("ShowAdditionalArgs");
    CHECK_EQUAL("ShowAdditionalArgs", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFreqTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalFreqTest.GetParameterDefault(index).GetText());

   // SimulatedTestResult
    index = LocalFreqTest.GetParameterIndex("SimulatedTestResult");
    CHECK_EQUAL("SimulatedTestResult", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalFreqTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFreqTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TM_RESULT:TM_PASS", LocalFreqTest.GetParameterDefault(index).GetText());

#if OBJECT_IMPLEMENTED
    // CustomDatalog
    index = LocalFreqTest.GetParameterIndex("CustomDatalog");
    CHECK_EQUAL("CustomDatalog", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_OBJECT, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_OBJECT, LocalFreqTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterDefault(index).GetConfig());
#endif

    // DisablePatternDatalog
    index = LocalFreqTest.GetParameterIndex("DisablePatternDatalog");
    CHECK_EQUAL("DisablePatternDatalog", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFreqTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalFreqTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalFreqTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // ExecuteSitesSerially
    index = LocalFreqTest.GetParameterIndex("ExecuteSitesSerially");
    CHECK_EQUAL("ExecuteSitesSerially", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFreqTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalFreqTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalFreqTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // EnablePerPinMeasurements
    index = LocalFreqTest.GetParameterIndex("EnablePerPinMeasurements");
    CHECK_EQUAL("EnablePerPinMeasurements", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFreqTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFreqTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalFreqTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalFreqTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // PerPinMeasurements
    index = LocalFreqTest.GetParameterIndex("PerPinMeasurements");
    CHECK_EQUAL("PerPinMeasurements", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_OUTPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalFreqTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalFreqTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // SimulatedPerPinMeasurements
    index = LocalFreqTest.GetParameterIndex("SimulatedPerPinMeasurements");
    CHECK_EQUAL("SimulatedPerPinMeasurements", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalFreqTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalFreqTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // NumberOfPulses
    index = LocalFreqTest.GetParameterIndex("NumberOfPulses");
    CHECK_EQUAL("NumberOfPulses", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_OUTPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_INT, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalFreqTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalFreqTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // SimulatedNumberOfPulses
    index = LocalFreqTest.GetParameterIndex("SimulatedNumberOfPulses");
    CHECK_EQUAL("SimulatedNumberOfPulses", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_INT, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalFreqTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalFreqTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // GateTime
    index = LocalFreqTest.GetParameterIndex("GateTime");
    CHECK_EQUAL("GateTime", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_OUTPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalFreqTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalFreqTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // SimulatedGateTime
    index = LocalFreqTest.GetParameterIndex("SimulatedGateTime");
    CHECK_EQUAL("SimulatedGateTime", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalFreqTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalFreqTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // MeasureResolution
    index = LocalFreqTest.GetParameterIndex("MeasureResolution");
    CHECK_EQUAL("MeasureResolution", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_OUTPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalFreqTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalFreqTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // SimulatedMeasureResolution
    index = LocalFreqTest.GetParameterIndex("SimulatedMeasureResolution");
    CHECK_EQUAL("SimulatedMeasureResolution", LocalFreqTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFreqTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalFreqTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalFreqTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalFreqTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }
}

TEST(MemberFunctions)
{
    // setup parameters for method execution tests
    CHECK_EQUAL(true, LocalFreqTest.ParamCheck());
    LocalFreqTest.SetTestPins(UTL_VOID);
    CHECK_EQUAL(true, LocalFreqTest.RuntimeParamCheck());
    LocalFreqTest.SetTestPins(PinML("OutG"));
    if (LocalFreqTest.RuntimeParamCheck() == true) {
        CHECK_EQUAL(TM_HAS_RESULT, LocalFreqTest.Execute());
    }
    CHECK_EQUAL(TM_NOTEST, LocalFreqTest.FreqTestCallback());
}

// ***************************************************************************** 
bool SetupSites()
{
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, 4);

    return true;
}

