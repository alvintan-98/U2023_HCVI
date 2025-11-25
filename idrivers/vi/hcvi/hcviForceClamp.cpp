/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/

#include "hcviProperties.h"
#include "hcviCommonSupport.h"
#include "hcviCompensationMap.h"
#include "vi/support/hcvi/config/hcviCalData.h"
#include "vi/support/hcvi/config/hcviConfigSupport.h"
#include "vi/support/hcvi/idriver/hcviChannelSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include <cmath> // Required for fabs()

using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

namespace {
  constexpr double EPSILON(1e-12);
  ChannelGangMgr& channelGangMgr = ChannelGangMgr::getReference();
  // LoadboardPresent& lbPresent = LoadboardPresent::reference();

}

HCVI_PR_FORCEV_SETUP::HCVI_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prMgr(nullptr),
  delayMgr(nullptr),
  prForceV(nullptr),
  prForceVRange(nullptr),
  prForceType(nullptr),
  prMeasureVRange(nullptr),
  prMeasureIRange(nullptr),
  prClampIMin(nullptr),
  prClampIMax(nullptr),
  prGateState(nullptr),
  prConfigMode(nullptr),
  prBandwidthFrequency(nullptr),
  prRailsAutoEnabled(nullptr),
  prVrailMin(nullptr),
  prVrailMax(nullptr),
  prRailsMode(nullptr),
  prRailsVSetup(nullptr),
  prAmmeterCompensation(nullptr),
  prChannelForceV(nullptr),
  prPerChannelClampIMin(nullptr),
  prPerChannelClampIMax(nullptr),
  prPerChannelIRange(nullptr),
  prConnectSetup(nullptr),
  prContinuousCurrentLimit(nullptr),
  prevRangeMI(rangesCI[FI_RANGE_5MA].dval) //default rangeMI
{
  // Intentionally left blank
}

