// *********************************************************************
// BoardIDTestUTlib.cpp
// Unit test code for BoardIDTest test method
// *********************************************************************

#include <unit_test/LtxUtso.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <ArrSupport.h>
#include <dlfcn.h>
#include <unistd.h>

// ***************************************************************************** 
#include "../BoardIDTest.h"

BoardIDTest LocalBoardIDTest;

TEST(LocalParameters)
{
    int index;

    // CallAfterSetup
    index = LocalBoardIDTest.GetParameterIndex("CallAfterSetup");
    CHECK_EQUAL("CallAfterSetup", LocalBoardIDTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalBoardIDTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalBoardIDTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalBoardIDTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalBoardIDTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalBoardIDTest.GetParameterDefault(index).GetConfig()); 

#if SYS_BIFS_DEFINED
    // IDSelect
    index = LocalBoardIDTest.GetParameterIndex("IDSelect");
    CHECK_EQUAL("IDSelect", LocalBoardIDTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalBoardIDTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalBoardIDTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalBoardIDTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalBoardIDTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalBoardIDTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"LTX_BOARD_ID_SELECT:1", LocalBoardIDTest.GetParameterDefault(index).GetText());
#endif

    // IDParameter
    index = LocalBoardIDTest.GetParameterIndex("IDParameter");
    CHECK_EQUAL("IDParameter", LocalBoardIDTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalBoardIDTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalBoardIDTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalBoardIDTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalBoardIDTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalBoardIDTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"BOARD_ID_PARAMETER_ENUM:PART_NUMBER", LocalBoardIDTest.GetParameterDefault(index).GetText());

    // LowLimit
    index = LocalBoardIDTest.GetParameterIndex("LowLimit");
    CHECK_EQUAL("LowLimit", LocalBoardIDTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalBoardIDTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_INT, LocalBoardIDTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalBoardIDTest.GetParameterValue(index).GetConfig());

    // HighLimit
    index = LocalBoardIDTest.GetParameterIndex("HighLimit");
    CHECK_EQUAL("HighLimit", LocalBoardIDTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalBoardIDTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_INT, LocalBoardIDTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalBoardIDTest.GetParameterValue(index).GetConfig());

    // CallAtEnd
    index = LocalBoardIDTest.GetParameterIndex("CallAtEnd");
    CHECK_EQUAL("CallAtEnd", LocalBoardIDTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalBoardIDTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalBoardIDTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalBoardIDTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalBoardIDTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalBoardIDTest.GetParameterDefault(index).GetConfig());

    // ShowAdditionalArgs
    index = LocalBoardIDTest.GetParameterIndex("ShowAdditionalArgs");
    CHECK_EQUAL("ShowAdditionalArgs", LocalBoardIDTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalBoardIDTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalBoardIDTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalBoardIDTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalBoardIDTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalBoardIDTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalBoardIDTest.GetParameterDefault(index).GetText());

   // SimulatedTestResult
    index = LocalBoardIDTest.GetParameterIndex("SimulatedTestResult");
    CHECK_EQUAL("SimulatedTestResult", LocalBoardIDTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalBoardIDTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalBoardIDTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalBoardIDTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalBoardIDTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalBoardIDTest.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TM_RESULT:TM_PASS", LocalBoardIDTest.GetParameterDefault(index).GetText());

#if CUSTOM_DATALOG_IMPLEMENTED
    // CustomDatalog
    index = LocalBoardIDTest.GetParameterIndex("CustomDatalog");
    CHECK_EQUAL("CustomDatalog", LocalBoardIDTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalBoardIDTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_OBJECT, LocalBoardIDTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalBoardIDTest.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_OBJECT, LocalBoardIDTest.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalBoardIDTest.GetParameterDefault(index).GetConfig());
    //CHECK_EQUAL(UTL_VOID, LocalBoardIDTest.GetParameterDefault(index));
#endif

    // SimulatedValue
    index = LocalBoardIDTest.GetParameterIndex("SimulatedValue");
    CHECK_EQUAL("SimulatedValue", LocalBoardIDTest.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalBoardIDTest.GetParameterDirection(index));
    CHECK_EQUAL(SV_INT, LocalBoardIDTest.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalBoardIDTest.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalBoardIDTest.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }
}

TEST(MemberFunctions)
{
    CHECK_EQUAL(TM_HAS_VALUE_AND_RESULT, LocalBoardIDTest.Execute());
    CHECK_EQUAL(true, LocalBoardIDTest.ParamCheck());
    CHECK_EQUAL(TM_NOTEST, LocalBoardIDTest.BoardIDTestCallback());
}
