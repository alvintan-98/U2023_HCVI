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
#include "vi/support/hcvi/config/hcviConfigSupport.h"
#include "vi/support/hcvi/idriver/hcviChannelSupport.h"
#include "testerbus/resource/RsrcItemIter.h"
#include <regex>

using namespace LTXC;
using namespace LTXC::PHX_HCVI;

HCVI_PR_CONFIG_SETUP::HCVI_PR_CONFIG_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prConfigVmax(nullptr),
  prConfigVmin(nullptr),
  prConfigImax(nullptr),
  prConfigImin(nullptr),
  prConfigMode(nullptr),
  prConfigVChannelLimit(nullptr),
  prConfigIChannelLimit(nullptr),
  prGateState(nullptr),
  prConnectPath(nullptr),
  prForceV(nullptr),
  prForceI(nullptr),
  prContinuousCurrentLimit(nullptr),
  prRailsVSetup(nullptr),
  prRailsMode(nullptr)
{
}

unsigned HCVI_PR_CONFIG_SETUP::calculateGangFactor(double maxI, double minI, double chanLimitI, bool isPulseMode, int &ret) const
{
  ret = true;
  const double reqI = std::max(std::abs(maxI), std::abs(minI));

  constexpr double continousLimitA = 2.5;
  constexpr double pulseNonHCLimitA = 5.0;
  constexpr double pulseHCLimitA = 30.0;

  const double perChLimit =
    (chanLimitI != 0.0) ? std::abs(chanLimitI)
    : (!isPulseMode)    ? continousLimitA 
    : (reqI <= pulseNonHCLimitA * +GANG_MAX) ? pulseNonHCLimitA 
    : pulseHCLimitA;

  // get the maximun gang factor that can satisfy both maxI and minI
  int factor = static_cast<int>(std::ceil(reqI / perChLimit));
  if (factor < 1) factor = 1;
  if (factor > 4) ret = false;

  return factor;
}

void HCVI_PR_CONFIG_SETUP::setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigVmax,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigVmin,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigImax,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigImin,
                                         HCVI_PR_CONFIG_MODE *lprConfigMode,
                                         HCVI_PR_FLOAT_MUX_PM1D *lprConfigVChannelLimit,
                                         HCVI_PR_FLOAT_MUX_PM1D *lprConfigIChannelLimit,
                                         HCVI_PR_GATE_STATE const *lprGateState,
                                         HCVI_PR_CONNECT_PATH const *lprConnectPath,
                                         HCVI_PR_FLOAT_MUX_PM1D const *lprForceV,
                                         HCVI_PR_FLOAT_MUX_PM1D const *lprForceI,
                                         HCVI_PR_FLOAT_MUX_PM1D const *lprContinuousCurrentLimit,
                                         HCVI_PR_RAILSV_SETUP *lprRailsVSetup,
                                         HCVI_PR_RAILS_MODE *lprRailsMode
                                         )
{

  prMgr = lprMgr;
  prConfigVmax = lprConfigVmax;
  prConfigVmin = lprConfigVmin;
  prConfigImax = lprConfigImax;
  prConfigImin = lprConfigImin;
  prConfigMode = lprConfigMode;
  prConfigVChannelLimit = lprConfigVChannelLimit;
  prConfigIChannelLimit = lprConfigIChannelLimit;
  prGateState = lprGateState;
  prConnectPath = lprConnectPath;
  prForceV = lprForceV;
  prForceI = lprForceI;
  prContinuousCurrentLimit = lprContinuousCurrentLimit;
  prRailsVSetup = lprRailsVSetup;
  prRailsMode = lprRailsMode;
}


