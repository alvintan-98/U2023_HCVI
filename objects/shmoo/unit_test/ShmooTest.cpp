////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <ostream>
#include <fstream>
#include <set>
#include <dlfcn.h>
#include "unit_test/LtxSutMacros.h"
#include "UNO_Shmoo.h"
#include "RunTimeData.hxx"
#include "object_load.hxx"
#include "UTL_UTest.h"
#include "UTL_MidData.h"
#include "UTL_ShmooAlgorithm.h"
#include "UtlDatalogMethod.h"

extern EVR_NestLevel         evR_nest_level;
extern EVR_DebuggerNestLevel evR_debugger_nest_level;

namespace {
  UNO_Shmoo     *shmoo1   = 0;
  UNO_Shmoo     *shmoo2   = 0;
  UNO_Shmoo     *shmoo3   = 0;
  EVO_FlowNode  *flownode = 0;
  bool           setHalt  = false;
  std::ofstream  callbackLog;

  class MyAlgorithm : public UTL::ShmooAlgorithm { // for negative test
  public:
    MyAlgorithm() : UTL::ShmooAlgorithm("MyAlgorithm") {}
    ~MyAlgorithm() {}
    unsigned       GetNumberOfSupportedAxes() const { return 1; }
    UTL::UnsignedM GetCoordinate(unsigned) const    { return 0; }
    void           Setup(const UTL::Shmoo &, UTL::ShmooData &) {}
    void           Begin() {}
    void           Next() {}
    UTL::BoolM     End() const { return true; }
  } mySearch;

  inline const char *getStr(bool val) { return (val ? "true" : "false"); }

  // plugin callback function
  void callback(const UTL::Shmoo &shmoo, bool done)
  {
    if (done)
      return;
    const UTL::ShmooData &data = shmoo.GetData();
    int rescnt = data.GetResultCount();
    int pin    = data.GetPinIndex();

    // SetupContext test
    static int cnt = 0;
    if (pin == 0 && cnt == 0) { // P000: first pin in bypin mode
      ++cnt;
      const EVO_Axis *axis = ev_RunTime.GetActiveShmooAxis();
      if (axis)
        callbackLog << "ActiveShmooAxis    : " << axis->GetName()
                    << ", PinFilter = " << axis->GetVariance(0)->GetPinFilter() << std::endl;
      else
        callbackLog << "ActiveShmooAxis    : Null" << std::endl;
      callbackLog << "SetupByPinContext  : " << getStr(UNO_Shmoo::SetupByPinContext());

      utl_IPinML pins = UTL_GetInternalPinML(UTL::PinML("AllOuts"));
      callbackLog << ", NumFilteredResources = "
                  << pins.GetFilteredTesterBusResource().getNumResourceItems() << std::endl;

      UNO_Shmoo::RestoreByPinContext();
      callbackLog << "RestoreByPinContext: NumFilteredResources = "
                  << pins.GetFilteredTesterBusResource().getNumResourceItems() << std::endl;
    }

    callbackLog << "callback: pin = " << pin << " result_cnt = " << rescnt;

    int coord[] = { 0, 0, 0 };
    int numAxes = data.GetNumberOfAxes();
    for (int idx = 0; idx < numAxes; ++idx) {
      UTL::UnsignedM axisCoord = data.GetAxisCoordinate(idx);
      callbackLog << " coord[" << idx << "] = " << axisCoord;
      coord[idx] = axisCoord[UTL::SITE_1];
    }

    for (int res = 0; res < rescnt; ++res)
      callbackLog << std::endl << "          value[" << res << "] = "
                << data.GetValue(res, coord[0], coord[1], coord[2], pin);
    callbackLog << std::endl;

    // to test axis change
    if (numAxes > 1) {
      for (int idx = 1; idx < numAxes; ++idx)
        callbackLog << "          axis" << (idx == 1 ? "Y" : "Z") << " = "
                    << shmoo.GetAxis(idx).GetExpression().GetValue() << std::endl;
    }

    // to test halt
    if (setHalt && coord[0] == 1) {
      shmoo2->SetHalt(true);
      setHalt = false;
    }
  }

  bool setupPrint(const char *name)
  {
    EVO_FlowNode *node = static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol(name, EV_UTEST));
    if (node) {
      node->Execute(); // enable/disable print out
      return true;
    }
    return false;
  }

  void changeBlockArg(UTL_UTest *utest, int blockIdx, const char *argName, const char *val)
  {
    UUT_Block *block = utest->GetBlock(blockIdx);
    int        index = (block ? block->GetArgIndex(argName) : -1);
    if (index > 0)
        block->ChangeArgExpr(val, index);
  }
};

//-----------------------------------------------------------------------------
TEST(AsciiSave)
{
  // remove the previous file
  unlink("save.uno");

  // save to a file
  ObjectProcess::StandAloneSaving("save.uno", shmoo1);

  // compare the saved file ignoring the first line
  CHECK(system("diff -I Unison: shmoo.uno save.uno") == 0);
}

//-----------------------------------------------------------------------------
TEST(Get)
{
  CHECK_EQUAL("Comment string",                  shmoo1->GetComment());
  CHECK_EQUAL("Title 1",                         shmoo1->GetTitle());
  CHECK_EQUAL(false,                              shmoo1->GetTestGroupEnable());
//   CHECK_EQUAL("Continuity",                      shmoo1->GetTestGroup()->GetName());
//   CHECK_EQUAL("AllPinsContinuity",               shmoo1->GetBlock());
  CHECK_EQUAL(true,                              shmoo1->GetByPin());
  CHECK_EQUAL("SCAN",                            shmoo1->GetAlgorithm());
  CHECK_EQUAL("ASCII_STDOUT",                    shmoo1->GetFormatter());
//   CHECK_EQUAL("Continuity.AllPinsContinuity",    shmoo1->GetTestGroupName());

  CHECK_EQUAL(2,                                 shmoo1->GetNumAxes());
  CHECK_EQUAL("Axis1",                           shmoo1->GetAxis(0)->GetName());
  CHECK_EQUAL("Axis2",                           shmoo1->GetAxis(1)->GetName());
  CHECK_EQUAL(1,                                 shmoo1->GetAxisId(0));
  CHECK_EQUAL(2,                                 shmoo1->GetAxisId(1));

  CHECK_EQUAL(false,                             shmoo1->GetHalt());

  UTL::ShmooData &data = shmoo1->GetData();
}

