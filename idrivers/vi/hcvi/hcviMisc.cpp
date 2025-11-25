/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "hcviCommonSupport.h"
#include "hcviProperties.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "vi/support/hcvi/config/hcviCalData.h"
#include "vi/support/hcvi/config/hcviConfigSupport.h"
#include "vi/support/hcvi/idriver/hcviChannelSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include "testerbus/resource/SlotRsrcIter.h"

using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

namespace {
  // enery costs, (B for balanced, P for positive, N for negative)
  //   1. ENERGY_BALANCED
  //      B to P
  //      B to N
  //      P to B
  //      N to B
  //   2. ENERGY_POS_NEG
  //      P to N
  //      N to P
  constexpr double ENERGY_BALANCED(0.128);   // in [J]oules
  constexpr double ENERGY_POS_NEG(0.328);    // in [J]oules
  constexpr double ENERGY_COOLING_RATE(3.0); // in [W]atts or [J]oules/[s]econd
  constexpr double ENERGY_LIMITATION(5.0);   // in J, A maximum amount of energy allowed to be in the Zener(s) at any given time.
  constexpr double RAILSV_BAL_SEPARATION_MIN(20.0);

  constexpr unsigned DIG_CSR_EN_MV(2);
  constexpr unsigned DIG_CSR_EN_MI(1);

  constexpr unsigned CH_CSR1_WDOG_ERR_CLR(1);
  constexpr unsigned CH_CSR2_PULSE_MODE_CONTINUOUS(0);

  constexpr double HCVI_RAILSV_NEG_CONTINUOUS_MAX(-9.0);
  constexpr double HCVI_RAILSV_POS_CONTINUOUS_MIN( 9.0);
}

HCVI_PR_DUTY_CYCLE_CREDIT::HCVI_PR_DUTY_CYCLE_CREDIT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, double minVal, double maxVal, double initVal):
  HCVI_PR_FLOAT_PM1D(propertyId, description, numRsrcPerBucket, minVal, maxVal, initVal)
{
  // Intentionally left blank
}

void HCVI_PR_DUTY_CYCLE_CREDIT::Read(utl_IPinML const &pins, FloatM1D &value)
{
  if (!checkNoSlave(pins, "Unable to read duty cycle credit by a non-master pin, pins contains non-master pin."))
    return;

  constexpr unsigned maxGateOnCounter(200); // 200 counts means 0% credit, 0 counts means 100% credit
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRWFloatM1DIter vItr(value, pinItr);
  for (; !pinItr.End(); ++pinItr) {
    const Core::ResourceItem &masterItem(pinItr->GetTesterBusResourceItem());
    Core::Resource rsrc(masterItem);
    if (ChannelGangMgr::getReference().isGanged(masterItem)) {
      ChannelGangMgr::getReference().expandRsrc(rsrc, masterItem);
    }

    double result(1.0);
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
      reg.setResource(rItr->getFirstResourceItem());
      if (reg.read(CH_CSR1) & CH_CSR1_WDOG_ERR) { // Gate error
        result = 0.0;
      }
      else {
        double gateOnCounter(static_cast<double>(static_cast<int>(reg.read(CH_MISC) & CH_MISC_DATA)));
        result = std::min(result, 1.0 - (gateOnCounter / maxGateOnCounter));
      }
    }
    *vItr = result;
  }
}


HCVI_PR_RAILSV_SETUP::HCVI_PR_RAILSV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  voltageShift(9.0),
  prMgr(nullptr),
  prVrailMin(nullptr),
  prVrailMax(nullptr),
  prRailsMode(nullptr),
  prForceType(nullptr),
  prForceIRange(nullptr),
  prGateState(nullptr),
  prMeasureType(nullptr),
  prRailsVBal(nullptr),
  prRailsVPos(nullptr),
  prRailsVNeg(nullptr),
  prRailsVHighCurrent(nullptr),
  prRailsAutoEnabled(nullptr),
  prConfigMode(nullptr),
  prForceV(nullptr),
  prForceI(nullptr),
  prClampIMin(nullptr),
  prClampIMax(nullptr)
{
  Core::Resource rsrc("HCVI");
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    EnergyStateList &energyStates(lastEnergyStates[sItr.getSlotId()]);
    energyStates.emplace_back(EnergyState()); // 4 channels
    energyStates.emplace_back(EnergyState());
    energyStates.emplace_back(EnergyState());
    energyStates.emplace_back(EnergyState());
  }
}

void HCVI_PR_RAILSV_SETUP::setProperties(UTL_PROPERTY_MANAGER const *lprMgr, HCVI_PR_FLOAT_MUX_PM1D *lprVrailMin, HCVI_PR_FLOAT_MUX_PM1D *lprVrailMax, HCVI_PR_RAILS_MODE *lprRailsMode, HCVI_PR_FORCE_TYPE *lprForceType, HCVI_PR_FLOAT_MUX_PM1D *lprForceIRange, HCVI_PR_GATE_STATE *lprGateState, UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> *lprMeasureType, HCVI_PR_FLOAT_MUX_PM1D const *lprRailsVBal, HCVI_PR_FLOAT_MUX_PM1D const *lprRailsVPos, HCVI_PR_FLOAT_MUX_PM1D const *lprRailsVNeg, HCVI_PR_FLOAT_MUX_PM1D const *lprRailsVHighCurrent, UTL_PROPERTY_BOOL_MUX_PM1D *lprRailsAutoEnabled, HCVI_PR_CONFIG_MODE *lprConfigMode, HCVI_PR_FLOAT_MUX_PM1D *lprForceV, HCVI_PR_FLOAT_MUX_PM1D *lprForceI, HCVI_PR_FLOAT_MUX_PM1D *lprClampIMin, HCVI_PR_FLOAT_MUX_PM1D *lprClampIMax, HCVI_PR_TIMEOUT *lprTimeout)
{
  prMgr = lprMgr;
  prVrailMin = lprVrailMin;
  prVrailMax = lprVrailMax;
  prRailsMode = lprRailsMode;
  prForceType = lprForceType;
  prForceIRange = lprForceIRange;
  prGateState = lprGateState;
  prMeasureType = lprMeasureType;
  prRailsVBal = lprRailsVBal;
  prRailsVPos = lprRailsVPos;
  prRailsVNeg = lprRailsVNeg;
  prRailsVHighCurrent = lprRailsVHighCurrent;
  prRailsAutoEnabled = lprRailsAutoEnabled;
  prConfigMode = lprConfigMode;
  prForceV = lprForceV;
  prForceI = lprForceI;
  prClampIMin = lprClampIMin;
  prClampIMax = lprClampIMax;
  prTimeout = lprTimeout;
}

HCVI_PR_RAILSV_SETUP::GateOnOffHandler::GateOnOffHandler(HCVI_PR_RAILSV_SETUP& prRailsVSetup, Core::Register& reg, const Core::Resource& masterRsrc, const Core::Resource& expandedRsrc, VI_GATE_STATE gateState, VI_MEASURE_TYPE measType) :
  prRailsVSetup(prRailsVSetup), 
  rsrc(expandedRsrc), 
  reg(reg),
  isDoGateOff(gateState == VI_GATE_ON),
  isDoSetMeasureType(measType != VI_MEASURE_V)
{
  // perform gate-off and set FV=0V to ensure pass CH_CSR2:OM checking
  if (isDoGateOff || isDoSetMeasureType) {
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      reg.setResource(rsrcItr.getResourceItem());

      if (isDoGateOff) {
        // when gateoff is set, fw writes the value of CH_GDAC to fdac. The default value of CH_GDAC is 0x8000, which is the zero value.
        reg.write(GATE_ON, GATE_ON_GATE_ON_WE); // gateoff and force zero
      }

      if (isDoSetMeasureType) {
        reg.write(DIG_CSR, DIG_CSR_EN_WE | (DIG_CSR_EN & (DIG_CSR_EN_MV << DIG_CSR_EN_OFFSET))); //10: capture just voltage
      }
    }
  }
}