bool HCVI_PR_CONFIG_SETUP::Validate(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value) const
{
  Profiler profiler("HCVI_PR_CONFIG_SETUP::Validate");

  const UTL_VI_CONFIG_SETUP_STRUCT& st(static_cast<const UTL_VI_CONFIG_SETUP_STRUCT&>(value));
  bool ret(true);


  auto validatePinTypeConstraints = [&] (utl_IPinMLIter const &piter, bool &enableGanging) -> bool {
    bool ret(true);
    unsigned pinTypeID = (*piter).GetPinTypeID();
    UTLPinTypeStruct ptStruct(pinTypeID);
    UTLPinType pinType(ptStruct.PinTypeObjID);
    UTLVIPinType viPinType = pinType.GetVIPinType();
    if (viPinType.Valid()) {
      enableGanging = viPinType.CheckControlFlag(UTLVIPinType::AllowGanging);

      UTL::Expression expr = pinType.GetMaxAbsExpr(PINTYPE_VOLTAGE);
      if ((viPinType.GetMaxAbsoluteCurrent() != UTL_VOID) || (expr.Valid() && expr.GetFloatValue().GetScalarValue() != UTL_VOID_VALUE)) {
        UTL_ReportError(UTL_ERR_INVALID_PIN, "Dynamic ganging/ unganging is not allowed. Please check the associated PinType in PackageTool, of which the constraints for current and voltage should be empty. (HCVI/VI_PR_CONFIG_SETUP)", *piter, UTL_VOID, __FILE__, __LINE__);
        ret = false;
      }
    }
    return ret;
  };

  switch (st.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK: {
    UsedChannelRecord usedChannelRecord;
    for (utl_IPinMLIter piter = pins.RBegin(); !piter.End(); --piter) {
      const int instance(piter->GetInstance());

      if (!usedChannelRecord.insert(instance)) continue;

      // doesn't allow gang/ungang the channel because the constraints have previously setup via the PinType.
      bool enableGanging(false);
      if (!validatePinTypeConstraints(piter, enableGanging)) ret &= false;

      if (prConnectPath->GetCache(instance) != VI_DISCONNECTED) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "It is not allowed to set pins independent while the pin is not disconnected. (HCVI/VI_PR_CONFIG_SETUP)",
                        *piter,
                        UTL_VOID,
                        __FILE__, __LINE__);
        ret &= false;
      }
      
      if (prGateState->GetCache(instance) == VI_GATE_ON) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "It is not allowed to set pins independent while the pin is not in gate off state. (HCVI/VI_PR_CONFIG_SETUP)",
                        *piter,
                        UTL_VOID,
                        __FILE__, __LINE__);
        ret &= false;
      }
    }
    break;
  }

  //VI.SetConfig(pins, config, maxI, maxV, minI, minV, chanLimitI, chanLimitV). The parameters are all siteless except "pin".
  case UTL_VI_SET_CONFIG_WITH_LIMITS_TASK:
  {
    double forceVmin, forceVmax;
    prForceV->GetConstraints(forceVmin, forceVmax);

    double iLimitMin, iLimitMax;
    prForceI->GetConstraints(iLimitMin, iLimitMax);
    if (st.Config != UTL_VOID && st.Config.GetScalarValue() == VI_CONFIG_CONTINUOUS) prContinuousCurrentLimit->GetConstraints(iLimitMin, iLimitMax);

    const double maxV = (st.MaxV == UTL_VOID) ? 0.0 : st.MaxV.GetScalarValue();
    const double minV = (st.MinV == UTL_VOID) ? 0.0 : st.MinV.GetScalarValue();
    const double maxI = (st.MaxI == UTL_VOID) ? 0.0 : st.MaxI.GetScalarValue();
    const double minI = (st.MinI == UTL_VOID) ? 0.0 : st.MinI.GetScalarValue();
    const double chanLimitV = (st.ChanLimitV == UTL_VOID) ? forceVmax: st.ChanLimitV.GetScalarValue();
    const double chanLimitI = (st.ChanLimitI == UTL_VOID) ? 0.0: st.ChanLimitI.GetScalarValue();

    {
      std::ostringstream msg;
      UTL_ErrorValueList errors;
      msg << "Regarding HCVI with VI.SetConfig(), ";
      if (st.Config == UTL_VOID || st.MaxV == UTL_VOID || st.MaxI == UTL_VOID) {
        msg << "Config, MaxI, and MaxV are required parameters.";
        if (st.Config == UTL_VOID)
          errors.push_back(UTL_ErrorValueInfo("Config", UTL_VOID));
        if (st.MaxI == UTL_VOID)
          errors.push_back(UTL_ErrorValueInfo("MaxI", UTL_VOID));
        if (st.MaxV == UTL_VOID)
          errors.push_back(UTL_ErrorValueInfo("MaxV", UTL_VOID));
      }

      if (st.Config != UTL_VOID && st.Config.GetScalarValue() != VI_CONFIG_PULSED && st.Config.GetScalarValue() != VI_CONFIG_CONTINUOUS) {
        msg << " supported config mode are VI_CONFIG_PULSED and VI_CONFIG_CONTINUOUS.";
        errors.push_back(UTL_ErrorValueInfo("Config", VIConfigModeS(st.Config.GetScalarValue())));
      }

      if (st.MaxI != UTL_VOID) {
        if(maxI < 0 || maxI > iLimitMax * +GANG_MAX) {
          msg << " MaxI should be between 0A and " << iLimitMax * +GANG_MAX << "A.";
          errors.push_back(UTL_ErrorValueInfo("MaxI", FloatS(st.MaxI.GetScalarValue())));
        }
      }

      if (st.MaxV != UTL_VOID) {
        if (maxV < 0 || maxV > forceVmax) {
          msg << " MaxV should be between 0V and 60V.";
          errors.push_back(UTL_ErrorValueInfo("MaxV", FloatS(st.MaxV.GetScalarValue())));
        }
      }

      if (st.MinI != UTL_VOID) {
        if (minI < iLimitMin * +GANG_MAX || minI > 0) {
            msg << " MinI should be between " << iLimitMin * +GANG_MAX << "A and 0A.";
          errors.push_back(UTL_ErrorValueInfo("MinI", FloatS(st.MinI.GetScalarValue())));
        }
      }

      if (st.MinV != UTL_VOID) {
        if (minV < forceVmin || minV > 0) {
          msg << " MinV should be between -60V and 0V.";
          errors.push_back(UTL_ErrorValueInfo("MinV", FloatS(st.MinV.GetScalarValue())));
        }
      }

      if (st.ChanLimitI != UTL_VOID) {
        if (chanLimitI < iLimitMin || chanLimitI > iLimitMax || std::abs(chanLimitI) == 0.0) {
          msg << " ChanLimitI should between " << iLimitMin << "A and " << iLimitMax << "A and not be 0.0A.";
          errors.push_back(UTL_ErrorValueInfo("ChnLimitI", FloatS(st.ChanLimitI.GetScalarValue())));
        }
      }

      if (st.ChanLimitV != UTL_VOID) {
        if (chanLimitV < forceVmin || chanLimitV > forceVmax) {
          msg << " ChanLimitV should between -60V and 60V.";
          errors.push_back(UTL_ErrorValueInfo("ChnLimitV", FloatS(st.ChanLimitV.GetScalarValue())));
        }
      }

      if (errors.size()) {
        ret &= false;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      msg.str().c_str(),
                      *prMgr->GetCurrentPins(),
                      NO_SITES,
                      errors,
                      __FILE__, __LINE__);
        return ret;
      }
    }

    int retGang(true);
    const bool isPulseMode(st.Config.GetScalarValue() == VI_CONFIG_PULSED);
    const int gangFactor = calculateGangFactor(maxI, minI, chanLimitI, isPulseMode, retGang);

    if (!retGang) {
      ret &= false;
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "For HCVI, the valid number of ganged channels is 1 to 4. Please check the combination of MaxI, MinI and ChnLimitI. (HCVI/VI_PR_CONFIG_SETUP)",
                      *prMgr->GetCurrentPins(),
                      NO_SITES,
                      "MaxI", st.MaxI == UTL_VOID ? UTL_VOID : FloatS(maxI),
                      "MinI", st.MinI == UTL_VOID ? UTL_VOID : FloatS(minI),
                      "ChnLimitI", st.ChanLimitI == UTL_VOID ? UTL_VOID : FloatS(chanLimitI),
                      "gangFactor", IntS(gangFactor),
                      __FILE__,
                      __LINE__);
      return ret;
    }

    {
      std::ostringstream msg;
      UTL_ErrorValueList errors;
      msg << "Regarding HCVI with VI.SetConfig(), ";
      if (st.ChanLimitV != UTL_VOID) {
        // there is no stacking in HCVI, so chanLimitV is not possible to be smaller than maxV or minV
        bool isFailed = false;
        if (std::abs(chanLimitV) < maxV) {
          errors.push_back(UTL_ErrorValueInfo("MaxV", st.MaxV == UTL_VOID ? UTL_VOID : FloatS(st.MaxV.GetScalarValue())));
          isFailed = true;
        }
        if (-std::abs(chanLimitV) > minV) {
          errors.push_back(UTL_ErrorValueInfo("MinV", st.MinV == UTL_VOID ? UTL_VOID : FloatS(st.MinV.GetScalarValue())));
          isFailed = true;
        }
        if (isFailed)
          msg << "ChanLimitV should not smaller than the magnitude of MaxV or MinV because there is no stacking in HCVI.";
          errors.push_back(UTL_ErrorValueInfo("ChnLimitV", FloatS(st.ChanLimitV.GetScalarValue())));
      }

      if (st.ChanLimitI != UTL_VOID) {
        // gangFacotor has been calculated to satisfy maxI and minI, so just verify the chanLimitI*gangFactor >= maxI/minI
        bool isFailed = false;
        if (std::abs(chanLimitI) * gangFactor < maxI) {
          errors.push_back(UTL_ErrorValueInfo("MaxI", st.MaxI == UTL_VOID ? UTL_VOID : FloatS(st.MaxI.GetScalarValue())));
          isFailed = true;
        }
        if (-std::abs(chanLimitI) * gangFactor > minI) {
          errors.push_back(UTL_ErrorValueInfo("MinI", st.MinI == UTL_VOID ? UTL_VOID : FloatS(st.MinI.GetScalarValue())));
          isFailed = true;
        }
        if (isFailed) {
          msg << " In other hand, the magnitude of ChanLimitI times the gang factor should be greater or equal to the MaxI or MinI. (HCVI/VI_PR_CONFIG_SETUP)";
          errors.push_back(UTL_ErrorValueInfo("ChnLimitI", FloatS(st.ChanLimitI.GetScalarValue())));
          errors.push_back(UTL_ErrorValueInfo("Gang Factor", IntS(gangFactor)));
        }
      }

      if (errors.size()) {
        ret &= false;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), *prMgr->GetCurrentPins(), NO_SITES, errors, __FILE__, __LINE__);
        return ret;
      }
    }

    Core::Resource const &rsrcs = pins.GetFilteredTesterBusResource();
    Core::Resource busyRsrcs = detectAllAwgBusyRsrcs(rsrcs);
    Core::Resource concernedBusyRsrcs(rsrcs);
    concernedBusyRsrcs &= busyRsrcs;
    const bool hasAwgBusy = concernedBusyRsrcs.any();
    unsigned numAwgError(0);
    StringS pinStr;

    UsedChannelRecord usedChannelRecord;
    for (utl_IPinMLIter piter = pins.RBegin(); !piter.End(); --piter) {
      const int instance(piter->GetInstance());

      if (!usedChannelRecord.insert(instance)) continue;

      const Core::ResourceItem &masterItem(piter->GetTesterBusResourceItem());

      if (gangFactor > 1) {
        if (prConnectPath->GetCache(instance) != VI_DISCONNECTED) {
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
                          "It is not allowed to do dynamic ganging while the pin is not disconnected. (HCVI/VI_PR_CONFIG_SETUP)",
                          *piter,
                          UTL_VOID,
                          __FILE__, __LINE__);
          ret &= false;
        }

        if (prGateState->GetCache(instance) == VI_GATE_ON) {
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
                          "It is not allowed to do dynamic ganging while the pin is not in gate off state. (HCVI/VI_PR_CONFIG_SETUP)",
                          *piter,
                          UTL_VOID,
                          __FILE__, __LINE__);
          ret &= false;
        }
      }

      if (!isPulseMode && prRailsMode->GetCache(instance) == VI_RAILS_HIGH_CURRENT) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "It is not allowed to set to continuous mode while the pin is in high current rail mode. (HCVI/VI_PR_CONFIG_SETUP)",
                        *piter,
                        "Rail mode", VIRailsModeS(VI_RAILS_HIGH_CURRENT),
                        __FILE__, __LINE__);
        ret &= false;
      }

      const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_HCVI);
      const int channel(channelIndex % NUM_CHANNELS_PER_BOARD_HCVI + 1); // 1 base
      if (!ChannelGangMgr::getReference().isLegalMasterChannel(channel, gangFactor)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Channel usage error - specified pin is not a valid master channel of ganged group. (HCVI/VI_PR_CONFIG_SETUP)",
                        UTL_GetPinMLFromPgid((*piter).GetPgid()),
                        (*piter).GetSite(),
                        "Gang Multiplier",
                        IntS(gangFactor),
                        __FILE__,
                        __LINE__);
        ret &= false;
      }
      else {
        // doesn't allow gang/ungang the channel because the constraints have previously setup via the PinType.
        bool enableGanging(false);
        if (!validatePinTypeConstraints(piter, enableGanging)) ret &= false;
        else {
          // check enable ganging in PinType when gangFactor > 1 
          if (gangFactor > 1 && !enableGanging) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Dynamic ganging is not allowed. Please check the associated PinType in PackageTool, of which the 'Enable Ganging' should be selected. (HCVI/VI_PR_CONFIG_SETUP)",
                            *piter,
                            "Gang Multiplier",
                            IntS(gangFactor),
                            __FILE__, __LINE__);
            ret &= false;
          }

          // check all resources are not ganged already
          for (int offset(0); offset < gangFactor; ++offset) {
            const Core::ResourceItem &offsetItem = getChannelOffsetRsrcItem(masterItem, offset);
            if (ChannelGangMgr::getReference().isGanged(offsetItem)) {
              UTL_ReportError(UTL_ERR_INVALID_SETUP,
                              "The channel is already dynamic ganged. Please call VI.SetConfigIndependent() to ungang it first. (HCVI/VI_PR_CONFIG_SETUP)",
                              *piter,
                              UTL_VOID,
                              __FILE__, __LINE__);
              ret &= false;
            }
          }
        }
      }

      // check AWG busy status
      if (gangFactor > 1 && hasAwgBusy && concernedBusyRsrcs.hasIntersect(masterItem)) {
        if (numAwgError) {
          pinStr += ", "; // separate existing message
        }
        pinStr += masterItem.getName().c_str();
        ++numAwgError;
      }
    } // for (piter = pins.RBegin(); !piter.End(); --piter)

    if (numAwgError) {
      ret &= false;
      UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                      "Cannot do dynamic ganging on a pin that is used by an active waveform (HCVI/VI_PR_CONFIG_SETUP).",
                      *prMgr->GetCurrentPins(),
                      NO_SITES,
                      "Active pin resources", pinStr,
                      __FILE__, __LINE__);
    }

    break;
  }

  case UTL_VI_SET_CONFIG_NO_MODE_TASK:
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "HCVI doesn't support VI.SetConfig(const PinML &Pins, const FloatM &MaxV, const FloatM &MaxI)",
                      *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      ret &= false;
      break;

  case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "HCVI doesn't support VI.SetConfig(const PinML &Pins, const FloatM &MaxV, const FloatM &MaxI, const VIConfigModeM &Config)",
                      *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      ret &= false;
      break;

  default:
    ret &= false;
    break;
  }
  return ret;
}

