// *********************************************************************
// MemoryTestUTlib.cpp
// Unit test code for MemoryTest test method
// *********************************************************************

#include <unit_test/LtxUtso.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <ArrSupport.h>
#include <dlfcn.h>
#include <unistd.h>

// ***************************************************************************** 
#include "../MemoryTest.h"

MemoryTest LocalMemoryTest;

TEST(LocalParameters)
{
    int index;

    // TestPins
    index = LocalMemoryTest.GetParameterIndex("TestPins");
    CHECK_EQUAL("TestPins", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalMemoryTest.GetParameterValue(index).GetConfig());

    // LevelsSetup
    index = LocalMemoryTest.GetParameterIndex("LevelsSetup");
    CHECK_EQUAL("LevelsSetup", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalMemoryTest.GetParameterValue(index).GetConfig());

    // CallAfterSetup
    index = LocalMemoryTest.GetParameterIndex("CallAfterSetup");
    CHECK_EQUAL("CallAfterSetup", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalMemoryTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMemoryTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterDefault(index).GetConfig());

    // TestPatternBurst
    index = LocalMemoryTest.GetParameterIndex("TestPatternBurst");
    CHECK_EQUAL("TestPatternBurst", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalMemoryTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMemoryTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterDefault(index).GetConfig());

    // DataRetentionTime
    index = LocalMemoryTest.GetParameterIndex("DataRetentionTime");
    CHECK_EQUAL("DataRetentionTime", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterValue(index).GetConfig());

    // EnableFailLogging
    index = LocalMemoryTest.GetParameterIndex("EnableFailLogging");
    CHECK_EQUAL("EnableFailLogging", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMemoryTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalMemoryTest.GetParameterDefault(index).GetText());

#if DIGITAL_IMPLEMENTED
    // BitMapMode
    index = LocalMemoryTest.GetParameterIndex("BitMapMode");
    CHECK_EQUAL("BitMapMode", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMemoryTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"COLLECT_MODE:COLLECT_RESET", LocalMemoryTest.GetParameterDefault(index).GetText());
#endif

#if OBJECT_IMPLEMENTED
    // BitMapObject
    index = LocalMemoryTest.GetParameterIndex("BitMapObject");
    CHECK_EQUAL("BitMapObject", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_OBJECT, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterValue(index).GetConfig());
#endif

    // MaxFailToLog
    index = LocalMemoryTest.GetParameterIndex("MaxFailToLog");
    CHECK_EQUAL("MaxFailToLog", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_INT, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterValue(index).GetConfig());

    // TimeOut
    index = LocalMemoryTest.GetParameterIndex("TimeOut");
    CHECK_EQUAL("TimeOut", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_FLOAT, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterValue(index).GetConfig());

    // RedundancyResults
    index = LocalMemoryTest.GetParameterIndex("RedundancyResults");
    CHECK_EQUAL("RedundancyResults", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalMemoryTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMemoryTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterDefault(index).GetConfig());

    // CallAtEnd
    index = LocalMemoryTest.GetParameterIndex("CallAtEnd");
    CHECK_EQUAL("CallAtEnd", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalMemoryTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMemoryTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterDefault(index).GetConfig());

    // ShowAdditionalArgs
    index = LocalMemoryTest.GetParameterIndex("ShowAdditionalArgs");
    CHECK_EQUAL("ShowAdditionalArgs", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMemoryTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalMemoryTest.GetParameterDefault(index).GetText());

    // SimulatedTestResult
    index = LocalMemoryTest.GetParameterIndex("SimulatedTestResult");
    CHECK_EQUAL("SimulatedTestResult", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalMemoryTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMemoryTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TM_RESULT:TM_PASS", LocalMemoryTest.GetParameterDefault(index).GetText());

#if OBJECT_IMPLEMENTED
    // CustomDatalog
    index = LocalMemoryTest.GetParameterIndex("CustomDatalog");
    CHECK_EQUAL("CustomDatalog", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_OBJECT, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_OBJECT, LocalMemoryTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterDefault(index).GetConfig());
#endif

    // NumFailsToLog
    index = LocalMemoryTest.GetParameterIndex("NumFailsToLog");
    CHECK_EQUAL("NumFailsToLog", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_INT, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalMemoryTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // ExecuteSitesSerially
    index = LocalMemoryTest.GetParameterIndex("ExecuteSitesSerially");
    CHECK_EQUAL("ExecuteSitesSerially", LocalMemoryTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalMemoryTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalMemoryTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalMemoryTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalMemoryTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalMemoryTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalMemoryTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }
}

TEST(MemberFunctions)
{
    CHECK_EQUAL(TM_HAS_RESULT, LocalMemoryTest.Execute());
    CHECK_EQUAL(true, LocalMemoryTest.ParamCheck());
    CHECK_EQUAL(TM_PASS, LocalMemoryTest.MemoryTestCallback());
}