bool HCVI_PR_FORCEV_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  Profiler p ("HCVI_PR_FORCEV_SETUP::Validate");

  const UTL_VI_FORCEV_SETUP_STRUCT& val(static_cast<const UTL_VI_FORCEV_SETUP_STRUCT&>(value));
  const bool isGanged(!channelGangMgr.isNotGangedAtAll());
  ExitState retState;

  auto checkBandwidth = [this](const utl_IPinMLIter& piter) -> bool {
    double maxBandwidthV;
    const int instance = piter->GetInstance();
    const double bandwidth = prBandwidthFrequency->GetCache(instance);
    // 160 kHz is the maximum bandwidth frequency for ForceV
    prBandwidthFrequency->GetMaxConstraintsV(maxBandwidthV);
     if (bandwidth > maxBandwidthV) {
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Please at first set correct Bandwidth frequency value.",
                      *piter,
                      "Value", FloatS(bandwidth),
                      "Max Frequency for ForceV", FloatS(maxBandwidthV),
                      __FILE__, __LINE__);
      return false;
    }
    return true;
  };

  auto checkClampsILimits = [this](const double clampMin, const double clampMax, const double forceV, const utl_IPinMLIter& piter) -> bool {
    // - ClampI limits depend on whether we are in continuous config mode (must be in autorails mode) or not
    // * if continuous mode: CIminLimit=[-0.75A if FV>0.1V else -2.5A, 0A]; CImaxLimit=[0A, 0.75A if FV<-0.1V else 2.5A]
    // * ⁠if pulse mode: CIminLimit=[-5A, 0A]; CImaxLimit=[0A, 5A]
    // 
    // A table illustrates above rules as below:
    // | continuous mode | FV < -0.1V | -0.1V <= FV <= 0.1V | FV > 0.1V |
    // | --------------- | ---------- | ------------------- | --------- |
    // | clampImax (A)   | 0 ~ 0.75   | 0 ~ 2.5             | 0 ~ 2.5   |
    // | clampImin (A)   | -2.5 ~ 0   | -2.5 ~ 0            | -0.75 ~ 0 |
    constexpr double ciContMinP1V(-0.75); // continuous mode, CIminLimit when FV > 0.1V
    constexpr double ciContMaxP1V(0.75); // continuous mode, CImaxLimit when FV < -0.1V
    constexpr double ciContMin(-2.5); // continuous mode, CIminLimit when FV <= 0.1V
    constexpr double ciContMax(2.5); // continuous mode, CImaxLimit when FV >= -0.1V
    constexpr double ciPlusMin(-5.0); // plus mode
    constexpr double ciPlusMax(5.0); // plus mode
    const bool continuous(prConfigMode->GetCache(piter->GetInstance()) == VI_CONFIG_CONTINUOUS);
    const double gangFactor = ChannelGangMgr::getReference().getGangMultiplier(piter->GetTesterBusResourceItem());
    const double ciMaxLimit = (continuous ? (forceV < -0.1 ? ciContMaxP1V : ciContMax) : ciPlusMax) * gangFactor; // consider ganging
    const double ciMinLimit = (continuous ? (forceV >  0.1 ? ciContMinP1V : ciContMin) : ciPlusMin) * gangFactor; // consider ganging
    if (clampMin < ciMinLimit || clampMax > ciMaxLimit) {
      const std::string strMode(continuous ? "continuous" : "plus");
      const std::string strFVRange(forceV < -0.1 ? "< -0.1V" : (forceV > 0.1 ? "> 0.1V" : "between -0.1V and 0.1V"));
      std::ostringstream stm;
      stm << "Current Clamp out of " << strMode << " mode limitations when Force Voltage " << strFVRange << ".";
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      stm.str().c_str(),
                      *piter,
                      "Value", addUnitForVIvalue(forceV, "V"),
                      "Minimum clamp", addUnitForVIvalue(ciMinLimit, "V"),
                      "Maximum clamp", addUnitForVIvalue(ciMaxLimit, "V"),
                      __FILE__, __LINE__);
      return false;
    }
    return true;
  };

  auto checkMinAndMaxClamp = [](const double clampMin, const double clampMax, const utl_IPinMLIter& piter) -> bool {
    if (clampMax <= clampMin) {
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Max clamp can't be less than or equal to Min clamp.",
                      *piter,
                      "Max Clamp", addUnitForVIvalue(clampMax, "A"),
                      "Min Clamp", addUnitForVIvalue(clampMin, "A"),
                      __FILE__, __LINE__);
      return false;
    }
    return true;
  };

  auto checkMIRange = [this](const double clampMin, const double clampMax, const utl_IPinMLIter& piter, const double* setMIRange = nullptr) -> bool {
    //for VI_FORCE_V, if the requested current clamps exceed the current range an error will be reported and the hardware state will not be changed.
    const double gangFactor = ChannelGangMgr::getReference().getGangMultiplier(piter->GetTesterBusResourceItem());
    double miGangedRange = setMIRange ? getActualRange(*setMIRange, gangFactor, rangesFI) : prMeasureIRange->GetCache(piter->GetInstance());
    if (std::fabs(miGangedRange) < std::max(std::fabs(clampMin), std::fabs(clampMax))) {
      UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Measure IRange must be equal or greater than IClamp absolute values in force voltage mode",
                        *piter,
                        "Maximum clamp value", addUnitForVIvalue(clampMax, "A"),
                        "Minimum clamp value", addUnitForVIvalue(clampMin, "A"),
                        "Measure Range value", addUnitForVIvalue(miGangedRange , "A"),
                        __FILE__, __LINE__);
      return false;
    }

    return true;
  };

  auto checkRails = [this](const double forceV, const utl_IPinMLIter& piter) -> bool {
    const int instance = piter->GetInstance();
    const bool railAuto(prRailsAutoEnabled->GetCache(instance));

    if (!railAuto) {
      const double railMin = prVrailMin->GetCache(instance);
      const double railMax = prVrailMax->GetCache(instance);

      if (forceV < railMin || forceV > railMax) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force voltage out of rails range.",
                        *piter,
                        "Value", addUnitForVIvalue(forceV, "V"),
                        "Minimum rail", addUnitForVIvalue(railMin, "V"),
                        "Maximum rail", addUnitForVIvalue(railMax, "V"),
                        __FILE__, __LINE__);
        return false;
      }
    }
    return true;
  };

  auto checkForceRange = [](const double forceV, const double forceRange, const utl_IPinMLIter& piter) -> bool {
    if (std::abs(forceV) > std::abs(forceRange)) {
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Force voltage out of range.",
                      *piter,
                      "Value", addUnitForVIvalue(forceV, "V"),
                      "Range", addUnitForVIvalue(forceRange, "V"),
                      __FILE__, __LINE__);
      return false;
    }
    return true;
  };

  auto checkIsSlave = [isGanged](const bool isClamp, const utl_IPinMLIter& piter) -> bool {
    const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
    const bool isSlave = !channelGangMgr.isMaster(rsrcItem);

    if(isClamp && isSlave ) { //error for clamp
      UTL_ReportError (UTL_ERR_GENERIC_WARNING, 
                       "non-master channel can't be used for SetClamp API in ganging mode",
                       *piter,
                       UTL_VOID, 
                       __FILE__, __LINE__);
      return false;
    }
    else if (!isClamp && isGanged && isSlave) { //error for force
      UTL_ReportError (UTL_ERR_INVALID_PIN, 
                       "Slave channel can't be used for Force API in ganging mode",
                       *piter,
                       UTL_VOID, 
                       __FILE__, __LINE__);
      return false;
    }
    return true;
  };

  auto checkAwgIdleForForceV = [&val, &pins, this] () -> bool {
    Core::Resource const &rsrcs = pins.GetFilteredTesterBusResource();
    Core::Resource busyRsrcs = detectAllAwgBusyRsrcs(rsrcs);
    Core::Resource concernedRsrc(rsrcs);
    concernedRsrc &= busyRsrcs;

    if (concernedRsrc.empty()) {
        return true;
    }

    unsigned numIClampError(0);
    unsigned numForceTypeError(0);
    unsigned numForceValueError(0);
    unsigned numForceRangeError(0);
    StringS iClampPinStr;
    StringS forceTypePinStr;
    StringS forceValuePinStr;
    StringS forceRangePinStr;
    std::ostringstream ssClampIMax;
    std::ostringstream ssClampIMin;
    std::ostringstream ssForceType;
    std::ostringstream ssForceValue;
    std::ostringstream ssForceRange;

    utl_IPinMLIter pinIter = pins.Begin();
    utl_IRFloatM1DIter forceValueIter(val.Vforce, pinIter);
    utl_IRFloatM1DIter forceRangeIter(val.Vrange, pinIter);
    utl_IRFloatM1DIter clampMinIter(val.Iclampmin, pinIter);
    utl_IRFloatM1DIter clampMaxIter(val.Iclampmax, pinIter);
    for (; !pinIter.End(); ++pinIter ) {
      const Core::ResourceItem& rsrcItem(pinIter->GetTesterBusResourceItem());
      if (concernedRsrc.isExclusive(rsrcItem)) continue; // skip irrelevant pin

      const int instance(pinIter->GetInstance());
      switch (val.Task) {
        case UTL_VI_SET_ICLAMPS_TASK:
          // error change Iclamps if we are currently in forceV
          if (prForceType->IsRedundant(instance, VI_FORCE_V)) {
            const double clampIMax(*clampMaxIter);
            const double clampIMin(*clampMinIter);
            if ((!prClampIMax->IsRedundant(instance, clampIMax)) || (!prClampIMin->IsRedundant(instance, clampIMin))) {
              if (numIClampError) { // separate existing message
                iClampPinStr += ", ";
                ssClampIMax << ", ";
                ssClampIMin << ", ";
              }

              iClampPinStr += rsrcItem.getName().c_str();
              ssClampIMax << clampIMax;
              ssClampIMin << clampIMin;
              ++numIClampError;
            }
          }
        break;
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
          // error change Iclamps if we are currently in forceV
          if (prForceType->IsRedundant(instance, VI_FORCE_V)) {
            const double clampIMax(*clampMaxIter);
            const double clampIMin(*clampMinIter);
            if ((!prClampIMax->IsRedundant(instance, clampIMax)) || (!prClampIMin->IsRedundant(instance, clampIMin))) {
              if (numIClampError) { // separate existing message
                iClampPinStr += ", ";
                ssClampIMax << ", ";
                ssClampIMin << ", ";
              }

              iClampPinStr += rsrcItem.getName().c_str();
              ssClampIMax << clampIMax;
              ssClampIMin << clampIMin;
              ++numIClampError;
            }
          }
          // continue
        case UTL_VI_FORCEV_WITH_RANGE_TASK:
        case UTL_VI_FORCEV_TASK:
        {
          // check forceType and if currently FI give an error
          if (prForceType->IsRedundant(instance, VI_FORCE_I)) {
            if (numForceTypeError) { // separate existing message
              forceTypePinStr += "; ";
              ssForceType << ", ";
            }

            forceTypePinStr += rsrcItem.getName().c_str();
            VI_FORCE_TYPE forceType(prForceType->GetCache(instance));
            switch (forceType) {
              case VI_FORCE_V: ssForceType << "VI_FORCE_V"; break;
              case VI_FORCE_I: ssForceType << "VI_FORCE_I"; break;
              default: ssForceType << "Not Supported"; break;
            }
            ++numForceTypeError;
          }

          // These tasks all have Vforce and Vrange values.
          const double vForce(*forceValueIter);
          const double vRange(*forceRangeIter);
          const RangeInfo &rangeFV(getHwRange(vRange, rangesFV));
          if (!prForceV->IsRedundant(instance, vForce)) {
            if (numForceValueError) { // separate existing message
              forceValuePinStr += ", ";
              ssForceValue << ", ";
            }

            forceValuePinStr += rsrcItem.getName().c_str();
            ssForceValue << vForce;
            ++numForceValueError;
          }
          if (!prForceVRange->IsRedundant(instance, rangeFV.dval)) {
            if (numForceRangeError) { // separate existing message
              forceRangePinStr += ", ";
              ssForceRange << ", ";
            }

            forceRangePinStr += rsrcItem.getName().c_str();
            ssForceRange << rangeFV.dval;
            ++numForceRangeError;
          }
          break;
        }
        default:
          break;
      } // end switch
    } // end loop

    bool ret(true);
    if (numIClampError) {
        ret = false;
        std::string errMsg(/* errHdr + */ "Cannot change IClamp value on a pin that is used by an active waveform.");
        UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
            errMsg.c_str(),
            *prMgr->GetCurrentPins(),
            NO_SITES,
            "Active pin resources", iClampPinStr,
            "IClamp max value per resource", StringS(ssClampIMax.str().c_str()),
            "IClamp min value per resource", StringS(ssClampIMin.str().c_str()),
            __FILE__, __LINE__);
    }

    if (numForceTypeError) {
        ret = false;
        std::string errMsg(/* errHdr + */ "Cannot change Force type on a pin that is used by an active waveform.");
        UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
            errMsg.c_str(),
            *prMgr->GetCurrentPins(),
            NO_SITES,
            "Active pin resources", forceTypePinStr,
            "Force type per resource", StringS(ssForceType.str().c_str()),
            __FILE__, __LINE__);
    }

    if (numForceValueError) {
        ret = false;
        std::string errMsg(/* errHdr + */ "Cannot change ForceV value on a pin that is used by an active waveform.");
        UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
            errMsg.c_str(),
            *prMgr->GetCurrentPins(),
            NO_SITES,
            "Active pin resources", forceValuePinStr,
            "ForceV value per resource", StringS(ssForceValue.str().c_str()),
            __FILE__, __LINE__);
    }

    if (numForceRangeError) {
        ret = false;
        std::string errMsg(/* errHdr + */  "Cannot change ForceV range on a pin that is used by an active waveform.");
        UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
            errMsg.c_str(),
            *prMgr->GetCurrentPins(),
            NO_SITES,
            "Active pin resources", forceRangePinStr,
            "ForceV range per resource", StringS(ssForceRange.str().c_str()),
            __FILE__, __LINE__);
    }
    return ret;
  };

  // - LB_PRESENT behavior same as VI100. HVAUTHZD is not used
  if (val.Task != UTL_VI_SET_ICLAMPS_TASK) {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher push(hwc, pins.GetFilteredTesterBusResource());
    const unsigned statusLbPresent(LbPresentChecker::getInstance().checkLbPresent(hwc));
    if (statusLbPresent) {
      std::ostringstream stm;
      if (statusLbPresent == STATUS_LB_PRESENT_ERR) {
        stm << "LoadBoard error is detected, changing force/clamps is forbidden. Please use VI.ReadAlarms to clear the error.";
      }
      else {
        stm << "LoadBoard error is detected and LoadBoard is not docked, changing force/clamps is forbidden. Please dock the LoadBoard and use VI.ReadAlarms to clear the error.";
      }
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
                      stm.str().c_str(),
                      *prMgr->GetCurrentPins(),
                      NO_SITES,
                      UTL_VOID,
                      __FILE__, __LINE__);
      return false;
    }
  }

  switch (val.Task) {
    // VI.Force (const PinML& pins, const VIForceTypeS& type, const FloatM1D& magnitude, const FloatM1D& range, const FloatM1D& clampMax, const FloatM1D& clampMin)
    // VI.Force (const PinML& pins, const VIForceTypeS& type, const FloatM1D& magnitude, const FloatM1D& range, const FloatM1D& measRange, const FloatM1D& clampMax, const FloatM1D& clampMin, const VIForceControlS& forceControl)
    case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
    {
      const bool isVoidMirng  = val.Imeasrange == UTL_VOID;

      // Call this to check against the pin type constraints:
      if (!prForceV->Validate(pins, val.Vforce)) {
        retState += false;
      }
      if (!prForceVRange->Validate(pins, val.Vrange)) {
        retState += false;
      }
      if (!prClampIMin->Validate(pins, val.Iclampmin)) {
        retState += false;
      }
      if (!prClampIMax->Validate(pins, val.Iclampmax)) {
        retState += false;
      }
      if (!isVoidMirng && !prMeasureIRange->Validate(pins, val.Imeasrange)) {
        retState += false;
      }
      retState += checkAwgIdleForForceV();

      // Check the force value against the range and the clamp spacing:
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter forceIter(val.Vforce, piter);
      utl_IRFloatM1DIter rangeIter(val.Vrange, piter);
      utl_IRFloatM1DIter clampMinIter(val.Iclampmin, piter);
      utl_IRFloatM1DIter clampMaxIter(val.Iclampmax, piter);
      utl_IRFloatM1DIter miRangeIter(val.Imeasrange, piter);
      for (piter = pins.Begin(); !piter.End(); ++piter) {
        double clampMin = *clampMinIter;
        double clampMax = *clampMaxIter;
        const double forceV = *forceIter;
        const double forceRange = *rangeIter;

        retState += checkBandwidth(piter);
        retState += checkMinAndMaxClamp(clampMin, clampMax, piter);
        if (isVoidMirng) {
          retState += checkMIRange(clampMin, clampMax, piter);
        } else {
          double mIrange = *miRangeIter;
          retState += checkMIRange(clampMin, clampMax, piter, &mIrange);
        }
        retState += checkRails(forceV, piter);
        retState += checkForceRange(forceV, forceRange, piter);
        retState += checkIsSlave(false, piter);

        // check if 30A mode is available when clamp exceeds 5A
        const double gangMultiplier = channelGangMgr.getGangMultiplier(piter->GetTesterBusResourceItem());
        if (std::max(-clampMin, clampMax) > rangesFI[FI_RANGE_5A].dval * gangMultiplier) {
          retState += check30AmodeAvailable(piter, prConnectSetup, prRailsMode);
        }
        // check clamps limits within pluse/continuous mode when clamp not exceed 5A
        else {
          retState += checkClampsILimits(clampMin, clampMax, forceV, piter);
        }
      }
      break;
    }
    // VI.ForceV (const PinML& pins, const FloatM1D& voltage, const FloatM1D& range)
    case UTL_VI_FORCEV_WITH_RANGE_TASK: 
    {
      if (!prForceVRange->Validate(pins, val.Vrange)) {
        return false;
      }
      if (!prForceV->Validate(pins, val.Vforce)) {
        return false;
      }
      retState += checkAwgIdleForForceV();

      // Check the force value againval the range:
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fvIter(val.Vforce, piter);
      utl_IRFloatM1DIter frIter(val.Vrange, piter);
      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const double forceV = *fvIter;
        const double forceRange = *frIter;

        retState += checkBandwidth(piter);
        retState += checkRails(forceV, piter);
        retState += checkForceRange(forceV, forceRange, piter);
        retState += checkIsSlave(false, piter);
      }
      break;
    }
    // VI.ForceV (const PinML& pins, const FloatM1D& voltage)
    case UTL_VI_FORCEV_TASK: 
    {
      if (!prForceV->Validate(pins, val.Vforce)) {
        return false;
      }
      retState += checkAwgIdleForForceV();

      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fviter(val.Vforce, piter);
      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const double forceV = *fviter;

        retState += checkBandwidth(piter);
        retState += checkRails(forceV, piter);
        retState += checkIsSlave(false, piter);
      }
      break;
    }
    // VI.SetClampsI(const PinML& pins, const FloatM1D& clampMax, const FloatM1D& clampMin)
    case UTL_VI_SET_ICLAMPS_TASK:
    {
      // Call this to check against the pin type constraints:
      if (!prClampIMin->Validate(pins, val.Iclampmin)) {
        return false;
      }
      if (!prClampIMax->Validate(pins, val.Iclampmax)) {
        return false;
      }
      retState += checkAwgIdleForForceV();

      utl_IPinMLIter piter;
      utl_IRFloatM1DIter cmniter(val.Iclampmin, piter);
      utl_IRFloatM1DIter cmxiter(val.Iclampmax, piter);

      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const double clampMin = *cmniter;
        const double clampMax = *cmxiter;

        retState += checkMinAndMaxClamp(clampMin, clampMax, piter);
        retState += checkMIRange(clampMin, clampMax, piter);
        retState += checkIsSlave(true, piter);

        const double gangMultiplier = channelGangMgr.getGangMultiplier(piter->GetTesterBusResourceItem());
        if (std::max(-clampMin, clampMax) > rangesFI[FI_RANGE_5A].dval * gangMultiplier) {
          retState += check30AmodeAvailable(piter, prConnectSetup, prRailsMode);
        }
      }
      break;
    }
    default:
      UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
        "Unsupported API (VI.Force/ForceV)", 
        NO_SITES,
        UTL_VOID,
        __FILE__, __LINE__);
      retState += false;
  }
  return retState.isNoError();
}