void HCVI_PR_CONFIG_SETUP::Write(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value)
{
  DO_PROFILE(Profiler profiler("HCVI_PR_CONFIG_SETUP::Write"));
  const UTL_VI_CONFIG_SETUP_STRUCT& st(static_cast<const UTL_VI_CONFIG_SETUP_STRUCT&>(value));

  switch (st.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
    SetPinsIndependent(pins);
    break;
  case UTL_VI_SET_CONFIG_WITH_LIMITS_TASK:
  {
    double forceVmin, forceVmax;
    double forceImin, forceImax;
    prForceV->GetConstraints(forceVmin, forceVmax);
    prForceI->GetConstraints(forceImin, forceImax);

    // maxV/maxI/configMode are required parameters
    const double maxV = st.MaxV.GetScalarValue();
    const double minV = (st.MinV == UTL_VOID) ? 0.0 : st.MinV.GetScalarValue();
    const double maxI = st.MaxI.GetScalarValue();
    const double minI = (st.MinI == UTL_VOID) ? 0.0 : st.MinI.GetScalarValue();
    const double chanLimitV = (st.ChanLimitV == UTL_VOID) ? forceVmax : st.ChanLimitV.GetScalarValue();
    const double chanLimitI = (st.ChanLimitI == UTL_VOID) ? 0.0: st.ChanLimitI.GetScalarValue();

    int retGang(true);
    const bool isPulseMode(st.Config.GetScalarValue() == VI_CONFIG_PULSED);
    const int gangFactor = calculateGangFactor(maxI, minI, chanLimitI, isPulseMode, retGang);

    const double actMaxI = maxI;
    const double actMinI = (st.MinI == UTL_VOID) ? (((st.ChanLimitI == UTL_VOID) ? (std::abs(maxI) <= 5.0 ? -5.0 : forceImin) : -std::abs(chanLimitI)) * gangFactor) : minI;
    const double actMaxV = maxV;
    const double actMinV = (st.MinV == UTL_VOID) ? -std::abs(chanLimitV) : minV;
    const double actChnLimitV = chanLimitV;
    const double actChnLimitI = (chanLimitI >= 0 ? 1.0 : -1.0) * std::max(actMaxI, std::abs(actMinI)) / gangFactor;


    UsedChannelRecord usedChannelRecord;
    for (utl_IPinMLIter piter = pins.RBegin(); !piter.End(); --piter) {
      const int instance(piter->GetInstance());

      if (!usedChannelRecord.insert(instance)) continue;

      const Core::ResourceItem &masterItem(piter->GetTesterBusResourceItem());

      ChannelGangMgr::getReference().insertGangedResource(masterItem, gangFactor);

      prConfigVmax->SetCache(instance, actMaxV);
      prConfigVmin->SetCache(instance, actMinV);
      prConfigVChannelLimit->SetCache(instance, actChnLimitV);
      prConfigImax->SetCache(instance, actMaxI);
      prConfigImin->SetCache(instance, actMinI);
      prConfigIChannelLimit->SetCache(instance, actChnLimitI);
      prConfigMode->SetCache(instance, isPulseMode ? VI_CONFIG_PULSED : VI_CONFIG_CONTINUOUS);

      // update hw constraints
      UTLPinTypeStruct ptStruct(piter->GetPinTypeID());
      UTLPinType pinType(ptStruct.PinTypeObjID);
      int hwType = piter->GetHardwareType();
      pinType.UpdateHWConstraint(hwType, PINTYPE_CURRENT, actMinI, actMaxI);
      pinType.UpdateHWConstraint(hwType, PINTYPE_VOLTAGE, actMinV, actMaxV);
    }
    break;
  }

  case UTL_VI_SET_CONFIG_NO_MODE_TASK:
  case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
  default:
    break;
  }
}