//-----------------------------------------------------------------------------
TEST(Set)
{
  BaseSymbol *axis1 = TR_FindSymbol("Axis1", EV_AXIS); CHECK(axis1);
  BaseSymbol *axis2 = TR_FindSymbol("Axis2", EV_AXIS); CHECK(axis2);
  unsigned    id    = shmoo1->GetAxisId(1);

  CHECK(shmoo1->DeleteAxis(0));                                 // delete axis
  CHECK_EQUAL(1,             shmoo1->GetNumAxes());
  CHECK_EQUAL(axis2,         shmoo1->GetAxis(0));
  CHECK_EQUAL(id,            shmoo1->GetAxisId(0));
  CHECK_EQUAL(true,          shmoo1->GetByPin());

  CHECK(shmoo1->SetAxis(0, static_cast<EVO_Axis *>(axis1)));    // change axis
  CHECK_EQUAL(1,             shmoo1->GetNumAxes());
  CHECK_EQUAL(axis1,         shmoo1->GetAxis(0));
  CHECK_EQUAL(id,            shmoo1->GetAxisId(0)); // id reused

  CHECK(shmoo1->InsertAxis(0, static_cast<EVO_Axis *>(axis2))); // insert axis
  CHECK_EQUAL(2,             shmoo1->GetNumAxes());
  CHECK_EQUAL(axis2,         shmoo1->GetAxis(0));
  CHECK_EQUAL(id + 1,        shmoo1->GetAxisId(0));
  CHECK_EQUAL(axis1,         shmoo1->GetAxis(1));
  CHECK_EQUAL(id,            shmoo1->GetAxisId(1));

  shmoo1->PutComment("New Comment");
  CHECK_EQUAL("New Comment", shmoo1->GetComment());

  shmoo1->SetTitle("New Title");
  CHECK_EQUAL("New Title",   shmoo1->GetTitle());

  shmoo1->SetTestGroupEnable(false);
  CHECK_EQUAL(false,         shmoo1->GetTestGroupEnable());

  shmoo1->SetByPin(false);
  CHECK_EQUAL(false,         shmoo1->GetByPin());

  shmoo1->SetAlgorithm("Algorithm2");
  CHECK_EQUAL("Algorithm2",  shmoo1->GetAlgorithm());

  shmoo1->SetFormatter("Formatter2");
  CHECK_EQUAL("Formatter2",  shmoo1->GetFormatter());

  CHECK(shmoo1->SetTestGroupName("Continuity"));
  CHECK_EQUAL("Continuity",  shmoo1->GetTestGroupName());
  CHECK(!shmoo1->GetBlock());

  shmoo1->SetHalt(true);
  CHECK_EQUAL(true,          shmoo1->GetHalt());
}

//-----------------------------------------------------------------------------
TEST(Clone)
{
  // normal clone
  UNO_Shmoo *shmoo = shmoo2->Clone("NewShmoo"); CHECK(shmoo);
  CHECK_EQUAL("NewShmoo",           shmoo->GetName());
  CHECK_EQUAL(3,                    shmoo->GetNumAxes());
  CHECK_EQUAL("Axis3",              shmoo->GetAxis(0)->GetName());
  CHECK_EQUAL("Axis4",              shmoo->GetAxis(1)->GetName());
  CHECK_EQUAL("Axis5",              shmoo->GetAxis(2)->GetName());
  CHECK_EQUAL(shmoo2->GetAxisId(0), shmoo->GetAxisId(0));
  CHECK_EQUAL(shmoo2->GetAxisId(1), shmoo->GetAxisId(1));
  CHECK_EQUAL(shmoo2->GetAxisId(2), shmoo->GetAxisId(2));

  // clone temporary object
  shmoo->SetCreatedByObjectAccessor(); // make temporary
  UNO_Shmoo *clone = shmoo->Clone("ShmooClone"); CHECK(shmoo);
  CHECK_EQUAL(false,               clone->IsCreatedByObjectAccessor());
  CHECK_EQUAL("ShmooClone",        clone->GetName());
  CHECK_EQUAL(3,                   clone->GetNumAxes());
  CHECK_EQUAL("ShmooCloneX",       clone->GetAxis(0)->GetName());
  CHECK_EQUAL("ShmooCloneY",       clone->GetAxis(1)->GetName());
  CHECK_EQUAL("ShmooCloneZ",       clone->GetAxis(2)->GetName());
  CHECK_EQUAL(shmoo->GetAxisId(0), clone->GetAxisId(0));
  CHECK_EQUAL(shmoo->GetAxisId(1), clone->GetAxisId(1));
  CHECK_EQUAL(shmoo->GetAxisId(2), clone->GetAxisId(2));

  // rename for the negative test below
  EVO_Axis *axis = clone->GetAxis(0);
  axis->Rename("ShmooClone2X");

  try { shmoo->Clone("ShmooClone2"); }
  catch (std::exception &ex) {
    CHECK_EQUAL("Failed to clone because object with the name for the new axis already exists: ShmooClone2X", ex.what());
  }
}

