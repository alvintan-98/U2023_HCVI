/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit tests all the functionality of the PSM1 tailor driver.
// HUT requires a tester with at least 1 PHX_PSM1 board and 1 system DMM.

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx> //for EV_CURTP
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"

namespace {
  // return true is on simulator
  bool isSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
  }

  int isDebug() {
    static int debug = !!::getenv("PSM1_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1ML(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " PinML " << padding << std::endl;
    }
  }
}

TEST(InitializeAdapterBoard)
{
  bool DBDone = false;
  StringS DB = "my_lb_PSM1";
  LTXC::Core::Resource psm1Rsrc("PSM1");
  LTXC::Core::Resource psm5Rsrc("PSM5");
  LTXC::Core::Resource psm7Rsrc("PSM7");
  LTXC::Core::Resource psm8Rsrc("PSM8");
 
  if (psm1Rsrc.empty()) {

    if (psm5Rsrc.empty()) { // PSM7 or PSM8

      if (psm7Rsrc.empty()) { // PSM8
        std::cout << "psm1Rsrc is empty" <<std::endl;
        std::cout << "psm5Rsrc is empty" <<std::endl;
        std::cout << "psm7Rsrc is empty" <<std::endl;
        DB = "my_lb_PSM8";
      }
      else { // PSM7
        std::cout << "psm1Rsrc is empty" <<std::endl;
        std::cout << "psm5Rsrc is empty" <<std::endl;
        std::cout << "psm8Rsrc is empty" <<std::endl;
        DB = "my_lb_PSM7";
      }
    }
    else { // PSM5
      std::cout << "psm1Rsrc is empty" <<std::endl;
      std::cout << "psm7Rsrc is empty" <<std::endl;
      std::cout << "psm8Rsrc is empty" <<std::endl;
      DB = "my_lb_PSM5";
    }
  } 
  // PSM1

  Adapterboard AB(DB);
  if (AB.Valid()) {
    BaseSymbol *symb = TR_FindSymbol((const char *)DB);
    if (symb != NULL) {
      EV_CURTP -> SetActiveLoadboard(symb);
      std::cout << "Setting Adapterboard to " << DB << std::endl;
      DBDone = true;
    }
  }
  
  CHECK(DBDone == true);
  
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded
TEST(Defaults)
{
  DumpDebug0("Defaults");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  // test using pinlist
  PinML pins("pgAll");
  CHECK(pins.Valid());

  // loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
  UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
  for (int cnt = 0; cnt < 3; ++cnt) {
    // Calbus
    CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pins));

    // test again after sot
    dvrMgr->ProcessEvent((!cnt) ? UTL_DRIVER_EVENT_PROGRAM_START : UTL_DRIVER_EVENT_END_OF_TEST);
  }
}

#if 0 // N/A
// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  DumpDebug0("NoOp");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pgAll");
}

// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
// CHECK_EQUAL() may be used as constraints are never rounded
TEST(Constraints)
{
  DumpDebug0("Constraints");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  // test using pinlist
  PinML pins("pgAll");
}
#endif

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate tailorPsm1EUT.err gold file
//   tailorPsm1EUT.ut
/*
TEST(NegativeTests)
{
  DumpDebug0("NegativeTests");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pgAll"), pinDmm("pinDmm");

  // Calbus
  DumpDebug1ML("Calbus");
  SYS.Connect(pins, SYS_PATH_DUT       , SYS_TAILOR_MODE_LOCAL       , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_RIPPLE    , SYS_TAILOR_MODE_LOCAL       , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_LOCAL     , SYS_TAILOR_MODE_LOCAL       , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE             , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE_SHORTED     , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF           , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF_SHORTED   , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF_AC        , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF_AC_SHORTED, pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_PSEUDO_DIFF    , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL           , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE          , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE_HIZ      , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_VM              , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_SE              , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_DIFF            , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_DIGITAL_MODE_SE_SHORTED , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V      , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_I      , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_R2W    , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_R4W    , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_MODE_ABUS               , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_DIGITAL_MODE_LOCAL      , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  SYS.Connect(pinDmm, SYS_PATH_INSTRUMENT, SYS_TAILOR_MODE_LOCAL     , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
}
*/

TEST(CalBus)
{
  DumpDebug0("CalBus");
  // run both on simulator and tester

  PinML pins("pgAll"), pinDmm("pinDmm");

  DumpDebug1ML("Connect");
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_TAILOR_MODE_LOCAL , pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pins));

  DumpDebug1ML("Disconnect");
  SYS.Disconnect(pins, pinDmm);
  CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pins));

  DumpDebug1ML("Connect");
  SYS.Connect(pins, SYS_PATH_INSTRUMENT, SYS_TAILOR_MODE_REMOTE, pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pins));

  DumpDebug1ML("DisconnectAll");
  SYS.DisconnectAll();
  CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pins));
}
