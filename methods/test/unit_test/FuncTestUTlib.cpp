// *********************************************************************
// FuncTestUTlib.cpp
// Unit test code for FuncTest test method
// *********************************************************************

#include <unit_test/LtxUtso.h>
#include <RunTimeData.hxx>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <ArrSupport.h>
#include <dlfcn.h>
#include <unistd.h>

// ***************************************************************************** 
#include "../FuncTest.h"

FuncTest LocalFuncTest;

TEST(LocalParameters)
{
    int index;

    // TestPins
    index = LocalFuncTest.GetParameterIndex("TestPins");
    CHECK_EQUAL("TestPins", LocalFuncTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFuncTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalFuncTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalFuncTest.GetParameterValue(index).GetConfig());

    // LevelsSetup
    index = LocalFuncTest.GetParameterIndex("LevelsSetup");
    CHECK_EQUAL("LevelsSetup", LocalFuncTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFuncTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalFuncTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalFuncTest.GetParameterValue(index).GetConfig());

    // CallAfterSetup
    index = LocalFuncTest.GetParameterIndex("CallAfterSetup");
    CHECK_EQUAL("CallAfterSetup", LocalFuncTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFuncTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalFuncTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalFuncTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFuncTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterDefault(index).GetConfig());

    // TestMode
    index = LocalFuncTest.GetParameterIndex("TestMode");
    CHECK_EQUAL("TestMode", LocalFuncTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFuncTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalFuncTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFuncTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FUNC_MODE_ENUM:SETUP_AND_EXECUTE", LocalFuncTest.GetParameterDefault(index).GetText());

    // TestPatternBurst
    index = LocalFuncTest.GetParameterIndex("TestPatternBurst");
    CHECK_EQUAL("TestPatternBurst", LocalFuncTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFuncTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalFuncTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalFuncTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFuncTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterDefault(index).GetConfig());

    // OverridePatternFails
    index = LocalFuncTest.GetParameterIndex("OverridePatternFails");
    CHECK_EQUAL("OverridePatternFails", LocalFuncTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFuncTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFuncTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFuncTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalFuncTest.GetParameterDefault(index).GetText());

    // CallAtEnd
    index = LocalFuncTest.GetParameterIndex("CallAtEnd");
    CHECK_EQUAL("CallAtEnd", LocalFuncTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFuncTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalFuncTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalFuncTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFuncTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterDefault(index).GetConfig());

    // ShowAdditionalArgs
    index = LocalFuncTest.GetParameterIndex("ShowAdditionalArgs");
    CHECK_EQUAL("ShowAdditionalArgs", LocalFuncTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFuncTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFuncTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFuncTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalFuncTest.GetParameterDefault(index).GetText());

    // SimulatedTestResult
    index = LocalFuncTest.GetParameterIndex("SimulatedTestResult");
    CHECK_EQUAL("SimulatedTestResult", LocalFuncTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFuncTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalFuncTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalFuncTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFuncTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TM_RESULT:TM_PASS", LocalFuncTest.GetParameterDefault(index).GetText());

#if DATALOG_IMPLEMENTED
    // CustomDatalog
    index = LocalFuncTest.GetParameterIndex("CustomDatalog");
    CHECK_EQUAL("CustomDatalog", LocalFuncTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFuncTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_OBJECT, LocalFuncTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_OBJECT, LocalFuncTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterDefault(index).GetConfig());
#endif

    // DisablePatternDatalog
    index = LocalFuncTest.GetParameterIndex("DisablePatternDatalog");
    CHECK_EQUAL("DisablePatternDatalog", LocalFuncTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFuncTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFuncTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFuncTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalFuncTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalFuncTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // ExecuteSitesSerially
    index = LocalFuncTest.GetParameterIndex("ExecuteSitesSerially");
    CHECK_EQUAL("ExecuteSitesSerially", LocalFuncTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFuncTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFuncTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFuncTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFuncTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalFuncTest.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalFuncTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }
}

TEST(MemberFunctions)
{
    int index;

    ev_RunTime.RegisterPSeq ((EVO_PSeq *)EV_CURTP->GetSymbolTable().Find("FuncPatSeq"));
    //ev_RunTime.RegisterPatSetup ((EVO_PatSetup *)bb); - PatternSetup version

    index = LocalFuncTest.GetParameterIndex("TestPins");
    LocalFuncTest.SetParameterValue(index,PinML("AllpinsG"));
    index = LocalFuncTest.GetParameterIndex("TestPatternBurst");
    LocalFuncTest.SetParameterValue(index,(BasicVar&)PatternBurst("FuncThread"));

    CHECK_EQUAL(true, LocalFuncTest.ParamCheck());
    CHECK_EQUAL(TM_HAS_RESULT, LocalFuncTest.Execute());
    CHECK_EQUAL(TM_PASS, LocalFuncTest.FuncTestCallback());
}

