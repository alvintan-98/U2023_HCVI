// *********************************************************************
// SearchTestUTlib.cpp
// Unit test code for SearchTest test method
// *********************************************************************

#include <unit_test/LtxUtso.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <ArrSupport.h>
#include <dlfcn.h>
#include <unistd.h>

// ***************************************************************************** 
#include "../SearchTest.h"

SearchTest LocalSearchTest;

TEST(LocalParameters)
{
    int index;

    // TestPins
    index = LocalSearchTest.GetParameterIndex("TestPins");
    CHECK_EQUAL("TestPins", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalSearchTest.GetParameterValue(index).GetConfig());

    // LevelsSetup
    index = LocalSearchTest.GetParameterIndex("LevelsSetup");
    CHECK_EQUAL("LevelsSetup", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalSearchTest.GetParameterValue(index).GetConfig());

    // SearchSetupFunction
    index = LocalSearchTest.GetParameterIndex("SearchSetupFunction");
    CHECK_EQUAL("SearchSetupFunction", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalSearchTest.GetParameterValue(index).GetConfig());

    // SearchAxis
    index = LocalSearchTest.GetParameterIndex("SearchAxis");
    CHECK_EQUAL("SearchAxis", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalSearchTest.GetParameterValue(index).GetConfig());

    // SearchAlgorithm
    index = LocalSearchTest.GetParameterIndex("SearchAlgorithm");
    CHECK_EQUAL("SearchAlgorithm", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalSearchTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalSearchTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalSearchTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"SEARCH_ALGORITHM:SEARCH_BINARY", LocalSearchTest.GetParameterDefault(index).GetText());

    // StepSetupFunction
    index = LocalSearchTest.GetParameterIndex("StepSetupFunction");
    CHECK_EQUAL("StepSetupFunction", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalSearchTest.GetParameterValue(index).GetConfig());

    // StepResultFunction
    index = LocalSearchTest.GetParameterIndex("StepResultFunction");
    CHECK_EQUAL("StepResultFunction", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalSearchTest.GetParameterValue(index).GetConfig());

    // StepPostProcessFunction
    index = LocalSearchTest.GetParameterIndex("StepPostProcessFunction");
    CHECK_EQUAL("StepPostProcessFunction", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalSearchTest.GetParameterValue(index).GetConfig());

    // TestPerPin
    index = LocalSearchTest.GetParameterIndex("TestPerPin");
    CHECK_EQUAL("TestPerPin", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalSearchTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalSearchTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalSearchTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalSearchTest.GetParameterDefault(index).GetText());

    // LowLimit
    index = LocalSearchTest.GetParameterIndex("LowLimit");
    CHECK_EQUAL("LowLimit", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalSearchTest.GetParameterValue(index).GetConfig());

    // HighLimit
    index = LocalSearchTest.GetParameterIndex("HighLimit");
    CHECK_EQUAL("HighLimit", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalSearchTest.GetParameterValue(index).GetConfig());

    // PostProcessFunction
    index = LocalSearchTest.GetParameterIndex("PostProcessFunction");
    CHECK_EQUAL("PostProcessFunction", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalSearchTest.GetParameterValue(index).GetConfig());

    // ShowAdditionalArgs
    index = LocalSearchTest.GetParameterIndex("ShowAdditionalArgs");
    CHECK_EQUAL("ShowAdditionalArgs", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalSearchTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalSearchTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalSearchTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalSearchTest.GetParameterDefault(index).GetText());

    // SimulatedTestResult
    index = LocalSearchTest.GetParameterIndex("SimulatedTestResult");
    CHECK_EQUAL("SimulatedTestResult", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalSearchTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalSearchTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalSearchTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TM_RESULT:TM_PASS", LocalSearchTest.GetParameterDefault(index).GetText());

#if OBJECT_IMPLEMENTED
    // CustomDatalog
    index = LocalSearchTest.GetParameterIndex("CustomDatalog");
    CHECK_EQUAL("CustomDatalog", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_OBJECT, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalSearchTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalSearchTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalSearchTest.GetParameterDefault(index).GetConfig());
#endif

    // OutputRunTimeErrors
    index = LocalSearchTest.GetParameterIndex("OutputRunTimeErrors");
    CHECK_EQUAL("OutputRunTimeErrors", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalSearchTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalSearchTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalSearchTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalSearchTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalSearchTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // ExecuteSitesSerially
    index = LocalSearchTest.GetParameterIndex("ExecuteSitesSerially");
    CHECK_EQUAL("ExecuteSitesSerially", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalSearchTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalSearchTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalSearchTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalSearchTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalSearchTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // PerPinMeasurements
    index = LocalSearchTest.GetParameterIndex("PerPinMeasurements");
    CHECK_EQUAL("PerPinMeasurements", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_OUTPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalSearchTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalSearchTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // SimulatedPerPinMeasurements
    index = LocalSearchTest.GetParameterIndex("SimulatedPerPinMeasurements");
    CHECK_EQUAL("SimulatedPerPinMeasurements", LocalSearchTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalSearchTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalSearchTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_ARRAY_M1D, LocalSearchTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalSearchTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

}

TEST(MemberFunctions)
{
    CHECK_EQUAL(TM_HAS_RESULT, LocalSearchTest.Execute());
    CHECK_EQUAL(true, LocalSearchTest.ParamCheck());
    CHECK_EQUAL(TM_NOTEST, LocalSearchTest.SearchStepFunction());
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