void HCVI_PR_FORCEV_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  Profiler p ("HCVI_PR_FORCEV_SETUP::Write");
  const UTL_VI_FORCEV_SETUP_STRUCT& val(static_cast<const UTL_VI_FORCEV_SETUP_STRUCT&>(value));
  double settlingTime(0.0);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  switch (val.Task) {
    case UTL_VI_FORCEV_TASK:
    {
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fvIter(val.Vforce, piter);

      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const int instance = piter->GetInstance();
        const double vforce = *fvIter;
        const double vrange = getActualRange(vforce, 1, rangesFV);
        double clampMin = prClampIMin->GetCache(instance);
        double clampMax = prClampIMax->GetCache(instance);
        setForceVWithIClamps(*piter, vforce, vrange, clampMin, clampMax, settlingTime, reg);
      }
      break;
    }
    case UTL_VI_FORCEV_WITH_RANGE_TASK:
    {
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fvIter(val.Vforce, piter);
      utl_IRFloatM1DIter frIter(val.Vrange, piter);

      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const int instance = piter->GetInstance();
        const double vforce = *fvIter;
        const double vrange = getActualRange(*frIter, 1, rangesFV);
        double clampMin = prClampIMin->GetCache(instance);
        double clampMax = prClampIMax->GetCache(instance);
        setForceVWithIClamps(*piter, vforce, vrange, clampMin, clampMax, settlingTime, reg);
      }
      break;
    }
    // VI.Force (const PinML& pins, const VIForceTypeS& type, const FloatM1D& magnitude, const FloatM1D& range, const FloatM1D& clampMax, const FloatM1D& clampMin)
    // VI.Force (const PinML& pins, const VIForceTypeS& type, const FloatM1D& magnitude, const FloatM1D& range, const FloatM1D& measRange, const FloatM1D& clampMax, const FloatM1D& clampMin, const VIForceControlS& forceControl)
    case UTL_VI_FORCEV_WITH_CLAMPS_TASK: {
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fvIter(val.Vforce, piter);
      utl_IRFloatM1DIter frIter(val.Vrange, piter);
      utl_IRFloatM1DIter cminIter(val.Iclampmin, piter);
      utl_IRFloatM1DIter cmaxIter(val.Iclampmax, piter);

      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const double vforce = *fvIter;
        const double vrange = *frIter;
        double clampMin = *cminIter;
        double clampMax = *cmaxIter;
        setForceVWithIClamps(*piter, vforce, vrange, clampMin, clampMax, settlingTime, reg);
      }
      break;
    }
    case UTL_VI_SET_ICLAMPS_TASK: {
      // TODO: Revisit this and other pinIter once we start the benchmark
      // The choices are to use serializer, write register with pin iteration as forward or reverse iteration
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter cmniter (val.Iclampmin, piter);
      utl_IRFloatM1DIter cmxiter (val.Iclampmax, piter);

      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const int instance(piter->GetInstance());
        const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());

        // Get the clamps and range:
        const double clampMin = *cmniter;
        const double clampMax = *cmxiter;
        const double rangeMI  = prMeasureIRange->GetCache(instance);
        const bool isRangeMIChanged   = rangeMI != prevRangeMI; //compare this with internally saved value to force register write again when it is not equal as saved value
        const bool isClampMinChanged  = !prClampIMin->IsRedundant (instance, clampMin);
        const bool isClampMaxChanged  = !prClampIMax->IsRedundant (instance, clampMax);

        if (prForceType->GetCache(instance) != VI_FORCE_V) {
          prClampIMin->SetCache(instance, clampMin);
          prClampIMax->SetCache(instance, clampMax);

          // The IsRedundant check in Force I/V skips register writes when cache values are unchanged
          // SetCacheDirty below ensures the next Force call reapplies the clamp values to the firmware.
          prClampIMin->SetCacheDirty(instance);
          prClampIMax->SetCacheDirty(instance);
        }
        else if (isRangeMIChanged || isClampMinChanged || isClampMaxChanged) {
          int gangMultiplier(1);
          Core::Resource expandedRsrc;
          if (ChannelGangMgr::getReference().isGanged(rsrcItem)) {
            channelGangMgr.expandRsrc(expandedRsrc, rsrcItem);
            gangMultiplier = channelGangMgr.getGangMultiplier(rsrcItem);
          }
          else {
            expandedRsrc += rsrcItem;
          }

          // Set clamps
          for (Core::SegmentRsrcIter segItr(expandedRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(expandedRsrc);
            clampISetup(rangeMI, clampMin, clampMax, isRangeMIChanged, isClampMinChanged, isClampMaxChanged, reg, instance);
          }

          const double perChannelclampIMin = clampMin / gangMultiplier;
          const double perChannelclampIMax = clampMax / gangMultiplier;
          const double perChannelIRange = rangeMI / gangMultiplier;
          prPerChannelClampIMin->SetCache(instance, perChannelclampIMin);
          prPerChannelClampIMax->SetCache(instance, perChannelclampIMax);
          prPerChannelIRange->SetCache(instance, perChannelIRange);
        }
      }
      break;
    }
    default:
      break; //This case will bever be reached. Validate will report an error first
  }

  if (settlingTime != 0) {
    delayMgr->QueueSystemDelay(settlingTime); // s
  }
}

void HCVI_PR_FORCEV_SETUP::setProperties(UTL_PROPERTY_MANAGER const *lprMgr, UTL_DELAY_MANAGER *ldelayMgr, HCVI_PR_FLOAT_MUX_PM1D *lprForceV, HCVI_PR_FLOAT_MUX_PM1D *lprForceVRange, HCVI_PR_FORCE_TYPE *lprForceType, HCVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange, HCVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange, HCVI_PR_FLOAT_MUX_PM1D *lprClampIMin, HCVI_PR_FLOAT_MUX_PM1D *lprClampIMax, HCVI_PR_GATE_STATE *lprGateState, HCVI_PR_CONFIG_MODE *lprConfigMode, HCVI_PR_BANDWIDTH_FREQUENCY *lprBandwidthFrequency, UTL_PROPERTY_BOOL_MUX_PM1D *lprRailsAutoEnabled, HCVI_PR_FLOAT_MUX_PM1D *lprVrailMin, HCVI_PR_FLOAT_MUX_PM1D *lprVrailMax, HCVI_PR_RAILS_MODE *lprRailsMode, HCVI_PR_RAILSV_SETUP *lprRailsVSetup, HCVI_PR_AMMETER_COMPENSATION *lprAmmeterCompensation, UTL_PROPERTY_FLOAT_MUX_PM1D *lprChannelForceV, UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMin, UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMax, UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelIRange, HCVI_PR_CONNECT_SETUP *lprConnectSetup, HCVI_PR_HS_CONNECT_MODE *lprHSConnectMode, HCVI_PR_FLOAT_MUX_PM1D *lprContinuousCurrentLimit)
{
  prMgr = lprMgr;
  delayMgr = ldelayMgr;
  prForceV = lprForceV;
  prForceVRange = lprForceVRange;
  prForceType = lprForceType;
  prMeasureVRange = lprMeasureVRange;
  prMeasureIRange = lprMeasureIRange;
  prClampIMin = lprClampIMin;
  prClampIMax = lprClampIMax;
  prGateState = lprGateState;
  prConfigMode = lprConfigMode;
  prBandwidthFrequency = lprBandwidthFrequency;
  prRailsAutoEnabled = lprRailsAutoEnabled;
  prVrailMin = lprVrailMin;
  prVrailMax = lprVrailMax;
  prRailsMode = lprRailsMode;
  prRailsVSetup = lprRailsVSetup;
  prAmmeterCompensation = lprAmmeterCompensation;
  prChannelForceV = lprChannelForceV;
  prPerChannelClampIMin = lprPerChannelClampIMin;
  prPerChannelClampIMax = lprPerChannelClampIMax;
  prPerChannelIRange = lprPerChannelIRange;
  prConnectSetup = lprConnectSetup;
  prHSConnectMode = lprHSConnectMode;
  prContinuousCurrentLimit = lprContinuousCurrentLimit;
}

void HCVI_PR_FORCEV_SETUP::setForceVWithIClamps(const utl_PinSRec& pinSRec, const double vforce, const double vrange, const double clampMin, const double clampMax, double &settlingTime, Core::Register &reg)
{
  const int instance(pinSRec.GetInstance());
  const double rangeMI = prMeasureIRange->GetCache(instance);
  const bool isRangeMIChanged   = rangeMI != prevRangeMI; //compare this with internally saved value to force register write again when it is not equal as saved value
  const bool isClampMinChanged  = !prClampIMin->IsRedundant (instance, clampMin);
  const bool isClampMaxChanged  = !prClampIMax->IsRedundant (instance, clampMax);
  const Core::ResourceItem &rsrcItem(pinSRec.GetTesterBusResourceItem());

  if (!prForceV->IsRedundant(instance, vforce) || !prForceVRange->IsRedundant (instance, vrange) || prForceType->GetCache(instance) != VI_FORCE_V || isRangeMIChanged || isClampMinChanged || isClampMaxChanged)
  {
    int gangMultiplier(1);
    Core::Resource expandedRsrc;
    if (channelGangMgr.isGanged(rsrcItem)) {
      channelGangMgr.expandRsrc(expandedRsrc, rsrcItem);
      gangMultiplier = channelGangMgr.getGangMultiplier(rsrcItem);
    }
    else {
      expandedRsrc += rsrcItem;
    }

    // Set clamps
    reg.setResource(rsrcItem);
    clampISetup(rangeMI, clampMin, clampMax, isRangeMIChanged, isClampMinChanged, isClampMaxChanged, reg, instance);

    const double perChannelClampIMax(clampMax / gangMultiplier);
    const double perChannelClampIMin(clampMin / gangMultiplier);
    const double perChannelIRange(rangeMI / gangMultiplier);
    if (!prPerChannelClampIMax->IsRedundant(instance, perChannelClampIMax) || !prPerChannelClampIMin->IsRedundant(instance, perChannelClampIMin) || !prPerChannelIRange->IsRedundant(instance, perChannelIRange)) {
      prPerChannelClampIMax->SetCache(instance, perChannelClampIMax);
      prPerChannelClampIMin->SetCache(instance, perChannelClampIMin);
      prPerChannelIRange->SetCache(instance, perChannelIRange);
    }
    // Set force
    forceVSetup(pinSRec, expandedRsrc, vforce, vrange, gangMultiplier, reg);
    // Update settling time
    const double vforceOld = prForceV->GetCache(instance);
    const double bandwidth = prBandwidthFrequency->GetCache(instance);
    if (prGateState->GetCache(instance) == VI_GATE_ON) {
      const HCVICompensationMap& pCompMap = HCVICompensationMap::getInstance();
      const double settlingTimeTemp(pCompMap.getFVSettlingTime(vforce, vforceOld, bandwidth, vrange, perChannelIRange));

      if (settlingTime < settlingTimeTemp) {
        settlingTime = settlingTimeTemp;
      }
    }
  }
  // check the HW state for Ammeter Compensation
  else if (prAmmeterCompensation->getHwState(instance) != prAmmeterCompensation->GetCache(instance))
  {
    reg.setResource(rsrcItem);
    reg.write(CH_FMODE, (prAmmeterCompensation->GetCache(instance) ? (CH_FMODE_AC_WE | CH_FMODE_AC) : CH_FMODE_AC_WE));
    prAmmeterCompensation->setHwState(instance, prAmmeterCompensation->GetCache(instance)); // update the HW state
  }
}

