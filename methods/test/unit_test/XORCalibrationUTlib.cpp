// *********************************************************************
// XORCalibrationUTlib.cpp
// Unit test code for XORCalibration test method
// *********************************************************************

#include <unit_test/LtxUtso.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <ArrSupport.h>
#include <dlfcn.h>
#include <unistd.h>

// ***************************************************************************** 
#include "../XORCalibration.h"

XORCalibration LocalXORCalibration;

TEST(LocalParameters)
{
    int index;

    // TestPins
    index = LocalXORCalibration.GetParameterIndex("TestPins");
    CHECK_EQUAL("TestPins", LocalXORCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalXORCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalXORCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalXORCalibration.GetParameterValue(index).GetConfig());

#if OBJECT_IMPLEMENTED
    // TcalObject
    index = LocalXORCalibration.GetParameterIndex("TcalObject");
    CHECK_EQUAL("TcalObject", LocalXORCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalXORCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_OBJECT, LocalXORCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_OBJECT, LocalXORCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterDefault(index).GetConfig());
#endif

    // CalibrationMode
    index = LocalXORCalibration.GetParameterIndex("CalibrationMode");
    CHECK_EQUAL("CalibrationMode", LocalXORCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalXORCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalXORCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalXORCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"XOR_CAL_MODE_ENUM:EXECUTE_CALIBRATION", LocalXORCalibration.GetParameterDefault(index).GetText());

    // ShowAdditionalArgs
    index = LocalXORCalibration.GetParameterIndex("ShowAdditionalArgs");
    CHECK_EQUAL("ShowAdditionalArgs", LocalXORCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalXORCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalXORCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalXORCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalXORCalibration.GetParameterDefault(index).GetText());

    // SimulatedTestResult
    index = LocalXORCalibration.GetParameterIndex("SimulatedTestResult");
    CHECK_EQUAL("SimulatedTestResult", LocalXORCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalXORCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalXORCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalXORCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalXORCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TM_RESULT:TM_PASS", LocalXORCalibration.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalXORCalibration.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // XOR_Edges
    index = LocalXORCalibration.GetParameterIndex("XOR_Edges");
    CHECK_EQUAL("XOR_Edges", LocalXORCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalXORCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_INT, LocalXORCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalXORCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"0", LocalXORCalibration.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalXORCalibration.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // Breakpoint
    index = LocalXORCalibration.GetParameterIndex("Breakpoint");
    CHECK_EQUAL("Breakpoint", LocalXORCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalXORCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalXORCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalXORCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"XOR_BREAKPOINT_ENUM:NO_BREAKPOINTS", LocalXORCalibration.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalXORCalibration.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // PrintSearchData
    index = LocalXORCalibration.GetParameterIndex("PrintSearchData");
    CHECK_EQUAL("PrintSearchData", LocalXORCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalXORCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalXORCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalXORCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalXORCalibration.GetParameterDefault(index).GetText());

    // PrintResults
    index = LocalXORCalibration.GetParameterIndex("PrintResults");
    CHECK_EQUAL("PrintResults", LocalXORCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalXORCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalXORCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalXORCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalXORCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"XOR_STEP_ENUM:NO_DATA_PRINTED", LocalXORCalibration.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalXORCalibration.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }
}

TEST(MemberFunctions)
{
    CHECK_EQUAL(TM_HAS_RESULT, LocalXORCalibration.Execute());
    CHECK_EQUAL(true, LocalXORCalibration.ParamCheck());
}