bool HCVI_PR_RAILSV_SETUP::GateOnOffHandler::isSettleDown()
{
  // HCVI: Use VI_ADC_DATA to check F0V settle
  bool const debugPrint(false);
  bool const isSim(Core::TesterBus::TesterItf::isSimMode());
  if (isSim) return true;

  constexpr int timeout_us = 5e6; // 5s
  constexpr int wait_us = 10;     // 10us per loop
  constexpr int target = 0x0000;
  constexpr int tolerance = 0x1000; 

  int elapsed = 0;
  for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
    reg.setResource(rsrcItr.getResourceItem());
    while (elapsed < timeout_us) {
      int adc = reg.read(VI_ADC_DATA);
      if (debugPrint) printf("[isSettleDown] elapsed=%d us, adc=0x%x\n", elapsed, adc);
      if (abs(adc - target) <= tolerance) {
        if (debugPrint) printf("[isSettleDown] Channel settled: adc=0x%x, target=0x%x\n", adc, target);
        break; // settle OK
      }
      Cosmos::MicroSecDelay::wait(wait_us); // wait 10us
      elapsed += wait_us;
    }
    if (elapsed >= timeout_us) {
      if (debugPrint) printf("[isSettleDown] TIMEOUT: elapsed=%d us, last adc=0x%x\n", elapsed, reg.read(VI_ADC_DATA));
      return false; // timeout
    }
  }
  if (debugPrint) printf("[isSettleDown] All channels settled within timeout.\n");
  return true;
}

HCVI_PR_RAILSV_SETUP::GateOnOffHandler::~GateOnOffHandler()
{
  if (isDoGateOff || isDoSetMeasureType) {
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      reg.setResource(rsrcItr.getResourceItem());

      if (isDoGateOff) {
        // restore gate state to ON
        reg.write(GATE_ON, GATE_ON_GATE_ON_WE | (GATE_ON_GATE_ON & (GATE_ON_GATE_ON << GATE_ON_GATE_ON_OFFSET)));
      }

      if (isDoSetMeasureType) {
        // restore measurement type to MI
        reg.write(DIG_CSR, DIG_CSR_EN_WE | (DIG_CSR_EN & (DIG_CSR_EN_MI << DIG_CSR_EN_OFFSET))); //01: capture current 
      }
    }
  }
}

void HCVI_PR_RAILSV_SETUP::init(Core::HWContext &hwc, std::vector<int> &updateInstances)
{
  // This method is to reset the registers and caches relevant to connect activities.
  // list of registers
  // RAIL_MISC, RDAC_DATA

  const double maxRail(prVrailMax->GetInitValue());
  const double minRail(prVrailMin->GetInitValue());
  const VI_RAILS_MODE railsMode(prRailsMode->GetInitValue());
  const bool autoRails(prRailsAutoEnabled->GetInitValue());

  UsedChannelRecord usedChannelRecord;
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      const Core::ResourceItem& rsrcItem(rItr.getFirstResourceItem());
      const int instance(getInstanceFromRsrcItem(rsrcItem));
      if (!usedChannelRecord.insert(instance)) continue;

      programPowerRails(rsrcItem, instance, minRail, maxRail, railsMode);
      prRailsAutoEnabled->SetCache(instance, autoRails);
    }
  }
}

