#ifndef TESTPROG_HXX
#endif
#ifndef UDSTASK_H
#endif
#ifndef UDIAGS_CONTROLLAYER_H
#endif
#ifndef UTL_UDSTaskDescription_H
#include <UTL_UDSTaskDescription.h>
#endif
#include "./UDSTaskSUTValues.h"
#include <DiagAdapterBoardGen.h>
#include "Unison.h"
#include "TMFamily.h"
#include "vector"
#include <dlfcn.h>
#include <UTL_MidData.h>
#include <UTL_UTest.h>
#include <RunTimeData.hxx>
#include <unit_test/LtxSutMacros.h>
#include <sstream>

using namespace std;
using namespace UDS;

TEST(InstallTable)
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());
}

TEST(DiagBridgeTMTestFail)
{
  UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();

  // create a test group
  EVO_FlowNode *flowNode = new(BASE_SHARED_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DiagBridgeFlowNodeFail");  
  CHECK(flowNode);
  flowNode->CreateTestGroup("DiagBridgeTM");
  ev_RunTime.RegisterFlowNode(flowNode);
  UTL_UTest *utest  = flowNode->GetTestGroupExecObj(); CHECK(utest);
  UUT_Block *ublock = utest->GetBlock(0);              CHECK(ublock);
  

  ublock->SetTitle("DiagBridgeUBlockFail");
  CHECK_EQUAL (ublock->GetArgName(0), "TaskName");
  CHECK(ublock->ChangeArgExpr("'DoesntExist'", 0));  // task Name
  CHECK_EQUAL (ublock->GetArgName(1), "TaskPinlist");
  CHECK(ublock->ChangeArgExpr("ALL_PINS", 1));   // configured Pins
  
  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  ublock->ExecInitialize(activeSites);  // initialize invokes the UDSTask::InitParams

  const char* retValue =
    ublock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_NOTEST", retValue);
}

TEST(DiagBridgeTMTest)
{
  UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();

  // create a test group
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DiagBridgeFlowNode");
  CHECK(flowNode);
  flowNode->CreateTestGroup("DiagBridgeTM");
  ev_RunTime.RegisterFlowNode(flowNode);
  UTL_UTest *utest  = flowNode->GetTestGroupExecObj(); CHECK(utest);
  UUT_Block *ublock = utest->GetBlock(0);              CHECK(ublock);

  ublock->SetTitle("DiagBridgeUBlock");
  CHECK_EQUAL (ublock->GetArgName(0), "TaskName");
  CHECK(ublock->ChangeArgExpr("'DiagSampleTask'", 0));  // task Name
  CHECK_EQUAL (ublock->GetArgName(1), "TaskPinlist");
  CHECK(ublock->ChangeArgExpr("ALL_PINS", 1));   // configured Pins
  
  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  ublock->ExecInitialize(activeSites);  // initialize invokes the UDSTask::InitParams

  char buffer[128];
#if 0 // we can enable this code after diana updates the infrastructure for dynamic parameters
  CHECK_EQUAL (ublock->GetNumArgs(), 7); // taskName, pinList, IntParam, UnsignedParam, FloatParam, BoolParam and StringParam
  CHECK_EQUAL (ublock->GetArgName(0), StringS("TaskName"));
  CHECK_EQUAL (ublock->GetArgName(1), StringS("TaskPinlist"));
  CHECK_EQUAL (ublock->GetArgName(2), "IntParam");
  std::ostringstream intstr(buffer);
  intstr << a.IntLow;
  ublock->ChangeArgExpr (buffer, 2);
  CHECK_EQUAL (ublock->GetArgName(3), "UnsignedParam");
  std::ostringstream uintstr(buffer);
  uintstr << a.UnsignedLow;
  ublock->ChangeArgExpr (buffer, 3);
  CHECK_EQUAL (ublock->GetArgName(4), "FloatParam");
  std::ostringstream floatstr(buffer);
  floatstr << a.FloatLow;
  ublock->ChangeArgExpr (buffer, 4);
  CHECK_EQUAL (ublock->GetArgName(5), "BoolParam");
  std::ostringstream boolstr(buffer);
  boolstr << (a.BoolParam.GetBoolS().GetScalarValue()) ? "TRUE" : "FALSE";
  ublock->ChangeArgExpr (buffer, 5);
  CHECK_EQUAL (ublock->GetArgName(6), "StringParam");
  std::ostringstream stringstr(buffer);
  stringstr << "'" << a.StringParam << "'";
  ublock->ChangeArgExpr (buffer, 6);
#endif
  evm_MethodPtrRec &MP = flowNode->GetTestMethodPtr(0);
  TMFamily *tmFamily = MP.GetUtlMethodPtr();
    CHECK_EQUAL(tmFamily->GetNumParameters(), 2);
    CHECK_EQUAL (tmFamily->GetParameterName(0), StringS("TaskName"));
    CHECK_EQUAL (tmFamily->GetParameterName(1), StringS("TaskPinlist"));

  ublock->ExecParamCheck(activeSites);  // ParamCheck invokes the UDSTask::UpdateCharParams

  // execute the block and check the results
  ublock->Execute(activeSites);

  const char* retValue =
    ublock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::RESULT, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_PASS", retValue);
}

bool LoadMyUnso(const char *sourceFile)
{
  bool dlstat = true;

  if (access(sourceFile, F_OK) == 0) {
    void *dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
    if (dlOpenPtr1 == NULL) {
      cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
           << dlerror() << endl;
      dlstat = false;
    }
  }
  else {
    cout << "FAILED: access(sourceFile, F_OK)" << endl;
    dlstat = false;
  }

  return dlstat;
}

bool Setup()
{
    UTLDiagAdapterBoardAutogen();  // generate loadboard and pin groups, normally called in Ghost.cxx
    setenv ("LTXC_DIAG_PATH", "/vobs/objects/diag_support/methods", 1);
//     const char *xmlFile =  "./UDSTest.xml";
//     UTLLoadUDSTaskDescFile(xmlFile);
    // Add some tasks to the global task list
     UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
     if (!globalTaskList)
         return false;
     globalTaskList->AddTaskDesc((bool)a.IsGroup, (const char *)a.InternalName, (const char *)a.Parent, (const char *)a.SourceLibrary, (const char *)a.ClassName);
     UTL_UDSTaskDesc *taskDesc = globalTaskList->GetTaskDesc("DiagSampleTask");
     if (!taskDesc)
         return false;
     taskDesc->EnableTask();
     taskDesc->SetExternalName(a.ExternalName);
     taskDesc->SetDescription(a.Description);
     taskDesc->SetOrder(a.Order);
     taskDesc->SetHardwareTypeStr(a.HardwareType);
     taskDesc->SetStdfName(a.StdfName);
     bool rval = true;
     rval &= taskDesc->AddTaskParameter("IntParam", (int)a.IntParam, "Sample Int Parameter");
     rval &= taskDesc->AddTaskParameter("UnsignedParam", (unsigned int)a.UnsignedParam, "Sample Unsigned Parameter");
     rval &= taskDesc->AddTaskParameter("FloatParam", (double)a.FloatParam, "Sample Float Parameter");
     rval &= taskDesc->AddTaskParameter("BoolParam", (bool)a.BoolParam, "Sample Bool Parameter");
     rval &= taskDesc->AddTaskParameter("StringParam", (const char *)a.StringParam, "Sample String Parameter");
     rval &= taskDesc->AddTaskLimits ("IntLimitParam", (int)a.IntParam, (int)a.IntLow, (int)a.IntHigh, (int)a.IntCond, "Sample Int Limit");
     rval &= taskDesc->AddTaskLimits ("UnsignedLimitParam", (unsigned int)a.UnsignedParam, (unsigned int)a.UnsignedLow, (unsigned int)a.UnsignedHigh, (unsigned int)a.UnsignedCond, "Sample Unsigned Limit");
     rval &= taskDesc->AddTaskLimits ("FloatLimitParam", (double)a.FloatParam, (double)a.FloatLow, (double)a.FloatHigh, (double)a.FloatCond, "Sample Float Limit");
     //
    // global params
    UTL_UDSGlobalOptions *global = EV_CURTP->GetUDSGlobalOptions();
    if (global)
    {
        global->SetUserRole(a.UserRole);     // user role being used
        global->SetDlogLevel(a.DlogLevel);    // Datalog collection
        if (a.BinaryDlog)
            global->EnableBinaryDlog();        // Dlog to STDF
        else
            global->DisableBinaryDlog();        // Dlog to STDF
        global->SetFactoryMode(a.FactoryMode);  // factory mode
        global->SetHaltOnFail(a.HaltOnFail);        // halt execution on fail
        global->SetBreakEnable(a.BreakEnable);
        global->SetBreakOnFail(a.BreakOnFail);       // break on fail enable
        global->SetBreakOnTestID(a.BreakOnTestID);     // break on TestID enable
        global->SetBreakOnPercentLimits(a.BreakOnPercentLimits);       // Break on %limits
        global->SetLoopCount(a.LoopCount);     // running loop count
    }
    // Open the libraries
    std::string unsoPath;
    const char *cd = getenv("CUSTOMER_DIR");
    const char *arch = getenv("ARCH_NAME");
    if (cd && arch)
    {
        unsoPath = cd;
        unsoPath += "/unison/dcv/methods/";
        unsoPath += arch;
        unsoPath += "/libDiagBridgeTestMethod.un.so";
    }
    LoadMyUnso(unsoPath.c_str());
    LoadMyUnso("./libDiagBridgeTMResultDummy.un.so");

    return true;
}



SIMPLE_RUN_ALL_WITH_SETUP(Setup)