#include <X11/Xlib.h>
//-----------------------------------------------------------------------------
TEST(LegacyAPIs)
{
  CHECK(!shmoo1->GetStatus().IsBitSet((EVP_PlotStatus::EVP_PlotStatusEnum)0xfff));

  EVP_TestSpaceStatus status = shmoo1->GetTestSpaceStatus(0);
  CHECK(status.IsBitSet(EVP_TestSpaceStatus::UseLastTestRtls));
  CHECK(!status.IsBitSet(EVP_TestSpaceStatus::UsePatCntOnFail));
  CHECK(!shmoo1->GetTestGroupEnable());

  shmoo1->SetLastTestRtls(0, false);
  shmoo1->SetPatCntOnFail(0, true);
  status = shmoo1->GetTestSpaceStatus(0);
  CHECK(!status.IsBitSet(EVP_TestSpaceStatus::UseLastTestRtls));
  CHECK(status.IsBitSet(EVP_TestSpaceStatus::UsePatCntOnFail));
  CHECK(shmoo1->GetTestGroupEnable());

  CHECK(!shmoo1->Readable()); 
  CHECK(shmoo1->Halted()); 
  shmoo1->SetIncrementalExec(true); // no-op

  CHECK(!shmoo1->SinglePointExec());
  shmoo1->SetSinglePointExec(true);
  CHECK(shmoo1->SinglePointExec());

  EVO_Coord coord;
  coord.SetCoord(0, 2);
  shmoo1->SetSinglePointExec(false);
  shmoo1->SinglePointExec(coord);
  CHECK(shmoo1->SinglePointExec());
  shmoo1->SetSinglePointExec(false);

  BaseSymbol *obj = TR_FindDisplaySymbol("Continuity", EV_UTEST); // find flow node
  CHECK_EQUAL(obj, shmoo1->GetTestGroup(0));

  shmoo1->SetTestGroup(0, 0);   // clear
  CHECK(!shmoo1->GetTestGroup(0));
  CHECK(shmoo1->GetTestGroupName().empty());

  shmoo1->SetTestGroup(obj, 0); // set
  CHECK_EQUAL(obj,          shmoo1->GetTestGroup(0));
  CHECK_EQUAL("Continuity", shmoo1->GetTestGroupName());

  extern Window WindowID;
  WindowID = 1; // to avoid assert error

  CHECK(!shmoo1->AmIRegistered());
  CHECK(!shmoo1->GetAxis(0)->AmIRegistered());
  CHECK(!shmoo1->GetAxis(1)->AmIRegistered());

  shmoo1->Register();
  CHECK(shmoo1->AmIRegistered());
  CHECK(shmoo1->GetAxis(0)->AmIRegistered());
  CHECK(shmoo1->GetAxis(1)->AmIRegistered());

  shmoo1->UnRegister();
  CHECK(!shmoo1->AmIRegistered());
  CHECK(!shmoo1->GetAxis(0)->AmIRegistered());
  CHECK(!shmoo1->GetAxis(1)->AmIRegistered());
}

//-----------------------------------------------------------------------------
TEST(Execute3D)
{
  // save current value
  const EVO_Axis *axis = shmoo2->GetAxis(0); CHECK(axis);
  Expr   expr(axis->GetVariance(0)->GetVariableName());
  double saveVal = expr.GetValue();

  // set to verify the legacy data container
  shmoo2->SetByPlotTool(true);

  // register plugin callback
  UNO_Shmoo::RegisterCallback(callback);
  callbackLog.open("callback.txt");
  callbackLog << "======================== 3D Test ==========================\n";

  // execute flow node: calls Shmoo Execute & ExecuteCoord
  flownode->Execute();

  // unregister plugin callback
  UNO_Shmoo::UnregisterCallback(callback);

  shmoo2->SetByPlotTool(false); // clear the flag

  // check axis is restored after ExecuteCoord since not at a breakpoint
  CHECK(saveVal == expr.GetValue());

  // check char mode is off after execution
  CHECK_EQUAL(UTLDatalogMethod::CHARACTERIZATION_OFF, UTLDatalogMethod::GetCharacterizationMode());

  // check DataSpace param check fail & value
  CHECK(!shmoo2->GetCheckParam(EVO_Coord(0, 0)));
  CHECK(shmoo2->GetCheckParam(EVO_Coord(4, 0)));
  CHECK(shmoo2->GetCheckParam(EVO_Coord(4, 1)));
  CHECK(shmoo2->GetCheckParam(EVO_Coord(4, 2)));
  CHECK_EQUAL(1, shmoo2->GetValue(EVO_Coord(0, 0))); // pass
  CHECK_EQUAL(0, shmoo2->GetValue(EVO_Coord(0, 2))); // fail
  CHECK_EQUAL(0, shmoo2->GetValue(EVO_Coord(1, 2))); // fail

  // DebugDump
  FILE *file = fopen("dump.out", "w"); CHECK(file);
  shmoo2->DebugDump(file, 0, 0);
  fclose(file);

  // cleanup
  shmoo2->Cleanup();
  shmoo2->BreakpointCleanup(true);

  // compare DataSpace & ShmooData in the dump file to the gold file
  std::ifstream dump("dump.out");
  if (dump) {
    // get length of file
    dump.seekg(0, dump.end);
    int len = dump.tellg();
    dump.seekg(0, dump.beg);

    // read data as a block
    char buf[len + 1];
    dump.read(buf, len);
    dump.close();
    buf[len] = 0;

    // save to a file from the DataSpace line
    const char *start = strstr(buf, "    DataSpace:");
    if (start) {
      std::ofstream data("data.txt");
      data << start;
      data.close();

      // compare to the gold file ignoring Line: lines
      CHECK(system("diff -I Line: data.gold data.txt") == 0);
    }
  }
}

//-----------------------------------------------------------------------------
TEST(Execute2D)
{
  shmoo2->DeleteAxis(2);

  callbackLog << "\n\n======================== 2D Test ==========================\n";

  // register plugin callback
  UNO_Shmoo::RegisterCallback(callback);

  // execute flow node: calls Shmoo Execute
  // generates 1st formatter output file Continuity_EvenContinuity_Shmoo2_<timestamp>.txt
  flownode->Execute();

  // unregister plugin callback
  UNO_Shmoo::UnregisterCallback(callback);

  shmoo2->Cleanup(); // cleanup
}