bool HCVI_PR_RAILSV_SETUP::Validate(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_RAILS_SETUP_STRUCT& val(static_cast<const UTL_VI_RAILS_SETUP_STRUCT&>(value));
  bool ret = true;

  auto checkAwgIdleForRailsV = [&pins, &val, this]() -> bool {
    Core::Resource const &rsrcs = pins.GetFilteredTesterBusResource();
    Core::Resource busyRsrcs = detectAllAwgBusyRsrcs(rsrcs);
    Core::Resource concernedRsrc(rsrcs);
    concernedRsrc &= busyRsrcs;

    if (concernedRsrc.empty()) {
      return true;
    }

    const bool hasUserRailMode(val.RailMode != VIRailsModeM1D(UTL_VOID));
    utl_IPinMLIter pinIter;
    utl_IREnumM1DIter modeIter(val.RailMode, pinIter);
    utl_IRFloatM1DIter railMaxIter(val.RailMax, pinIter);
    utl_IRFloatM1DIter railMinIter(val.RailMin, pinIter);
    unsigned numRailModeError(0);
    unsigned numRailValError(0);
    StringS railModePinStr;
    StringS railValPinStr;
    std::ostringstream ssRailMode;
    std::ostringstream ssRailMax;
    std::ostringstream ssRailMin;
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
      const Core::ResourceItem& rsrcItem(pinIter->GetTesterBusResourceItem());
      if (concernedRsrc.isExclusive(rsrcItem)) continue; //skip irrelevant pin

      // illegal conditions - report user pin index
      const int instance(pinIter->GetInstance());
      if (hasUserRailMode) { // for VI.SetRailsV(Pins, Vmax, Vmin, RailsMode), Vmax and Vmin are ignored
        const VI_RAILS_MODE railMode(static_cast<VI_RAILS_MODE>(*modeIter));
        if (!prRailsMode->IsRedundant(instance, railMode)) {
          if (numRailModeError) { // separate existing message
            railModePinStr += ", ";
            ssRailMode << ", ";
          }
          railModePinStr += rsrcItem.getName().c_str();
          switch (railMode) {
              case VI_RAILS_POSITIVE: ssRailMode << "VI_RAILS_POSITIVE"; break;
              case VI_RAILS_NEGATIVE: ssRailMode << "VI_RAILS_NEGATIVE"; break;
              case VI_RAILS_BALANCED: ssRailMode << "VI_RAILS_BALANCED"; break;
              case VI_RAILS_HIGH_CURRENT: ssRailMode << "VI_RAILS_HIGH_CURRENT"; break;
              default: ssRailMode << "Not Supported"; break;
          }
          ++numRailModeError;
        }
      }
      else { // for VI.SetRailsV(Pins, Vmax, Vmin), Vmax and Vmin decide the rail mode
        const double railMax(*railMaxIter);
        const double railMin(*railMinIter);
        if ((!prVrailMax->IsRedundant(instance, railMax)) || (!prVrailMin->IsRedundant(instance, railMin))) {
          if (numRailValError) { // separate existing message
            railValPinStr += ", ";
            ssRailMax << ", ";
            ssRailMin << ", ";
          }
          railValPinStr += rsrcItem.getName().c_str();
          ssRailMax << railMax;
          ssRailMin << railMin;
          ++numRailValError;
        }
      }
    }

    bool ret(true);
    if (numRailModeError) {
      ret = false;
      UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
          "Cannot change Rail Mode on a pin that is used by an active waveform.",
          *prMgr->GetCurrentPins(),
          NO_SITES,
          "Active pin resources", railModePinStr,
          "Rail mode per resource", StringS(ssRailMode.str().c_str()),
          __FILE__, __LINE__);
    }
    if (numRailValError) {
      ret = false;
      UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
          "Cannot change Rail value on a pin that is used by an active waveform.",
          *prMgr->GetCurrentPins(),
          NO_SITES,
          "Active pin resources", railValPinStr,
          "Rail max per resource", StringS(ssRailMax.str().c_str()),
          "Rail min per resource", StringS(ssRailMin.str().c_str()),
          __FILE__, __LINE__);
    }
    return ret;
  };

  switch (val.Task) {
  case UTL_RAILSV_TASK: {
    if (!ChannelGangMgr::getReference().isAllMasterPins(pins)) {
      UTL_ReportError(UTL_ERR_INVALID_PIN,
                      "It is not allowed to set rails while the pin is non-master, there is at least one non-master pin inside.",
                      *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      ret &= false;
    }

    if (val.RailMode != UTL_VOID) {
      utl_IPinMLIter pinItr(pins.Begin());
      utl_IRFloatM1DIter minItr(val.RailMin, pinItr);
      utl_IRFloatM1DIter maxItr(val.RailMax, pinItr);
      utl_IREnumM1DIter modeItr(val.RailMode, pinItr);
      for (; !pinItr.End(); ++pinItr) {
        const int instance(pinItr->GetInstance());
        switch (*modeItr) {
        case VI_RAILS_POSITIVE:
        case VI_RAILS_NEGATIVE:
        case VI_RAILS_BALANCED:
        {
          if (prRailsMode->GetCache(instance) == VI_RAILS_HIGH_CURRENT) {
            if (prForceType->GetCache(instance) == VI_FORCE_I && (std::fabs(prForceI->GetCache(instance)) > rangesFI[FI_RANGE_5A].dval)) {
              UTL_ReportError (UTL_ERR_INVALID_PIN, 
                               "force current value out of valid current range of VI_RAILS_POSITIVE, VI_RAILS_NEGATIVE, and VI_RAILS_BALANCED",
                               *pinItr,
                               "Imax", addUnitForVIvalue( rangesFI[FI_RANGE_5A].dval, "A"),
                               "Imin", addUnitForVIvalue(-rangesFI[FI_RANGE_5A].dval, "A"),
                               __FILE__, __LINE__);
              ret &= false;
            }

            else if (prForceType->GetCache(instance) == VI_FORCE_V && (std::max(-prClampIMin->GetCache(instance), prClampIMax->GetCache(instance)) > rangesFI[FI_RANGE_5A].dval)) {
              UTL_ReportError (UTL_ERR_INVALID_PIN, 
                               "IClamp value out of valid current range of VI_RAILS_POSITIVE, VI_RAILS_NEGATIVE, and VI_RAILS_BALANCED",
                               *pinItr,
                               "Imax", addUnitForVIvalue( rangesFI[FI_RANGE_5A].dval, "A"),
                               "Imin", addUnitForVIvalue(-rangesFI[FI_RANGE_5A].dval, "A"),
                               __FILE__, __LINE__);
              ret &= false;
            }
          }
          break;
        }
        case VI_RAILS_HIGH_CURRENT: {
          // only available in pulse mode
          if (prConfigMode->GetCache(instance) != VI_CONFIG_PULSED) {
            UTL_ReportError (UTL_ERR_INVALID_SETUP,
                             "High current rail mode is only available in pulse mode",
                             *pinItr,
                             "Config mode", VIConfigModeS(VI_CONFIG_CONTINUOUS),
                             __FILE__, __LINE__);
            ret &= false;
          }

          const double forceV(prForceV->GetCache(instance));
          double vminHCRail(0.0), vmaxHCRail(0.0);
          prRailsVHighCurrent->GetConstraints(vminHCRail, vmaxHCRail);
          if (forceV > vmaxHCRail) {
            UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                             "force voltage value out of high current rail voltage range",
                             *pinItr,
                             "Force value", addUnitForVIvalue(forceV, "V"),
                             "High Current Rail Voltage Max", addUnitForVIvalue(vmaxHCRail, "V"),
                             "High Current Rail Voltage Min", addUnitForVIvalue(vminHCRail, "V"),
                             __FILE__, __LINE__);
            ret &= false;
          }
          break;
        }
        default:
          UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                          "Unsupported rails mode, the valid rails mode are VI_RAILS_POSITIVE, VI_RAILS_NEGATIVE, VI_RAILS_HIGH_CURRENT, and VI_RAILS_BALANCED",
                          *prMgr->GetCurrentPins(), NO_SITES, 
                          "Vmax", addUnitForVIvalue(*maxItr, "V"),
                          "Vmin", addUnitForVIvalue(*minItr, "V"),
                          "RailsMode", VIRailsModeS(*modeItr),
                          __FILE__, __LINE__);
          ret = false;
        }
      }
    }
    else {
      if (!prMgr->ValidateProperty(VI_PR_VRAIL_MIN, pins, val.RailMin) || !prMgr->ValidateProperty(VI_PR_VRAIL_MAX, pins, val.RailMax))
        return false;

      utl_IPinMLIter pinItr(pins.Begin());
      utl_IRFloatM1DIter minItr(val.RailMin, pinItr);
      utl_IRFloatM1DIter maxItr(val.RailMax, pinItr);
      for (; !pinItr.End(); ++pinItr) {
        const double minRail(*minItr);
        const double maxRail(*maxItr);
        if (minRail >= maxRail) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                          "The rails setting is invalid, Vmin >= Vmax",
                          *pinItr,
                          "Vmax", addUnitForVIvalue(maxRail, "V"),
                          "Vmin", addUnitForVIvalue(minRail, "V"),
                          __FILE__, __LINE__);
          ret &= false;
        }

        double minRailBal, maxRailBal;
        double minRailPos, maxRailPos;
        double minRailNeg, maxRailNeg;
        prRailsVBal->GetConstraints(minRailBal, maxRailBal);
        prRailsVPos->GetConstraints(minRailPos, maxRailPos);
        prRailsVNeg->GetConstraints(minRailNeg, maxRailNeg);

        if (!(minRail >= minRailBal && maxRail <= maxRailBal) &&
            !(minRail >= minRailPos && maxRail <= maxRailPos) &&
            !(minRail >= minRailNeg && maxRail <= maxRailNeg)) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                          "The rails setting is invalid, the rails setting shall be in the range below",
                          *pinItr,
                          {{"Vmax", addUnitForVIvalue(maxRail, "V")},
                           {"Vmin", addUnitForVIvalue(minRail, "V")},
                           {"Valid range in VI_RAILS_POSITIVE", StringS(std::string(std::to_string(minRailPos) + "V to " + std::to_string(maxRailPos) + "V").c_str())},
                           {"Valid range in VI_RAILS_BALANCED", StringS(std::string(std::to_string(minRailBal) + "V to " + std::to_string(maxRailBal) + "V").c_str())},
                           {"Valid range in VI_RAILS_NEGATIVE", StringS(std::string(std::to_string(minRailNeg) + "V to " + std::to_string(maxRailNeg) + "V").c_str())}},
                          __FILE__, __LINE__);
          ret &= false;
        }
      }
    }

    // the AWG IDLE check must come after all other Rails validation to avoid unexpected conditions
    if (ret) {
      ret &= checkAwgIdleForRailsV();
    }
    break;
  }
  case UTL_AUTO_RAILS_TASK: {
    for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr) {
      if (!ChannelGangMgr::getReference().isMaster(pinItr->GetTesterBusResourceItem())) {
        UTL_ReportError(UTL_ERR_INVALID_PIN,
                        "It is not allowed to enable auto rails on non-master pin.",
                        *pinItr, 
                        UTL_VOID, 
                        __FILE__, __LINE__);

        ret &= false;
      }

      const int instance(pinItr->GetInstance());

      if (prRailsMode->GetCache(instance) == VI_RAILS_HIGH_CURRENT) {
        UTL_ReportError (UTL_ERR_INVALID_SETUP, 
                         "Auto rail enabling is not supported in High Current rail mode.",
                         *pinItr,
                         "Rail mode", VIRailsModeS(VI_RAILS_HIGH_CURRENT),
                         __FILE__, __LINE__);
        ret &= false;
      }

      if (prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS) {
        UTL_ReportError (UTL_ERR_INVALID_SETUP,
                         "Auto rail enabling is not supported in continuous mode",
                         *pinItr,
                         "Config mode", VIConfigModeS(VI_CONFIG_CONTINUOUS),
                         __FILE__, __LINE__);
        ret &= false;
      }
    }
    break;
  }
  default:
    return false; 
    break;
  }
  return ret;
}