void HCVI_PR_CONFIG_SETUP::SetPinsIndependent(utl_IPinML const &pins)
{
  double forceVmin, forceVmax;
  double forceImin, forceImax;
  prForceV->GetConstraints(forceVmin, forceVmax);
  prForceI->GetConstraints(forceImin, forceImax);

  Core::Resource expandedRsrc;
  ChannelGangMgr::getReference().expandRsrc(expandedRsrc, pins.GetFilteredTesterBusResource());
  prRailsVSetup->writePulseMode(expandedRsrc, true); // write register back to pulse mode

  UsedChannelRecord usedChannelRecord;
  for (utl_IPinMLIter piter(pins.RBegin()); !piter.End(); --piter) {
    const int instance(piter->GetInstance());

    if (!usedChannelRecord.insert(instance)) continue;

    const Core::ResourceItem &masterItem(piter->GetTesterBusResourceItem());

    prConfigImax->SetCache(instance, prConfigImax->GetInitValue());
    prConfigImin->SetCache(instance, prConfigImin->GetInitValue());
    prConfigIChannelLimit->SetCache(instance, prConfigIChannelLimit->GetInitValue());
    prConfigVmax->SetCache(instance, prConfigVmax->GetInitValue());
    prConfigVmin->SetCache(instance, prConfigVmin->GetInitValue());
    prConfigVChannelLimit->SetCache(instance, prConfigVChannelLimit->GetInitValue());
    prConfigMode->SetCache(instance, prConfigMode->GetInitValue());
    
    unsigned pinTypeID(piter->GetPinTypeID());
    UTLPinTypeStruct ptStruct(pinTypeID);
    UTLPinType pinType(ptStruct.PinTypeObjID);
    // update hw constraints
    int hwType(piter->GetHardwareType());
    pinType.UpdateHWConstraint(hwType, PINTYPE_CURRENT, -forceImax, forceImax);
    pinType.UpdateHWConstraint(hwType, PINTYPE_VOLTAGE, -forceVmax, forceVmax);

    ChannelGangMgr::getReference().removeGangedResource(masterItem);
  }
}


HCVI_PIN_TYPE_INTERPRETER::HCVI_PIN_TYPE_INTERPRETER(UTL_DRIVER *driver, int hwType) :
  VI_PIN_TYPE_INTERPRETER(driver, hwType),
  doReset(true)
{
}

void HCVI_PIN_TYPE_INTERPRETER::setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                                              UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigVmin,
                                              UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigVmax,
                                              UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigImin,
                                              UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigImax,
                                              HCVI_PR_FLOAT_MUX_PM1D      *lprForceV,
                                              HCVI_PR_FLOAT_MUX_PM1D      *lprForceI,
                                              HCVI_PR_FLOAT_MUX_PM1D      *lprForceVRange,
                                              HCVI_PR_FLOAT_MUX_PM1D      *lprForceIRange,
                                              HCVI_PR_FLOAT_MUX_PM1D      *lprMeasureVRange,
                                              HCVI_PR_FLOAT_MUX_PM1D      *lprMeasureIRange,
                                              HCVI_PR_FLOAT_MUX_PM1D      *lprClampVMin,
                                              HCVI_PR_FLOAT_MUX_PM1D      *lprClampVMax,
                                              UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMin,
                                              UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMax,
                                              HCVI_PR_FLOAT_MUX_PM1D      *lprClampIMin,
                                              HCVI_PR_FLOAT_MUX_PM1D      *lprClampIMax)
{
  prMgr = lprMgr;
  prConfigVmin    = lprConfigVmin;
  prConfigVmax    = lprConfigVmax;
  prConfigImin    = lprConfigImin;
  prConfigImax    = lprConfigImax;
  prForceV        = lprForceV;
  prForceI        = lprForceI;
  prForceVRange   = lprForceVRange;
  prForceIRange   = lprForceIRange;
  prMeasureVRange = lprMeasureVRange;
  prMeasureIRange = lprMeasureIRange;
  prClampVMin     = lprClampVMin;
  prClampVMax     = lprClampVMax;
  prClampIMin     = lprClampIMin;
  prClampIMax     = lprClampIMax;
  prPerChannelClampIMin = lprPerChannelClampIMin;
  prPerChannelClampIMax = lprPerChannelClampIMax;
  m_pinSharingInfo.setPropertyManager(lprMgr);
}

void HCVI_PIN_TYPE_INTERPRETER::PinSharingInfo::reset()
{
  if (!hasConstruct) return; // if it is not the first DoReset, return

  fullAndPartialRsrcsMask.clear();
  processedRsrcsMask.clear();
  rsrcsSharingErrorMap.clear();
  acrossPinTypeRsrcsMask.clear();
  pinTypeRsrcsMap.clear();
  hasConstruct = false;
}

void HCVI_PIN_TYPE_INTERPRETER::PinSharingInfo::construct(const UTLPinType& pinType)
{
  if (hasConstruct) return; // if it is not manipulating the first pinType, return

  Core::ResourceManager *rsrcMgr =  &Core::ResourceManager::Reference();
  const Core::ResourceManager::SiteGroups siteGroups = rsrcMgr->getSiteGroups();
  if (siteGroups.find(0) != siteGroups.end()) { // if site 0 does not exist, it means there are no shared (full/partial) resources
    // siteGroups[0] contains all shared rsrcs (full across sites, partial across sites and partial across pins and sites)
    // record fullAndPartialRsrcs contains rsrcs that looks like full sharing but also includes partial sharing
    Core::Resource fullAndPartialRsrcs = getAllHcviInstanceRsrcs();
    for (const auto &itr : siteGroups)
      fullAndPartialRsrcs &= *itr.second;
    fullAndPartialRsrcsMask = fullAndPartialRsrcs.constructMask(false);

    // record true partial sharing rsrcs across pins and sites
    Core::Resource truePartialRsrcs(*siteGroups.begin()->second);
    truePartialRsrcs &= getAllHcviInstanceRsrcs();
    truePartialRsrcs -= fullAndPartialRsrcs;

    // report errors for truePartialRsrcs
    std::array<std::string, 3> patterns = { "MixedPin[A-Z].", ".SiteShared[A-Z]", "_Xxx"}; // string to be removed
    if (truePartialRsrcs.any()) {
      for (Core::RsrcItemIter rItr(truePartialRsrcs); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
        std::string pinName = rsrcItem.getName();
        for (const auto &itr : patterns)
          pinName = std::regex_replace(pinName, std::regex(itr), "");
        rsrcsSharingErrorMap[rsrcItem.getRsrcNum()] = { pinName.c_str() };
      }
      reportAndClearError(pinType);
    }
  }
  hasConstruct = true;
}

// check all rsrcs with a single user pin (PinM)
void HCVI_PIN_TYPE_INTERPRETER::PinSharingInfo::checkAndRecordIllegalSharingRsrcs(const Cosmos::BitMask &rsrcsMask, const StringS &pinName)
{
  // already reported errors for true partial sharing in construct(),
  // so only need to check rsrcs that looks like full sharing but it's not legal, full sharing
  if (rsrcsMask.isSingle() ||                           // rsrcsMask is a true full sharing
    !fullAndPartialRsrcsMask.hasIntersect(rsrcsMask)) // rsrcsMask is a true non shared (not part of any shared rsrc)
    return;

  // record errors to be reported
  Cosmos::BitMask sharedRsrcMask = fullAndPartialRsrcsMask & rsrcsMask;
  for (auto maskItr = sharedRsrcMask.begin(); maskItr != sharedRsrcMask.end(); ++maskItr) {
    const auto itr = rsrcsSharingErrorMap.find(*maskItr);
    if (itr != rsrcsSharingErrorMap.end())
      itr->second.push_back(pinName);
    else
      rsrcsSharingErrorMap[*maskItr] = {pinName};
  }
}

