/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "../viHcviUT.h"
#include "vi/support/hcvi/idriver/hcviChannelSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG0::CPIN;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;
using namespace LTXC::UT_DEBUG;
using namespace HCVI_VI_UT;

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
  bool IsGangingConfiguration(DEF_TEST_OPTION);

  // Pins
  PinML const pinA("allViA");
  PinML const pinB("allViB");
  PinML const pinAB("allViAB");

  ResourceManager& rsrcMgr(ResourceManager::Reference());
  bool checkRegisterWithSlaves(const PinML& pinML, const int gangFactor, const char* regName, uint32_t regNo, const std::vector<RegisterFieldTest>& fieldExpectedVector)
  {
    bool           pass(true);
    const uint32_t numPins(pinML.GetNumPins());
    if (numPins < 1) {
      return pass;
    }
    const uint32_t maxRecords(verboseCount());
    const uint32_t verboseLvl(verboseLevel());
    uint32_t       displayRecords(0);

    // tuple <pin name, siteNo, rsrcName, actual value>
    std::vector<std::tuple<std::string, SITE, std::string, uint32_t>> rsrcNameAndRegValues;
    size_t   pinColumnWidth(10);
    size_t   resourceColumnWidth(10);
    size_t   registerColumnWidth(std::max((size_t)10, (size_t)strlen(regName)));
    uint32_t expectedRegValue(0);
    uint32_t testFieldMask   (0);

    Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
    utl_IPinML pins = UTL_GetInternalPinML(pinML);

    // combine the expected values of every fields and the total mask of the test fields.
    for (const auto& field : fieldExpectedVector) {
      expectedRegValue |= (field.expectedValue << field.offset);
      testFieldMask |= field.mask;
    }

    // for each resource item, get the name and register value, and then test the value against the expected one.
    // the results are collected and the appropriate column width for resource name is determined.
    const Sites savedSites(ActiveSites);
    for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
      SITE siteNo = siteIter.GetValue();

      for (uint32_t pinNo = 0; (pinNo < numPins); pinNo++) {
        const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);
        if (!pinSrec.Valid()) {
          continue;
        }

        const Core::ResourceItem& masterItem(pinSrec.GetTesterBusResourceItem());
        reg.setResource(masterItem);
        uint32_t actualRegValue = reg.read(regNo);
        rsrcNameAndRegValues.push_back(std::make_tuple(std::string(pinSrec.GetPinName()), siteNo, std::string(pinSrec.GetResourceName()), actualRegValue));
        pinColumnWidth = std::max(pinColumnWidth, std::get<0>(rsrcNameAndRegValues.back()).length());
        resourceColumnWidth = std::max(resourceColumnWidth, std::get<2>(rsrcNameAndRegValues.back()).length());
        pass &= (expectedRegValue == (actualRegValue & testFieldMask));
        for (auto gangIdx(1); gangIdx < gangFactor; ++gangIdx) { // check slave resources
          const Core::ResourceItem& rItem(getChannelOffsetRsrcItem(masterItem, gangIdx));
          const std::string rsrcName("Slot" + std::to_string(rItem.getSlotId()) + ".VI_" + std::to_string(pinSrec.GetBoardChannel() + gangIdx) + "_" + getPortStr(rItem));
          reg.setResource(rItem);
          actualRegValue = reg.read(regNo);
          rsrcNameAndRegValues.push_back(std::make_tuple(std::string(pinSrec.GetPinName() + "_slave"), siteNo, rsrcName, actualRegValue));
          pinColumnWidth = std::max(pinColumnWidth, std::get<0>(rsrcNameAndRegValues.back()).length());
          resourceColumnWidth = std::max(resourceColumnWidth, std::get<2>(rsrcNameAndRegValues.back()).length());
          pass &= (expectedRegValue == (actualRegValue & testFieldMask));
        }
      }
    }

    // only print the results when either any of them didn't pass the test or the verbose level is greater than 4
    if (pass && verboseLevel() < 5)
      return pass;

    // print the test result of each tested field for each resource item
    const char* passFail[] = { "*F*", " P " };
    dprintf("Check register:\n");
    dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", registerColumnWidth, "register", "mask", "shift", "actual", "expected", "P/F");
    dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", registerColumnWidth, "--------", "----", "-----", "------", "--------", "---");

    for (auto rsrcNameAndRegValue : rsrcNameAndRegValues) {
      std::string const& pinName         (std::get<0>(rsrcNameAndRegValue));
      uint32_t    const& siteNo          (std::get<1>(rsrcNameAndRegValue));
      std::string const& rsrcName        (std::get<2>(rsrcNameAndRegValue));
      uint32_t    const& regValue        (std::get<3>(rsrcNameAndRegValue));
      for (const auto& field : fieldExpectedVector) {
        uint32_t const actualValue  ((regValue & field.mask) >> field.offset);
        bool     const result       (field.expectedValue == actualValue     );
        dprintf("    %-*s%5d %-*s %-*s  0x%08x %6d 0x%08x 0x%08x %5s\n",
          pinColumnWidth     , pinName.c_str(),
          siteNo,
          resourceColumnWidth, rsrcName.c_str(),
          registerColumnWidth, regName,
          field.mask,
          field.offset, actualValue, field.expectedValue, passFail[result]);
          ++displayRecords;
        if (displayRecords >= maxRecords) {
          break;
        }
      }
      if (displayRecords >= maxRecords) {
        break;
      }
    }
    dprintf("\n");

    return pass;
  }
}