void HCVI_PR_RAILSV_SETUP::Write(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_VI_RAILS_SETUP_STRUCT& val(static_cast<const UTL_VI_RAILS_SETUP_STRUCT&>(value));

  switch (val.Task) {
  case UTL_RAILSV_TASK: {
    // if railMode is set, use it to determine the min/max rails
    // otherwise, use the min/max rails directly

    if (val.RailMode != UTL_VOID) {
      utl_IPinMLIter pinItr(pins.RBegin());
      utl_IREnumM1DIter railModeItr(val.RailMode, pinItr);
      UsedChannelRecord usedChannelRecord;
      for (; !pinItr.End(); --pinItr) {
        const int instance = pinItr->GetInstance();

        if (!usedChannelRecord.insert(instance)) continue;

        double minRail(0.0);
        double maxRail(0.0);

        switch (*railModeItr) {
        case VI_RAILS_POSITIVE:
          prRailsVPos->GetConstraints(minRail, maxRail);
          break;
        case VI_RAILS_NEGATIVE:
          prRailsVNeg->GetConstraints(minRail, maxRail);
          break;
        case VI_RAILS_BALANCED:
          prRailsVBal->GetConstraints(minRail, maxRail);
          break;
        case VI_RAILS_HIGH_CURRENT:
          prRailsVHighCurrent->GetConstraints(minRail, maxRail);
        default:
          break;
        }
        programPowerRails(pinItr->GetTesterBusResourceItem(), instance, minRail, maxRail, static_cast<VI_RAILS_MODE>(*railModeItr));
        prRailsAutoEnabled->SetCache(instance, false);
      }
    }
    else {
      double minRailBal, maxRailBal;
      double minRailNeg, maxRailNeg;
      prRailsVBal->GetConstraints(minRailBal, maxRailBal);
      prRailsVNeg->GetConstraints(minRailNeg, maxRailNeg);

      utl_IPinMLIter pinItr(pins.RBegin());
      utl_IRFloatM1DIter maxRailItr(val.RailMax, pinItr);
      utl_IRFloatM1DIter minRailItr(val.RailMin, pinItr);

      UsedChannelRecord usedChannelRecord;
      for (; !pinItr.End(); --pinItr) {
        const int instance = pinItr->GetInstance();
        if (!usedChannelRecord.insert(instance)) continue;

        VI_RAILS_MODE railsMode(VI_RAILS_BALANCED);
        if (*minRailItr >= minRailBal && *maxRailItr <= maxRailBal) {
          railsMode = VI_RAILS_BALANCED;
        }
        else if (*minRailItr >= minRailNeg && *maxRailItr <= maxRailNeg) {
          railsMode = VI_RAILS_NEGATIVE;
        }
        else {
          railsMode = VI_RAILS_POSITIVE;
        }
        programPowerRails(pinItr->GetTesterBusResourceItem(), instance, *minRailItr, *maxRailItr, railsMode);
        prRailsAutoEnabled->SetCache(instance, false);
      }
    }
    break;
  }
  case UTL_AUTO_RAILS_TASK:
    prRailsAutoEnabled->SetCache(pins, BoolM1D(pins.GetNumPins(), true));
    break;
  default:
    break;
  }
}

unsigned HCVI_PR_RAILSV_SETUP::railsDouble2reg(double dval)
{
  // use RDAC_DATA_POS which starts from zero
  static constexpr unsigned rDacDataStep(RDAC_DATA_POS + 1);
  unsigned const regval(static_cast<unsigned>(static_cast<int>(rDacDataStep * (45.9 - dval) / 37.7))); // hardcode in 1 place ok
  return (((regval & RDAC_DATA_POS) != regval)
          ? RDAC_DATA_POS // use maximum if the value exceeds the bit field
          : regval);
}

