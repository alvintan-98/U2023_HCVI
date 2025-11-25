/*************************************************************************\
* (c) Copyright 2023-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/

#include "viFpviEUT.h"
#include "unit_test/UnitTestDebug.h"
#include <unordered_map>

using namespace LTXC;
using namespace LTXC::UT_DEBUG;

namespace {
  /* verbose levels:
     0 - test names
     1 - fail + all of above
     2 - subtest names + all of above
     3 - subtest3 names + cout objects + all of above
     4 - all calls + P/F + all of above
     5 - expected vs actual + all of above
  */

  // false = skip test      true = run test
  bool DEF_TEST_OPTION(true);
  bool IsTestEotState(DEF_TEST_OPTION);
  bool IsTestStaticGanging(DEF_TEST_OPTION);
  bool IsTestInitialize(DEF_TEST_OPTION);
  bool IsTestTransient(DEF_TEST_OPTION);

  const PinML pins("allPins");
  UTL_DRIVER_MANAGER *drvMgr(UTL_DRIVER_MANAGER::GetDriverManager());

  // Warning: do not move to .h (because of static variables) unless it's rewritten to use a singleton
  bool isAllPinsFPVI(PinML const &pins) {
    typedef std::unordered_map<int, bool> AllFPVIsByPgid;// [pgid]=bool true=AllPins are FPVI
    static AllFPVIsByPgid allFPVIsByPgids;
    static Resource allFpviRscs("FPVI");

    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    int const pgid(ipins.GetPgid());
    AllFPVIsByPgid::iterator itr(allFPVIsByPgids.find(pgid));
    if (itr == allFPVIsByPgids.end()) { // not found: insert
      auto result(allFPVIsByPgids.emplace(pgid, allFpviRscs.fullyContains(ipins.GetFilteredTesterBusResource())));
      itr = result.first;
    }
    return (*itr).second;
  }
}

TEST(EotState)
{
  PrintTestName(IsTestEotState);
  if (isAllPinsFPVI(pins)) {
    subTestHeader("Process event UTL_DRIVER_EVENT_RESET_TEST test");
    VERBOSE(drvMgr->ProcessEvent(UTL_DRIVER_EVENT_RESET_TEST));
  }
}

////////////////////////////////////////////////////////////////////////////////
TEST(TestStaticGanging)
{
  PrintTestName(IsTestStaticGanging);

  CHECK(pins.Valid());

  int gangMultiplier = intVar("GangMultiplier", 1);
  int stackMultiplier = intVar("StackMultiplier", 1);

  VERBOSE_CHECK_EQUAL(pins, VI_CONFIG_PULSED, VI.GetConfigMode(pins));
  VERBOSE_CHECK_CLOSE(pins, FPVI_VOLTAGE_MAX * stackMultiplier, VI.GetConfigV(pins), 0.0);
  VERBOSE_CHECK_CLOSE(pins, FPVI_CURRENT_MAX * gangMultiplier, VI.GetConfigI(pins), 0.0);

  // Negative test: test one of them only
  const StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
  if (ActiveAdapterName == "AdapterBoardGang2") {
    NEGATIVE(VI.SetConfigIndependent(pins));
    NEGATIVE(VI.SetConfig(PinML("pin1"), FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX));
  }
}

TEST(TestInitialize)
{
  const PinML pins("pin1");

  // disable this test for FPVIx
  // FPVIx initialize all configuration max V/I value even static ganging, buggy?
  // FPVI detects static gang/stack pins and skip reset their max V/I.
  PrintTestName(IsTestInitialize && isAllPinsFPVI(pins));

  FloatM1D configVM1D(VI.GetConfigV(pins));
  FloatM1D configIM1D(VI.GetConfigI(pins));

  VERBOSE(VI.Initialize(pins));
  VERBOSE_CHECK_CLOSE(pins, configVM1D, VI.GetConfigV(pins), 0.0); // unchanged for static stack
  VERBOSE_CHECK_CLOSE(pins, configIM1D, VI.GetConfigI(pins), 0.0); // unchanged for static gang
}

TEST(TestTransient)
{
  PrintTestName(IsTestTransient);

  const PinML pins("allPins");
  CHECK(pins.Valid());

  int const gangMultiplier = intVar("GangMultiplier", 1);
  int const stackMultiplier = intVar("StackMultiplier", 1);
  float const transientLimV(40.0 * stackMultiplier);
  float const transientLimI(1.1  * gangMultiplier);

  // check default limits
  VERBOSE_CHECK_CLOSE(pins, FPVI_VOLTAGE_MAX, VI.GetTransientHighLimit(pins), 0.0);
  VERBOSE_CHECK_CLOSE(pins, FPVI_VOLTAGE_MIN, VI.GetTransientLowLimit(pins), 0.0);

  // force ganged current and check limits
  VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, transientLimI, -transientLimI));
  VERBOSE_CHECK_CLOSE(pins, transientLimI, VI.GetTransientHighLimit(pins), 0.0);
  VERBOSE_CHECK_CLOSE(pins, -transientLimI, VI.GetTransientLowLimit(pins), 0.0);

  // force stacked voltage and check limits
  VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, transientLimV, -transientLimV));
  VERBOSE_CHECK_CLOSE(pins, transientLimV, VI.GetTransientHighLimit(pins), 0.0);
  VERBOSE_CHECK_CLOSE(pins, -transientLimV, VI.GetTransientLowLimit(pins), 0.0);

  // Restore to default
  VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
  VERBOSE(VI.DisableTransientDetect(pins));
}