//-----------------------------------------------------------------------------
TEST(ExecuteByPin)
{
  // update for bypin mode
  shmoo2->DeleteAxis(1);
  shmoo2->SetByPin(true);
  CHECK(shmoo2->GetByPin());

  callbackLog << "\n\n======================== 1D ByPin Mode ==========================\n";

  // register plugin callback
  UNO_Shmoo::RegisterCallback(callback);

  // execute flow node: calls Shmoo2 Execute
  // generates 2nd formatter output file Continuity_EvenContinuity_Shmoo2_<timestamp>.txt
  flownode->Execute();

  // unregister plugin callback
  UNO_Shmoo::UnregisterCallback(callback);

  shmoo2->Cleanup(); // cleanup
}

//-----------------------------------------------------------------------------
TEST(SearchAlgorithms)
{
  shmoo2->SetByPin(false); // disable bypin mode

  // register plugin callback
  UNO_Shmoo::RegisterCallback(callback);

  std::string algorithm = shmoo2->GetAlgorithm(); // save current algorithm

  callbackLog << "\n\n================== 1D Linear Search Algorithm ===================\n";
  shmoo2->SetAlgorithm("LINEAR_SEARCH");
  flownode->Execute(); // generates 3rd Continuity_EvenContinuity_Shmoo2_<timestamp>.txt
  CHECK_EQUAL(1, shmoo2->GetData().GetNumberOfTransitions(UTL::SITE_1));
  CHECK_EQUAL(3, shmoo2->GetData().GetTransitionCoordinate(0, UTL::SITE_1));
  shmoo2->Cleanup(); // cleanup

  callbackLog << "\n\n================== 1D Binary Search Algorithm ===================\n";
  shmoo2->SetAlgorithm("BINARY_SEARCH");
  flownode->Execute(); // generates 4th Continuity_EvenContinuity_Shmoo2_<timestamp>.txt
  CHECK_EQUAL(1, shmoo2->GetData().GetNumberOfTransitions(UTL::SITE_1));
  CHECK_EQUAL(3, shmoo2->GetData().GetTransitionCoordinate(0, UTL::SITE_1));
  shmoo2->Cleanup(); // cleanup

  shmoo2->SetAlgorithm(algorithm.c_str()); // restore algorithm

  // unregister plugin callback
  UNO_Shmoo::UnregisterCallback(callback);
}

//-----------------------------------------------------------------------------
TEST(Halt)
{
  setHalt = true; // to set halt after coord 1

  // register plugin callback
  UNO_Shmoo::RegisterCallback(callback);

  callbackLog << "\n\n======================== Halt Test ==========================\n";

  // execute flow node: calls Shmoo2 Execute
  flownode->Execute();

  CHECK_EQUAL(true, shmoo2->GetHalt());
  shmoo2->SetHalt(false); // clear halt

  // unregister plugin callback
  UNO_Shmoo::UnregisterCallback(callback);

  // close the callback log file & compare it to the gold file
  // it includes all the previous test executions
  callbackLog.close();
  CHECK(system("diff callback.gold callback.txt") == 0);

  shmoo2->Cleanup(); // cleanup
  setHalt = false;
}

//-----------------------------------------------------------------------------
#include "UTL_GenBurstExec.h"
TEST(LegacyTestFailCount)
{
  UTL_BurstManager::instance()->SetActive(1); // to have an active PatSetup

  // check the result is disabled
  UTL_UTest *utest = flownode->GetTestGroupExecObj(); CHECK(utest);
  UUT_Block *block = utest->GetBlock(1);              CHECK(block);
  CHECK(!block->GetCharacterizationResultEnable("Fail Cycle Count"));

  shmoo2->SetByPlotTool(true);      // enable plot tool
  shmoo2->SetPatCntOnFail(0, true); // enable test fail count

  // execute flow node: calls Shmoo2 Execute
  flownode->Execute();

  shmoo2->SetPatCntOnFail(0, false); // disable test fail count
  shmoo2->SetByPlotTool(false);      // clear the flag

  // check the result is restored back to disable after execution
  CHECK(!block->GetCharacterizationResultEnable("Fail Cycle Count"));

  // check global fail count values in ShmooData
  int resIdx = 2;
  UTL::ShmooData &data = shmoo2->GetData();
  CHECK_EQUAL(3,                               data.GetResultCount());
  CHECK_EQUAL("Test Result",                   data.GetResultName(0));
  CHECK_EQUAL("Force Value",                   data.GetResultName(1));
  CHECK_EQUAL("Fail Cycle Count",              data.GetResultName(resIdx));
  CHECK_EQUAL(UTL::ShmooData::VALUE_UnsignedM, data.GetResultType(resIdx));
  CHECK_EQUAL(1,                               data.GetValue(resIdx, 0).GetUnsignedM());
  CHECK_EQUAL(2,                               data.GetValue(resIdx, 1).GetUnsignedM());
  CHECK_EQUAL(3,                               data.GetValue(resIdx, 2).GetUnsignedM());
  CHECK_EQUAL(4,                               data.GetValue(resIdx, 3).GetUnsignedM());
  CHECK_EQUAL(5,                               data.GetValue(resIdx, 4).GetUnsignedM());

  // check data in the plot legacy container
  EVO_DataSpace &space = shmoo2->GetDataSpace();
  CHECK_EQUAL(EXPR_INTEGER, space.GetDataType().GetType());
  CHECK_EQUAL(1.0,          space.GetValue(EVO_Coord(0)));
  CHECK_EQUAL(2.0,          space.GetValue(EVO_Coord(1)));
  CHECK_EQUAL(3.0,          space.GetValue(EVO_Coord(2)));
  CHECK_EQUAL(4.0,          space.GetValue(EVO_Coord(3)));
  CHECK_EQUAL(5.0,          space.GetValue(EVO_Coord(4)));

  shmoo2->Cleanup(); // cleanup
}

//-----------------------------------------------------------------------------
TEST(DefaultCallback)
{
  EVO_FlowNode *node = static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol("ExecFunc", EV_UTEST));
  CHECK(node);

  FILE *file = freopen("execfunc.txt", "w", stderr); // redirect execution output to a file

  // execute flow node: calls Shmoo3 Execute
  // generates formatter output file ExecFunc_Block0_Shmoo3_<timestamp>.txt
  node->Execute();

  shmoo3 = static_cast<UNO_Shmoo *>(TR_FindSymbol("Shmoo3", EV_SHMOO)); CHECK(shmoo3);
  shmoo3->DebugDumpData(file, 0);

  fclose(stderr); // close redirection

  // compare with the gold file
  CHECK(system("diff execfunc.gold execfunc.txt") == 0);
}

