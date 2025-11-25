// *********************************************************************
// ConnectionsUTlib.cpp
// Unit test code for Connections test method
// *********************************************************************

#include <unit_test/LtxUtso.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <ArrSupport.h>
#include <dlfcn.h>
#include <unistd.h>

// ***************************************************************************** 
#include "../Connections.h"

class TestConnections : public Connections
{
 public:
    void SetTestPins(PinML pins) { TestPins = pins; }
} LocalConnections;


TEST(LocalParameters)
{
    int index;

    // TestPins
    index = LocalConnections.GetParameterIndex("TestPins");
    CHECK_EQUAL("TestPins", LocalConnections.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalConnections.GetParameterDirection(index));
    CHECK_EQUAL(SV_PIN, LocalConnections.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_LIST_M, LocalConnections.GetParameterValue(index).GetConfig());

    // LevelsSetup
    index = LocalConnections.GetParameterIndex("LevelsSetup");
    CHECK_EQUAL("LevelsSetup", LocalConnections.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalConnections.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalConnections.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalConnections.GetParameterValue(index).GetConfig());

    // CallAfterSetup
    index = LocalConnections.GetParameterIndex("CallAfterSetup");
    CHECK_EQUAL("CallAfterSetup", LocalConnections.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalConnections.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalConnections.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalConnections.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalConnections.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalConnections.GetParameterDefault(index).GetConfig()); 

    // PinControl
    index = LocalConnections.GetParameterIndex("PinControl");
    CHECK_EQUAL("PinControl", LocalConnections.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalConnections.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalConnections.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalConnections.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalConnections.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalConnections.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"CONNECTION_ENUM:NO_ACTION", LocalConnections.GetParameterDefault(index).GetText());

    // CallAtEnd
    index = LocalConnections.GetParameterIndex("CallAtEnd");
    CHECK_EQUAL("CallAtEnd", LocalConnections.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalConnections.GetParameterDirection(index));
    CHECK_EQUAL(SV_TYPE_NONE, LocalConnections.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_CONFIG_NONE, LocalConnections.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalConnections.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalConnections.GetParameterDefault(index).GetConfig());

    // ShowAdditionalArgs
    index = LocalConnections.GetParameterIndex("ShowAdditionalArgs");
    CHECK_EQUAL("ShowAdditionalArgs", LocalConnections.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalConnections.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalConnections.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalConnections.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalConnections.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalConnections.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalConnections.GetParameterDefault(index).GetText());

   // SimulatedTestResult
    index = LocalConnections.GetParameterIndex("SimulatedTestResult");
    CHECK_EQUAL("SimulatedTestResult", LocalConnections.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalConnections.GetParameterDirection(index));
    CHECK_EQUAL(SV_ENUM, LocalConnections.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_M, LocalConnections.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalConnections.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalConnections.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"TM_RESULT:TM_PASS", LocalConnections.GetParameterDefault(index).GetText());

#if OBJECT_IMPLEMENTED
    // CustomDatalog
    index = LocalConnections.GetParameterIndex("CustomDatalog");
    CHECK_EQUAL("CustomDatalog", LocalConnections.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalConnections.GetParameterDirection(index));
    CHECK_EQUAL(SV_OBJECT, LocalConnections.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalConnections.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_OBJECT, LocalConnections.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalConnections.GetParameterDefault(index).GetConfig());
#endif

    // ExecuteSitesSerially
    index = LocalConnections.GetParameterIndex("ExecuteSitesSerially");
    CHECK_EQUAL("ExecuteSitesSerially", LocalConnections.GetParameterName(index));
    CHECK_EQUAL(TM_INPUT_PARAM, LocalConnections.GetParameterDirection(index));
    CHECK_EQUAL(SV_BOOL, LocalConnections.GetParameterValue(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalConnections.GetParameterValue(index).GetConfig());
    CHECK_EQUAL(SV_STRING, LocalConnections.GetParameterDefault(index).GetType());
    CHECK_EQUAL(SV_SCALAR_S, LocalConnections.GetParameterDefault(index).GetConfig());
    CHECK_EQUAL((StringS)"FALSE", LocalConnections.GetParameterDefault(index).GetText());
    {
        StringS tmp_str = LocalConnections.GetParameterAttribute(index, "display-if");
        CHECK_EQUAL((StringS)"..ShowAdditionalArgs", tmp_str);
    }
}

TEST(MemberFunctions)
{
    CHECK_EQUAL(true, LocalConnections.ParamCheck());
    LocalConnections.SetTestPins(UTL_VOID);
    CHECK_EQUAL(false, LocalConnections.RuntimeParamCheck());
    LocalConnections.SetTestPins(PinML("InG"));
    if (LocalConnections.RuntimeParamCheck() == true) {
        CHECK_EQUAL(TM_HAS_RESULT, LocalConnections.Execute());
    }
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

