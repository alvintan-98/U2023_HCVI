// *********************************************************************
// PowerTestUTlib.cpp
// Unit test code for PowerTest test method
// *********************************************************************

#include <unit_test/LtxUtso.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <ArrSupport.h>
#include <dlfcn.h>
#include <unistd.h>

// ***************************************************************************** 
#include "../PowerTest.h"

PowerTest LocalPowerTest;

TEST(LocalParameters)
{
    int index;

    // TestPins
    index = LocalPowerTest.GetParameterIndex("TestPins");
    CHECK_EQUAL("TestPins", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalPowerTest.GetParameterValue(index).GetConfig());

    // LevelsSetup
    index = LocalPowerTest.GetParameterIndex("LevelsSetup");
    CHECK_EQUAL("LevelsSetup", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalPowerTest.GetParameterValue(index).GetConfig());

    // CallAfterSetup
    index = LocalPowerTest.GetParameterIndex("CallAfterSetup");
    CHECK_EQUAL("CallAfterSetup", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalPowerTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalPowerTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterDefault(index).GetConfig()); 

    // MeasurementDelay
    index = LocalPowerTest.GetParameterIndex("MeasurementDelay");
    CHECK_EQUAL("MeasurementDelay", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterValue(index).GetConfig());
    {
        FloatS tmp_float = LocalPowerTest.GetParameterValue(index).GetFloatS();
        CHECK_EQUAL("S", tmp_float.GetUnits());
    }

    // ForcedVoltage
    index = LocalPowerTest.GetParameterIndex("ForcedVoltage");
    CHECK_EQUAL("ForcedVoltage", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalPowerTest.GetParameterValue(index).GetConfig());
    {
        FloatM tmp_float = LocalPowerTest.GetParameterValue(index).GetFloatM();
        CHECK_EQUAL("V", tmp_float.GetUnits());
    }

    // MaxAllowedCurrent
    index = LocalPowerTest.GetParameterIndex("MaxAllowedCurrent");
    CHECK_EQUAL("MaxAllowedCurrent", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalPowerTest.GetParameterValue(index).GetConfig());
    {
        FloatM tmp_float = LocalPowerTest.GetParameterValue(index).GetFloatM();
        CHECK_EQUAL("A", tmp_float.GetUnits());
    }

    // MaxExpectedCurrent
    index = LocalPowerTest.GetParameterIndex("MaxExpectedCurrent");
    CHECK_EQUAL("MaxExpectedCurrent", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalPowerTest.GetParameterValue(index).GetConfig());
    {
        FloatM tmp_float = LocalPowerTest.GetParameterValue(index).GetFloatM();
        CHECK_EQUAL("A", tmp_float.GetUnits());
    }

    // MethodOfTest
    index = LocalPowerTest.GetParameterIndex("MethodOfTest");
    CHECK_EQUAL("MethodOfTest", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalPowerTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"LTX_POWER_TEST_METHOD:STATIC", LocalPowerTest.GetParameterDefault(index).GetText());

    // PresetTestPins
    index = LocalPowerTest.GetParameterIndex("PresetTestPins");
    CHECK_EQUAL("PresetTestPins", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalPowerTest.GetParameterValue(index).GetConfig());

    // PresetPatternBurst
    index = LocalPowerTest.GetParameterIndex("PresetPatternBurst");
    CHECK_EQUAL("PresetPatternBurst", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalPowerTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalPowerTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterDefault(index).GetConfig());

    // OverridePatternFails
    index = LocalPowerTest.GetParameterIndex("OverridePatternFails");
    CHECK_EQUAL("OverridePatternFails", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalPowerTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalPowerTest.GetParameterDefault(index).GetText());

    // PresetPinsHigh
    index = LocalPowerTest.GetParameterIndex("PresetPinsHigh");
    CHECK_EQUAL("PresetPinsHigh", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalPowerTest.GetParameterValue(index).GetConfig());

    // PresetPinsLow
    index = LocalPowerTest.GetParameterIndex("PresetPinsLow");
    CHECK_EQUAL("PresetPinsLow", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalPowerTest.GetParameterValue(index).GetConfig());

    // CallAfterPreset
    index = LocalPowerTest.GetParameterIndex("CallAfterPreset");
    CHECK_EQUAL("CallAfterPreset", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalPowerTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalPowerTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterDefault(index).GetConfig());

    // SetupRangeAfterPreset
    index = LocalPowerTest.GetParameterIndex("SetupRangeAfterPreset");
    CHECK_EQUAL("SetupRangeAfterPreset", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalPowerTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalPowerTest.GetParameterDefault(index).GetText());

    // PresetSupplyPins
    index = LocalPowerTest.GetParameterIndex("PresetSupplyPins");
    CHECK_EQUAL("PresetSupplyPins", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalPowerTest.GetParameterValue(index).GetConfig());

    // LowLimit
    index = LocalPowerTest.GetParameterIndex("LowLimit");
    CHECK_EQUAL("LowLimit", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalPowerTest.GetParameterValue(index).GetConfig());
    {
        FloatM tmp_float = LocalPowerTest.GetParameterValue(index).GetFloatM();
        CHECK_EQUAL("A", tmp_float.GetUnits());
    }

    // HighLimit
    index = LocalPowerTest.GetParameterIndex("HighLimit");
    CHECK_EQUAL("HighLimit", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalPowerTest.GetParameterValue(index).GetConfig());
    {
        FloatM tmp_float = LocalPowerTest.GetParameterValue(index).GetFloatM();
        CHECK_EQUAL("A", tmp_float.GetUnits());
    }

    // CallAtEnd
    index = LocalPowerTest.GetParameterIndex("CallAtEnd");
    CHECK_EQUAL("CallAtEnd", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalPowerTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalPowerTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterDefault(index).GetConfig());

    // ShowAdditionalArgs
    index = LocalPowerTest.GetParameterIndex("ShowAdditionalArgs");
    CHECK_EQUAL("ShowAdditionalArgs", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalPowerTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalPowerTest.GetParameterDefault(index).GetText());

   // SimulatedTestResult
    index = LocalPowerTest.GetParameterIndex("SimulatedTestResult");
    CHECK_EQUAL("SimulatedTestResult", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalPowerTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalPowerTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TM_RESULT:TM_PASS", LocalPowerTest.GetParameterDefault(index).GetText());

#if OBJECT_IMPLEMENTED
    // CustomDatalog
    index = LocalPowerTest.GetParameterIndex("CustomDatalog");
    CHECK_EQUAL("CustomDatalog", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_OBJECT, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_OBJECT, LocalPowerTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterDefault(index).GetConfig());
#endif

    // DisablePatternDatalog
    index = LocalPowerTest.GetParameterIndex("DisablePatternDatalog");
    CHECK_EQUAL("DisablePatternDatalog", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalPowerTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalPowerTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalPowerTest.GetParameterAttribute(index, "display_if");
        CHECK_EQUAL((StringS)"ShowAdditionalArgs", tmp_str);
    }

    // ExecuteSitesSerially
    index = LocalPowerTest.GetParameterIndex("ExecuteSitesSerially");
    CHECK_EQUAL("ExecuteSitesSerially", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalPowerTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalPowerTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalPowerTest.GetParameterAttribute(index, "display_if");
        CHECK_EQUAL((StringS)"ShowAdditionalArgs", tmp_str);
    }

    // MeasurementAverages
    index = LocalPowerTest.GetParameterIndex("MeasurementAverages");
    CHECK_EQUAL("MeasurementAverages", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_UINT, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalPowerTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalPowerTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"5", LocalPowerTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalPowerTest.GetParameterAttribute(index, "display_if");
        CHECK_EQUAL((StringS)"ShowAdditionalArgs", tmp_str);
    }

    // PerPinMeasurements
    index = LocalPowerTest.GetParameterIndex("PerPinMeasurements");
    CHECK_EQUAL("PerPinMeasurements", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_OUTPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalPowerTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalPowerTest.GetParameterAttribute(index, "display_if");
        CHECK_EQUAL((StringS)"ShowAdditionalArgs", tmp_str);
    }

    // SimulatedPerPinMeasurements
    index = LocalPowerTest.GetParameterIndex("SimulatedPerPinMeasurements");
    CHECK_EQUAL("SimulatedPerPinMeasurements", LocalPowerTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalPowerTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalPowerTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalPowerTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalPowerTest.GetParameterAttribute(index, "display_if");
        CHECK_EQUAL((StringS)"ShowAdditionalArgs", tmp_str);
    }
}

TEST(MemberFunctions)
{
    CHECK_EQUAL(TM_HAS_RESULT, LocalPowerTest.Execute());
    CHECK_EQUAL(true, LocalPowerTest.ParamCheck());
    CHECK_EQUAL(false, LocalPowerTest.PowerTestAsynchronousMeasure().AnyNotEqual(0.0));
    CHECK_EQUAL(false, LocalPowerTest.PowerTestSynchronousMeasure().AnyNotEqual(0.0));
}