//-----------------------------------------------------------------------------
TEST(FormatterFiles)
{
  // get the formatter output file list
  CHECK(system("/bin/ls log | sort > logfiles") == 0);
  std::ifstream file("logfiles");
  std::vector<std::string> files;
  while (file.good()) {
    char buf[1024];
    file.getline(buf, 1024);
    if (buf[0] != 0)
      files.push_back(buf);
  }
  file.close();

  // check file names
  CHECK_EQUAL(5, files.size());
  CHECK_EQUAL(0, files[0].find("Continuity_EvenContinuity_Shmoo2_"));
  CHECK_EQUAL(0, files[1].find("Continuity_EvenContinuity_Shmoo2_"));
  CHECK_EQUAL(0, files[2].find("Continuity_EvenContinuity_Shmoo2_"));
  CHECK_EQUAL(0, files[3].find("Continuity_EvenContinuity_Shmoo2_"));
  CHECK_EQUAL(0, files[4].find("ExecFunc_Block0_Shmoo3_"));

  // compare to gold files ignoring the Time lines
  const char *goldfiles[] = { "fmt2D.gold", "fmt1Dbypin.gold",
                              "fmtlinear.gold", "fmtbinary.gold", "fmt1D.gold" };
  for (int idx = 0; idx < 5; ++idx) {
    char buf[256];
    snprintf(buf, 256, "diff -I Time %s log/%s", goldfiles[idx], files[idx].c_str());
    CHECK(system(buf) == 0);
  }
}

//-----------------------------------------------------------------------------
TEST(TestGroupMode)
{
  // disable characterization of block 1
  UTL_UTest *utest = flownode->GetTestGroupExecObj(); CHECK(utest);
  changeBlockArg(utest, 1, "CharacterizationEnable", "FALSE");

  // enable chartool since TestGroup is only valid from CharTool
  shmoo2->SetByCharTool(true);
  shmoo2->SetCharToolTest(true);

  shmoo2->SetTestGroupEnable(true); // enable TestGroup mode

  CHECK(setupPrint("EnablePrint"));                 // enable print out
  FILE *file = freopen("testgrp.txt", "w", stderr); // redirect execution output to a file

  // to emulate as running in the ghost server
  evR_nest_level          = 1;
  evR_debugger_nest_level = 1;

  /// Test TestGroup

  // setup to generate fails for block 2
  BaseSymbol *axis = TR_FindSymbol("Axis6", EV_AXIS); CHECK(axis);
  CHECK(shmoo2->SetAxis(0, static_cast<EVO_Axis *>(axis)));         // change axis
  changeBlockArg(utest, 2, "SimulatedPerPinMeasurements", "500mV"); // change sim value

  // execute TestGroup
  std::cerr << "<< Executing Continuity: Changing OddContinuity.LowLimit >>" << std::endl;
  shmoo2->SetTestGroupName("Continuity");
  shmoo2->Execute();
  shmoo2->DebugDumpData(file, 0);

  /// Test TestGroup.Block

  // setup to generate fails for block 1
  axis = TR_FindSymbol("Axis7", EV_AXIS); CHECK(axis);
  CHECK(shmoo2->SetAxis(0, static_cast<EVO_Axis *>(axis)));         // change axis
  changeBlockArg(utest, 1, "SimulatedPerPinMeasurements", "500mV"); // change sim value
  shmoo2->SetByPin(true); // enable bypin mode

  // disable block to see if gets enabled during execution
  UUT_Block *block  = utest->GetBlock(1);
  Expr      *enable = block->GetEnableExpr(); CHECK(enable);
  enable->Change("FALSE");

  // execute TestGroup.Block
  std::cerr << std::endl << "<< Executing Continuity.EvenContinuity in ByPin mode: Changing HighLimit >>" << std::endl;
  shmoo2->SetTestGroupName("Continuity.EvenContinuity");
  shmoo2->Execute();
  shmoo2->DebugDumpData(file, 0);

  /// Test Re-execute

  // change block1 sim value not to generate fails
  changeBlockArg(utest, 1, "SimulatedPerPinMeasurements", "300mV");

  // re-execute single points for non bypin mode
  std::cerr << std::endl << "<< Re-executing Continuity.EvenContinuity Single points in non-ByPin mode >>"
            << std::endl;
  shmoo2->SetByPin(false); // disable bypin mode
  shmoo2->ExecuteCoord(0); // reexecute x = 0
  shmoo2->ExecuteCoord(1); // reexecute x = 1
  shmoo2->ExecuteCoord(ShmooPoints{{0, 0, 0}, {1, 0, 0}}); // reexecute x = 0 & 1
  shmoo2->DebugDumpData(file, 0);

  evR_nest_level          = 0;
  evR_debugger_nest_level = 0;

  fclose(stderr);                    // close redirection
  CHECK(setupPrint("DisablePrint")); // disable print out

  // compare with the gold file
  CHECK(system("diff testgrp.gold testgrp.txt") == 0);

  // check block is still disabled
  CHECK_EQUAL(0, enable->GetIntValue());

  shmoo2->Cleanup();

 // disable chartool
  shmoo2->SetByCharTool(false);
  shmoo2->SetCharToolTest(false);
}

