// *********************************************************************
// FocusCalibrationUTlib.cpp
// Unit test code for FocusCalibration test method
// *********************************************************************

#include <unit_test/LtxUtso.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <ArrSupport.h>
#include <dlfcn.h>
#include <unistd.h>

// ***************************************************************************** 
#include "../FocusCalibration.h"

FocusCalibration LocalFocusCalibration;

TEST(LocalParameters)
{
    int index;

    // TestPins
    index = LocalFocusCalibration.GetParameterIndex("TestPins");
    CHECK_EQUAL("TestPins", LocalFocusCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFocusCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalFocusCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalFocusCalibration.GetParameterValue(index).GetConfig());

#if OBJECT_IMPLEMENTED
    // TcalObject
    index = LocalFocusCalibration.GetParameterIndex("TcalObject");
    CHECK_EQUAL("TcalObject", LocalFocusCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFocusCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_OBJECT, LocalFocusCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_OBJECT, LocalFocusCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterDefault(index).GetConfig());
#endif

    // LevelsSetup
    index = LocalFocusCalibration.GetParameterIndex("LevelsSetup");
    CHECK_EQUAL("LevelsSetup", LocalFocusCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFocusCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalFocusCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalFocusCalibration.GetParameterValue(index).GetConfig());

    // CalibrationMode
    index = LocalFocusCalibration.GetParameterIndex("CalibrationMode");
    CHECK_EQUAL("CalibrationMode", LocalFocusCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFocusCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalFocusCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFocusCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FOCUS_CAL_MODE_ENUM:EXECUTE_CALIBRATION", LocalFocusCalibration.GetParameterDefault(index).GetText());

    // ShowAdditionalArgs
    index = LocalFocusCalibration.GetParameterIndex("ShowAdditionalArgs");
    CHECK_EQUAL("ShowAdditionalArgs", LocalFocusCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFocusCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFocusCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFocusCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalFocusCalibration.GetParameterDefault(index).GetText());

    // SimulatedTestResult
    index = LocalFocusCalibration.GetParameterIndex("SimulatedTestResult");
    CHECK_EQUAL("SimulatedTestResult", LocalFocusCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFocusCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalFocusCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalFocusCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFocusCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TM_RESULT:TM_PASS", LocalFocusCalibration.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalFocusCalibration.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // DriverAlignEnable
    index = LocalFocusCalibration.GetParameterIndex("DriverAlignEnable");
    CHECK_EQUAL("DriverAlignEnable", LocalFocusCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFocusCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFocusCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFocusCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TRUE", LocalFocusCalibration.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalFocusCalibration.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // UserLoadBoardEnable
    index = LocalFocusCalibration.GetParameterIndex("UserLoadBoardEnable");
    CHECK_EQUAL("UserLoadBoardEnable", LocalFocusCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFocusCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFocusCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFocusCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TRUE", LocalFocusCalibration.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalFocusCalibration.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // SaveCalFile
    index = LocalFocusCalibration.GetParameterIndex("SaveCalFile");
    CHECK_EQUAL("SaveCalFile", LocalFocusCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFocusCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFocusCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFocusCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TRUE", LocalFocusCalibration.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalFocusCalibration.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // LBLengthCacheSuffix
    index = LocalFocusCalibration.GetParameterIndex("LBLengthCacheSuffix");
    CHECK_EQUAL("LBLengthCacheSuffix", LocalFocusCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFocusCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_STRING, LocalFocusCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterValue(index).GetConfig());
    {
        StringS tmp_str = LocalFocusCalibration.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // FlushDriverCache
    index = LocalFocusCalibration.GetParameterIndex("FlushDriverCache");
    CHECK_EQUAL("FlushDriverCache", LocalFocusCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFocusCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFocusCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFocusCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TRUE", LocalFocusCalibration.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalFocusCalibration.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

    // FlushLengthCache
    index = LocalFocusCalibration.GetParameterIndex("FlushLengthCache");
    CHECK_EQUAL("FlushLengthCache", LocalFocusCalibration.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalFocusCalibration.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalFocusCalibration.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalFocusCalibration.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalFocusCalibration.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalFocusCalibration.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalFocusCalibration.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }

}

TEST(MemberFunctions)
{
    CHECK_EQUAL(TM_HAS_RESULT, LocalFocusCalibration.Execute());
    CHECK_EQUAL(true, LocalFocusCalibration.ParamCheck());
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