void HCVI_PR_RAILSV_SETUP::writePulseMode(const Core::Resource& expandedRsrc, bool isPulseMode)
{
  const unsigned regVal(CH_CSR2_PULSE_MODE_WE | (CH_CSR2_PULSE_MODE & ((isPulseMode ? CH_CSR2_PULSE_MODE_RESET : CH_CSR2_PULSE_MODE_CONTINUOUS) << CH_CSR2_PULSE_MODE_OFFSET)));

  // consider ganging and segments
  Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
  for (Core::SegmentRsrcIter segItr(expandedRsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    reg.write(CH_CSR2, regVal);
  }
}

// called by force current/voltage while auto-rails is enabled
void HCVI_PR_RAILSV_SETUP::setPowerRails(const Core::ResourceItem& masterItem, const double minRail, const double maxRail)
{
  const int instance(getInstanceFromRsrcItem(masterItem));
  const bool isPulseMode(prConfigMode->GetCache(instance) == VI_CONFIG_PULSED);
  VI_RAILS_MODE railsMode(prRailsMode->GetCache(instance));

  double newMinRail(0.0), newMaxRail(0.0);
  double maxPosConstraint(0.0), minPosConstraint(0.0);
  double maxNegConstraint(0.0), minNegConstraint(0.0);
  double maxBalConstraint(0.0), minBalConstraint(0.0);
  prRailsVPos->GetConstraints(minPosConstraint, maxPosConstraint);
  prRailsVNeg->GetConstraints(minNegConstraint, maxNegConstraint);
  prRailsVBal->GetConstraints(minBalConstraint, maxBalConstraint);

  bool isModeChangeNeeded(false);
  const double negativeMaxV(isPulseMode ? maxNegConstraint : HCVI_RAILSV_NEG_CONTINUOUS_MAX);
  const double positiveMinV(isPulseMode ? minPosConstraint : HCVI_RAILSV_POS_CONTINUOUS_MIN);

  switch (railsMode) {
  case VI_RAILS_BALANCED:
    isModeChangeNeeded = !(minRail >= minBalConstraint && maxRail <= maxBalConstraint);
    break;
  case VI_RAILS_NEGATIVE:
    isModeChangeNeeded = !(minRail >= minNegConstraint && maxRail <= negativeMaxV);
    break;
  case VI_RAILS_POSITIVE:
    isModeChangeNeeded = !(minRail >= positiveMinV && maxRail <= maxPosConstraint);
    break;
  case VI_RAILS_HIGH_CURRENT:
    // unreachable, as auto-rails is not allowed in high current mode 
    break;
  }

  if (isModeChangeNeeded) {
    if (minRail >= minBalConstraint && maxRail <= maxBalConstraint) {
      railsMode = VI_RAILS_BALANCED;
      newMinRail = (minRail > 0) ? 0 : std::max(minRail, minBalConstraint);
      newMaxRail = (maxRail < 0) ? 0 : std::min(maxRail, maxBalConstraint);
    }
    else if (minRail >= minNegConstraint && maxRail <= negativeMaxV) {
      railsMode = VI_RAILS_NEGATIVE;
      newMinRail = (minRail > 0) ? 0 : std::max(minRail, minNegConstraint);
      newMaxRail = (maxRail < 0) ? 0 : std::min(maxRail, negativeMaxV);
    }
    else if (minRail >= positiveMinV && maxRail <= maxPosConstraint) {
      railsMode = VI_RAILS_POSITIVE;
      newMinRail = (minRail > 0) ? 0 : std::max(minRail, positiveMinV);
      newMaxRail = (maxRail < 0) ? 0 : std::min(maxRail, maxPosConstraint);
    }
  }
  else { // the rails is not changed when current rails is wide enough
    newMinRail = (minRail > 0) ? 0 : std::min(minRail, prVrailMin->GetCache(instance));
    newMaxRail = (maxRail < 0) ? 0 : std::max(maxRail, prVrailMax->GetCache(instance));
  }

  if (!prVrailMin->IsRedundant(instance, newMinRail) || !prVrailMax->IsRedundant(instance, newMaxRail)) {
    programPowerRails(masterItem, instance, newMinRail, newMaxRail, railsMode); // update max/min rails but no rails switching
  }
}

void HCVI_PR_RAILSV_SETUP::programPowerRails(const Core::ResourceItem& masterItem, const int instance, const double minRail, const double maxRail, const VI_RAILS_MODE railsMode)
{
  const bool isMaxRailUpdated(!prVrailMax->IsRedundant(instance, maxRail));
  const bool isMinRailUpdated(!prVrailMin->IsRedundant(instance, minRail));
  const bool isRailsModeUpdated(!prRailsMode->IsRedundant(instance, railsMode));
  if (!isMaxRailUpdated && !isMinRailUpdated && !isRailsModeUpdated) {
    // no need to update the rails, just return
    return;
  }

  unsigned int railModeRegVal(0);
  double hwPosRailVal(0.0);
  double hwNegRailVal(0.0);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  switch (railsMode) {
  case VI_RAILS_POSITIVE:
    hwPosRailVal = (maxRail + voltageShift) / 2.0;
    hwNegRailVal = hwPosRailVal;
    railModeRegVal = 1; // RAIL_MISC_SW_A_POS
    break;
  case VI_RAILS_NEGATIVE:
    hwNegRailVal = -(minRail - voltageShift) / 2.0;
    hwPosRailVal = hwNegRailVal;
    railModeRegVal = 2; // RAIL_MISC_SW_A_NEG
    break;
  case VI_RAILS_BALANCED:
  case VI_RAILS_HIGH_CURRENT:
    hwNegRailVal = -(minRail - voltageShift);
    hwPosRailVal = maxRail + voltageShift;
    railModeRegVal = 0; // RAIL_MISC_SW_A_SPLIT
    if (prForceType->GetCache(instance) == VI_FORCE_I && getHwRange(prForceIRange->GetCache(instance) / (ChannelGangMgr::getReference().getGangMultiplier(masterItem)), rangesFI).calIdx <= FI_RANGE_50MA) { // maintain rails separation for IRange 5uA to 50mA
      if (hwNegRailVal < RAILSV_BAL_SEPARATION_MIN) {
        hwNegRailVal = RAILSV_BAL_SEPARATION_MIN;
      }
      if (hwPosRailVal < RAILSV_BAL_SEPARATION_MIN) {
        hwPosRailVal = RAILSV_BAL_SEPARATION_MIN;
      }
    }
    break;
  default:
    break;
  }

  Core::Resource expandedRsrc;
  ChannelGangMgr::getReference().expandRsrc(expandedRsrc, masterItem);
  const VI_RAILS_MODE preRailsMode(prRailsMode->GetCache(instance));
  // ====
  // - Rail Switch BAL/POS/NEG to 30A Pulsed Power Domain
  // Step 1: Whenever a user requests a rail to switch its mode, "RailsMode", API, the following set of operations is forced from the SW driver. This will remain constant and unchanged.
  //   a)  If Force Gate On
  //     a.  Gate Off (HiZ/Loz) pending current configuration state.
  //     b.  FV=0, FV Range = 5V, MV Range is unchanged
  //     c.  Wait 10us, Measure Channel Output, MV
  //       i.  Repeat c until MV <= 0x1000 (1/8th FSR)
  // Step 2: Wait until Energy Monitor is below threshold
  //   a)  Mathematical Formula based upon E = (1/2)CV2
  //     a.  BAL = 128mJ & POS/NEG = 328mJ
  // Step 3: Switch to Split Mode, if necessary, condition
  // Step 4: Write RDAC value, if not at +/-10V
  //   a.  dcval = +/-10V HW, SW = +/-1V
  //   b.  Note: Remove the ramping restrictions from FW
  //     i.  This is required and recommended to allow the logic to implement the bleeder mode. This is faster and safer operation.
  //         Only time to avoid Ramping of the RDAC value is when it is required to explicitly go into the 30A mode. Else keep the current algorithm as designed. HW team is currently unaware of the effect of the 4x capacitance increase of PA05. That is, when the RDAC is moving more positively, the current ramping function is to remain.
  // Step 5. Enable 30A concurrent to write RDAC value (Provided direct program of RDAC 10V)
  // Step 6: Gate Back On, if previous state was Gate ON returns to previous state
  // 
  // ====
  // - Rail Switch 30A to BAL/POS/NEG Power Domain
  // Step 1: Whenever a user requests a rail to switch its mode, "RailsMode", API, the following set of operations is forced from the SW driver. This will remain constant and unchanged.
  //   b)  If Force Gate On
  //     a.  Gate Off (HiZ/Loz) pending current configuration state.
  //     b.  FV=0, FV Range = 5V, MV Range is unchanged
  //     c.  Wait 10us, Measure Channel Output, MV
  //       i.  Repeat c until MV <= 0x1000 (1/8th FSR)
  // Step 2: Wait until Energy Monitor is below threshold
  //   b)  Mathematical Formula based upon E = (1/2)CV2
  //     b.  BAL = 128mJ & POS/NEG = 328mJ
  // Step 3: Disconnect the 30A BPS via the appropriate control lines
  //   FC_30A_ENABLE_POS_L & FC_30A_ENABLE_NEG_L
  // Step 4: Switch to new requested "RailsMode"
  // Step 5: Write RDAC to new requested dcval 
  // Step 6: Gate Back On, if previous state was Gate ON returns to previous state
  // 
  // ====
  // P: positive rail mode, N: negative rail mode, B: balanced rail mode, H: high current rail mode
  // gateoff: set gate off and force 0V
  // disable HC: disable high current mode (30A BPS and bleeding)
  // dissipation: wait for energy dissipation
  // enable HC: enable high current mode (30A BPS and bleeding)
  // 
  // The following table summarizes when to do gateoff, disable high current mode, wait for energy dissipation, and enable high current mode during rails switching
  // 
  // | preRailsMode | railsMode | gateoff | disable HC | dissipation | enable HC |
  // | ------------ | --------- | ------- | ---------- | ----------- | --------- |
  // | P or N       | H         | Y       |            | Y           | Y         |
  // | B            | H         |         |            |             | Y         |
  // | H            | P or N    | Y       | Y          | Y           |           |
  // | H            | B         |         |            |             |           |
  const bool isNeedEnergyDissipation = [&] () -> bool {
    if (isRailsModeUpdated) {
      // switch between BALANCED and HIGH_CURRENT does not need energy dissipation
      if ((preRailsMode == VI_RAILS_BALANCED && railsMode == VI_RAILS_HIGH_CURRENT) || 
          (preRailsMode == VI_RAILS_HIGH_CURRENT && railsMode == VI_RAILS_BALANCED) ) {
        return false;
      }
      return true;
    }
    return false; // no rails mode change, no need to wait for energy dissipation
  } ();
  const bool isEnterHCMode = (preRailsMode != VI_RAILS_HIGH_CURRENT) && (railsMode == VI_RAILS_HIGH_CURRENT); // enter high current mode
  const bool isLeaveHCMode = (preRailsMode == VI_RAILS_HIGH_CURRENT) && (railsMode != VI_RAILS_HIGH_CURRENT); // leave high current mode

  if (isRailsModeUpdated) {
    std::vector<std::unique_ptr<GateOnOffHandler>> gateOnOffHandlers;
    const VI_GATE_STATE gateState(prGateState->GetCache(instance));
    const VI_MEASURE_TYPE measType(prMeasureType->GetCache(instance));
    gateOnOffHandlers.emplace_back(new GateOnOffHandler(*this, reg, masterItem, expandedRsrc, gateState, measType)); // This class handles the behavior of gate on/off and measure type change
    if (!gateOnOffHandlers.back()->isSettleDown()) { // It's not supposed to reach here unless hardware issue.
      UTL_ReportError(UTL_ERR_INTERNAL,
                      "Unable to change rail regions because the driver did not gate off successfully. The operation timed out while setting the rails.",
                      *prMgr->GetCurrentPins(),
                      NO_SITES,
                      UTL_VOID,
                      __FILE__, __LINE__);
      return;
    } // End of check force 0V
  }

  HCVICalData &calData(HCVICalData::reference(masterItem.getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));
  bool const isSim(Core::TesterBus::TesterItf::isSimMode());

  for (Core::SegmentRsrcIter segItr(expandedRsrc); !segItr.atEnd(); ++segItr) {
    const Core::Resource segRsrc(*segItr);

    if (!isSim) {
      // Wait for RAIL_DAC_BUSY to clear (up to user timeout defaulted to 2seconds) before writing to RDAC_DATA which may initiate new FW ramping
      // the max RDAC value is 0xFFF=4095, and we know ramping rate is 4lsb = 10us, the max ramping time is about 10ms
      // choose 10ms * 10 = 100ms = 100000us as a safe timeout
      const int timeoutUs(1.0e5);
      LTXC::Core::HwStatus::TagPtr waitTag(reg.getTag(0));
      waitTag->append(LTXC::Core::HwStatus::Event(reg.getStatusItem("RAIL_DAC_BUSY").get(), LTXC::Core::HwStatus::IsClear), timeoutUs);
      reg.waitForTag(waitTag);
      // check if RAIL_DAC_BUSY is still busy, report error
      if (reg.getStatusItem("RAIL_DAC_BUSY")->isSet()) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP, 
                        "Fail to program the new rail settings because the prior rail setting had not been settled yet. Please try VI.Wait() to wait for power rail to settle",
                        *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      }
    }

    for (Core::RsrcItemIter rsrcItr(segRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      const Core::ResourceItem& rItem(rsrcItr.getResourceItem());
      const int chan = rsrcItem2RelativeChannel(rItem); // 0-based channel index
      reg.setResource(rItem);

      // calibrate and write the rails to DRAC_DATA
      auto writeRDAC = [&] (const double hwPosRailVal, const double hwNegRailVal, const bool isWriteHC) {
        Core::InstrCal::DArray const &coeff(calData.rail);
        Cosmos::ConstArrayOfDouble const &calCoeffRailPos(calData.useDefaults[HCVICalData::HCVI_RAILS] ? coeff.getDefault() : coeff.getElement()[0][chan].getDArray());
        Cosmos::ConstArrayOfDouble const &calCoeffRailNeg(calData.useDefaults[HCVICalData::HCVI_RAILS] ? coeff.getDefault() : coeff.getElement()[1][chan].getDArray());
        const double hwPosRailCalVal = (hwPosRailVal - calCoeffRailPos[0]) * calCoeffRailPos[1];
        const double hwNegRailCalVal = (hwNegRailVal - calCoeffRailNeg[0]) * calCoeffRailNeg[1];
        const unsigned posRampDisabledRegVal = (isWriteHC ? 1 : 0); // disable FW ramping if we are writing to high current mode
        const unsigned negRampDisabledRegVal = (isWriteHC ? 1 : 0); // disable FW ramping if we are writing to high current mode

        reg.write(RDAC_DATA, (RDAC_DATA_POS_RAMP_DISABLE & (posRampDisabledRegVal << RDAC_DATA_POS_RAMP_DISABLE_OFFSET)) | // disable pos ramping
                            RDAC_DATA_POS_WE | (RDAC_DATA_POS & (railsDouble2reg(hwPosRailCalVal) << RDAC_DATA_POS_OFFSET)) | // write pos rail
                            (RDAC_DATA_NEG_RAMP_DISABLE & (negRampDisabledRegVal << RDAC_DATA_NEG_RAMP_DISABLE_OFFSET)) | // disable neg ramping
                            RDAC_DATA_NEG_WE | (RDAC_DATA_NEG & (railsDouble2reg(hwNegRailCalVal) << RDAC_DATA_NEG_OFFSET))); // write neg rail
      };

      // steps tp switch between legacy POS/NEG/BAL and HIGH_CURRENT power domains:
      //   1. gate off, FV=0V, FVRange=5V, MVRange unchanged, check & repeat per 10us for MV <= 0x1000
      //   2. wait energy monitor
      //   3. if leaving 30A Power Domain, disable 30A 
      //   4. switch to requested mode (write RAIL_MISC)
      //   5. write RDAC:
      //       - if entering 30A Power Domain, write to dcval(+/-10V) without FW ramping
      //       - otherwise, requested dcval with FW ramping
      //   6. enable 30A if entering 30A Power Domain
      //   7. gate back on

      // SPR188025, forced wait for power dissipation to avoid burning diodes
      EnergyState &lastEnergyState(lastEnergyStates[rItem.getSlotId()][chan]);
      if (isNeedEnergyDissipation) {
        const Cosmos::CpuTickTime &lastSwitchTime(lastEnergyState.time);
        const double lastEnergy(lastEnergyState.energy); // accumulated energy of last rail switching
        const double newEnergy((preRailsMode == VI_RAILS_BALANCED || railsMode == VI_RAILS_BALANCED) ? ENERGY_BALANCED : ENERGY_POS_NEG);
        const double dissipatedEnergy = Cosmos::CpuTickTime().time(lastSwitchTime) * ENERGY_COOLING_RATE;
        // 1. if time interval from last rail switching to now is long enough to dissipate last energy, we will have a zero last energy.
        // 2. plus expected energy bump of incoming rail switching
        double accumulatedEnergy = ((lastEnergy > dissipatedEnergy) ? (lastEnergy - dissipatedEnergy) : 0.0) + newEnergy;
        // if accumulated energy after rail switching larger than threshold, force wait until it not over threshold to protect diodes from burning
        if (accumulatedEnergy > ENERGY_LIMITATION) {
          // Force a wait here to prevent any overheating Zeners
          const double usDelay((accumulatedEnergy - ENERGY_LIMITATION) / ENERGY_COOLING_RATE * 1.0e6);
          Cosmos::MicroSecDelay::wait(usDelay);
          accumulatedEnergy = ENERGY_LIMITATION;
        }
        lastEnergyState.energy = accumulatedEnergy;
      }

      if (isRailsModeUpdated) {
        const unsigned regRailMiscModeVal(RAIL_MISC_RAIL_SW_A_WE | (RAIL_MISC_RAIL_SW_A & (railModeRegVal << RAIL_MISC_RAIL_SW_A_OFFSET)));
        if (isEnterHCMode) {
          reg.write(RAIL_MISC, regRailMiscModeVal);
          writeRDAC(10.0, 10.0, true); // write RDAC: 10.0V, set to a safe range to protect POS/NEG power supply, disable ramping
          reg.write(RAIL_MISC, RAIL_MISC_30A_EN_WE | (RAIL_MISC_30A_EN & (1 << RAIL_MISC_30A_EN_OFFSET))); // enable high current mode
        }
        else if (isLeaveHCMode) {
          // disable 30A if leaving 30A Rails mode
          reg.write(RAIL_MISC, RAIL_MISC_30A_EN_WE | (RAIL_MISC_30A_EN & (0 << RAIL_MISC_30A_EN_OFFSET)) | regRailMiscModeVal);
        }
        else { // legacy rails mode switching
          reg.write(RAIL_MISC, regRailMiscModeVal);
        }
        lastEnergyState.time.tag(); // set timestamp for last rail switching
      }
      if (isEnterHCMode || isMaxRailUpdated || isMinRailUpdated) { // update the rails if railMax or railMin is changed
        writeRDAC(hwPosRailVal, hwNegRailVal, false);
      }
    }
  }

  if (isRailsModeUpdated) prRailsMode->SetCache(instance, railsMode);
  if (isMaxRailUpdated)   prVrailMax->SetCache(instance, maxRail);
  if (isMinRailUpdated)   prVrailMin->SetCache(instance, minRail);
}

HCVI_PR_TIMEOUT::HCVI_PR_TIMEOUT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, double minVal, double maxVal, double initVal):
  UTL_PROPERTY_FLOAT_S(propertyId, description, initVal),
  _min(minVal),
  _max(maxVal)
{
  // Intentionally left blank
}