void HCVI_PR_FORCEV_SETUP::forceVSetup(const utl_PinSRec &pinSRec, Core::Resource &expandedRsrc, const double vforce, const double vrange, const int gangMultiplier, Core::Register& reg) const 
{
  const Core::ResourceItem &rsrcItem(pinSRec.GetTesterBusResourceItem());
  const int instance(pinSRec.GetInstance());
  Core::Resource expandRsrc;
  if (channelGangMgr.isGanged(rsrcItem)) {
    channelGangMgr.expandRsrc(expandRsrc, rsrcItem);
  }
  else {
    expandRsrc += rsrcItem;
  }

  // Set Rails
  const bool isPulseMode(prConfigMode->GetCache(instance) == VI_CONFIG_PULSED);
  prRailsVSetup->writePulseMode(expandRsrc, isPulseMode);
  if (prRailsAutoEnabled->GetCache(instance)) {
    prRailsVSetup->setPowerRails(rsrcItem, vforce, vforce);
  }

  RangeInfo const &rangeFV(getHwRange(vrange, rangesFV));
  // calData for specific board
  HCVICalData const &calData(HCVICalData::reference(rsrcItem.getInstrInfo(), Core::InstrCal::READONLY_CAL));
  Core::InstrCal::DArray const &coeffFv(calData.dac.fv);

  const int masterChan = rsrcItem2RelativeChannel(rsrcItem); // 0-based channel index
  int inst(instance);
  // expanded rsrcs in board
  for (Core::RsrcItemIter rItr(expandedRsrc); !rItr.atEnd(); ++rItr, inst += NUM_RESOURCES_PER_CHANNEL_HCVI) {
    const Core::ResourceItem &rItem(rItr.getResourceItem());
    const int chan = rsrcItem2RelativeChannel(rItem); // 0-based channel index
    // per-channel cal coeffs
    Cosmos::ConstArrayOfDouble const& calCoeffFv = calData.useDefaults[HCVICalData::HCVI_FV] ? coeffFv.getDefault() : coeffFv.getElement()[rangeFV.calIdx][chan].getDArray();

    reg.setResource(rItem);
    if (gangMultiplier > 1) {
      // handle when the last mode is FI & ganging mode
      // nothing to do for bw freq
      reg.write(CH_FDAC, CH_FDAC_F_DATA & (d2uFDAC(0.0, calCoeffFv, rangeFV.lsb) << CH_FDAC_F_DATA_OFFSET));
      reg.write(CH_FMODE, CH_FMODE_LD);
      if (chan != masterChan) { // handle the slave channels only
        reg.write(CH_GATE_OFF, CH_GATE_OFF_IS_WE | CH_GATE_OFF_IS);
        const unsigned masterBit(masterChan + 1);
        switch (chan) {
        case 1: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH2MSTR_WE | masterBit << RLY_I_SHARE_CH2MSTR_OFFSET); break; // SEG1
        case 2: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH1MSTR_WE | masterBit << RLY_I_SHARE_CH1MSTR_OFFSET); break; // SEG2
        case 3: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH2MSTR_WE | masterBit << RLY_I_SHARE_CH2MSTR_OFFSET); break; // SEG2
        case 0: // can never be a slave channel // SEG1
        default:
          break;
        }
      }
    }

    reg.write(CH_FDAC, CH_FDAC_F_DATA & (d2uFDAC(vforce, calCoeffFv, rangeFV.lsb) << CH_FDAC_F_DATA_OFFSET));
    unsigned int rangeRegVal(rangeFV.uval);
    rangeRegVal |= (!prAmmeterCompensation->GetCache(inst)) ? CH_FMODE_AC_WE : (CH_FMODE_AC_WE | CH_FMODE_AC);
    rangeRegVal |= CH_FMODE_LD; // load setting
    reg.write(CH_FMODE, rangeRegVal);

    prChannelForceV->SetCache(inst, vforce);
    // store the HW state
    prAmmeterCompensation->setHwState(inst, prAmmeterCompensation->GetCache(inst));
  }

  prForceV->SetCache(instance, vforce);
  prForceVRange->SetCache(instance, vrange);
  prForceType->SetCache(instance, VI_FORCE_V);
}

void HCVI_PR_FORCEV_SETUP::updateFwClampIwithNewMeasureIRange(const double newPromotedRangeMI, Core::Register& reg, const int instance)
{
  // - The following code is extracted from HCVI_PR_FORCEV_SETUP::clampISetup()
  // - Since MeasureIRange is going to be updated, the clampI DAC value should be updated as well.
  // - caller should ensure the reg is set to correct resource with or without ganging

  // CDAC !R1/R1 are independent and do not need to always be written together if no change
  // For clampsI, need to consider rangeMI change even when clamps value is same
  RangeCalInfo const &rangeCI(getHwRange(newPromotedRangeMI, rangesCI));
  // clamp dac need to be updated when range/value is changed
  const double clampMin = prClampIMin->GetCache(instance);
  const double clampMax = prClampIMax->GetCache(instance);
  reg.write(CH_CDAC, d2uCDAC(-clampMin, rangeCI));
  reg.write(CH_CDAC, CH_CDAC_R1 | d2uCDAC(clampMax, rangeCI));
  // not write FI range register under VI_MODE_VM
  int portAInstance(instance), portBInstance(instance), portABInstance(instance);
  unsigned int rangeRegVal(CH_FMODE_LD);
  getRelativePortsInstance(instance, portAInstance, portBInstance, portABInstance);
  if (prHSConnectMode->GetCache(portAInstance) != VI_MODE_VM && prHSConnectMode->GetCache(portBInstance) != VI_MODE_VM && prHSConnectMode->GetCache(portABInstance) != VI_MODE_VM) {
    rangeRegVal |= rangeCI.uval;
  }
  reg.write(CH_FMODE, rangeRegVal); // Always update FMODE on range change
}

void HCVI_PR_FORCEV_SETUP::clampISetup(const double rangeMI, const double clampMin, const double clampMax, const bool isRangeMIChanged, const bool isClampMinChanged, const bool isClampMaxChanged, Core::Register &reg, const int instance)
{
  const double chanForceV(prChannelForceV->GetCache(instance));
  double clampMinLimited = clampMin;
  double clampMaxLimited = clampMax;
  double continuousCurrentMin, continuousCurrentMax;
  prContinuousCurrentLimit->GetConstraints(continuousCurrentMin, continuousCurrentMax);

  if (prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS) { 
    if (chanForceV > 0.1) 
      clampMinLimited = (clampMin < continuousCurrentMin) ? continuousCurrentMin: clampMin;
    else
      clampMinLimited = (clampMin < -continuousCurrentMax) ? -continuousCurrentMax : clampMin;
    if (chanForceV < -0.1)
      clampMaxLimited = (clampMax > -continuousCurrentMin) ? -continuousCurrentMin : clampMax;
    else
      clampMaxLimited = (clampMax > continuousCurrentMax) ? continuousCurrentMax : clampMax;
  }

  // CDAC !R1/R1 are independent and do not need to always be written together if no change
  // For clampsI, need to consider rangeMI change even when clamps value is same
  RangeCalInfo const &rangeCI(getHwRange(rangeMI, rangesCI));
  // clamp dac need to be updated when range/value is changed
  if (isRangeMIChanged || isClampMinChanged) {
    reg.write(CH_CDAC, d2uCDAC(-clampMinLimited, rangeCI));
    prClampIMin->SetCache(instance, clampMin);  // input clampMin, not clampMinLimited
  }
  if (isRangeMIChanged || isClampMaxChanged) {
    reg.write(CH_CDAC, CH_CDAC_R1 | d2uCDAC(clampMaxLimited, rangeCI));
    prClampIMax->SetCache(instance, clampMax);
  }

  // check if range changed
  if (isRangeMIChanged || isClampMinChanged || isClampMaxChanged) {
    // not write FI range register under VI_MODE_VM
    int portAInstance(instance), portBInstance(instance), portABInstance(instance);
    unsigned int rangeRegVal(CH_FMODE_LD);
    getRelativePortsInstance(instance, portAInstance, portBInstance, portABInstance);
    if (prHSConnectMode->GetCache(portAInstance) != VI_MODE_VM && prHSConnectMode->GetCache(portBInstance) != VI_MODE_VM && prHSConnectMode->GetCache(portABInstance) != VI_MODE_VM) {
      rangeRegVal |= rangeCI.uval;
    }
    reg.write(CH_FMODE, rangeRegVal); // Always update FMODE on range change

    if (isRangeMIChanged) {
      prevRangeMI = rangeMI;
    }
  }
}

void HCVI_PR_FORCEV_SETUP::init(Core::HWContext &hwc)
{
  // This method is to reset the registers and caches relevant to connect activities.
  // list of registers
  // CH_FDAC, CH_FMODE, CH_MMODE
  const RangeInfo &rangeFVdef(getHwRange(prForceVRange->GetInitValue(), rangesFV)); //default FVRange
  const RangeCalInfo &rangeCIdef(getHwRange(prMeasureIRange->GetInitValue(), rangesCI)); //default IRange
  const HwMVRangeInfo rangeMVdef(prMeasureVRange->GetInitValue());
  Core::Register &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    Core::Resource segRsrc(*segItr);
    for (Core::RsrcItemIter rItr(segRsrc); !rItr.atEnd(); ++rItr) {
      const Core::ResourceItem &rItem(rItr.getResourceItem());
      const int chan = rsrcItem2RelativeChannel(rItem); // 0-based channel index
      // calData for specific board
      HCVICalData const &calData(HCVICalData::reference(rItem.getInstrInfo(), Core::InstrCal::READONLY_CAL));
      Core::InstrCal::DArray const &coeffFv(calData.dac.fv);
      // per-channel cal coeffs
      Cosmos::ConstArrayOfDouble const& calCoeffFv = calData.useDefaults[HCVICalData::HCVI_FV] ? coeffFv.getDefault() : coeffFv.getElement()[rangeFVdef.calIdx][chan].getDArray();
      reg.setResource(rItem);
      reg.write(CH_FDAC, CH_FDAC_F_DATA & (d2uFDAC(0.0, calCoeffFv, rangeFVdef.lsb) << CH_FDAC_F_DATA_OFFSET)); //FV 0V
      
      // consider ganging for some caches
      const int gangFactor(ChannelGangMgr::getReference().getGangMultiplier(rItem));
      const int instance(getInstanceFromRsrcItem(rItem));
      prClampIMin->SetCache(instance, prClampIMin->GetInitValue() * gangFactor);
      prClampIMin->SetCacheDirty(instance);
      prClampIMax->SetCache(instance, prClampIMax->GetInitValue() * gangFactor);
      prClampIMax->SetCacheDirty(instance);
      prPerChannelClampIMin->SetCache(instance, prPerChannelClampIMin->GetInitValue() * gangFactor);
      prPerChannelClampIMax->SetCache(instance, prPerChannelClampIMax->GetInitValue() * gangFactor);
      prForceV->SetCache(instance, prForceV->GetInitValue());
      prForceVRange->SetCache(instance, prForceVRange->GetInitValue());
      prMeasureVRange->SetCache(instance, prMeasureVRange->GetInitValue());
      prForceType->SetCache(instance, prForceType->GetInitValue());
      prPerChannelIRange->SetCache(instance, prPerChannelIRange->GetInitValue());
    }
    reg.setResource(segRsrc);
    reg.write(CH_MMODE, CH_MMODE_MEAS_GAIN_WE | (rangeMVdef.getRegVal() << CH_MMODE_MEAS_GAIN_OFFSET));
    reg.write(CH_FMODE, CH_FMODE_LD |
                        CH_FMODE_AC_WE | (CH_FMODE_AC & (CH_FMODE_AC_RESET << CH_FMODE_AC_OFFSET)) | //Set AC mode to default
                        CH_FMODE_BW_MUX_WE | (CH_FMODE_BW_MUX & (CH_FMODE_BW_MUX_RESET << CH_FMODE_BW_MUX_OFFSET)) | //Set bandwidth 5k
                        rangeCIdef.uval |
                        rangeFVdef.uval);
  }
}

HCVI_PR_FORCEI_SETUP::HCVI_PR_FORCEI_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prMgr(nullptr),
  prConfigMode(nullptr),
  prClampVMin(nullptr),
  prClampVMax(nullptr),
  prForceType(nullptr),
  prForceI(nullptr),
  prForceIRange(nullptr),
  prMeasureVRange(nullptr),
  prVrailMin(nullptr),
  prVrailMax(nullptr),
  prPrepareMeasureVrange(nullptr),
  prMeasureIRange(nullptr),
  prRailsAutoEnabled(nullptr),
  prAmmeterCompensation(nullptr),
  prMeasureType(nullptr),
  prRailsVSetup(nullptr),
  prConnectSetup(nullptr),
  prRailsMode(nullptr),
  prPerChannelClampVMin(nullptr),
  prPerChannelClampVMax(nullptr)
{
  // Intentionally left blank
}