TEST(GangingConfiguration)
{
  PrintTestName(IsGangingConfiguration);
  constexpr double lowCurrentChannelLimit(5.0);
  constexpr double highCurrentChannelLimit(30.0);

  const PinML testPins(pinA);
  const int gangMultiplier(intVar("GangMultiplier", 1));
  const bool isHighCurrent(boolVar("IsHighCurrent", false));
  const double expConfigIMax((isHighCurrent ? highCurrentChannelLimit : lowCurrentChannelLimit) * gangMultiplier);
  const double expConfigIMin((isHighCurrent ? -highCurrentChannelLimit : -lowCurrentChannelLimit) * gangMultiplier);
  const double expChannelLimitI(HCVI_CURRENT_MAX);
  FloatM1D configMaxI, configMinI, channelLimitI;
  VERBOSE(VI.GetConfigI(testPins, configMaxI, configMinI, channelLimitI));
  VERBOSE_CHECK_CLOSE(testPins, expConfigIMax, configMaxI, 0.0);
  VERBOSE_CHECK_CLOSE(testPins, expConfigIMin, configMinI, 0.0);
  VERBOSE_CHECK_CLOSE(testPins, expChannelLimitI, channelLimitI, 0.0);
  VERBOSE_CHECK_CLOSE(testPins, expConfigIMax, VI.GetConfigI(testPins), 0.0);

  FloatM1D configMaxV, configMinV, channelLimitV;
  VERBOSE(VI.GetConfigV(testPins, configMaxV, configMinV, channelLimitV));
  VERBOSE_CHECK_CLOSE(testPins, HCVI_VOLTAGE_MAX, configMaxV, 0.0);
  VERBOSE_CHECK_CLOSE(testPins, HCVI_VOLTAGE_MIN, configMinV, 0.0);
  VERBOSE_CHECK_CLOSE(testPins, HCVI_VOLTAGE_MAX, channelLimitV, 0.0);
  VERBOSE_CHECK_CLOSE(testPins, HCVI_VOLTAGE_MAX, VI.GetConfigV(testPins), 0.0);

  FloatS1D maxConstraints, minConstraints;
  VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_VFORCE, maxConstraints, minConstraints));
  VERBOSE_CHECK_CLOSE(testPins, HCVI_VOLTAGE_MAX, maxConstraints, 0.0);
  VERBOSE_CHECK_CLOSE(testPins, HCVI_VOLTAGE_MIN, minConstraints, 0.0);

  VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_IFORCE, maxConstraints, minConstraints));
  VERBOSE_CHECK_CLOSE(testPins, HCVI_CURRENT_MAX * gangMultiplier, maxConstraints, 0.0);
  VERBOSE_CHECK_CLOSE(testPins, HCVI_CURRENT_MIN * gangMultiplier, minConstraints, 0.0);

  VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_VCLAMP_MAX, maxConstraints, minConstraints));
  VERBOSE_CHECK_CLOSE(testPins, HCVI_VOLTAGE_MAX, maxConstraints, 0.0);

  VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_VCLAMP_MIN, maxConstraints, minConstraints));
  VERBOSE_CHECK_CLOSE(testPins, HCVI_VOLTAGE_MIN, minConstraints, 0.0);

  VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_ICLAMP_MAX, maxConstraints, minConstraints));
  VERBOSE_CHECK_CLOSE(testPins, expConfigIMax, maxConstraints, 0.0);

  VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_ICLAMP_MIN, maxConstraints, minConstraints));
  VERBOSE_CHECK_CLOSE(testPins, expConfigIMin, minConstraints, 0.0);

  VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_VMEASURE, maxConstraints, minConstraints));
  VERBOSE_CHECK_CLOSE(testPins, HCVI_VOLTAGE_MAX, maxConstraints, 0.0);
  VERBOSE_CHECK_CLOSE(testPins, HCVI_VOLTAGE_MIN, minConstraints, 0.0);

  VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_IMEASURE, maxConstraints, minConstraints));
  VERBOSE_CHECK_CLOSE(testPins, HCVI_CURRENT_MAX * gangMultiplier, maxConstraints, 0.0);
  VERBOSE_CHECK_CLOSE(testPins, HCVI_CURRENT_MIN * gangMultiplier, minConstraints, 0.0);

  VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE));
  VERBOSE_CHECK(checkRegisterWithSlaves(testPins, gangMultiplier, CH_CSR2_REG_NAME, CH_CSR2, {
    { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     0 },
    { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  0 }
  }));
  VERBOSE_CHECK(checkRegisterWithSlaves(testPins, gangMultiplier, RLY_REG_NAME, RLY, {
    { RLY_GC,    RLY_GC_OFFSET,    0 },
    { RLY_RHS1,  RLY_RHS1_OFFSET,  1 },
    { RLY_RLS1,  RLY_RLS1_OFFSET,  1 },
    { RLY_FH1,   RLY_FH1_OFFSET,   1 },
    { RLY_FL1,   RLY_FL1_OFFSET,   1 }
  }));

  VERBOSE(VI.Disconnect(testPins));
  VERBOSE_CHECK(checkRegisterWithSlaves(testPins, gangMultiplier, CH_CSR2_REG_NAME, CH_CSR2, {
    { CH_CSR2_LLS,     CH_CSR2_LLS_OFFSET,     1 },
    { CH_CSR2_HS_RLY,  CH_CSR2_HS_RLY_OFFSET,  1 }
  }));
  VERBOSE_CHECK(checkRegisterWithSlaves(testPins, gangMultiplier, RLY_REG_NAME, RLY, {
    { RLY_GC,    RLY_GC_OFFSET,    1 },
    { RLY_RHS1,  RLY_RHS1_OFFSET,  0 },
    { RLY_RLS1,  RLY_RLS1_OFFSET,  0 },
    { RLY_FH1,   RLY_FH1_OFFSET,   0 },
    { RLY_FL1,   RLY_FL1_OFFSET,   0 }
  }));
}