HCVI_PR_WAIT::HCVI_PR_WAIT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, bool initVal):
  UTL_PROPERTY_BOOL_PM1D(propertyId, description, numRsrcPerBucket, initVal)
{
  // Intentionally left blank
}

void HCVI_PR_WAIT::setProperties(UTL_PROPERTY_MANAGER const *lprMgr, HCVI_PR_TIMEOUT *lprTimeout) {
  prMgr = lprMgr;
  prTimeout = lprTimeout;
}

void HCVI_PR_WAIT::Read(utl_IPinML const &pins, BoolM1D& value)
{
  //This line should be the very first. It's very time sensitive used for checking timeout.
  const std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();

  if (!ChannelGangMgr::getReference().isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN, 
                    "Unable to Wait for a non-master pin, pins contains non-master pin.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
  }

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource busyRsrc; // will contains master and slaves busy resources
  Core::Resource const masterRsrc(pins.GetFilteredTesterBusResource());
  Core::Resource allRsrc(masterRsrc);
  if (!ChannelGangMgr::getReference().isNotGangedAtAll())
    ChannelGangMgr::getReference().expandRsrc(allRsrc, masterRsrc);
  // Check if no busy bit is set
  for (Core::SegmentRsrcIter segItr(allRsrc); !segItr.atEnd(); ++segItr) {
    const Core::ResourceItem& rItem(segItr->getFirstResourceItem());
    reg.setResource(rItem);
    if (reg.getStatusItem("CAPTURE_BSY")->isSet() || reg.getStatusItem("AWG_BUSY")->isSet() || reg.getStatusItem("RAIL_DAC_BUSY")->isSet()) {
      busyRsrc |= *segItr;
    }
  }

  if (busyRsrc.any()) {
    //lambda: calculate elapsed time since stepping into this function
    auto calculateElapsedTime = [&begin]() -> int {
      const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
      return std::chrono::duration_cast<std::chrono::microseconds>(now - begin).count();
    };

    const int timeoutUs(prTimeout->GetCache() * 1e6);
    const int intervalOfReadRegister(6); // 2 us interval for read a register, and each of resource will read 3 registers
    int remainUs(timeoutUs - calculateElapsedTime());
    while (busyRsrc.any() && remainUs > 0) {
      int intervalUs(busyRsrc.getNumResourceItems() * intervalOfReadRegister);
      hwc.usDelay().wait(intervalUs);

      Core::Resource tmpBusyRsrc(busyRsrc);
      for (Core::RsrcItemIter rItr(tmpBusyRsrc); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem& rItem(rItr.getFirstResourceItem());
        reg.setResource(rItem);
        
        // check ADC busy
        const int segChn0Base = rsrcItem2RelativeChannel(rItem) % PHX_HCVI::NUM_CHANNELS_PER_SEGMENT_HCVI;
        bool isStillBusy(reg.getStatusItem(CAPTURE_BSY_ITEMS[segChn0Base])->isSet());
        // check AWG busy
        isStillBusy |= (reg.read(AWG_CSR) & AWG_CSR_BUSY);
        // check Rail DAC busy
        isStillBusy |= (reg.read(RAIL_MISC) & RAIL_MISC_RP);
        

        if (!isStillBusy) {
          busyRsrc -= rItem;
        }
      }

      remainUs = timeoutUs - calculateElapsedTime();
    }

    // busyRsrc contains both master and slaves busy resources for now
    // if either the master or slaves is busy, add the master resource to masterBusyRsrc
    Core::Resource masterBusyRsrc;
    if (busyRsrc.any()) {
      if (ChannelGangMgr::getReference().isNotGangedAtAll()) {
        masterBusyRsrc = busyRsrc;
      }
      else {
        for (Core::RsrcItemIter rItr(masterRsrc); !rItr.atEnd(); ++rItr) {
          const Core::ResourceItem& rItem(rItr->getFirstResourceItem());
          Core::Resource rsrc;
          if (ChannelGangMgr::getReference().isGanged(rItem)) {
            ChannelGangMgr::getReference().expandRsrc(rsrc, rItem);
          }
          if (busyRsrc.hasIntersect(rsrc))
            masterBusyRsrc += rItem;
        }
      }
    }
    
    value = false; // set false as default
    if (masterBusyRsrc.any()) {
      utl_IPinML busyPins(pins);
      busyPins.FilterToTesterBusRsrc(masterBusyRsrc);
      utl_IPinMLIter pinItr(busyPins.Begin());
      utl_IRWBoolM1DIter vItr (value, pinItr);
      for (; !pinItr.End(); ++pinItr) {
        *vItr = true;
      }
    }
  }
  else {
    value = false;
  }
}