bool HCVI_PR_FORCEI_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  Profiler profiler("HCVI_PR_FORCEI_SETUP::Validate");
  const UTL_VI_FORCEI_SETUP_STRUCT& val(static_cast<const UTL_VI_FORCEI_SETUP_STRUCT&>(value));

  auto checkConfigMode = [&](const utl_IPinMLIter &pinItr) -> bool {
    if (prConfigMode->GetCache(pinItr->GetInstance()) == VI_CONFIG_CONTINUOUS) {
      UTL_ReportError(UTL_ERR_INVALID_PIN, 
                      "Can not force current while pin is in voltage supply mode", 
                      *pinItr, 
                      "Mode", VIConfigModeS(VI_CONFIG_CONTINUOUS), 
                      __FILE__, __LINE__);
      return false;
    }
    return true;
  };

  auto checkVClampsWithRails = [&](const utl_IPinMLIter &pinItr, double clampMax = UTL_VOID_VALUE, double clampMin = UTL_VOID_VALUE) -> bool {
    double vRailMin;
    double vRailMax;
    const int instance(pinItr->GetInstance());
    if (!prRailsAutoEnabled->GetCache(instance)) {
      vRailMin = prVrailMin->GetCache(instance);
      vRailMax = prVrailMax->GetCache(instance);
    }
    else {
      prVrailMax->GetMaxConstraints(vRailMax);
      prVrailMin->GetMinConstraints(vRailMin);
    }
    
    if (clampMax == UTL_VOID_VALUE) {
      clampMax = prClampVMax->GetCache(instance);
      }
    if (clampMin == UTL_VOID_VALUE) {
      clampMin = prClampVMin->GetCache(instance);
    }

    if (clampMin < vRailMin || clampMax > vRailMax) {
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                      "Voltage clamps out of rails range.", 
                      *pinItr,
                      "Maximum clamp", addUnitForVIvalue(clampMax, "V"),
                      "Minimum clamp", addUnitForVIvalue(clampMin, "V"),
                      "Maximum rail",  addUnitForVIvalue(vRailMax, "V"),
                      "Minimum rail",  addUnitForVIvalue(vRailMin, "V"), 
                      __FILE__, __LINE__);
      return false;
    }
    return true;
  };

  auto checkClampsVWithinMeasureVRange = [this](const utl_IPinMLIter &pinItr, const UTL_VI_FORCEI_SETUP_TASK task, const double clampMax = UTL_VOID_VALUE, const double clampMin = UTL_VOID_VALUE) -> bool {
    bool isNewMeasVrngGiven = false;
    const int instance(pinItr->GetInstance());
    
    //only need to run this validation for this specific case
    if (task == UTL_VI_FORCEI_WITH_CLAMPS_TASK ||
        task == UTL_VI_FORCEI_WITH_RANGE_TASK  ||
        task == UTL_VI_FORCEI_TASK             ||
        (task == UTL_VI_SET_VCLAMPS_TASK && prForceType->IsRedundant(instance, VI_FORCE_I)) ||
        prHSConnectMode->IsRedundant(instance, VI_MODE_VM) || prGateState->IsRedundant(instance, VI_GATE_OFF_HIZ)) { //is in FORCE_I

      if ( task == UTL_VI_FORCEI_WITH_CLAMPS_TASK ) {
        // validate using the promoted (new - if it was provided) user specified Measure Vrange
        // prPrepareMeasureVrange value is passed from another property and cannot be checked using isRedundant
        // it needs to be checked using cache != init
        isNewMeasVrngGiven = (prPrepareMeasureVrange->getCache(instance) != prPrepareMeasureVrange->getInitValue());
      }

      const double measureVrange(isNewMeasVrngGiven     ? HwMVRangeInfo(prPrepareMeasureVrange->getCache(instance)).getRange() 
                                                        : prMeasureVRange->GetCache(instance));
      const double maxVClamp(clampMax != UTL_VOID_VALUE ? clampMax : prClampVMax->GetCache(instance));
      const double minVClamp(clampMin != UTL_VOID_VALUE ? clampMin : prClampVMin->GetCache(instance));

      // If the requested voltage clamps exceed the measure voltage range an error will be reported and the hardware state will not be changed.
      if ((maxVClamp > (measureVrange + EPSILON)) || (fabs(minVClamp) > (measureVrange + EPSILON))) {
        UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                        "VClamp values should be within the MeasureVrange",
                        *pinItr,
                        "Minimum Vclamp value", addUnitForVIvalue(minVClamp, "V"),
                        "Maximum Vclamp value", addUnitForVIvalue(maxVClamp, "V"),
                        "Measure Vrange value", addUnitForVIvalue(measureVrange , "V"),
                        __FILE__, __LINE__);
        return false;
      }
    }
    return true;
  };

  auto checkForceValueAgainstRange = [] (const utl_IPinMLIter &pinItr, const double iForce, const double iRange) -> bool {
    if (fabs(iForce) > fabs(iRange)) {
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                      "Force current can't be greater than range.", 
                      *pinItr, 
                      "Value", addUnitForVIvalue(iForce, "A"), 
                      "Range", addUnitForVIvalue(iRange, "A"), 
                      __FILE__, __LINE__);
      return false;
      }
    return true;
  };

  auto checkSlaveChannel = [] (const utl_IPinMLIter &pinItr, bool isSetClamps = false) -> bool {
    bool isNoGangAtAll(ChannelGangMgr::getReference().isNotGangedAtAll());
    if (!isNoGangAtAll && !ChannelGangMgr::getReference().isMaster(pinItr->GetTesterBusResourceItem())) {
      std::ostringstream stm;
      if (isSetClamps) {
        stm << "non-master channel can't be used for SetClamp API in ganging mode";
      }
      else {
        stm << "It is not allowed to force current on non-master pin.";
      }
      UTL_ReportError(UTL_ERR_INVALID_PIN, 
                      stm.str().c_str(),
                      *pinItr, 
                      UTL_VOID, 
                      __FILE__, __LINE__);
      return false;
    }
    return true;
  };

  auto checkAwgIdleForForceI = [&val, &pins, this] () -> bool {
    Core::Resource const &rsrcs = pins.GetFilteredTesterBusResource();
    Core::Resource busyRsrcs = detectAllAwgBusyRsrcs(rsrcs);
    Core::Resource concernedRsrc(rsrcs);
    concernedRsrc &= busyRsrcs;

    if (concernedRsrc.empty()) {
        return true;
    }

    unsigned numVClampError(0);
    unsigned numForceTypeError(0);
    unsigned numForceValueError(0);
    unsigned numForceRangeError(0);
    StringS vClampPinStr;
    StringS forceTypePinStr;
    StringS forceValuePinStr;
    StringS forceRangePinStr;
    std::ostringstream ssClampVMax;
    std::ostringstream ssClampVMin;
    std::ostringstream ssForceType;
    std::ostringstream ssForceValue;
    std::ostringstream ssForceRange;

    utl_IPinMLIter pinIter = pins.Begin();
    utl_IRFloatM1DIter forceValueIter(val.Iforce, pinIter);
    utl_IRFloatM1DIter forceRangeIter(val.Irange, pinIter);
    utl_IRFloatM1DIter clampMinIter(val.Vclampmin, pinIter);
    utl_IRFloatM1DIter clampMaxIter(val.Vclampmax, pinIter);
    for (; !pinIter.End(); ++pinIter ) {
      const Core::ResourceItem& rsrcItem(pinIter->GetTesterBusResourceItem());
      if (concernedRsrc.isExclusive(rsrcItem)) continue; // skip irrelevant pin

      const int instance(pinIter->GetInstance());
      switch (val.Task) {
        case UTL_VI_SET_VCLAMPS_TASK:
          // error change Vclamps if we are currently in forceI
          if (prForceType->IsRedundant(instance, VI_FORCE_I)) {
            const double ClampVMax(*clampMaxIter);
            const double ClampVMin(*clampMinIter);
            if ((!prClampVMax->IsRedundant(instance, ClampVMax)) || (!prClampVMin->IsRedundant(instance, ClampVMin))) {
              if (numVClampError) { // separate existing message
                vClampPinStr += ", ";
                ssClampVMax << ", ";
                ssClampVMin << ", ";
              }

              vClampPinStr += rsrcItem.getName().c_str();
              ssClampVMax << ClampVMax;
              ssClampVMin << ClampVMin;
              ++numVClampError;
            }
          }
        break;
        case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
          // error change Vclamps if we are currently in forceI
          if (prForceType->IsRedundant(instance, VI_FORCE_I)) {
            const double ClampVMax(*clampMaxIter);
            const double ClampVMin(*clampMinIter);
            if ((!prClampVMax->IsRedundant(instance, ClampVMax)) || (!prClampVMin->IsRedundant(instance, ClampVMin))) {
              if (numVClampError) { // separate existing message
                vClampPinStr += ", ";
                ssClampVMax << ", ";
                ssClampVMin << ", ";
              }

              vClampPinStr += rsrcItem.getName().c_str();
              ssClampVMax << ClampVMax;
              ssClampVMin << ClampVMin;
              ++numVClampError;
            }
          }
          // continue
        case UTL_VI_FORCEI_WITH_RANGE_TASK:
        case UTL_VI_FORCEI_TASK:
        {
          // check forceType and if currently FV give an error
          if (prForceType->IsRedundant(instance, VI_FORCE_V)) {
            if (numForceTypeError) { // separate existing message
              forceTypePinStr += "; ";
              ssForceType << ", ";
            }

            forceTypePinStr += rsrcItem.getName().c_str();
            VI_FORCE_TYPE forceType(prForceType->GetCache(instance));
            switch (forceType) {
              case VI_FORCE_V: ssForceType << "VI_FORCE_V"; break;
              case VI_FORCE_I: ssForceType << "VI_FORCE_I"; break;
              default: ssForceType << "Not Supported"; break;
            }
            ++numForceTypeError;
          }

          // These tasks all have Vforce and Vrange values.
          const double iForce(*forceValueIter);
          const double iRange(*forceRangeIter);
          const RangeInfo &rangeFI(getHwRange(iRange, rangesFI));
          if (!prForceI->IsRedundant(instance, iForce)) {
            if (numForceValueError) { // separate existing message
              forceValuePinStr += ", ";
              ssForceValue << ", ";
            }

            forceValuePinStr += rsrcItem.getName().c_str();
            ssForceValue << iForce;
            ++numForceValueError;
          }
          if (!prForceIRange->IsRedundant(instance, rangeFI.dval)) {
            if (numForceRangeError) { // separate existing message
              forceRangePinStr += ", ";
              ssForceRange << ", ";
            }

            forceRangePinStr += rsrcItem.getName().c_str();
            ssForceRange << rangeFI.dval;
            ++numForceRangeError;
          }
          break;
        }
        default:
          break;
      } // end switch
    } // end loop

    bool ret(true);
    if (numVClampError) {
        ret = false;
        std::string errMsg(/* errHdr + */ "Cannot change VClamp value on a pin that is used by an active waveform.");
        UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
            errMsg.c_str(),
            *prMgr->GetCurrentPins(),
            NO_SITES,
            "Active pin resources", vClampPinStr,
            "VClamp max value per resource", StringS(ssClampVMax.str().c_str()),
            "VClamp min value per resource", StringS(ssClampVMin.str().c_str()),
            __FILE__, __LINE__);
    }

    if (numForceTypeError) {
        ret = false;
        std::string errMsg(/* errHdr + */ "Cannot change Force type on a pin that is used by an active waveform.");
        UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
            errMsg.c_str(),
            *prMgr->GetCurrentPins(),
            NO_SITES,
            "Active pin resources", forceTypePinStr,
            "Force type per resource", StringS(ssForceType.str().c_str()),
            __FILE__, __LINE__);
    }

    if (numForceValueError) {
        ret = false;
        std::string errMsg(/* errHdr + */ "Cannot change ForceI value on a pin that is used by an active waveform.");
        UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
            errMsg.c_str(),
            *prMgr->GetCurrentPins(),
            NO_SITES,
            "Active pin resources", forceValuePinStr,
            "ForceI value per resource", StringS(ssForceValue.str().c_str()),
            __FILE__, __LINE__);
    }

    if (numForceRangeError) {
        ret = false;
        std::string errMsg(/* errHdr + */  "Cannot change ForceI range on a pin that is used by an active waveform.");
        UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
            errMsg.c_str(),
            *prMgr->GetCurrentPins(),
            NO_SITES,
            "Active pin resources", forceRangePinStr,
            "ForceI range per resource", StringS(ssForceRange.str().c_str()),
            __FILE__, __LINE__);
    }
    return ret;
  };

  double maxForceI, minForceI;
  double maxFIRange, minFIRange;
  prForceI->GetConstraints(minForceI, maxForceI);
  prForceIRange->GetConstraints(minFIRange, maxFIRange);
  auto checkForceI = [maxForceI, minForceI] (const utl_IPinMLIter &pinItr, const double chanForceI) -> bool {
    if (chanForceI < minForceI || chanForceI > maxForceI) {
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Force current value exceeds hardware capability.",
                      *pinItr,
                      "Value", addUnitForVIvalue(chanForceI, "A"),
                      "Minimum", addUnitForVIvalue(minForceI, "A"),
                      "Maximum", addUnitForVIvalue(maxForceI, "A"),
                      __FILE__, __LINE__);
      return false;
    }
    return true;
  };
  auto checkForceIRange = [maxFIRange, minFIRange] (const utl_IPinMLIter &pinItr, const double chanForceIRange) -> bool {
    if (chanForceIRange < minFIRange || chanForceIRange > maxFIRange) {
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Force current range value exceeds hardware capability.",
                      *pinItr,
                      "Value", addUnitForVIvalue(chanForceIRange, "A"),
                      "Minimum", addUnitForVIvalue(minFIRange, "A"),
                      "Maximum", addUnitForVIvalue(maxFIRange, "A"),
                      __FILE__, __LINE__);
      return false;
    }
    return true;
  };

  bool ret(true);
  if (val.Task != UTL_VI_SET_VCLAMPS_TASK) {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher push(hwc, pins.GetFilteredTesterBusResource());
    const unsigned statusLbPresent(LbPresentChecker::getInstance().checkLbPresent(hwc));
    if (statusLbPresent) {        
      std::ostringstream stm;
      if (statusLbPresent == STATUS_LB_PRESENT_ERR) {
        stm << "LoadBoard error is detected, changing force/clamps is forbidden. Please use VI.ReadAlarms to clear the error.";
      }
      else {
        stm << "LoadBoard error is detected and LoadBoard is not docked, changing force/clamps is forbidden. Please dock the LoadBoard and use VI.ReadAlarms to clear the error.";
      }
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
                      stm.str().c_str(),
                      *prMgr->GetCurrentPins(),
                      NO_SITES,
                      UTL_VOID,
                      __FILE__, __LINE__);
      return false;
    }
  }

  switch(val.Task){
    case UTL_VI_FORCEI_TASK: {
      ret &= checkAwgIdleForForceI();

      const bool isIForceScalar(val.Iforce.GetDataConfig() == SV_SCALAR_S);
      utl_IPinMLIter pinItr(pins.Begin());
      utl_IRFloatM1DIter iForceItr(isIForceScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(val.Iforce, pinItr));
      const double iForceScalar(isIForceScalar ? val.Iforce.GetScalarValue() : UTL_VOID_VALUE);
      for (; !pinItr.End(); ++pinItr) {
        ret &= checkSlaveChannel(pinItr);
        ret &= checkConfigMode(pinItr);
        ret &= checkVClampsWithRails(pinItr);
        ret &= checkClampsVWithinMeasureVRange(pinItr, val.Task);
        const double gangMultiplier(ChannelGangMgr::getReference().getGangMultiplier(pinItr->GetTesterBusResourceItem()));
        const double chanForceI((isIForceScalar ? iForceScalar : *iForceItr) / gangMultiplier);
        ret &= checkForceI(pinItr, chanForceI);
        if (std::fabs(chanForceI) > rangesFI[FI_RANGE_5A].dval) {
          ret &= check30AmodeAvailable(pinItr, prConnectSetup, prRailsMode);
        }
      }
      return ret;
    }
    case UTL_VI_FORCEI_WITH_RANGE_TASK: {
      ret &= checkAwgIdleForForceI();

      const bool isIForceScalar(val.Iforce.GetDataConfig() == SV_SCALAR_S);
      const bool isIRangeScalar(val.Irange.GetDataConfig() == SV_SCALAR_S);
      utl_IPinMLIter pinItr(pins.Begin());
      utl_IRFloatM1DIter iForceItr(isIForceScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(val.Iforce, pinItr));
      utl_IRFloatM1DIter iRangeItr(isIRangeScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(val.Irange, pinItr));
      const double iForceScalar(isIForceScalar ? val.Iforce.GetScalarValue() : UTL_VOID_VALUE);
      double iRangeScalar(isIRangeScalar ? val.Irange.GetScalarValue() : UTL_VOID_VALUE);
      for (; !pinItr.End(); ++pinItr) {
        ret &= checkSlaveChannel(pinItr);
        ret &= checkConfigMode(pinItr);
        ret &= checkVClampsWithRails(pinItr);
        ret &= checkClampsVWithinMeasureVRange(pinItr, val.Task);
        const double forceI(isIForceScalar ? iForceScalar : *iForceItr);
        const double forceIRange(isIRangeScalar ? iRangeScalar : *iRangeItr);
        ret &= checkForceValueAgainstRange(pinItr, forceI, forceIRange);
        const double gangMultiplier(ChannelGangMgr::getReference().getGangMultiplier(pinItr->GetTesterBusResourceItem()));
        const double chanForceI(forceI / gangMultiplier);
        const double chanForceIRange(forceIRange / gangMultiplier);
        const double chanActualRange(getActualRange(forceIRange, gangMultiplier, rangesFI) / gangMultiplier);
        ret &= checkForceI(pinItr, chanForceI);
        ret &= checkForceIRange(pinItr, chanForceIRange);
        // chanForceIRange always be mapped to a one of valid rangesFI (if over max, it will be mapped to max), no need to check invalid range
        if ((std::fabs(chanForceI) > rangesFI[FI_RANGE_5A].dval) || (chanActualRange == rangesFI[FI_RANGE_30A].dval)) {
          ret &= check30AmodeAvailable(pinItr, prConnectSetup, prRailsMode);
        }
      }
      return ret;
    }
    case UTL_VI_FORCEI_WITH_CLAMPS_TASK: {
      ret &= prClampVMin->Validate(pins, val.Vclampmin);
      ret &= prClampVMax->Validate(pins, val.Vclampmax);
      ret &= checkAwgIdleForForceI();

      const bool isIForceScalar(val.Iforce.GetDataConfig() == SV_SCALAR_S);
      const bool isIRangeScalar(val.Irange.GetDataConfig() == SV_SCALAR_S);
      const bool isVClampMinScalar(val.Vclampmin.GetDataConfig() == SV_SCALAR_S);
      const bool isVClampMaxScalar(val.Vclampmax.GetDataConfig() == SV_SCALAR_S);
      const double iForceScalar(isIForceScalar ? val.Iforce.GetScalarValue() : UTL_VOID_VALUE);
      const double iRangeScalar(isIRangeScalar ? val.Irange.GetScalarValue() : UTL_VOID_VALUE);
      const double vClampMinScalar(isVClampMinScalar ? val.Vclampmin.GetScalarValue() : UTL_VOID_VALUE);
      const double vClampMaxScalar(isVClampMaxScalar ? val.Vclampmax.GetScalarValue() : UTL_VOID_VALUE);
      utl_IPinMLIter pinItr;
      utl_IRFloatM1DIter iForceItr(isIForceScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(val.Iforce, pinItr));
      utl_IRFloatM1DIter iRangeItr(isIRangeScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(val.Irange, pinItr));
      utl_IRFloatM1DIter vClampMinItr(isVClampMinScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(val.Vclampmin, pinItr));
      utl_IRFloatM1DIter vClampMaxItr(isVClampMaxScalar ? utl_IRFloatM1DIter() : utl_IRFloatM1DIter(val.Vclampmax, pinItr));
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const double vClampMin(isVClampMinScalar ? vClampMinScalar : *vClampMinItr);
        const double vClampMax(isVClampMaxScalar ? vClampMaxScalar : *vClampMaxItr);
        ret &= checkSlaveChannel(pinItr);
        ret &= checkConfigMode(pinItr);
        ret &= checkVClampsWithRails(pinItr, vClampMax, vClampMin);
        ret &= checkClampsVWithinMeasureVRange(pinItr, val.Task, vClampMax, vClampMin);
        const double forceI(isIForceScalar ? iForceScalar : *iForceItr);
        const double forceIRange(isIRangeScalar ? iRangeScalar : *iRangeItr);
        ret &= checkForceValueAgainstRange(pinItr, forceI, forceIRange);

        const double gangMultiplier(ChannelGangMgr::getReference().getGangMultiplier(pinItr->GetTesterBusResourceItem()));
        const double chanForceI(forceI / gangMultiplier);
        const double chanForceIRange(forceIRange / gangMultiplier);
        const double chanActualRange(getActualRange(forceIRange, gangMultiplier, rangesFI) / gangMultiplier);
        ret &= checkForceI(pinItr, chanForceI);
        ret &= checkForceIRange(pinItr, chanForceIRange);
        // chanForceIRange always be mapped to a one of valid rangesFI (if over max, it will be mapped to max), no need to check invalid range
        if ((std::fabs(chanForceI) > rangesFI[FI_RANGE_5A].dval) || (chanActualRange == rangesFI[FI_RANGE_30A].dval)) {
          ret &= check30AmodeAvailable(pinItr, prConnectSetup, prRailsMode);
        }

        const int instance(pinItr->GetInstance());
        VI_MEASURE_TYPE activeMeasType(prMeasureType->GetCache(instance));
        if (activeMeasType == VI_MEASURE_V || activeMeasType == VI_MEASURE_V_I) {
          if (prPrepareMeasureVrange->getCache(instance) != prPrepareMeasureVrange->getInitValue()) {
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());
            const Core::ResourceItem& rsrcItem = pinItr->GetTesterBusResourceItem();
            reg.setResource(rsrcItem);
            const int segChn0Base = rsrcItem2RelativeChannel(rsrcItem) % PHX_HCVI::NUM_CHANNELS_PER_SEGMENT_HCVI;
            if (reg.getStatusItem(CAPTURE_BSY_ITEMS[segChn0Base])->isSet()) {
              UTL_ReportError(UTL_ERR_INVALID_SETUP, 
                              "Can not change MV range while a measurement is armed or busy.", 
                              *pinItr, 
                              "Property", StringS(GetName()),
                              "Task", StringS("UTL_VI_FORCEI_WITH_CLAMPS_TASK"), 
                              __FILE__, __LINE__);
              ret &= false;
            }
          }
        }
        
        if (vClampMax <= vClampMin) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                          "Max clamp can't be less or equal to Min clamp.", 
                          *pinItr, 
                          "Max Clamp", addUnitForVIvalue(vClampMax, "V"), 
                          "Min Clamp", addUnitForVIvalue(vClampMin, "V"), 
                          __FILE__, __LINE__);
          ret &= false;
        }
      }
      return ret;
    }
    case UTL_VI_SET_VCLAMPS_TASK: {
      // Call this to check against the pin type constraints:
      if (!prClampVMin->Validate(pins, val.Vclampmin)) {
        return false;
      }
      if (!prClampVMax->Validate(pins, val.Vclampmax)) {
        return false;
      }
      ret &= checkAwgIdleForForceI();

      utl_IPinMLIter piter;
      utl_IRFloatM1DIter cmniter(val.Vclampmin, piter);
      utl_IRFloatM1DIter cmxiter(val.Vclampmax, piter);
      UsedChannelRecord usedChannelRecord;

      for (piter = pins.RBegin(); !piter.End(); --piter) {
        const int instance(piter->GetInstance());

        if (usedChannelRecord.insert(instance)) {

          double clampMin = *cmniter;
          double clampMax = *cmxiter;

          ret &= checkClampsVWithinMeasureVRange(piter, val.Task, clampMax, clampMin);
          ret &= checkVClampsWithRails(piter, clampMax, clampMin);

          if (prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS) {
            PinML thisPin = UTL_GetPinMLFromPgid((*piter).GetPgid());
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                             "Can not set V clamps while pin is in voltage supply mode",
                             thisPin,
                             (*piter).GetSite(),
                             "Vmax", (FloatS)(*cmxiter),
                             "Vmin", (FloatS)(*cmniter),
                             __FILE__, __LINE__);
            ret &= false;
          }

          if (clampMax <= clampMin) {
            UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                             "Vclamp: Vmax can't be less than or equal to Vmin",
                             *piter,
                             "Vmax", FloatS(clampMax),
                             "Vmin", FloatS(clampMin),
                             __FILE__, __LINE__);
            ret &= false;
          }

          ret &= checkSlaveChannel(piter, true);
        }
      }
      return ret;
    }
    default:
      UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                       "Unsupported API (VI.Force/ForceI)",
                       NO_SITES,
                       UTL_VOID,
                       __FILE__, __LINE__);
      return false;
  }
  return true;
}