//-----------------------------------------------------------------------------
TEST(Negative)
{
  CHECK(!shmoo1->SetTestGroupName("MyTestGroup"));       // undefined test group
  CHECK(!shmoo1->SetTestGroupName("Continuity.Block1")); // undefined block

  CHECK(!shmoo1->SetAxis(3, 0)); // max # axes more than 3

  EVO_Axis *axis3 = static_cast<EVO_Axis *>(TR_FindSymbol("Axis3", EV_AXIS)); CHECK(axis3);
  CHECK(shmoo1->InsertAxis(2, axis3));
  CHECK_EQUAL(3, shmoo1->GetNumAxes());
  CHECK(!shmoo1->InsertAxis(2, axis3)); // max # axes more than 3
  CHECK(shmoo1->DeleteAxis(2));

  EVO_Axis *axis1 = shmoo1->GetAxis(1);
  CHECK(shmoo1->DeleteAxis(1));
  CHECK(!shmoo1->SetAxis(2, 0)); // index out of range
  shmoo1->SetAxis(1, axis1);

  // Cannot execute Shmoo errors

  // enable breakpoint
  evR_nest_level = 2;
  evR_debugger_nest_level = 2;

  CHECK(!shmoo1->Execute());        // error: at procedural breakpoint
  evR_debugger_nest_level = 0;
  shmoo1->SetTestGroupEnable(true);
  CHECK(!shmoo1->Execute());        // error: testgroup mode not supported
  shmoo1->SetTestGroupEnable(false);
  CHECK(!shmoo1->Execute());        // error: not within valid test context
  evR_nest_level = 1;               // disable breakpoint 

  shmoo1->SetByCharTool(true);
  CHECK(!shmoo1->Execute()); // error: callbackfunction supported only at breakpoint

  shmoo1->SetTestGroupEnable(true);
  CHECK(shmoo1->SetTestGroupName(0));            // clear testgroup
  CHECK(!shmoo1->Execute());                     // error: no testgroup defined
  CHECK(shmoo1->SetTestGroupName("Continuity")); // put back testgroup
  shmoo1->SetByCharTool(false);
  CHECK(!shmoo1->Execute()); // error: testgroup mode not supported

  shmoo1->SetTestGroupEnable(false);
  ev_RunTime.RegisterFlowNode(flownode);
  CHECK(!shmoo1->Execute()); // error: no callbackfunction nor active block
  ev_RunTime.RegisterTestBlock((UUT_Block *)1);
  shmoo1->SetAlgorithm("MY_ALGORITHM");
  CHECK(!shmoo1->Execute()); // error: invalid algorithm
  shmoo1->SetAlgorithm("MyAlgorithm");
  CHECK(!shmoo1->Execute()); // error: shmoo has more axes than algorithm
  UNO_Shmoo *shmoo = new(BASE_SHMINFO) UNO_Shmoo; CHECK(shmoo);
  CHECK(!shmoo->Validate(false)); // returns false for no axes
  shmoo->SetAxis(0, axis1);
  CHECK(!shmoo->Execute());  // error: anonymous shmoo
  ev_RunTime.RegisterFlowNode(0);
  ev_RunTime.UnRegisterTestBlock();

  // bypin mode errors

  evR_nest_level          = 1;
  evR_debugger_nest_level = 1;
  shmoo2->SetByCharTool(true);
  shmoo2->SetCharToolTest(true);

  BaseSymbol *axis = TR_FindSymbol("Axis8", EV_AXIS); CHECK(axis);
  CHECK(shmoo2->InsertAxis(1, static_cast<EVO_Axis *>(axis))); // insert axis
  shmoo2->SetByPin(true);
  shmoo2->Execute(); // By-pin mode requires only the 1st axis to have pins
  CHECK(shmoo2->DeleteAxis(0));
  shmoo2->Execute(); // Tracking parameters with by-pin mode is not supported
  axis = TR_FindSymbol("Axis6", EV_AXIS); CHECK(axis);
  CHECK(shmoo2->InsertAxis(0, static_cast<EVO_Axis *>(axis))); // insert axis
  shmoo2->Execute(); // By-pin mode requires valid pins

  shmoo2->SetByCharTool(false);
  shmoo2->SetCharToolTest(false);
  evR_nest_level          = 0;
  evR_debugger_nest_level = 0;

  // invalid shmoo formatter
  shmoo3->SetFormatter("MY_FORMATTER");
  EVO_FlowNode *node = static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol("ExecFunc", EV_UTEST));
  node->Execute();
}

//-----------------------------------------------------------------------------
TEST(Constructors)
{
  // save shmoo1 to a file
  unlink("copysrc.uno");
  ObjectProcess::StandAloneSaving("copysrc.uno", shmoo1, true);

  // make a copy and save to a file
  UNO_Shmoo *copy  = new(BASE_SHMINFO) UNO_Shmoo(*shmoo1); CHECK(copy);
  shmoo1->Destruct();
  copy->Rename("Shmoo1");
  unlink("copy.uno");
  ObjectProcess::StandAloneSaving("copy.uno", copy, true);

  // compare saved files
  CHECK(system("diff copysrc.uno copy.uno") == 0);
}

//-----------------------------------------------------------------------------
TEST(Clear)
{
  shmoo1 = static_cast<UNO_Shmoo *>(TR_FindSymbol("Shmoo1", EV_SHMOO)); CHECK(shmoo1);

  CHECK(!shmoo1->GetTestGroupName().empty());
  CHECK(shmoo1->SetTestGroupName(0));
  CHECK(shmoo1->GetTestGroupName().empty());

  CHECK(shmoo1->GetTitle());
  shmoo1->SetTitle(0);
  CHECK(!shmoo1->GetTitle());

  CHECK(shmoo1->GetAlgorithm());
  shmoo1->SetAlgorithm(0);
  CHECK(!shmoo1->GetAlgorithm());
  CHECK_EQUAL(ShmooAlgorithmName::Scan, shmoo1->GetAlgorithm(true)); // default

  CHECK(shmoo1->GetFormatter());
  shmoo1->SetFormatter(0);
  CHECK(!shmoo1->GetFormatter());
  CHECK_EQUAL("ASCII_STDOUT", shmoo1->GetFormatter(true)); // default
}