HCVI_PR_WAIT_FOR_CHARGE::HCVI_PR_WAIT_FOR_CHARGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, bool initVal):
  UTL_PROPERTY_BOOL_PM1D(propertyId, description, numRsrcPerBucket, initVal), prGateState(nullptr)
{
  // Intentionally left blank
}

void HCVI_PR_WAIT_FOR_CHARGE::setProperties(HCVI_PR_GATE_STATE *lprGateState)
{
  prGateState = lprGateState;
}

void HCVI_PR_WAIT_FOR_CHARGE::Read(utl_IPinML const &pins, BoolM1D& value)
{
  if (!checkNoSlave(pins, "Unable to Wait for charge with a non-master pin, pins contains non-master pin."))
    return;

  // The opertion of expiring the credit/charge/pulse wait-delay
  //    1) expand the resources to include channels that are ganged with the pins that were passed in
  //    2) determine the channels that need recharge
  //    3) gate-off the channels that need recharge
  //    4) wait-for recharge for all the resources
  //    5) gate the channels back on.
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  Core::Resource needRechargeRsrc;
  Core::Resource expandedRsrc;
  ChannelGangMgr::getReference().expandRsrc(expandedRsrc, rsrc);
  for (Core::RsrcItemIter rItr(expandedRsrc); !rItr.atEnd(); ++rItr) {
    const Core::ResourceItem &rItem(rItr.getFirstResourceItem());
    reg.setResource(rItem);
    if (reg.read(CH_MISC) & CH_MISC_DATA) {
      needRechargeRsrc |= rItem;
    }
  }

  if (needRechargeRsrc.empty()) {
    value = false;
    return;
  }

  Core::Resource rsrcToGateOff;
  for (Core::RsrcItemIter rItr(needRechargeRsrc); !rItr.atEnd(); ++rItr) {
    const Core::ResourceItem &rItem(rItr.getFirstResourceItem());
    const int instance(getInstanceFromRsrcItem(rItem));
    if (VI_GATE_ON == prGateState->GetCache(instance)) {
      rsrcToGateOff |= rItem;
      reg.setResource(rItem);
      reg.write(GATE_ON, GATE_ON_GATE_ON_WE); // gate off here, gate on will be done after wait for charge
    }
  }

  const std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
  auto calculateElapsedTime = [&begin]() -> int {
    const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(now - begin).count();
  };

  constexpr unsigned waitForChargeTimeout(500000); // 0.5s, in unit of us
  constexpr unsigned waitForChargeInterval(10); // 10us
  Core::Resource timeoutRsrc;
  for (Core::RsrcItemIter rItr(needRechargeRsrc); !rItr.atEnd(); ++rItr) {
    const Core::ResourceItem &rItem(rItr.getFirstResourceItem());
    reg.setResource(rItem);
    unsigned gateState(reg.read(CH_CSR1) & CH_CSR1_WDOG_SM);
    unsigned gateOnCnt(reg.read(CH_MISC) & CH_MISC_DATA);
    int remainingUs(waitForChargeTimeout - calculateElapsedTime()); // this counter takes about 0.5s for timeout
    while (((gateState != 0) || (gateOnCnt != 0)) && remainingUs > 0) {
      gateState = reg.read(CH_CSR1) & CH_CSR1_WDOG_SM;
      gateOnCnt = reg.read(CH_MISC) & CH_MISC_DATA;
      reg.waitForTag(reg.getTag(waitForChargeInterval));
      remainingUs = waitForChargeTimeout - calculateElapsedTime();
    }

    if (((gateState != 0) || (gateOnCnt != 0)) && remainingUs <= 0) { // the timeout is global for all resources, check the gate status for result
      timeoutRsrc |= rItem;
    }
  }

  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRWBoolM1DIter vItr(value, pinItr);
  for (; !pinItr.End(); ++pinItr) {
    const Core::ResourceItem &masterItem(pinItr->GetTesterBusResourceItem());
    Core::Resource rsrc(masterItem);
    if (ChannelGangMgr::getReference().isGanged(masterItem)) {
      ChannelGangMgr::getReference().expandRsrc(rsrc, masterItem);
    }
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
      const Core::ResourceItem &rItem(rItr.getFirstResourceItem());
      reg.setResource(rItem);
      reg.write(CH_CSR1, CH_CSR1_WDOG_ERR & (CH_CSR1_WDOG_ERR_CLR << CH_CSR1_WDOG_ERR_OFFSET)); // clear WDOG_ERR latched

      if (rsrcToGateOff.hasIntersect(rItem)) {
        constexpr unsigned gateOnRegVal(1);
        reg.write(GATE_ON, GATE_ON_GATE_ON_WE | (GATE_ON_GATE_ON & (gateOnRegVal << GATE_ON_GATE_ON_OFFSET))); // gate back on
      }
    }

    if (timeoutRsrc.hasIntersect(masterItem)) {
      *vItr = true;
    }
    else {
      *vItr = false;
    }
  }
}