void HCVI_PR_FORCEI_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  Profiler profiler("HCVI_PR_FORCEI_SETUP::Write");
  const UTL_VI_FORCEI_SETUP_STRUCT& val(static_cast<const UTL_VI_FORCEI_SETUP_STRUCT&>(value));
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  auto writeRegisterForClamps = [](Core::Register &reg, double vClampMin, double vClampMax, bool isClampMinChanged, bool isClampMaxChanged, bool isLDNeeded = true) {
    //Clamp DAC !R1/R1 are independent and do not need to always be written together if no change
    if (isClampMinChanged) {
      reg.write(CH_CDAC, d2uCDAC(-vClampMin, rangeC60V));
    }
    if (isClampMaxChanged) {
      reg.write(CH_CDAC, CH_CDAC_R1 | d2uCDAC(vClampMax, rangeC60V));
    }
    if (isLDNeeded) {
      reg.write(CH_FMODE, CH_FMODE_LD);
    }
  };

  auto writeRegisterForForceAndClamps = [&](Core::Register &reg, double iForce, Cosmos::ConstArrayOfDouble const &calCoeffFi, RangeInfo const &rangeInfoFI, double vClampMin, double vClampMax, const bool isClampMinChanged, const bool isClampMaxChanged, const bool isAmmeterCompensation) {
    reg.write(CH_FDAC, CH_FDAC_F_DATA & (d2uFDAC(iForce, calCoeffFi, rangeInfoFI.lsb)) << CH_FDAC_F_DATA_OFFSET);
    writeRegisterForClamps(reg, vClampMin, vClampMax, isClampMinChanged, isClampMaxChanged, false);
    reg.write(CH_FMODE, CH_FMODE_LD | rangeInfoFI.uval | (isAmmeterCompensation ? (CH_FMODE_AC_WE | CH_FMODE_AC) : CH_FMODE_AC_WE));
  };

  auto forceISetupWithClamps = [&] (const Core::ResourceItem &masterItem, const int instance, double iForce, double &iRange, double vClampMin, double vClampMax) {
    const bool isClampMinRedundant(prClampVMin->IsRedundant(instance, vClampMin));
    const bool isClampMaxRedundant(prClampVMax->IsRedundant(instance, vClampMax));
    const double gangMultiplier(ChannelGangMgr::getReference().getGangMultiplier(masterItem));
    iRange = getActualRange(iRange, gangMultiplier, rangesFI);
    if (!prForceI->IsRedundant(instance, iForce) || !prForceIRange->IsRedundant(instance, iRange) || prForceType->GetCache(instance) != VI_FORCE_I  || !isClampMinRedundant || !isClampMaxRedundant) {
      HCVICalData const &calData(HCVICalData::reference(masterItem.getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));
      Core::InstrCal::DArray const &coeffFi(calData.dac.fi);

      if (prRailsAutoEnabled->GetCache(instance) && (!isClampMinRedundant || !isClampMaxRedundant)) {
        prRailsVSetup->setPowerRails(masterItem, vClampMin, vClampMax); // ganging is handled inside the rails setup
      }

      if (!ChannelGangMgr::getReference().isGanged(masterItem)) { // non ganged
        RangeInfo const &rangeFI(getHwRange(iRange, rangesFI));
        const int chanIndex = rsrcItem2RelativeChannel(masterItem);
        Cosmos::ConstArrayOfDouble const &calCoeffFi(calData.useDefaults[HCVICalData::HCVI_FI] ? coeffFi.getDefault() : coeffFi.getElement()[rangeFI.calIdx][chanIndex].getDArray());
        reg.setResource(masterItem);
        writeRegisterForForceAndClamps(reg, iForce, calCoeffFi, rangeFI, vClampMin, vClampMax, !isClampMinRedundant, !isClampMaxRedundant, prAmmeterCompensation->GetCache(instance));
        // store the HW state
        prAmmeterCompensation->setHwState(instance, prAmmeterCompensation->GetCache(instance));
        return;
      }

      const double chanForceI(iForce / gangMultiplier);
      RangeInfo const &chanRangeFI(getHwRange(iRange / gangMultiplier, rangesFI));
      Core::Resource expandedRsrc;
      ChannelGangMgr::getReference().expandRsrc(expandedRsrc, masterItem);
      for (Core::RsrcItemIter rItr(expandedRsrc); !rItr.atEnd(); ++rItr) {
        Core::ResourceItem const &rItem(rItr.getResourceItem());
        const int chanIndex = rsrcItem2RelativeChannel(rItem);
        const int instOfRsrcItem(getInstanceFromRsrcItem(rItem));
        Core::InstrCal::DArray const &coeffFv(calData.dac.fv);
        Cosmos::ConstArrayOfDouble const &calCoeffFi(calData.useDefaults[HCVICalData::HCVI_FI] ? coeffFi.getDefault() : coeffFi.getElement()[chanRangeFI.calIdx][chanIndex].getDArray());
        reg.setResource(rItem);
        if (!prForceType->IsRedundant(instOfRsrcItem, VI_FORCE_I)) {
          RangeInfo const &rangef2p5v(rangesFV[FV_RANGE_2P5V]);
          Cosmos::ConstArrayOfDouble const &calCoeffFv(calData.useDefaults[HCVICalData::HCVI_FV] ? coeffFv.getDefault() : coeffFv.getElement()[rangef2p5v.calIdx][chanIndex].getDArray());
          // force 0 to avoid hot switching of RLY_I_SHARE
          reg.write(CH_FDAC, CH_FDAC_F_DATA & (d2uFDAC(0.0, calCoeffFv, rangef2p5v.lsb) << CH_FDAC_F_DATA_OFFSET));
          reg.write(CH_FMODE, CH_FMODE_LD | rangef2p5v.uval);

          // disable current sharing
          reg.write(CH_GATE_OFF, CH_GATE_OFF_IS_WE);
          switch (chanIndex) {
          case 1: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH2MSTR_WE); break; // SEG1
          case 2: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH1MSTR_WE); break; // SEG2
          case 3: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH2MSTR_WE); break; // SEG2
          case 0: // can never be a slave channel
          default:
            break;
          }
          prForceType->SetCache(instOfRsrcItem, VI_FORCE_I); // update for slave channels
        }

        bool isClampMinChanged = !prClampVMin->IsRedundant(instOfRsrcItem, vClampMin);
        bool isClampMaxChanged = !prClampVMax->IsRedundant(instOfRsrcItem, vClampMax);
        bool isAmmeterCompensation(prAmmeterCompensation->GetCache(instOfRsrcItem));
        writeRegisterForForceAndClamps(reg, chanForceI, calCoeffFi, chanRangeFI, vClampMin, vClampMax, isClampMinChanged, isClampMaxChanged, isAmmeterCompensation);
        if (isClampMinChanged) { // update for slave channels
          prClampVMin->SetCache(instOfRsrcItem, vClampMin);
        }
        if (isClampMaxChanged) { // update for slave channels
          prClampVMax->SetCache(instOfRsrcItem, vClampMax);
        }

        // store the HW state
        prAmmeterCompensation->setHwState(instOfRsrcItem, prAmmeterCompensation->GetCache(instOfRsrcItem));
      }
    }
    // check the HW state for Ammeter Compensation
    else if (prAmmeterCompensation->getHwState(instance) != prAmmeterCompensation->GetCache(instance))
    {
      reg.setResource(masterItem);
      reg.write(CH_FMODE, (prAmmeterCompensation->GetCache(instance) ? (CH_FMODE_AC_WE | CH_FMODE_AC) : CH_FMODE_AC_WE));
      prAmmeterCompensation->setHwState(instance, prAmmeterCompensation->GetCache(instance)); // update the HW state
    }
  };

  switch (val.Task) {
    case UTL_VI_FORCEI_TASK:
    case UTL_VI_FORCEI_WITH_RANGE_TASK: {
      utl_IPinMLIter pinItr;
      utl_IRFloatM1DIter iForceItr(val.Iforce, pinItr);
      utl_IRFloatM1DIter iRangeItr(val.Irange, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const int instance(pinItr->GetInstance());
        const double iForce(*iForceItr);
        double actualIRange(*iRangeItr);
        forceISetupWithClamps(pinItr->GetTesterBusResourceItem(), instance, iForce, actualIRange, prClampVMin->GetCache(instance), prClampVMax->GetCache(instance));
        prForceI->SetCache(instance, iForce);
        prForceIRange->SetCache(instance, actualIRange);
        prMeasureIRange->SetCache(instance, actualIRange);
        prForceType->SetCache(instance, VI_FORCE_I);
      }
      break;
    }
    case UTL_VI_FORCEI_WITH_CLAMPS_TASK: {
      utl_IPinMLIter pinItr;
      utl_IRFloatM1DIter iForceItr(val.Iforce, pinItr);
      utl_IRFloatM1DIter iRangeItr(val.Irange, pinItr);
      utl_IRFloatM1DIter vClampMinItr(val.Vclampmin, pinItr);
      utl_IRFloatM1DIter vClampMaxItr(val.Vclampmax, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const int instance(pinItr->GetInstance());
        const double iForce(*iForceItr);
        double actualIRange(*iRangeItr);
        double vClampMin(*vClampMinItr);
        double vClampMax(*vClampMaxItr);
        forceISetupWithClamps(pinItr->GetTesterBusResourceItem(), instance, iForce, actualIRange, vClampMin, vClampMax);
        prForceI->SetCache(instance, iForce);
        prForceIRange->SetCache(instance, actualIRange);
        prMeasureIRange->SetCache(instance, actualIRange);
        prForceType->SetCache(instance, VI_FORCE_I);
        prClampVMax->SetCache(instance, vClampMax);
        prClampVMin->SetCache(instance, vClampMin);
        if(prPrepareMeasureVrange->getCache(instance) != prPrepareMeasureVrange->getInitValue()){
          prMeasureVRange->SetCache(instance,  HwMVRangeInfo(prPrepareMeasureVrange->getCache(instance)).getRange());
          prPrepareMeasureVrange->initializeCache(pins); //restore prPrepareMeasureVrange to default after setting the prMeasureVRange;
        }
      }
      break;
    }
    case UTL_VI_SET_VCLAMPS_TASK: {
      utl_IPinMLIter  piter;
      utl_IRFloatM1DIter cmniter (val.Vclampmin, piter);
      utl_IRFloatM1DIter cmxiter (val.Vclampmax, piter);
      
      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const int instance(piter->GetInstance());
        const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
        const double clampMin = *cmniter;
        const double clampMax = *cmxiter;
        const bool isClampMinChanged = !prClampVMin->IsRedundant (instance, clampMin);
        const bool isClampMaxChanged = !prClampVMax->IsRedundant (instance, clampMax);

        if (prForceType->GetCache(instance) != VI_FORCE_I) {
          prClampVMin->SetCache(instance, clampMin);
          prClampVMax->SetCache(instance, clampMax);

          // The IsRedundant check in Force I/V skips register writes when cache values are unchanged
          // SetCacheDirty below ensures the next Force call reapplies the clamp values to the firmware.
          prClampVMin->SetCacheDirty(instance);
          prClampVMax->SetCacheDirty(instance);
        } else if (isClampMinChanged || isClampMaxChanged) {
          // set rails
          if (prRailsAutoEnabled->GetCache(instance)) {
            prRailsVSetup->setPowerRails(rsrcItem, clampMin, clampMax);
          }
          
          if (!ChannelGangMgr::getReference().isGanged(rsrcItem)){
            reg.setResource(rsrcItem);
            writeRegisterForClamps(reg, clampMin, clampMax, isClampMinChanged, isClampMaxChanged);
            if(isClampMinChanged) {
              prClampVMin->SetCache(instance, clampMin);
            }
            if(isClampMaxChanged) {
              prClampVMax->SetCache(instance, clampMax);
            }
            continue;
          }
          
          Core::Resource rsrc;
          ChannelGangMgr::getReference().expandRsrc(rsrc, rsrcItem);
          for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
            Core::ResourceItem const &rItem(rItr.getResourceItem());
            const int instOfRsrcItem(getInstanceFromRsrcItem(rItem));
            const bool isClampMinRedundant(prClampVMin->IsRedundant(instOfRsrcItem, clampMin));
            const bool isClampMaxRedundant(prClampVMax->IsRedundant(instOfRsrcItem, clampMax));
            reg.setResource(rItem);
            writeRegisterForClamps(reg, clampMin, clampMax, !isClampMinRedundant, !isClampMaxRedundant);
            if(!isClampMinRedundant) {
              prClampVMin->SetCache(instOfRsrcItem, clampMin);
            }
            if(!isClampMaxRedundant) {
              prClampVMax->SetCache(instOfRsrcItem, clampMax);
            }
          }
        }
      }
      break;
    }
    default:
      break; // This case will bever be reached. Validate will report an error first
  }
}