//-----------------------------------------------------------------------------
TEST(MoveAxis)
{
  BaseSymbol *axis1 = TR_FindSymbol("Axis1", EV_AXIS); CHECK(axis1);
  BaseSymbol *axis2 = TR_FindSymbol("Axis2", EV_AXIS); CHECK(axis2);
  BaseSymbol *axis3 = TR_FindSymbol("Axis3", EV_AXIS); CHECK(axis3);

  const bool Before = true;
  const bool After  = false;

  // two axes

  shmoo1->SetAxis(0, static_cast<EVO_Axis *>(axis1));
  shmoo1->SetAxis(1, static_cast<EVO_Axis *>(axis2));
  CHECK_EQUAL(2, shmoo1->GetNumAxes());
  CHECK_EQUAL(axis1, shmoo1->GetAxis(0));
  CHECK_EQUAL(axis2, shmoo1->GetAxis(1));

  unsigned id1 = shmoo1->GetAxisId(0);
  unsigned id2 = shmoo1->GetAxisId(1);

  shmoo1->MoveAxis(0, 1, After);
  CHECK_EQUAL(axis2, shmoo1->GetAxis(0));
  CHECK_EQUAL(axis1, shmoo1->GetAxis(1));
  shmoo1->MoveAxis(0, 1, Before); // nothing to do

  shmoo1->MoveAxis(1, 0, After);  // nothing to do
  shmoo1->MoveAxis(1, 0, Before);
  CHECK_EQUAL(axis1, shmoo1->GetAxis(0));
  CHECK_EQUAL(axis2, shmoo1->GetAxis(1));

  // three axes

  shmoo1->SetAxis(2, static_cast<EVO_Axis *>(axis3));
  CHECK_EQUAL(axis3, shmoo1->GetAxis(2));

  unsigned id3 = shmoo1->GetAxisId(2);

  shmoo1->MoveAxis(0, 1, After);
  CHECK_EQUAL(axis2, shmoo1->GetAxis(0));
  CHECK_EQUAL(axis1, shmoo1->GetAxis(1));
  CHECK_EQUAL(axis3, shmoo1->GetAxis(2));
  shmoo1->MoveAxis(0, 1, Before); // nothing to do

  shmoo1->MoveAxis(0, 2, After);
  CHECK_EQUAL(axis1, shmoo1->GetAxis(0));
  CHECK_EQUAL(axis3, shmoo1->GetAxis(1));
  CHECK_EQUAL(axis2, shmoo1->GetAxis(2));
  shmoo1->MoveAxis(0, 2, Before);
  CHECK_EQUAL(axis3, shmoo1->GetAxis(0));
  CHECK_EQUAL(axis1, shmoo1->GetAxis(1));
  CHECK_EQUAL(axis2, shmoo1->GetAxis(2));

  shmoo1->MoveAxis(1, 0, After); // nothing to do
  shmoo1->MoveAxis(1, 0, Before);
  CHECK_EQUAL(axis1, shmoo1->GetAxis(0));
  CHECK_EQUAL(axis3, shmoo1->GetAxis(1));
  CHECK_EQUAL(axis2, shmoo1->GetAxis(2));

  shmoo1->MoveAxis(1, 2, After);
  CHECK_EQUAL(axis1, shmoo1->GetAxis(0));
  CHECK_EQUAL(axis2, shmoo1->GetAxis(1));
  CHECK_EQUAL(axis3, shmoo1->GetAxis(2));
  shmoo1->MoveAxis(1, 2, Before); // nothing to do

  shmoo1->MoveAxis(2, 0, After);
  CHECK_EQUAL(axis1, shmoo1->GetAxis(0));
  CHECK_EQUAL(axis3, shmoo1->GetAxis(1));
  CHECK_EQUAL(axis2, shmoo1->GetAxis(2));
  shmoo1->MoveAxis(2, 0, Before);
  CHECK_EQUAL(axis2, shmoo1->GetAxis(0));
  CHECK_EQUAL(axis1, shmoo1->GetAxis(1));
  CHECK_EQUAL(axis3, shmoo1->GetAxis(2));

  shmoo1->MoveAxis(2, 1, After); // nothing to do
  shmoo1->MoveAxis(2, 1, Before);
  CHECK_EQUAL(axis2, shmoo1->GetAxis(0));
  CHECK_EQUAL(axis3, shmoo1->GetAxis(1));
  CHECK_EQUAL(axis1, shmoo1->GetAxis(2));

  // check ids follow axes
  CHECK_EQUAL(id2, shmoo1->GetAxisId(0));
  CHECK_EQUAL(id3, shmoo1->GetAxisId(1));
  CHECK_EQUAL(id1, shmoo1->GetAxisId(2));

  // check ids are unique
  std::set<unsigned> ids;
  ids.insert(id1);
  ids.insert(id2);
  ids.insert(id3);
  CHECK_EQUAL(3, ids.size());

  try { shmoo1->MoveAxis(-1, 1, Before); }
  catch (std::exception &ex) { CHECK_EQUAL("Invalid index to move", ex.what()); }

  try { shmoo1->MoveAxis(0, 3, Before); }
  catch (std::exception &ex) { CHECK_EQUAL("Invalid index to move", ex.what()); }
}

//-----------------------------------------------------------------------------
TEST(InsertAfter)
{
  EVO_Axis *axis1 = static_cast<EVO_Axis *>(TR_FindSymbol("Axis1", EV_AXIS)); CHECK(axis1);
  EVO_Axis *axis2 = static_cast<EVO_Axis *>(TR_FindSymbol("Axis2", EV_AXIS)); CHECK(axis2);
  EVO_Axis *axis3 = static_cast<EVO_Axis *>(TR_FindSymbol("Axis3", EV_AXIS)); CHECK(axis3);

  // delete all axes
  shmoo1->DeleteAxis(2);
  shmoo1->DeleteAxis(1);
  shmoo1->DeleteAxis(0);

  shmoo1->InsertAxis(0, axis1, false);
  CHECK_EQUAL(1, shmoo1->GetNumAxes());
  CHECK_EQUAL(axis1, shmoo1->GetAxis(0));

  shmoo1->InsertAxis(0, axis2, false);
  CHECK_EQUAL(2, shmoo1->GetNumAxes());
  CHECK_EQUAL(axis1, shmoo1->GetAxis(0));
  CHECK_EQUAL(axis2, shmoo1->GetAxis(1));

  shmoo1->InsertAxis(0, axis3, false);
  CHECK_EQUAL(3, shmoo1->GetNumAxes());
  CHECK_EQUAL(axis1, shmoo1->GetAxis(0));
  CHECK_EQUAL(axis3, shmoo1->GetAxis(1));
  CHECK_EQUAL(axis2, shmoo1->GetAxis(2));
}

