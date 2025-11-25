// *********************************************************************
// MarginTestUTlib.cpp
// Unit test code for MarginTest test method
// *********************************************************************

#include <unit_test/LtxUtso.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <ArrSupport.h>
#include <dlfcn.h>
#include <unistd.h>

// ***************************************************************************** 
#include "../MarginTest.h"

MarginTest LocalMarginTest;

TEST(LocalParameters)
{
    int index;

    // TestPins
    index = LocalMarginTest.GetParameterIndex("TestPins");
    CHECK_EQUAL("TestPins", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalMarginTest.GetParameterValue(index).GetConfig());

    // LevelsSetup
    index = LocalMarginTest.GetParameterIndex("LevelsSetup");
    CHECK_EQUAL("LevelsSetup", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalMarginTest.GetParameterValue(index).GetConfig());

    // CallAfterSetup
    index = LocalMarginTest.GetParameterIndex("CallAfterSetup");
    CHECK_EQUAL("CallAfterSetup", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig()); 

    // MarginMode
    index = LocalMarginTest.GetParameterIndex("MarginMode");
    CHECK_EQUAL("MarginMode", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"MARGIN_TYPE_ENUM:MARGIN_LEVELS", LocalMarginTest.GetParameterDefault(index).GetText());

    // Level
    index = LocalMarginTest.GetParameterIndex("Level");
    CHECK_EQUAL("Level", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"MARGIN_LEVEL_ENUM:AUTOMATIC_LEVEL", LocalMarginTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalMarginTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..MarginMode = MARGIN_TYPE_ENUM:MARGIN_LEVELS", tmp_str);
    }

    // Timing
    index = LocalMarginTest.GetParameterIndex("Timing");
    CHECK_EQUAL("Timing", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"MARGIN_EDGES_ENUM:AUTOMATIC_TIMING", LocalMarginTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalMarginTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..MarginMode = MARGIN_TYPE_ENUM:MARGIN_TIMING", tmp_str);
    }

    // PresetTestPins
    index = LocalMarginTest.GetParameterIndex("PresetTestPins");
    CHECK_EQUAL("PresetTestPins", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalMarginTest.GetParameterValue(index).GetConfig());

    // PresetPatternBurst
    index = LocalMarginTest.GetParameterIndex("PresetPatternBurst");
    CHECK_EQUAL("PresetPatternBurst", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());

    // CallAfterPreset
    index = LocalMarginTest.GetParameterIndex("CallAfterPreset");
    CHECK_EQUAL("CallAfterPreset", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
 
     // Execution
    index = LocalMarginTest.GetParameterIndex("Execution");
    CHECK_EQUAL("Execution", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"MARGIN_EXEC_ENUM:DEFAULT", LocalMarginTest.GetParameterDefault(index).GetText());

    // RangeSelection
    index = LocalMarginTest.GetParameterIndex("RangeSelection");
    CHECK_EQUAL("RangeSelection", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"MARGIN_RANGE_ENUM:ABSOLUTE", LocalMarginTest.GetParameterDefault(index).GetText());

    // LocalTestSetup
    index = LocalMarginTest.GetParameterIndex("LocalTestSetup");
    CHECK_EQUAL("LocalTestSetup", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalMarginTest.GetParameterDefault(index).GetText());

    // StartValue
    index = LocalMarginTest.GetParameterIndex("StartValue");
    CHECK_EQUAL("StartValue", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalMarginTest.GetParameterValue(index).GetConfig());

    // StopValue
    index = LocalMarginTest.GetParameterIndex("StopValue");
    CHECK_EQUAL("StopValue", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalMarginTest.GetParameterValue(index).GetConfig());

    // IncrementSize
    index = LocalMarginTest.GetParameterIndex("IncrementSize");
    CHECK_EQUAL("IncrementSize", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalMarginTest.GetParameterValue(index).GetConfig());

    // LowMarginLimit
    index = LocalMarginTest.GetParameterIndex("LowMarginLimit");
    CHECK_EQUAL("LowMarginLimit", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalMarginTest.GetParameterValue(index).GetConfig());

    // HighMarginLimit
    index = LocalMarginTest.GetParameterIndex("HighMarginLimit");
    CHECK_EQUAL("HighMarginLimit", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalMarginTest.GetParameterValue(index).GetConfig());

    // FileAccessMode
    index = LocalMarginTest.GetParameterIndex("FileAccessMode");
    CHECK_EQUAL("FileAccessMode", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"MARGIN_FILE_OP_ENUM:DO_NOT_WRITE", LocalMarginTest.GetParameterDefault(index).GetText());

    // OutputFileName
    index = LocalMarginTest.GetParameterIndex("OutputFileName");
    CHECK_EQUAL("OutputFileName", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterValue(index).GetConfig());

    // BypassScanOutput
    index = LocalMarginTest.GetParameterIndex("BypassScanOutput");
    CHECK_EQUAL("BypassScanOutput", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalMarginTest.GetParameterDefault(index).GetText());

    // CallAtEnd
    index = LocalMarginTest.GetParameterIndex("CallAtEnd");
    CHECK_EQUAL("CallAtEnd", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
 
    // ShowAdditionalArgs
    index = LocalMarginTest.GetParameterIndex("ShowAdditionalArgs");
    CHECK_EQUAL("ShowAdditionalArgs", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalMarginTest.GetParameterDefault(index).GetText());

   // SimulatedTestResult
    index = LocalMarginTest.GetParameterIndex("SimulatedTestResult");
    CHECK_EQUAL("SimulatedTestResult", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TM_RESULT:TM_PASS", LocalMarginTest.GetParameterDefault(index).GetText());

#if OBJECT_IMPLEMENTED
    // CustomDatalog
    index = LocalMarginTest.GetParameterIndex("CustomDatalog");
    CHECK_EQUAL("CustomDatalog", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_OBJECT, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_OBJECT, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
#endif

    // DisablePatternDatalog
    index = LocalMarginTest.GetParameterIndex("DisablePatternDatalog");
    CHECK_EQUAL("DisablePatternDatalog", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalMarginTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalMarginTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // ExecuteSitesSerially
    index = LocalMarginTest.GetParameterIndex("ExecuteSitesSerially");
    CHECK_EQUAL("ExecuteSitesSerially", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalMarginTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalMarginTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // EnablePerPinMeasurements
    index = LocalMarginTest.GetParameterIndex("EnablePerPinMeasurements");
    CHECK_EQUAL("EnablePerPinMeasurements", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMarginTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMarginTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalMarginTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalMarginTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // PerPinMeasurements
    index = LocalMarginTest.GetParameterIndex("PerPinMeasurements");
    CHECK_EQUAL("PerPinMeasurements", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_OUTPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalMarginTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalMarginTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // SimulatedPerPinMeasurements
    index = LocalMarginTest.GetParameterIndex("SimulatedPerPinMeasurements");
    CHECK_EQUAL("SimulatedPerPinMeasurements", LocalMarginTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMarginTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalMarginTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalMarginTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalMarginTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }
}

TEST(MemberFunctions)
{
    CHECK_EQUAL(TM_HAS_RESULT, LocalMarginTest.Execute());
    CHECK_EQUAL(true, LocalMarginTest.ParamCheck());
    CHECK_EQUAL(TM_NOTEST, LocalMarginTest.MarginTestCallback());
}