void HCVI_PIN_TYPE_INTERPRETER::PinSharingInfo::checkAndRecordIllegalPinTypeRsrc(const int &rsrcNum, const PinTypeConstraintArr &arr)
{
  if (processedRsrcsMask[rsrcNum]) { // found the same rsrc that appear in previous pinType(s)
    const auto itr = pinTypeRsrcsMap.find(arr);
    if (itr != pinTypeRsrcsMap.end()) {
      if (!itr->second[rsrcNum])
          acrossPinTypeRsrcsMask += rsrcNum; // found the same pinType, but it does not contain the rsrc
    }
    else {
      acrossPinTypeRsrcsMask += rsrcNum;     // not found the same pinType, the rsrc already appeared in previous different pinType
    }
  }
}

void HCVI_PIN_TYPE_INTERPRETER::PinSharingInfo::reportAndClearError(const UTLPinType& pinType)
{
  if (rsrcsSharingErrorMap.empty() && acrossPinTypeRsrcsMask.empty()) return; // no errors

  Core::ResourceManager *rsrcMgr = &Core::ResourceManager::Reference();
  std::ostringstream stm;
  // report cross sites/pins error
  if (!rsrcsSharingErrorMap.empty()) {
    stm << "HCVI does not support partial sharing of pin resource." << std::endl;
    for (auto &it : rsrcsSharingErrorMap) {
      int rsrcNum = it.first;
      const Core::ResourceItem& rsrcItem = rsrcMgr->getResourceItem(rsrcNum);
      stm << rsrcItem2ErrStr(rsrcItem)
          << " is partially shared across "
          << (it.second.size() > 1 ? "pins and sites" : "sites")
          << " by Pins: ";
      // print pinNames
      for (auto &pinName : it.second) {
        stm << pinName << ((&pinName != &it.second.back()) ? ", " : ".");
      }
      stm << std::endl;
    }
    rsrcsSharingErrorMap.clear();
    UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
                    stm.str().c_str(),
                    *prMgr->GetCurrentPins(), NO_SITES, pinType.GetPinTypeObject(), __FILE__, __LINE__);
  }

  if (acrossPinTypeRsrcsMask.any()) {
    stm.clear();
    stm << "HCVI does not allow resource sharing by PinTypes that have different constraints." << std::endl;
    // report cross pinType error
    for (auto maskItr = acrossPinTypeRsrcsMask.begin(); maskItr != acrossPinTypeRsrcsMask.end(); ++maskItr) {
      const Core::ResourceItem& rsrcItem = rsrcMgr->getResourceItem(*maskItr);
      stm << rsrcItem2ErrStr(rsrcItem)
          << " is used by PinTypes that have different constraints." << std::endl;
    }
    acrossPinTypeRsrcsMask.clear();
    UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
                    stm.str().c_str(),
                    *prMgr->GetCurrentPins(), NO_SITES, pinType.GetPinTypeObject(), __FILE__, __LINE__);
  }
}

void HCVI_PIN_TYPE_INTERPRETER::PinSharingInfo::recordProcessedRsrcsAndPinType(const Cosmos::BitMask &rsrcsMask, const PinTypeConstraintArr &arr)
{
  processedRsrcsMask |= rsrcsMask;      // all processed rsrcs thus far for all processed pintypes
  const auto itr = pinTypeRsrcsMap.find(arr);
  if (itr != pinTypeRsrcsMap.end())
    itr->second |= rsrcsMask;          // found the same pinType, add rsrcs to the found pinType
  else
    pinTypeRsrcsMap[arr] = rsrcsMask; // add new pinType and rsrcs to pinTypeRsrcsMap
}