void HCVI_PR_FORCEI_SETUP::setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                                         HCVI_PR_CONFIG_MODE *lprConfigMode,
                                         HCVI_PR_GATE_STATE *lprGateState,
                                         HCVI_PR_HS_CONNECT_MODE *lprHSConnectMode,
                                         HCVI_PR_FLOAT_MUX_PM1D *lprClampVMin,
                                         HCVI_PR_FLOAT_MUX_PM1D *lprClampVMax,
                                         HCVI_PR_FORCE_TYPE *lprForceType,
                                         HCVI_PR_FLOAT_MUX_PM1D *lprForceI,
                                         HCVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                                         HCVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                                         HCVI_PR_FLOAT_MUX_PM1D *lprVrailMin,
                                         HCVI_PR_FLOAT_MUX_PM1D *lprVrailMax,
                                         HCVI_PR_PREPARE_MEASURE_VRANGE*lprPrepareMeasureVrange,
                                         HCVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                                         UTL_PROPERTY_BOOL_MUX_PM1D *lprRailsAutoEnabled,
                                         HCVI_PR_AMMETER_COMPENSATION *lprAmmeterCompensation,
                                         UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> *lprMeasureType,
                                         HCVI_PR_RAILSV_SETUP *lprRailsVSetup,
                                         HCVI_PR_CONNECT_SETUP *lprConnectSetup,
                                         HCVI_PR_RAILS_MODE *lprRailsMode,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMin,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMax)
{
  prMgr = lprMgr;
  prConfigMode = lprConfigMode;
  prGateState = lprGateState;
  prHSConnectMode = lprHSConnectMode;
  prClampVMin = lprClampVMin;
  prClampVMax = lprClampVMax;
  prForceType = lprForceType;
  prForceI = lprForceI;
  prForceIRange = lprForceIRange;
  prMeasureVRange = lprMeasureVRange;
  prVrailMin = lprVrailMin;
  prVrailMax = lprVrailMax;
  prPrepareMeasureVrange = lprPrepareMeasureVrange;
  prMeasureIRange = lprMeasureIRange;
  prRailsAutoEnabled = lprRailsAutoEnabled;
  prAmmeterCompensation = lprAmmeterCompensation;
  prMeasureType = lprMeasureType;
  prRailsVSetup = lprRailsVSetup;
  prConnectSetup = lprConnectSetup;
  prRailsMode = lprRailsMode;
  prPerChannelClampVMin = lprPerChannelClampVMin;
  prPerChannelClampVMax = lprPerChannelClampVMax;
}