//-----------------------------------------------------------------------------
TEST(AxisInternalStartStop)
{
  // test the case when the axis start or stop has the same parameter as sendto

  EVO_Axis *axis = static_cast<EVO_Axis *>(TR_FindSymbol("AxisStart", EV_AXIS)); CHECK(axis);

  axis->SaveState();
  axis->Setup(true);
  axis->Execute(0); CHECK_EQUAL(0.0, axis->GetValue(0, 1));
  axis->Execute(1); CHECK_EQUAL(1.0, axis->GetValue(0, 2));
  axis->Execute(2); CHECK_EQUAL(2.0, axis->GetValue(0, 3));
  axis->Execute(3); CHECK_EQUAL(3.0, axis->GetValue(0, 4));
  axis->RestoreState();

  axis->SaveState();
  axis->Setup(false);
  axis->Execute(1); CHECK_EQUAL(1.0, axis->GetValue(0, 2));
  axis->Execute(2); CHECK_EQUAL(2.0, axis->GetValue(0, 3));
  axis->RestoreState();

  axis = static_cast<EVO_Axis *>(TR_FindSymbol("AxisStop", EV_AXIS)); CHECK(axis);

  axis->SaveState();
  axis->Setup(true);
  axis->Execute(0); CHECK_EQUAL(0.0, axis->GetValue(0, 1));
  axis->Execute(1); CHECK_EQUAL(1.0, axis->GetValue(0, 2));
  axis->Execute(2); CHECK_EQUAL(2.0, axis->GetValue(0, 3));
  axis->Execute(3); CHECK_EQUAL(3.0, axis->GetValue(0, 4));
  axis->RestoreState();

  axis->SaveState();
  axis->Setup(false);
  axis->Execute(1); CHECK_EQUAL(1.0, axis->GetValue(0, 2));
  axis->Execute(2); CHECK_EQUAL(2.0, axis->GetValue(0, 3));
  axis->RestoreState();
}

//-----------------------------------------------------------------------------
TEST(Destructor)
{
  // to test SetAncChange

  CHECK_EQUAL(2, shmoo2->GetNumAxes());
  BaseSymbol *axis = shmoo2->GetAxis(0); CHECK(axis);
  axis->Destruct();
  CHECK_EQUAL(1, shmoo2->GetNumAxes());

  EVO_SharedFlowNode *testGrp = shmoo2->GetTestGroup(); CHECK(testGrp);
  testGrp->Destruct();
  CHECK(!shmoo2->GetTestGroup());

  shmoo2->Destruct();
  shmoo3->Destruct();
}

TEST(TestGroupShmoo)
{
    FILE *file = freopen("inlineshmoo.txt", "w", stderr); // redirect execution output to a file

    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("TestGroupFlow", EV_NEW_FLOW));
    CHECK_ABORT_FAIL(flow);
    flow->Execute();
    UNO_Shmoo* voh_shmoo = static_cast<UNO_Shmoo *>(TR_FindSymbol("voh_plot", EV_SHMOO)); 
    CHECK_ABORT_FAIL(voh_shmoo);
    voh_shmoo->DebugDumpData(file, 0);
    fclose(stderr);                    // close redirection

    // compare with the gold file. Ignore lines with "Time", since they change
    CHECK(system("diff -I 'Time' inlineshmoo.gold inlineshmoo.txt") == 0);
}

//-----------------------------------------------------------------------------
bool loadMyUnso()
{
  // load my .un.so
  const char *unso = "./libDCTestLib.un.so";
  bool dlstat = true;
  if (access(unso, F_OK) == 0) {
    if (!dlopen(unso, RTLD_LAZY)) {
      cout << "FAILED: dlopen(" << unso << ", RTLD_LAZY): " << dlerror() << endl;
      dlstat = false;
    }
  }
  else {
    cout << "FAILED: access(" << unso << ", F_OK)" << endl;
    dlstat = false;
  }

  // load my .un.so
  const char *unso2 = "./libShmooTestAppLib.un.so";
  dlstat = true;
  if (access(unso2, F_OK) == 0) {
    if (!dlopen(unso2, RTLD_LAZY)) {
      cout << "FAILED: dlopen(" << unso2 << ", RTLD_LAZY): " << dlerror() << endl;
      dlstat = false;
    }
  }
  else {
    cout << "FAILED: access(" << unso2 << ", F_OK)" << endl;
    dlstat = false;
  }

  if (dlstat)
    return UTL_MidData::InstallTableIntoSharedMemory();

  return dlstat;
}
  
//-----------------------------------------------------------------------------
bool init()
{
  Expr::SetProcessType(EXPR_PROC_EXEC); // for ExprVariance which does assignment

  UTL::ShmooFormatter::SetOutputPath("./log"); // set output path
  system("/bin/rm -rf log");                // remove previous directory

  shmoo1 = static_cast<UNO_Shmoo *>(TR_FindSymbol("Shmoo1", EV_SHMOO));
  if (!shmoo1)
    std::cout << "Cannot find 'Shmoo1'" << std::endl;

  shmoo2 = static_cast<UNO_Shmoo *>(TR_FindSymbol("Shmoo2", EV_SHMOO));
  if (!shmoo1)
    std::cout << "Cannot find 'Shmoo2'" << std::endl;

  flownode = static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol("Continuity", EV_UTEST));
  if (!flownode)
    std::cout << "Cannot find 'Continuity'" << std::endl;

  return (shmoo1 && shmoo2 && flownode);
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("tc.uno", loadMyUnso, init);