void HCVI_PIN_TYPE_INTERPRETER::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  Profiler p ("HCVI_PIN_TYPE_INTERPRETER::Write");
  // Note this method gets called once per unique pin type name, where __Type = VI and __Instrument contains the token "HCVI"
  UTLPinTypeStruct const &val(static_cast<UTLPinTypeStruct const &>(value));

  // The base class needs to be called first in order to initialize the constraints tracking infrastructure
  VI_PIN_TYPE_INTERPRETER::Write(pins, value);

  //This method will be called multiple times in the order of {If-block, If-block, ... (n times), Else-block, Else-block, ...(n times)} for n PinTypes.
  if (val.DoReset) { // cleanup for new configuration
    if (doReset) { //reset once.
      ChannelGangMgr::getReference().clear();
      m_pinSharingInfo.reset();
      doReset = false;
    }
    return;
  }

  //Raise the flag so that next time the procedure of reseting SW content will be executed in the If-block.
  doReset = true;

  //======================================================================================================
  //Validations:
  // 1. Examine if the PinType object itself and its content are valid. If not, report and return.
  //     1-1. PinType object itself
  //     1-2. PinType content
  // 2. Examine the deduced gang multiplier and the condition of allowing ganging are valid and consistent.
  //    If not, report and return.
  // 3. The following two validations can go on independently within a pin-loop. Collect all the error messages
  //    of all the failures and report them after the pin-loop completes.
  //      3-1. PinSharing
  //      3-2. Ganging
  //           3-2-1. master channel
  //           3-2-2. slave channel(s)
  //======================================================================================================
  
  //Validation (1-1): check pin type objects itself
  UTLPinType pinType(val.PinTypeObjID);
  if ( !pinType.Valid() || (PINTYPE_VI_PIN != pinType.GetBasicType()) ) {
    pinType.SetResolveError();
    return;
  }
  const UTLVIPinType pinTypeVi(pinType.GetVIPinType());
  if ( !pinTypeVi.Valid() ) {
    pinType.SetResolveError();
    return;
  }

  //Access the PinType content and validate it
  const double hwVmax (prConfigVmax->GetInitValue());
  const double hwVmin (prConfigVmin->GetInitValue());
  const double hwImax (prConfigImax->GetInitValue() * +GANG_MAX);
  const double hwImin (prConfigImin->GetInitValue() * +GANG_MAX);

  FloatS vMax(UTL_VOID), vMin(UTL_VOID), iMax(UTL_VOID), iMin(UTL_VOID);
  pinType.GetUserConstraints(PINTYPE_VOLTAGE, vMin, vMax);
  pinType.GetUserConstraints(PINTYPE_CURRENT, iMin, iMax);

  // TODO, support load capacitance definition in the adapterboard
  // FloatS cMin(UTL_VOID), cMax(UTL_VOID);
  // pinType.GetUserConstraints(PINTYPE_DECOUPLING, cMin, cMax);

  auto validatePinTypeContent = [=](std::stringstream& ssMsg) -> bool {
    static const char *strTitleRange = "[PinType for HCVI] Constraint(s) out of range\n";
    bool retRange = true;
    bool retOrder = true;

    if (vMin != UTL_VOID && (vMin < hwVmin || vMin > 0.0))  {
      if (retRange) ssMsg << strTitleRange;
      ssMsg << "Minimum voltage out of range."
            << std::endl << "value: " << addUnitForVIvalue(vMin, "V")
            << std::endl << "Min: "   << addUnitForVIvalue(hwVmin, "V")
            << std::endl << "Max: "   << addUnitForVIvalue(0.0, "V")
            << std::endl;
      retRange = false;
    }
    if (vMax != UTL_VOID && (vMax < 0.0 || vMax > hwVmax)) {
      if (retRange) ssMsg << strTitleRange;
      ssMsg << "Maximum voltage out of range."
            << std::endl << "value: " << addUnitForVIvalue(vMax, "V")
            << std::endl << "Min: "   << addUnitForVIvalue(0.0, "V")
            << std::endl << "Max: "   << addUnitForVIvalue(hwVmax, "V")
            << std::endl;
      retRange = false;
    }
    if (iMin != UTL_VOID && (iMin < hwImin || iMin > 0.0)) {
      if (retRange) ssMsg << strTitleRange;
      ssMsg << "Minimum current out of range."
            << std::endl << "value: " << addUnitForVIvalue(iMin, "A")
            << std::endl << "Min: "   << addUnitForVIvalue(hwImin, "A")
            << std::endl << "Max: "   << addUnitForVIvalue(0.0, "A")
            << std::endl;
      retRange = false;
    }
    if (iMax != UTL_VOID && (iMax < 0.0 || iMax > hwImax)) {
      if (retRange) ssMsg << strTitleRange;
      ssMsg << "Maximum current out of range."
            << std::endl << "value: " << addUnitForVIvalue(iMax, "A")
            << std::endl << "Min: "   << addUnitForVIvalue(0.0, "A")
            << std::endl << "Max: "   << addUnitForVIvalue(hwImax, "A")
            << std::endl;
      retRange = false;
    }
    if (!retRange || !retOrder) {
      iPinML2ErrSS(pins, ssMsg);
      return false;
    }
    return true;
  };

  std::stringstream ssErrMsg;
  const bool hasUserConstraint =
            (vMax != UTL_VOID) || (vMin != UTL_VOID) ||
            (iMax != UTL_VOID) || (iMin != UTL_VOID) ; //||
            //(cMax != UTL_VOID) || (cMin != UTL_VOID) ;

  //Validation (1-2) - PinType content
  if (hasUserConstraint) {
    if (!validatePinTypeContent(ssErrMsg)) {
      pinType.SetResolveError();
      UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                       ssErrMsg.str().c_str(),
                       *prMgr->GetCurrentPins(),
                       NO_SITES, pinType.GetPinTypeObject(),
                       __FILE__, __LINE__);
      return;
    }
  }

  /// determine gangFactor, configI and configV
  int gangFactor = +GANG_X1;
  double configImin = prConfigImin->GetInitValue();
  double configImax = prConfigImax->GetInitValue();
  double configVmin = prConfigVmin->GetInitValue();
  double configVmax = prConfigVmax->GetInitValue();
  if (hasUserConstraint) {
    configImin = iMin == UTL_VOID ? 0.0 : (double)iMin;
    configImax = iMax == UTL_VOID ? 0.0 : (double)iMax;
    const double reqImax = std::max(fabs(configImin), fabs(configImax));
    const int gangFactorNonHighCurrent = reqImax == 0.0 ? +GANG_X1 : std::ceil(reqImax /  5.0);
    const int gangFactorHighCurrent    = reqImax == 0.0 ? +GANG_X1 : std::ceil(reqImax / 30.0);
    bool isHighCurrent = false;
    if (gangFactorNonHighCurrent > +GANG_MAX) {
      isHighCurrent = true;
      gangFactor = gangFactorHighCurrent;
    }
    else {
      isHighCurrent = false;
      gangFactor = gangFactorNonHighCurrent;
    }

    configImin = iMin == UTL_VOID ? (isHighCurrent ? -30.0 * gangFactor : -5.0 * gangFactor ) : (double)iMin;
    configImax = iMax == UTL_VOID ? (isHighCurrent ?  30.0 * gangFactor :  5.0 * gangFactor ) : (double)iMax;
  }

  const GANG_MULTIPLIER gangMultiplier(static_cast<GANG_MULTIPLIER>(gangFactor));
  const bool allowGanging = (UTL_DRIVER_MANAGER::IsUDSProgram()) ? true : pinTypeVi.CheckControlFlag(UTLVIPinType::AllowGanging);

  auto validateGangMultiplier = [gangMultiplier, allowGanging, gangFactor,
                                  &pins,
                                  &vMax = std::as_const(vMax),
                                  &vMin = std::as_const(vMin),
                                  &iMax = std::as_const(iMax),
                                  &iMin = std::as_const(iMin)]
      (std::stringstream& ssMsg) -> bool {

    static const StringS empty;

    if (!allowGanging && gangMultiplier != GANG_X1) {
      ssMsg << "[PinType for HCVI] Does not allow ganging but the constraints would yield ganged channels."
            << std::endl << "Number of ganged channels: " << gangFactor
            << std::endl << "Max current of constraint: " << (iMax != UTL_VOID ? addUnitForVIvalue(iMax, "A").GetText() : empty)
            << std::endl << "Min current of constraint: " << (iMin != UTL_VOID ? addUnitForVIvalue(iMin, "A").GetText() : empty)
            << std::endl;
      iPinML2ErrSS(pins, ssMsg);
      return false;
    }

    return true;
  };

  //Validation (2) - Deduced gang multiplier and the condition of allowing ganging or not.
  if (!validateGangMultiplier(ssErrMsg)) {
    pinType.SetResolveError();
    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                     ssErrMsg.str().c_str(),
                     *prMgr->GetCurrentPins(),
                     NO_SITES, pinType.GetPinTypeObject(),
                     __FILE__, __LINE__);
    return;
  }

  bool passGanging = true; // updated in validation (3-2)
  PinSharingInfo::PinTypeConstraintArr pinTypeConstraints = {vMin, vMax, iMin, iMax};
  Cosmos::BitMask pinMRsrcMask; // all resources of the PinM
  std::stringstream ssErrMsgGanging;

  m_pinSharingInfo.construct(pinType);
  for (auto pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    //Validation (3-1) - PinSharing
    const Core::ResourceItem& rsrcItem = pinItr->GetTesterBusResourceItem();
    const int rsrcNum = rsrcItem.getRsrcNum();
    pinMRsrcMask += rsrcNum;

    // check pinType, if the rsrc appears in different pinTypes
    m_pinSharingInfo.checkAndRecordIllegalPinTypeRsrc(rsrcNum, pinTypeConstraints);

    if (m_pinSharingInfo.anyRsrcNeedToValidate()) {
      utl_IPinMLIter tmpItr(pinItr);
      ++tmpItr;
      // Check the rsrcs within a single user pin
      if (tmpItr.End() || pinItr->GetPgid() != tmpItr->GetPgid()) { // if the current pinItr is the last in a single user pin
        // Conditions for entering this, ex. 2 user pins and maxSite = 3, pinItr for 2*3 = 6 times
        // 1st pinItr => user pin 1, site 1, pgid 113
        // 2nd pinItr => user pin 1, site 2, pgid 113
        // 3rd pinItr => user pin 1, site 3, pgid 113 <= pinItr
        // 4th pinItr => user pin 2, site 1, pgid 114 <= tmpItr
        // 5th pinItr => user pin 2, site 2, pgid 114
        // 6th pinItr => user pin 2, site 3, pgid 114 <= pinItr
        // 7th pinItr.End() is true                   <= tmpItr
        // the 3rd and 6th pinItr will enter this if condition
        m_pinSharingInfo.checkAndRecordIllegalSharingRsrcs(pinMRsrcMask, pinItr->GetPinName());
        pinMRsrcMask.clear();
      }
    }

    //Validation (3-2) - Ganging
    static const char *errGangingTitle = "[HCVI Ganging] Invalid ganging condition(s).\n";

    //Validation (3-2-1) - master channel of Ganging
    if (false == ChannelGangMgr::isLegalMasterChannel(pinItr->GetBoardChannel(), gangMultiplier)) {
      if (passGanging) ssErrMsgGanging << errGangingTitle;
      //single line
      ssErrMsgGanging << iPinMLIter2ErrStr(pinItr)
                      << FmtStrBuffer(" - Channel #%d cannot be the master of x%d ganging.", pinItr->GetBoardChannel(), gangMultiplier).getBuf()
                      << std::endl;
      passGanging &= false;
      continue;
    }

    auto validateGangedChn = [gangMultiplier,
                              &ssErrMsgGanging,
                              &pinItr = std::as_const(pinItr),
                              &rsrcItem,
                              &passGanging = std::as_const(passGanging)]
        (const int slaveChnOffset) -> bool {

      const Core::ResourceItem &slaveRsrcItem = getChannelOffsetRsrcItem(rsrcItem, slaveChnOffset);
      if (ChannelGangMgr::getReference().isGanged(slaveRsrcItem)) {
        if (passGanging) ssErrMsgGanging << errGangingTitle;
        //FIXME: the error message is expected to include the Pin information which occupied the channel beforehand.
        ssErrMsgGanging << iPinMLIter2ErrStr(pinItr)
                        << " - " << rsrcItem2ErrStr(slaveRsrcItem)
                        << FmtStrBuffer(" cannot be the slave of x%d ganging because it was used in another ganging configuration.", gangMultiplier).getBuf()
                        << std::endl;
        return false;
      }
      return true;
    };

    //Validation (3-2-2) - slave channel(s) of Ganging
    for (int slaveOffset = 1; slaveOffset < gangFactor; ++slaveOffset) {
      passGanging &= validateGangedChn(slaveOffset);
    }
  }
  m_pinSharingInfo.recordProcessedRsrcsAndPinType(pins.GetFilteredTesterBusResource().constructMask(false),
                                                  pinTypeConstraints);

  //Error reporting for validation (3).
  if (m_pinSharingInfo.hasErrors() || !passGanging) {
    pinType.SetResolveError();

    if (m_pinSharingInfo.hasErrors())
      m_pinSharingInfo.reportAndClearError(pinType);

    if (!passGanging)
      UTL_ReportError (UTL_ERR_INVALID_CONTEXT,
                       ssErrMsgGanging.str().c_str(),
                       *prMgr->GetCurrentPins(),
                       NO_SITES, pinType.GetPinTypeObject(),
                       __FILE__, __LINE__);
    return;
  }

  const double vclampMax = vMax == UTL_VOID ? prClampVMax->GetInitValue() : std::min(prClampVMax->GetInitValue(), configVmax);
  const double vclampMin = vMin == UTL_VOID ? prClampVMin->GetInitValue() : std::max(prClampVMin->GetInitValue(), configVmin);
  const double iclampMax = iMax == UTL_VOID ? prClampIMax->GetInitValue() * gangFactor : std::min(prClampIMax->GetInitValue() * gangFactor, configImax);
  const double iclampMin = iMin == UTL_VOID ? prClampIMin->GetInitValue() * gangFactor : std::max(prClampIMin->GetInitValue() * gangFactor, configImin);

  UsedChannelRecord usedChannelRecord;
  for (auto pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    const int instance = pinItr->GetInstance();

    if (!usedChannelRecord.insert(instance)) continue;

    if (gangFactor > 1)
      ChannelGangMgr::getReference().insertGangedResource(pinItr->GetTesterBusResourceItem(), gangFactor);

    // update caches
    prConfigImin   ->SetCache(instance, configImin);
    prConfigImax   ->SetCache(instance, configImax);
    prConfigVmin   ->SetCache(instance, configVmin);
    prConfigVmax   ->SetCache(instance, configVmax);
    prForceV       ->SetCache(instance, prForceV->GetInitValue());
    prForceI       ->SetCache(instance, prForceI->GetInitValue());
    prForceVRange  ->SetCache(instance, prForceVRange->GetInitValue());
    prForceIRange  ->SetCache(instance, prForceIRange->GetInitValue() * gangFactor);
    prMeasureVRange->SetCache(instance, prMeasureVRange->GetInitValue());
    prMeasureIRange->SetCache(instance, prMeasureIRange->GetInitValue() * gangFactor);
    prClampVMin    ->SetCache(instance, vclampMin);
    prClampVMin    ->SetCacheDirty(instance);
    prClampVMax    ->SetCache(instance, vclampMax);
    prClampVMax    ->SetCacheDirty(instance);
    prClampIMin    ->SetCache(instance, iclampMin);
    prClampIMin    ->SetCacheDirty(instance);
    prClampIMax    ->SetCache(instance, iclampMax);
    prClampIMax    ->SetCacheDirty(instance);
    prPerChannelClampIMin->SetCache(instance, iclampMin / gangFactor);
    prPerChannelClampIMin->SetCacheDirty(instance);
    prPerChannelClampIMax->SetCache(instance, iclampMax / gangFactor);
    prPerChannelClampIMax->SetCacheDirty(instance);
  }

  //update HW constraints
  //@source@: /vobs/objects/include/dev/UTL_LevelsSupport.h
  //@source@: /vobs/src/4gl/class/UTLObjects/UTLLevelsSupport.cxx
  pinType.UpdateHWConstraint(GetHWType(), PINTYPE_VOLTAGE, configVmin, configVmax);
  pinType.UpdateHWConstraint(GetHWType(), PINTYPE_CURRENT, configImin, configImax);
}