void HCVI_PR_FORCEI_SETUP::init(Core::HWContext &hwc, std::vector<int> &updateInstances)
{
  // This method is to reset the registers and caches relevant to connect activities.
  // list of registers
  // CH_CDAC, CH_FMODE
  static const RangeCalInfo &rangeCIdef(rangesCI[FI_RANGE_5MA]); // default IRange
  static unsigned const regValCIdef(static_cast<unsigned>(static_cast<int>(rangeCIdef.fullScale / rangeCIdef.lsb)));

  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    Core::Resource segRsrc(*segItr);
    reg.setResource(segRsrc);
    reg.write(CH_CDAC, CH_CDAC_C_DATA & (regValCIdef << CH_CDAC_C_DATA_OFFSET)); //Negative Clamp
    reg.write(CH_CDAC, CH_CDAC_R1 | (CH_CDAC_C_DATA & (regValCIdef << CH_CDAC_C_DATA_OFFSET))); //Positive Clamp
    reg.write(CH_FMODE, rangeCIdef.uval); // set Force I range 5mA
  }
  for (const int instance : updateInstances) {
    const Core::ResourceItem& rItem(*instance2RsrcItemPtr[instance]);
    const int gangFactor(ChannelGangMgr::getReference().getGangMultiplier(rItem));

    prClampVMin->SetCache(instance, prClampVMin->GetInitValue());
    prClampVMax->SetCache(instance, prClampVMax->GetInitValue());
    prPerChannelClampVMin->SetCache(instance, prPerChannelClampVMin->GetInitValue());
    prPerChannelClampVMax->SetCache(instance, prPerChannelClampVMax->GetInitValue());
    prForceI->SetCache(instance, prForceI->GetInitValue());
    prForceIRange->SetCache(instance, prForceIRange->GetInitValue() * gangFactor); //IRanges are shared. Make them aligned.
  }
}

HCVI_PR_FORCE_CONTROL::HCVI_PR_FORCE_CONTROL(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_STRUCT_PINML(propertyId, description)
{
  // Intentionally left blank
}

void HCVI_PR_FORCE_CONTROL::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  // TODO
}

HCVI_PR_PREPARE_MEASURE_VRANGE::HCVI_PR_PREPARE_MEASURE_VRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_STRUCT_PINML(propertyId, description)
{
  // Intentionally left blank
}

void HCVI_PR_PREPARE_MEASURE_VRANGE::initializeCache(const utl_IPinML& pins) const
{
  DO_PROFILE(Profiler profiler("HCVI_PR_PREPARE_MEASURE_VRANGE::init(pins)"));

  for ( utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter ) {
    const int instance(pinIter->GetInstance());
    prMeasureVrangeSeLocal->InitializeCache(instance);
  }
}

bool HCVI_PR_PREPARE_MEASURE_VRANGE::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  Profiler profiler("HCVI_PR_PREPARE_MEASURE_VRANGE::Validate");
  const UTL_VI_PREPARE_MEASURE_VRANGE_STRUCT& st = (const UTL_VI_PREPARE_MEASURE_VRANGE_STRUCT&)value;
  ExitState retState;
  M1dPortABChecker<> mvrangeChecker(st.Vmeasrange, "measure vrange", PROMOTE_TYPE::MV_RANGE);
  retState += checkPortsHaveTheSameValue(pins, {&mvrangeChecker});

  if ( UTL_VI_PREPARE_MEASURE_VRANGE_TASK != st.Task ) {
    UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER),
                    "Unsupported Task (HCVI/PREPARE_MEASURE_VRANGE)",
                    NO_SITES,
                    IntS(st.Task),
                    __FILE__, __LINE__);
    return false;
  }

  retState += prMeasureVrangeSeLocal->Validate(pins, st.Vmeasrange);
  return retState.isNoError();
}

void HCVI_PR_PREPARE_MEASURE_VRANGE::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Profiler profiler("HCVI_PR_PREPARE_MEASURE_VRANGE::Write");

  const UTL_VI_PREPARE_MEASURE_VRANGE_STRUCT& st = (const UTL_VI_PREPARE_MEASURE_VRANGE_STRUCT&)value;
  prMeasureVrangeSeLocal->SetCache(pins, st.Vmeasrange);
}

void HCVI_PR_PREPARE_MEASURE_VRANGE::setProperties(HCVI_PR_MEASURE_VRANGE_SE_LOCAL *lprMeasureVrangeSeLocal)
{
  prMeasureVrangeSeLocal = lprMeasureVrangeSeLocal;
}

double HCVI_PR_PREPARE_MEASURE_VRANGE::getCache(const int instance) const
{
  return prMeasureVrangeSeLocal->GetCache(instance); 
}

double HCVI_PR_PREPARE_MEASURE_VRANGE::getInitValue() const
{
  return prMeasureVrangeSeLocal->GetInitValue();
}

bool HCVI_PR_PREPARE_MEASURE_VRANGE::isRedundant(const int instance, const double val) const
{
  return prMeasureVrangeSeLocal->IsRedundant(instance, val);
}

void HCVI_PR_PREPARE_MEASURE_VRANGE::setCache(const int instance, const double val) const
{
  prMeasureVrangeSeLocal->SetCache(instance, val);
}

HCVI_PR_MEASURE_VRANGE_SE_LOCAL::HCVI_PR_MEASURE_VRANGE_SE_LOCAL(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, unsigned numMuxPaths, double mini, double maxi, double init):
  HCVI_PR_FLOAT_MUX_PM1D(propertyId, usageFlags, maxRsrcPerBucket, numMuxPaths, mini, maxi, init)
{
  // Intentionally left blank
}

bool HCVI_PR_MEASURE_VRANGE_SE_LOCAL::Validate(const utl_IPinML& pins, const FloatM1D& value) const
{
  DO_PROFILE(Profiler profiler("HCVI_PR_MEASURE_VRANGE_SE_LOCAL::Validate"));

  ExitState retState;
  M1dPortABChecker<> mvrangeChecker(value, "measure vrange", PROMOTE_TYPE::MV_RANGE);
  retState += checkPortsHaveTheSameValue(pins, {&mvrangeChecker});

  double min = 0, max = 0;
  GetConstraints(min, max);

  // if all vranges in value are the same value
  if ( value.GetDataConfig() == SV_SCALAR_S ) {
    // get single value
    double single_value = value.GetScalarValue();

    // check value against constraints and return false if not valid
    if ( (single_value < min) || (max < single_value) ) {
      //this->SetUnitsIfUndefined(value, this->GetUnits());
      UTL_ReportError (changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                        "Value out of range",
                        *prMgr->GetCurrentPins(),
                        NO_SITES,
                        "Property", StringS("HCVI/VI_PR_MEASURE_VRANGE_SE_LOCAL"),
                        "value",    addUnitForVIvalue(value, "V"),
                        "Min",      addUnitForVIvalue(min, "V"),
                        "Max",      addUnitForVIvalue(max, "V"),
                        __FILE__, __LINE__);
      retState += false;
    }
  } 
  else {
    // if not single value
    utl_IPinMLIter      piter;
    utl_IRFloatM1DIter  viter (value, piter);

    for ( piter = pins.Begin(); !piter.End(); ++piter ) {
      double val = *viter;
      if ( (val < min) || (max < val) ) {
        UTL_ReportError (changeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE),
                          "Value out of range",
                          *piter,
                          "Property", StringS("HCVI/VI_PR_MEASURE_VRANGE_SE_LOCAL"),
                          "value",    addUnitForVIvalue(value, "V"),
                          "Min",      addUnitForVIvalue(min, "V"),
                          "Max",      addUnitForVIvalue(max, "V"),
                          __FILE__, __LINE__);
        retState += false;
        break;
      }
    }
  }
  return retState.isNoError();
}

void HCVI_PR_MEASURE_VRANGE_SE_LOCAL::setProperties(UTL_PROPERTY_MANAGER const *lprMgr)
{
  prMgr = lprMgr;
}