HCVI_PR_MANAGE_ALARM::HCVI_PR_MANAGE_ALARM(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_STRUCT_PINML(propertyId, description)
{
  // Intentionally left blank
}

bool HCVI_PR_MANAGE_ALARM::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  // TODO: To be implemented
  return true;
}

void HCVI_PR_MANAGE_ALARM::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  // TODO: To be implemented
}

void HCVI_PR_MANAGE_ALARM::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
  // TODO: To be implemented
}

HCVI_PR_ALARM_STATUS::HCVI_PR_ALARM_STATUS(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_STRUCT_PINML(propertyId, description)
{
  // Intentionally left blank
}

void HCVI_PR_ALARM_STATUS::Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT& value)
{
  if (!checkNoSlave(pins, "Unable to read alarm status by a non-master pin, pins contains non-master pin."))
    return;

  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  UTL_VI_READALARM_STRUCT const &val(static_cast<const UTL_VI_READALARM_STRUCT&>(value));
  unsigned const alarmToClear = val.AlarmsToClear;
  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRWIntM1DIter alarmsItr(val.Alarms, pinItr);
  for (; !pinItr.End(); ++pinItr) {
    const Core::ResourceItem &masterItem(pinItr->GetTesterBusResourceItem());
    Core::Resource rsrc(masterItem);
    if (ChannelGangMgr::getReference().isGanged(masterItem))
      ChannelGangMgr::getReference().expandRsrc(rsrc, masterItem);

    int alarms(VI_ALARM_NONE);
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
      reg.setResource(rItr->getFirstResourceItem());
      
      const unsigned chCsr1RegVal(reg.read(CH_CSR1));
      const unsigned clampErrVal((chCsr1RegVal & CH_CSR1_CLAMP_ERR) >> CH_CSR1_CLAMP_ERR_OFFSET);
      constexpr unsigned clampErrPos(1), clampErrNeg(2), clampErrClear(1);
      unsigned alarmClearRegVal(0);
      if (clampErrVal == clampErrPos) {
        alarms |= VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP;
      }
      if (clampErrVal == clampErrNeg) {
        alarms |= VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP;
      }
      if (alarmToClear & (VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP_MIN + VI_ALARM_CLAMP)) {
        alarmClearRegVal |= CH_CSR1_CLAMP_ERR & (clampErrClear << CH_CSR1_CLAMP_ERR_OFFSET); // clear CLAMP_ERR latched
      }

      const unsigned wdogErrVal((chCsr1RegVal & CH_CSR1_WDOG_ERR) >> CH_CSR1_WDOG_ERR_OFFSET);
      constexpr unsigned wdogGateOnErr(1);
      if (wdogErrVal == wdogGateOnErr) {
        alarms |= VI_ALARM_GATE;
      }
      if (alarmToClear & (VI_ALARM_GATE)) {
        alarmClearRegVal |= CH_CSR1_WDOG_ERR & (CH_CSR1_WDOG_ERR_CLR << CH_CSR1_WDOG_ERR_OFFSET); // clear WDOG_ERR latched
      }

      if (alarmClearRegVal != 0) {
        reg.write(CH_CSR1, alarmClearRegVal);
      }
        
      // TODO check transient detect latches
    }
     
    if ((reg.read(BRD_CSR) & BRD_CSR_LB_PRESENT_ERR) == BRD_CSR_LB_PRESENT_ERR) {
      alarms |= VI_ALARM_GATE;
    }
    if (alarmToClear & VI_ALARM_GATE) {
      reg.write(BRD_CSR, BRD_CSR_LB_PRESENT_ERR); // clear LB_PRESENT latched
    }
     
    *alarmsItr = alarms;
  }
}