HCVI_PR_MCL_EXECUTIVE::HCVI_PR_MCL_EXECUTIVE(UTL_DRIVER* ldriver, int lhwType):
  VI_MCL_EXECUTIVE(ldriver, lhwType),
  driver(ldriver),
  prMgr(nullptr),
  prClampIMin(nullptr),
  prClampIMax(nullptr),
  prClampVMin(nullptr),
  prClampVMax(nullptr),
  prForceVSetup(nullptr),
  prForceISetup(nullptr),
  prPrepareMeasureVrange(nullptr)
{
  // Intentionally left blank
}

void HCVI_PR_MCL_EXECUTIVE::setProperties(UTL_PROPERTY_MANAGER *lprMgr,
                                          HCVI_PR_FLOAT_MUX_PM1D *lprClampIMin,
                                          HCVI_PR_FLOAT_MUX_PM1D *lprClampIMax,
                                          HCVI_PR_FLOAT_MUX_PM1D *lprClampVMin,
                                          HCVI_PR_FLOAT_MUX_PM1D *lprClampVMax,
                                          HCVI_PR_FORCEV_SETUP *lprForceVSetup,
                                          HCVI_PR_FORCEI_SETUP *lprForceISetup,
                                          HCVI_PR_PREPARE_MEASURE_VRANGE *lprPrepareMeasureVrange)
{
  prMgr = lprMgr;
  prClampIMin = lprClampIMin;
  prClampIMax = lprClampIMax;
  prClampVMin = lprClampVMin;
  prClampVMax = lprClampVMax;
  prForceVSetup = lprForceVSetup;
  prForceISetup = lprForceISetup;
  prPrepareMeasureVrange = lprPrepareMeasureVrange;
}

void HCVI_PR_MCL_EXECUTIVE::Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
  Profiler p ("HCVI_PR_MCL_EXECUTIVE::Write");

  UTLMCLCallbackDataStruct &mcl_struct = (UTLMCLCallbackDataStruct &)value;
  int num_pins = pins.GetNumPins();

  // Establish parentDriver for this call sequence.  Auto restores prior setting on exit.
  UTL_PROPERTY_MANAGER::StuffContext stuffer(prMgr, driver);

  // Need these to cache the DCRef and Pin Type values:
  static FloatM dcref_force_range = UTL_VOID,
                dcref_meas_range  = UTL_VOID,
                dcref_clamp_max   = UTL_VOID,
                dcref_clamp_min   = UTL_VOID;

  switch (mcl_struct.Id)
  {
  //---------------------------- DCRef Column (VI Column)-------------------------
  //The switch case is executed according to order define in VI_LEVELS_INTERPRETER
    case UTL::VI_DCREF_CLAMP_LO:
      dcref_clamp_min = mcl_struct.Value;
      break;
    case UTL::VI_DCREF_CLAMP_HI:
      dcref_clamp_max = mcl_struct.Value;
      break;
    case UTL::VI_DCREF_MEAS_RANGE:
      dcref_meas_range = mcl_struct.Value;
      break;
    case UTL::VI_DCREF_FORCE_RANGE:
      dcref_force_range = mcl_struct.Value;
      break;
    case UTL::VI_DCREF_FORCE_V:
    {
      // Get the force value:
      FloatM1D force_value (num_pins, mcl_struct.Value);
      FloatM1D force_range;
      force_range.Resize (num_pins);
      if (dcref_force_range != UTL_VOID) {
        force_range = dcref_force_range;

        // Clear the static value so that we know if it's missing the next time.
        dcref_force_range = UTL_VOID;
      }
      else {
        // VI_MCL_EXECUTIVE usesGetOverallConstraints for force range if it's not defined.
        // TODO: To investigate if the issue here (consistency problem in VI100) also affect HCVI
        // For HCVI use the forceV value as the forceV range to be like the ForceV property.
        force_range = force_value;
      }

      // Set the measure range if specified:
      bool measRangeSet(false);
      FloatM1D meas_range;
      meas_range.Resize(num_pins);
      if (dcref_meas_range != UTL_VOID) {
        measRangeSet = true;
        meas_range = dcref_meas_range;

        // Clear the static value so that we know if it's missing the next time.
        dcref_meas_range = UTL_VOID;
      }

      // Set the clamps if specified:
      FloatM1D iclamp_max;
      FloatM1D iclamp_min;
      iclamp_max.Resize(num_pins);
      iclamp_min.Resize(num_pins);
      if (dcref_clamp_max != UTL_VOID || dcref_clamp_min != UTL_VOID) {
        iclamp_max = ((dcref_clamp_max != UTL_VOID) ? dcref_clamp_max: -dcref_clamp_min);
        iclamp_min = ((dcref_clamp_min != UTL_VOID) ? dcref_clamp_min: -dcref_clamp_max);

        // Clear the static values so that we know if they are missing the next time.
        dcref_clamp_max = UTL_VOID;
        dcref_clamp_min = UTL_VOID;
      }
      else {
        for (utl_IPinMLIter pinIter(pins.Begin());! pinIter.End(); ++pinIter) {
          const utl_PinSRec &pinSRec = *pinIter;
          int instance(pinSRec.GetInstance());
          SITE site(pinSRec.GetSite());
          int index(pinSRec.GetPinIndex());
          FloatS1DRef iclampMinRef(iclamp_min[site]);
          iclampMinRef[index] = prClampIMin->GetCache(instance);
          FloatS1DRef iclampMaxRef(iclamp_max[site]);
          iclampMaxRef[index] = prClampIMax->GetCache(instance);
        }
      }

      // Iclamps have to stay within the measureIRange.
      // The FORCEV_SETUP property will handle the order of operations between measureIRange and IClamps.
      // If Iclamp is greater than measureIRange then give error.
      // If the measureIRange is changing and is larger than existing clamp or new clamp then write measureIRange then ForceV.
      if (false == measRangeSet) {
        UTL_VI_FORCEV_SETUP_STRUCT forceStruct(UTL_VI_FORCEV_WITH_CLAMPS_TASK, force_value, force_range, iclamp_max, iclamp_min, true);
        bool valid = prForceVSetup->Validate(pins, forceStruct);
        if (valid)
          prForceVSetup->Write(pins, forceStruct);
      }
      else {
        UTL_VI_FORCEV_SETUP_STRUCT forceStruct(UTL_VI_FORCEV_WITH_CLAMPS_TASK, force_value, force_range, meas_range, iclamp_max, iclamp_min, true);
        bool valid = prForceVSetup->Validate(pins, forceStruct);
        if (valid) {
          prForceVSetup->Write(pins, forceStruct);
        }
      }
      break;
    }
    case UTL::VI_DCREF_FORCE_I:
    {
      // Get the force value:
      FloatM1D force_value (num_pins, mcl_struct.Value);
      FloatM1D force_range;
      force_range.Resize (num_pins);
      if (dcref_force_range != UTL_VOID) {
        force_range = dcref_force_range;
        dcref_force_range = UTL_VOID; // Clear the static value so that we know if it's missing the next time.
      }
      else {
        // VI_MCL_EXECUTIVE usesGetOverallConstraints for force range if it's not defined.
        // TODO: To investigate if the issue here (consistency problem in VI100) also affect HCVI
        // For HCVI use the forceI value as the forceI range to be like the ForceI property.
        force_range = force_value;
      }

      // Set the measure range if specified:
      bool measRangeSet(false);
      FloatM1D meas_range;
      meas_range.Resize(num_pins);
      if (dcref_meas_range != UTL_VOID) {
        measRangeSet = true;
        meas_range = dcref_meas_range;

        // Clear the static value so that we know if it's missing the next time.
        dcref_meas_range = UTL_VOID;
      }

      // Set the clamps if specified:
      FloatM1D vclamp_max;
      FloatM1D vclamp_min;
      vclamp_max.Resize(num_pins);
      vclamp_min.Resize(num_pins);
      if (dcref_clamp_max != UTL_VOID || dcref_clamp_min != UTL_VOID) {
        vclamp_max = ((dcref_clamp_max != UTL_VOID) ? dcref_clamp_max: -dcref_clamp_min);
        vclamp_min = ((dcref_clamp_min != UTL_VOID) ? dcref_clamp_min: -dcref_clamp_max);

        // Clear the static values so that we know if they are missing the next time.
        dcref_clamp_max = UTL_VOID;
        dcref_clamp_min = UTL_VOID;
      }
      else {
        for (utl_IPinMLIter pinIter(pins.Begin());! pinIter.End(); ++pinIter) {
          const utl_PinSRec &pinSRec = *pinIter;
          int instance(pinSRec.GetInstance());
          SITE site(pinSRec.GetSite());
          int index(pinSRec.GetPinIndex());
          FloatS1DRef vclampMinRef(vclamp_min[site]);
          vclampMinRef[index] = prClampVMin->GetCache(instance);
          FloatS1DRef vclampMaxRef(vclamp_max[site]);
          vclampMaxRef[index] = prClampVMax->GetCache(instance);
        }
      }

      // Vclamps have to stay within the measureVRange.
      // The FORCEI_SETUP property will handle the order of operations between measureVRange and VClamps.
      // If Vclamp is greater than measureVRange then give error.
      // If the measureVRange is changing and is larger than existing Vclamp or new Vclamp then write measureVRange then ForceI.
      if (false == measRangeSet)
      {
        UTL_VI_FORCEI_SETUP_STRUCT forceStruct(UTL_VI_FORCEI_WITH_CLAMPS_TASK, force_value, force_range, vclamp_max, vclamp_min, true);
        bool valid = prForceISetup->Validate(pins, forceStruct);
        if (valid)
          prForceISetup->Write(pins, forceStruct);
      }
      else {
        UTL_VI_PREPARE_MEASURE_VRANGE_STRUCT prepareMeasVRangeStruct(UTL_VI_PREPARE_MEASURE_VRANGE_TASK, meas_range, true);
        bool valid_measRange = prPrepareMeasureVrange->Validate(pins, prepareMeasVRangeStruct);
        if (valid_measRange) {
          prPrepareMeasureVrange->Write(pins, prepareMeasVRangeStruct);
          UTL_VI_FORCEI_SETUP_STRUCT forceStruct(UTL_VI_FORCEI_WITH_CLAMPS_TASK, force_value, force_range, vclamp_max, vclamp_min, true);
          bool valid = prForceISetup->Validate(pins, forceStruct);
          if (valid) {
            prForceISetup->Write(pins, forceStruct);
          }
        }
      }
      break;
    }

//---------------------------------Power Column ---------------------------------------------------------
//    case UTL::VI_POWER_VCC:
//-------------------------------- Power Pin Type -------------------------------------------------------
//    case UTL::VI_PT_RESERVED:
//    case UTL::VI_PT_COMP:
//    case UTL::VI_PT_TIME_CONST:
//    case UTL::VI_PT_GAIN:
//-------------------------------------------------------------------------------------------------------
      default:
        /* Intentional fallthrough to base class implementation*/
        VI_MCL_EXECUTIVE::Write(pins, value);
  }
}
