/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "hcviDriver.h"
#include "hcviProperties.h"
#include "hcviCommonSupport.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "vi/support/hcvi/config/hcviConfigSupport.h"
#include "vi/support/hcvi/idriver/hcviChannelSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include <functional>

using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

namespace {
  template <typename T, size_t LEN>
  constexpr size_t getArrayLen(const T (&arr)[LEN]) { return sizeof(arr)/sizeof(T); }

  struct Bandwidth {
    const double maxFreq;
    const unsigned uval;
  };
  
  // last entry is default Bandwidth
  std::vector<Bandwidth> const bandwidths {
    {  5000.0, 0x0},
    { 10000.0, 0x1},
    { 20000.0, 0x2},
    { 40000.0, 0x3},
    { 80000.0, 0x4},
    {160000.0, 0x5},
    {320000.0, 0x6},
    {640000.0, 0x7}
  };

  Bandwidth const &getHwBandwidth(double value) {
    for (Bandwidth const &bandwidth : bandwidths) {
      if (value <= bandwidth.maxFreq) // TODO not taking into account lsb
        return bandwidth;
    }
    return bandwidths.back(); // last entry is default Bandwidth
  }

  const Core::Resource getAllPortsRsrcs(const Core::ResourceItem &rsrcItem) {
    Core::ResourceManager *rsrcMgr = &Core::ResourceManager::Reference();
    Core::Resource allPortsRsrc(rsrcItem);
    const int relativeId(rsrcItem.getInstrRelativeId());

    switch (relativeId & 0x5) {
      case 0: // rsrcItem = portA
      {
        allPortsRsrc |= rsrcMgr->getResourceItem(rsrcItem.getRsrcNum() + 1);
        if ((relativeId & 0x3) == 0) // rsrcItem = 1_A or 3_A
          allPortsRsrc |= rsrcMgr->getResourceItem(rsrcItem.getRsrcNum() + 4);
        else // rsrcItem = 2_A or 4_A
          allPortsRsrc |= rsrcMgr->getResourceItem(rsrcItem.getRsrcNum() + 3);
      }
      break;
      case 1: // rsrcItem = portB
      {
        allPortsRsrc |= rsrcMgr->getResourceItem(rsrcItem.getRsrcNum() - 1);
        if ((relativeId & 0x3) == 1) // rsrcItem = 1_B or 3_B
          allPortsRsrc |= rsrcMgr->getResourceItem(rsrcItem.getRsrcNum() + 3);
        else // rsrcItem = 2_B or 4_B
          allPortsRsrc |= rsrcMgr->getResourceItem(rsrcItem.getRsrcNum() + 2);
      }
      break;
      case 4: // rsrcItem = 1_AB or 3_AB
        allPortsRsrc |= rsrcMgr->getResourceItem(rsrcItem.getRsrcNum() - 4);
        allPortsRsrc |= rsrcMgr->getResourceItem(rsrcItem.getRsrcNum() - 3);
        break;
      case 5: // rsrcItem = 2_AB or 4_AB
        allPortsRsrc |= rsrcMgr->getResourceItem(rsrcItem.getRsrcNum() - 3);
        allPortsRsrc |= rsrcMgr->getResourceItem(rsrcItem.getRsrcNum() - 2);
        break;
    }
    return allPortsRsrc;
  }  
}

//-------------------------------------------------------------------------------
// Initialize
HCVI_PR_INITIALIZE::HCVI_PR_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_INT_PINML(propertyId, description),
  prConfigVmax(nullptr),
  prConfigVmin(nullptr),
  prConfigImax(nullptr),
  prConfigImin(nullptr),
  prConfigMode(nullptr),
  prConnectSetup(nullptr),
  prGateState(nullptr),
  prForceVSetup(nullptr),
  prForceISetup(nullptr),
  prRailsVSetup(nullptr),
  prMeasureSetup(nullptr),
  prAmmeterCompensation(nullptr),
  prBandwidthFrequency(nullptr),
  prTriggerConnect(nullptr),
  prWfDelete(nullptr),
  prWfPrepare(nullptr),
  prRemoteSenseMode(nullptr),
  prConfigVChannelLimit(nullptr),
  prConfigIChannelLimit(nullptr)
{
    // Intentionally left blank
}

void HCVI_PR_INITIALIZE::setProperties(UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigVmax, UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigVmin, UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigImax, UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigImin, HCVI_PR_CONFIG_MODE *lprConfigMode, HCVI_PR_CONNECT_SETUP *lprConnectSetup, HCVI_PR_GATE_STATE *lprGateState, HCVI_PR_FORCEV_SETUP *lprForceVSetup, HCVI_PR_FORCEI_SETUP *lprForceISetup, HCVI_PR_RAILSV_SETUP *lprRailsVSetup, HCVI_PR_MEASURE_SETUP *lprMeasureSetup, HCVI_PR_AMMETER_COMPENSATION *lprAmmeterCompensation, HCVI_PR_BANDWIDTH_FREQUENCY *lprBandwidthFrequency, HCVI_PR_TRIGGER_CONNECT *lprTriggerConnect, HCVI_PR_WAVEFORM_DELETE *lprWfDelete, HCVI_PR_WAVEFORM_PREPARE *lprWfPrepare, HCVI_PR_REMOTE_SENSE_MODE *lprRemoteSenseMode, HCVI_PR_FLOAT_MUX_PM1D *lprConfigVChannelLimit, HCVI_PR_FLOAT_MUX_PM1D *lprConfigIChannelLimit)
{
  prConfigVmax = lprConfigVmax;
  prConfigVmin = lprConfigVmin;
  prConfigImax = lprConfigImax;
  prConfigImin = lprConfigImin;
  prConfigMode = lprConfigMode;
  prConnectSetup = lprConnectSetup;
  prGateState = lprGateState;
  prForceVSetup = lprForceVSetup;
  prForceISetup = lprForceISetup;
  prRailsVSetup = lprRailsVSetup;
  prMeasureSetup = lprMeasureSetup;
  prAmmeterCompensation = lprAmmeterCompensation;
  prBandwidthFrequency = lprBandwidthFrequency;
  prTriggerConnect = lprTriggerConnect;
  prWfDelete = lprWfDelete;
  prWfPrepare = lprWfPrepare;
  prRemoteSenseMode = lprRemoteSenseMode;
  prConfigVChannelLimit = lprConfigVChannelLimit;
  prConfigIChannelLimit = lprConfigIChannelLimit;
}

void HCVI_PR_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{
  Profiler profiler ("HCVI_PR_INITIALIZE::Write");

  // iterate channels in active sites only
  utl_IPinMLIter pinItr;
  UsedChannelRecord usedChannelRecord;
  Core::Resource allRsrc;
  Core::Resource allPortsRsrcs;
  Core::Resource allStaticGangedRsrcs; // static ganged rsrcs
  std::vector<int> instances;
  std::vector<int> instancesAllPorts;
  std::vector<int> nonStaticInstances; // not static ganged rsrc

  auto checkConfiguration = [&] (const utl_PinSRec& pinSRec, Core::ResourceItem const &rItem, bool &isStatic) {
    unsigned pinTypeID = pinSRec.GetPinTypeID();
    UTLPinTypeStruct ptStruct(pinTypeID);
    UTLPinType pinType(ptStruct.PinTypeObjID);
    UTLVIPinType viPinType = pinType.GetVIPinType();

    if (viPinType.Valid() && viPinType.CheckControlFlag(UTLVIPinType::AllowGanging)) {
      UTL::Expression expr = pinType.GetMaxAbsExpr(PINTYPE_VOLTAGE);
      isStatic = (viPinType.GetMaxAbsoluteCurrent() != UTL_VOID) || (expr.Valid() && expr.GetFloatValue().GetScalarValue() != FloatS(UTL_VOID));
      if (isStatic) // static ganged
        allStaticGangedRsrcs += rItem;
    }
  };

  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    const utl_PinSRec& pinSRec(*pinItr);
    const int instance(pinSRec.GetInstance());
    const Core::ResourceItem& rsrcItem(pinSRec.GetTesterBusResourceItem());

    bool isStaticGanged(false);
    // initialize channel based properties
    if (!usedChannelRecord[instance]) {
      if (!ChannelGangMgr::getReference().isMaster(rsrcItem)) {
        continue;
      }

      usedChannelRecord.insert(instance);
      checkConfiguration(pinSRec, rsrcItem, isStaticGanged);

      Core::Resource expandRsrc;
      Core::Resource expandAllPortsRsrcs;
      ChannelGangMgr::getReference().expandRsrc(expandRsrc, rsrcItem);
      ChannelGangMgr::getReference().expandRsrc(expandAllPortsRsrcs, getAllPortsRsrcs(rsrcItem));
      allRsrc += expandRsrc;
      allPortsRsrcs += expandAllPortsRsrcs;
      for (Core::RsrcItemIter rItr(expandRsrc); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem& rItem(rItr->getFirstResourceItem());
        const int expandInstances(getInstanceFromRsrcItem(rItem));
        instances.push_back(expandInstances);
        if (!isStaticGanged) { // not static ganged
          nonStaticInstances.push_back(expandInstances);
        }
      }
      for (Core::RsrcItemIter rItr(expandAllPortsRsrcs); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem& rItem(rItr->getFirstResourceItem());
        const int expandInstances(getInstanceFromRsrcItem(rItem));
        instancesAllPorts.push_back(expandInstances);
      }
    }

    if (!isStaticGanged) { // ignore the static ganging pins.
      const unsigned pinTypeID = pinSRec.GetPinTypeID();
      UTLPinTypeStruct ptStruct(pinTypeID);
      UTLPinType pinType(ptStruct.PinTypeObjID);

      const int hwType(HCVI_DRIVER::GetHardwareType());
      pinType.UpdateHWConstraint(hwType, PINTYPE_CURRENT, prConfigImin->GetInitValue(), prConfigImax->GetInitValue());
      pinType.UpdateHWConstraint(hwType, PINTYPE_VOLTAGE, prConfigVmin->GetInitValue(), prConfigVmax->GetInitValue());
      ChannelGangMgr::getReference().removeGangedResource(rsrcItem);
    }
  }

  //----------------------------------------------------------------------------
  // Abandon execution of the property if static ganging was broken by LB_PRESENT_ERR
  //----------------------------------------------------------------------------

  bool const isSim(Core::TesterBus::TesterItf::isSimMode());

  auto rsrcItem2ErrStr = [](const Core::ResourceItem& rsrcItem) -> std::string {
    std::stringstream stm;
    const int relID = rsrcItem.getInstrRelativeId();
    const int relChannelID = rsrcItem2RelativeChannel(rsrcItem); // 0-based channel index
    const char *portSuffix = ((relID & 0x4) != 0) ? "AB" : (rsrcItem.getRsrcNum() & 1 ? "B" : "A");
    stm << "Pin resource Slot" << rsrcItem.getSlotId()
        << ".VI_" << relChannelID + 1
        << "_" << portSuffix;
    return stm.str();
  };

  if (!isSim) {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    unsigned statusLbPresent(LbPresentChecker::getInstance().checkLbPresent(hwc));
    std::ostringstream errRsrcNames;

    bool staticGangingBroken(false);
    if (!allStaticGangedRsrcs.empty() && (statusLbPresent != 0)) {
      for (Core::SegmentRsrcIter segItr(allRsrc); !segItr.atEnd(); ++segItr) {
        // If a segment contains static ganging and the error bit is asserted, it's an error case.
        // The order of sub-expressions in the if-condition matters for efficiency.
        if (allStaticGangedRsrcs.hasIntersect(*segItr) && (statusLbPresent == STATUS_LB_PRESENT_ERR)) {
          staticGangingBroken = true;
          // Loop to construct the error string
          for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
            const Core::ResourceItem& rsrcItem(rItr->getFirstResourceItem());
            if (allStaticGangedRsrcs.hasIntersect(rsrcItem)) 
              errRsrcNames << "\n " << rsrcItem2ErrStr(rsrcItem);
          }
        } 
      }
    }

    if (staticGangingBroken) {
      std::ostringstream errMsg;
        errMsg << "Regarding HCVI pins with VI.Initialize(), loadboard error is detected. Please unload the test program, dock the loadboard, and then reload the test program."
               << errRsrcNames.str();
      UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), errMsg.str().c_str(), NO_SITES, UTL_ErrorValueList(), __FILE__, __LINE__);
      return;
    }
  }

  // call the Init() methods in the well-defined order.
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::HWContext::ResourcePusher push(hwc, allRsrc);

  // Abort waveforms
  prWfDelete->abortSourcing(hwc);

  // Abort measurements
  prMeasureSetup->abortCapture(pins);

  prGateState->init(hwc, instances);
  prRailsVSetup->init(hwc, instances);
  prForceISetup->init(hwc, instances);
  prForceVSetup->init(hwc);
  prMeasureSetup->init(hwc);
  // Restore AWG (Source Waveforms)
  prWfPrepare->init(hwc, instancesAllPorts);

  Core::HWContext::ResourcePusher pushAB(hwc, allPortsRsrcs);
  prConnectSetup->init(hwc, instancesAllPorts);
  prRemoteSenseMode->init(instancesAllPorts);

  // restore remaining caches
  for (const int instance : nonStaticInstances) {
    prConfigImin->SetCache(instance, prConfigImin->GetInitValue());
    prConfigImax->SetCache(instance, prConfigImax->GetInitValue());
    prConfigVmin->SetCache(instance, prConfigVmin->GetInitValue());
    prConfigVmax->SetCache(instance, prConfigVmax->GetInitValue());
  }

  for (const int instance : instances) {
    prConfigMode->SetCache(instance, prConfigMode->GetInitValue());
    prConfigVChannelLimit->SetCache(instance, prConfigVChannelLimit->GetInitValue());
    prConfigIChannelLimit->SetCache(instance, prConfigIChannelLimit->GetInitValue());
    prAmmeterCompensation->SetCache(instance, prAmmeterCompensation->GetInitValue());
    prBandwidthFrequency->SetCache(instance, prBandwidthFrequency->GetInitValue());
    // store the HW state based on default value
    prAmmeterCompensation->setHwState(instance, prAmmeterCompensation->GetInitValue());
    // TODO: enable if BandwidthV is implemented in the future
    // prCompensationVCLoad->SetCache(instance, prCompensationVCLoad->GetInitValue());
    // prCompensationVType->SetCache(instance, prCompensationVType->GetInitValue());
    prTriggerConnect->disconnectMeasureTrigger(instance, VI_TRIGGER_START);
    prTriggerConnect->disconnectMeasureTrigger(instance, VI_TRIGGER_STEP );
    prTriggerConnect->disconnectSourceTrigger (instance, VI_TRIGGER_START);
    prTriggerConnect->disconnectSourceTrigger (instance, VI_TRIGGER_STEP );
  }
}

//-------------------------------------------------------------------------------
// Trigger
HCVI_PR_TRIGGER_CONNECT::HCVI_PR_TRIGGER_CONNECT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prMeasureTriggerStatusStart(nullptr),
  prMeasureTriggerStatusStep(nullptr),
  prMeasureTriggerSyncrefStart(nullptr),
  prMeasureTriggerSyncrefStep(nullptr),
  prMeasureTrigSyncrefLineStart(nullptr),
  prMeasureTrigSyncrefLineStep(nullptr),
  prSourceTriggerStatusStart(nullptr),
  prSourceTriggerStatusStep(nullptr),
  prSourceTriggerSyncrefStart(nullptr),
  prSourceTriggerSyncrefStep(nullptr),
  prSourceTrigSyncrefLineStart(nullptr),
  prSourceTrigSyncrefLineStep(nullptr)
{
  // Intentionally left blank
}

void HCVI_PR_TRIGGER_CONNECT::setProperties(HCVI_PR_TRIGGER_STATUS       *lprMeasureTriggerStatusStart,
                                            HCVI_PR_TRIGGER_STATUS       *lprMeasureTriggerStatusStep,
                                            UTL_PROPERTY_STRING_MUX_PM1D *lprMeasureTriggerSyncrefStart,
                                            UTL_PROPERTY_STRING_MUX_PM1D *lprMeasureTriggerSyncrefStep,
                                            UTL_PROPERTY_INT_MUX_PM1D    *lprMeasureTrigSyncrefLineStart,
                                            UTL_PROPERTY_INT_MUX_PM1D    *lprMeasureTrigSyncrefLineStep,
                                            HCVI_PR_TRIGGER_STATUS       *lprSourceTriggerStatusStart,
                                            HCVI_PR_TRIGGER_STATUS       *lprSourceTriggerStatusStep,
                                            UTL_PROPERTY_STRING_MUX_PM1D *lprSourceTriggerSyncrefStart,
                                            UTL_PROPERTY_STRING_MUX_PM1D *lprSourceTriggerSyncrefStep,
                                            UTL_PROPERTY_INT_MUX_PM1D    *lprSourceTrigSyncrefLineStart,
                                            UTL_PROPERTY_INT_MUX_PM1D    *lprSourceTrigSyncrefLineStep)
{
  prMeasureTriggerStatusStart   = lprMeasureTriggerStatusStart;
  prMeasureTriggerStatusStep    = lprMeasureTriggerStatusStep;
  prMeasureTriggerSyncrefStart  = lprMeasureTriggerSyncrefStart;
  prMeasureTriggerSyncrefStep   = lprMeasureTriggerSyncrefStep;
  prMeasureTrigSyncrefLineStart = lprMeasureTrigSyncrefLineStart;
  prMeasureTrigSyncrefLineStep  = lprMeasureTrigSyncrefLineStep;
  prSourceTriggerStatusStart    = lprSourceTriggerStatusStart;
  prSourceTriggerStatusStep     = lprSourceTriggerStatusStep;
  prSourceTriggerSyncrefStart   = lprSourceTriggerSyncrefStart;
  prSourceTriggerSyncrefStep    = lprSourceTriggerSyncrefStep;
  prSourceTrigSyncrefLineStart  = lprSourceTrigSyncrefLineStart;
  prSourceTrigSyncrefLineStep   = lprSourceTrigSyncrefLineStep;
}

bool HCVI_PR_TRIGGER_CONNECT::Validate(utl_IPinML const &pins, const UTL_GENERIC_STRUCT &value) const
{
  Profiler profiler("HCVI_PR_TRIGGER_CONNECT::Validate");

  const UTL_VI_TRIGGER_CONNECT_STRUCT& st = static_cast<const UTL_VI_TRIGGER_CONNECT_STRUCT&>(value);
  const StringS& syncRef(st.SyncRef);
  const VITriggerTypeS triggerType = st.Type;

  // Check valid trigger types for HCVI
  static const VI_TRIGGER_TYPE arrMeasureConnect[] = { VI_TRIGGER_START, VI_TRIGGER_STEP };
  static const VI_TRIGGER_TYPE arrSourceConnect[]  = { VI_TRIGGER_START, VI_TRIGGER_STEP };
  static auto &                arrMeasureDisconn   = arrMeasureConnect;
  static auto &                arrSourceDisconn    = arrSourceConnect;

  //---------------------------------------------------------------------------------------
  // lambda functions: common usage in this function
  //---------------------------------------------------------------------------------------

  // Check if triggerType is included in the input array
  auto CheckTriggerType = [&triggerType](const VI_TRIGGER_TYPE *const pArr, const size_t count) -> bool {
    if (UTL_VOID == triggerType) {
      return false;
    }
    // The predicate lambda checks if an element equals the captured triggerType
    return std::any_of(pArr, pArr + count, [&](const VI_TRIGGER_TYPE& currentElement) {
      return currentElement == triggerType;
    });
  };

  auto CheckIdleForConnectTrigger = [&st, &pins, &syncRef, &triggerType, this](std::function<Core::Resource(const Core::Resource&)> detectBusyRsrcs) -> bool {
    // Update trigger connection only when there is no concerned busy pin,
    // and the requested connect status values have changes from the pre-existing states.
    std::string errMsg;
    m_bHasDifferent = false;
    Core::Resource affectedRsrc;
    utl_IPinMLIter pinIter = pins.Begin();

    // Collect the resources of which the requested connection is different to the pre-existing state.
    switch (st.Task) {
    case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK: {
      utl_IRIntM1DIter syncRefLineIter(st.SyncRefLine, pinIter);
      HCVI_PR_TRIGGER_STATUS       *prMeasureTriggerStatus   = (triggerType == VI_TRIGGER_START ? prMeasureTriggerStatusStart   : prMeasureTriggerStatusStep  );
      UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncref  = (triggerType == VI_TRIGGER_START ? prMeasureTriggerSyncrefStart  : prMeasureTriggerSyncrefStep );
      UTL_PROPERTY_INT_MUX_PM1D    *prMeasureTrigSyncrefLine = (triggerType == VI_TRIGGER_START ? prMeasureTrigSyncrefLineStart : prMeasureTrigSyncrefLineStep);

      for (; !pinIter.End(); ++pinIter) {
        const int instance = pinIter->GetInstance();
        const Core::ResourceItem& rsrcItem = pinIter->GetTesterBusResourceItem();

        if (prMeasureTriggerStatus  ->IsRedundant(instance, CONNECT_ON) &&
            prMeasureTriggerSyncref ->IsRedundant(instance, syncRef) &&
            prMeasureTrigSyncrefLine->IsRedundant(instance, *syncRefLineIter)) {
          continue;
        }

        affectedRsrc += rsrcItem;
      }
      errMsg = "VI.ConnectMeasureTrigger() failed because a measurement is currently active.";
      break;
    }
    case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK: {
      HCVI_PR_TRIGGER_STATUS *prMeasureTriggerStatus = (triggerType == VI_TRIGGER_START ? prMeasureTriggerStatusStart : prMeasureTriggerStatusStep);
      for (; !pinIter.End(); ++pinIter) {
        const int instance = pinIter->GetInstance();
        const Core::ResourceItem& rsrcItem = pinIter->GetTesterBusResourceItem();

        if (prMeasureTriggerStatus->IsRedundant(instance, CONNECT_OFF)) {
          continue;
        }

        affectedRsrc += rsrcItem;
      }
      errMsg = "VI.DisconnectMeasureTrigger() failed because a measurement is currently active.";
      break;
    }
    case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK: {
      utl_IRIntM1DIter syncRefLineIter(st.SyncRefLine, pinIter);
      HCVI_PR_TRIGGER_STATUS       *prSourceTriggerStatus   = (triggerType == VI_TRIGGER_START ? prSourceTriggerStatusStart   : prSourceTriggerStatusStep  );
      UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncref  = (triggerType == VI_TRIGGER_START ? prSourceTriggerSyncrefStart  : prSourceTriggerSyncrefStep );
      UTL_PROPERTY_INT_MUX_PM1D    *prSourceTrigSyncrefLine = (triggerType == VI_TRIGGER_START ? prSourceTrigSyncrefLineStart : prSourceTrigSyncrefLineStep);

      for (; !pinIter.End(); ++pinIter) {
        const int instance = pinIter->GetInstance();
        const Core::ResourceItem& rsrcItem = pinIter->GetTesterBusResourceItem();

        if (prSourceTriggerStatus  ->IsRedundant(instance, CONNECT_ON) &&
            prSourceTriggerSyncref ->IsRedundant(instance, syncRef) &&
            prSourceTrigSyncrefLine->IsRedundant(instance, *syncRefLineIter)) {
          continue;
        }

        affectedRsrc += rsrcItem;
      }
      errMsg = "VI.ConnectSourceTrigger() failed because a waveform is currently active.";
      break;
    }
    case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK: {
      HCVI_PR_TRIGGER_STATUS *prSourceTriggerStatus = (triggerType == VI_TRIGGER_START ? prSourceTriggerStatusStart : prSourceTriggerStatusStep);
      for (; !pinIter.End(); ++pinIter) {
        const int instance = pinIter->GetInstance();
        const Core::ResourceItem& rsrcItem = pinIter->GetTesterBusResourceItem();

        if (prSourceTriggerStatus->IsRedundant(instance, CONNECT_OFF)) {
          continue;
        }

        affectedRsrc += rsrcItem;
      }
      errMsg = "VI.DisconnectSourceTrigger() failed because a waveform is currently active.";
      break;
    }
    default:
      break;
    }

    // Everything is identical. No need to do the Write()
    if (affectedRsrc.empty()) {
      return true;
    }

    m_bHasDifferent = true;

    const Core::Resource& busyRsrc = detectBusyRsrcs(affectedRsrc);
    affectedRsrc &= busyRsrc;

    if (affectedRsrc.empty()) {
      return true;
    }

    // Regarding the busy resources, check if the concerned resource is busy or not
    bool bRet = true;
    unsigned numError(0);
    StringS activePinsStr;
    for(Core::RsrcItemIter rItr(affectedRsrc); !rItr.atEnd(); ++rItr) {
      const Core::ResourceItem& rsrcItem(rItr.getFirstResourceItem());

      // Illegal - report user pin index
      if (numError) {
        activePinsStr += ", ";
      }

      activePinsStr += rsrcItem.getName().c_str();
      ++numError;
    }

    if (numError) {
      bRet = false;
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
                      errMsg.c_str(),
                      NO_SITES,
                      "Type", EnumS<VI_TRIGGER_TYPE>(st.Type),
                      "Active pin resources", activePinsStr,
                      __FILE__, __LINE__);
    }
    return bRet;
  };

  //---------------------------------------------------------------------------------------
  // end of lambda functions
  //---------------------------------------------------------------------------------------

  bool retState = true;

  for (auto piter = pins.Begin(); !piter.End(); ++piter) {
    if (!ChannelGangMgr::getReference().isMaster(piter->GetTesterBusResourceItem())) {
      UTL_ReportError (UTL_ERR_INVALID_PIN,
                       "Slave pin is illegal (HCVI/VI_PR_TRIGGER_CONNECT)",
                       *piter, UTL_VOID, __FILE__, __LINE__);
      retState = false;
    }
  }

  M1dPortABChecker<> syncRefLineChecker(st.SyncRefLine, "syncRef line");
  if (!checkPortsHaveTheSameValue(pins, {&syncRefLineChecker})) {
    retState = false;
  }

  switch (st.Task) {
  case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
    if (!CheckTriggerType(arrMeasureConnect, getArrayLen(arrMeasureConnect))) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Trigger Type for ConnectMeasureTrigger (HCVI/VI_TRIGGER_CONNECT)",
                      NO_SITES, st.Type, __FILE__, __LINE__);
      retState = false;
    }
    if (!CheckIdleForConnectTrigger(detectAllCaptureBusyRsrcs)) {
      retState = false;
    }
    break;

  case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
    if (!CheckTriggerType(arrMeasureDisconn, getArrayLen(arrMeasureDisconn))) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Trigger Type for DisconnectMeasureTrigger (HCVI/VI_TRIGGER_CONNECT)",
                      NO_SITES, st.Type, __FILE__, __LINE__);
      retState = false;
    }
    if (!CheckIdleForConnectTrigger(detectAllCaptureBusyRsrcs)) {
      retState = false;
    }
    break;

  case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
    if (!CheckTriggerType(arrSourceConnect, getArrayLen(arrSourceConnect))) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Trigger Type for ConnectSourceTrigger (HCVI/VI_TRIGGER_CONNECT)",
                      NO_SITES, st.Type, __FILE__, __LINE__);
      retState = false;
    }
    if (!CheckIdleForConnectTrigger(detectAllAwgBusyRsrcs)) {
      retState = false;
    }
    break;

  case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
    if (!CheckTriggerType(arrSourceDisconn, getArrayLen(arrSourceDisconn))) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Trigger Type for DisconnectSourceTrigger (HCVI/VI_TRIGGER_CONNECT)",
                      NO_SITES, st.Type, __FILE__, __LINE__);
      retState = false;
    }
    if (!CheckIdleForConnectTrigger(detectAllAwgBusyRsrcs)) {
      retState = false;
    }
    break;

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Task (HCVI/VI_TRIGGER_CONNECT)",
                    NO_SITES, IntS(st.Task), __FILE__, __LINE__);
    retState = false;
    break;
  }

  return retState;
}

void HCVI_PR_TRIGGER_CONNECT::Write(utl_IPinML const &pins, const UTL_GENERIC_STRUCT &value)
{
  Profiler profiler("HCVI_PR_TRIGGER_CONNECT::Write");

  const UTL_VI_TRIGGER_CONNECT_STRUCT& st = static_cast<const UTL_VI_TRIGGER_CONNECT_STRUCT&>(value);
  const VI_TRIGGER_TYPE triggerType = st.Type;
  const StringS& syncRef(st.SyncRef); // only scalar value from the structure

  switch (st.Task) {
  // void UTL_VI::ConnectMeasureTrigger (const PinML& pins, const VITriggerTypeS& type, const StringS& syncRef)
  case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
    if (m_bHasDifferent) {
      HCVI_PR_TRIGGER_STATUS       *prMeasureTriggerStatus   = (triggerType == VI_TRIGGER_START ? prMeasureTriggerStatusStart   : prMeasureTriggerStatusStep  );
      UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncref  = (triggerType == VI_TRIGGER_START ? prMeasureTriggerSyncrefStart  : prMeasureTriggerSyncrefStep );
      UTL_PROPERTY_INT_MUX_PM1D    *prMeasureTrigSyncrefLine = (triggerType == VI_TRIGGER_START ? prMeasureTrigSyncrefLineStart : prMeasureTrigSyncrefLineStep);
      const VI_TRIGGER_TYPE otherTrigType(triggerType == VI_TRIGGER_START ? VI_TRIGGER_STEP : VI_TRIGGER_START);

      utl_IPinMLIter pinItr;
      utl_IRIntM1DIter syncRefLineItr(st.SyncRefLine, pinItr);

      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const int instance = (*pinItr).GetInstance();

        // No hw setting here. EVMAP with 1to1 mapping of 8 backplane event lines to segment event lines has already handled by CpiBasicUserEvent::setup()
        disconnectMeasureTrigger(instance, otherTrigType);
        prMeasureTriggerStatus  ->SetCache(instance, CONNECT_ON);
        prMeasureTriggerSyncref ->SetCache(instance, syncRef);
        prMeasureTrigSyncrefLine->SetCache(instance, *syncRefLineItr);
      }
    }
    break;

  // void UTL_VI::DisconnectMeasureTrigger (const PinML& pins, const VITriggerTypeS& type)
  case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
    if (m_bHasDifferent) {
      Core::Resource allRsrcs = pins.GetFilteredTesterBusResource();
      for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const int instance = (*pinItr).GetInstance();
        const Core::ResourceItem& rsrcItem = pinItr->GetTesterBusResourceItem();

        disconnectMeasureTrigger(instance, triggerType);

        Core::Resource expandRsrc;
        ChannelGangMgr::getReference().expandRsrc(expandRsrc, rsrcItem);
        allRsrcs += expandRsrc;
      }

      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      for (Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(DIG_CSR, DIG_CSR_TR_WE);
      }
    }
    break;

  // void UTL_VI::ConnectSourceTrigger (const PinML& pins, const VITriggerTypeS& type, const StringS& syncRef)
  case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
    if (m_bHasDifferent) {
      HCVI_PR_TRIGGER_STATUS       *prSourceTriggerStatus   = (triggerType == VI_TRIGGER_START ? prSourceTriggerStatusStart   : prSourceTriggerStatusStep  );
      UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncref  = (triggerType == VI_TRIGGER_START ? prSourceTriggerSyncrefStart  : prSourceTriggerSyncrefStep );
      UTL_PROPERTY_INT_MUX_PM1D    *prSourceTrigSyncrefLine = (triggerType == VI_TRIGGER_START ? prSourceTrigSyncrefLineStart : prSourceTrigSyncrefLineStep);
      const VI_TRIGGER_TYPE otherTrigType(triggerType == VI_TRIGGER_START ? VI_TRIGGER_STEP : VI_TRIGGER_START);

      utl_IPinMLIter pinItr;
      utl_IRIntM1DIter syncRefLineItr(st.SyncRefLine, pinItr);

      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const int instance = (*pinItr).GetInstance();

        disconnectSourceTrigger(instance, otherTrigType);
        prSourceTriggerStatus  ->SetCache(instance, CONNECT_ON);
        prSourceTriggerSyncref ->SetCache(instance, syncRef);
        prSourceTrigSyncrefLine->SetCache(instance, *syncRefLineItr);
      }
    }
    break;

  // void UTL_VI::DisconnectSourceTrigger (const PinML& pins, const VITriggerTypeS& type)
  case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
    if (m_bHasDifferent) {
      for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const int instance = (*pinItr).GetInstance();
        disconnectSourceTrigger(instance, triggerType);
      }
    }
    break;

  default:
    // Should never reach here after validation
    break;
  }
}

void HCVI_PR_TRIGGER_CONNECT::disconnectMeasureTrigger(int instance, const VI_TRIGGER_TYPE type)
{
  HCVI_PR_TRIGGER_STATUS       *prMeasureTriggerStatus   = (type == VI_TRIGGER_START ? prMeasureTriggerStatusStart   : prMeasureTriggerStatusStep  );
  UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncref  = (type == VI_TRIGGER_START ? prMeasureTriggerSyncrefStart  : prMeasureTriggerSyncrefStep );
  UTL_PROPERTY_INT_MUX_PM1D    *prMeasureTrigSyncrefLine = (type == VI_TRIGGER_START ? prMeasureTrigSyncrefLineStart : prMeasureTrigSyncrefLineStep);

  if (prMeasureTriggerStatus->GetCache(instance) != prMeasureTriggerStatus->GetInitValue()) { // CONNECT_OFF
    prMeasureTriggerStatus  ->SetCache(instance, prMeasureTriggerStatus  ->GetInitValue());
    prMeasureTriggerSyncref ->SetCache(instance, prMeasureTriggerSyncref ->GetInitValue());
    prMeasureTrigSyncrefLine->SetCache(instance, prMeasureTrigSyncrefLine->GetInitValue());
  }
}

void HCVI_PR_TRIGGER_CONNECT::disconnectSourceTrigger(int instance, const VI_TRIGGER_TYPE type)
{
  HCVI_PR_TRIGGER_STATUS       *prSourceTriggerStatus   = (type == VI_TRIGGER_START ? prSourceTriggerStatusStart   : prSourceTriggerStatusStep  );
  UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncref  = (type == VI_TRIGGER_START ? prSourceTriggerSyncrefStart  : prSourceTriggerSyncrefStep );
  UTL_PROPERTY_INT_MUX_PM1D    *prSourceTrigSyncrefLine = (type == VI_TRIGGER_START ? prSourceTrigSyncrefLineStart : prSourceTrigSyncrefLineStep);

  if (prSourceTriggerStatus->GetCache(instance) != prSourceTriggerStatus->GetInitValue()) { // CONNECT_OFF
    prSourceTriggerStatus  ->SetCache(instance, prSourceTriggerStatus  ->GetInitValue());
    prSourceTriggerSyncref ->SetCache(instance, prSourceTriggerSyncref ->GetInitValue());
    prSourceTrigSyncrefLine->SetCache(instance, prSourceTrigSyncrefLine->GetInitValue());
  }
}

//-------------------------------------------------------------------------------
// Ammeter & Load Compensation
HCVI_PR_AMMETER_COMPENSATION::HCVI_PR_AMMETER_COMPENSATION(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, bool initVal, int numRsrcPerChannel):
  UTL_PROPERTY_BOOL_MUX_PM1D(propertyId, description, numRsrcPerBucket, initVal, numRsrcPerChannel)
{
    // Intentionally left blank
}

void HCVI_PR_AMMETER_COMPENSATION::setHwState(int instance, bool value)
{
  int mux_instance = instance / GetMuxPathsNum();
  if (value) hwState += mux_instance;
  else hwState -= mux_instance;
}

void HCVI_PR_AMMETER_COMPENSATION::setHwState(const utl_IPinML& pins, const BoolM1D& value)
{
  utl_IPinMLIter ipin;
  utl_IRBoolM1DIter ivalue(value, ipin);
  for (ipin = pins.Begin(); !ipin.End(); ipin++) {
    setHwState(ipin->GetInstance(), *ivalue);
  } 
}

bool HCVI_PR_AMMETER_COMPENSATION::getHwState(int instance) const
{
  return hwState[instance / GetMuxPathsNum()];
}

//-------------------------------------------------------------------------------
// Bandwidth Frequency
HCVI_PR_BANDWIDTH_FREQUENCY::HCVI_PR_BANDWIDTH_FREQUENCY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int numRsrcPerChannel, double minVal, double maxValI, double maxValV, double initVal):
  HCVI_PR_FLOAT_MUX_PM1D(propertyId, description, numRsrcPerBucket, numRsrcPerChannel, minVal, maxValI, initVal),
  prMgr(nullptr),
  prForceType(nullptr),
  minBandwidth(minVal),
  maxBandwidthI(maxValI),
  maxBandwidthV(maxValV)
{
    // Intentionally left blank
}

void HCVI_PR_BANDWIDTH_FREQUENCY::setProperties(UTL_PROPERTY_MANAGER const *lprMgr, HCVI_PR_FORCE_TYPE *lprForceType) {
  prMgr = lprMgr;
  prForceType = lprForceType;
}

void HCVI_PR_BANDWIDTH_FREQUENCY::GetAllConstraints(double& minVal, double& maxValI, double& maxValV) const
{
  minVal = minBandwidth;
  maxValI = maxBandwidthI;
  maxValV = maxBandwidthV;
}

void HCVI_PR_BANDWIDTH_FREQUENCY::GetMaxConstraintsV(double& maxValV) const
{
  maxValV = maxBandwidthV;
}

bool HCVI_PR_BANDWIDTH_FREQUENCY::Validate(const utl_IPinML& pins, const FloatM1D& value) const
{
  Profiler profiler("HCVI_PR_BANDWIDTH_FREQUENCY::Validate");

  ExitState retState;
  if (!ChannelGangMgr::getReference().isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to set bandwidth frequency while the pin is non-master, there is at least one non-master pin inside.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    retState += false;
  }

  Core::Resource const &rsrcs = pins.GetFilteredTesterBusResource();
  Core::Resource busyRsrcs = detectAllAwgBusyRsrcs(rsrcs);
  Core::Resource concernedBusyRsrcs(rsrcs);
  concernedBusyRsrcs &= busyRsrcs;

  const bool hasAwgBusy = concernedBusyRsrcs.any();

  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRFloatM1DIter viter(value, pinItr);
  unsigned numAwgError(0);
  StringS pinStr;
  std::ostringstream ssFreq;
  for (; !pinItr.End(); ++pinItr) {
    const int instance(pinItr->GetInstance());
    const bool isForceV(prForceType->GetCache(instance) == VI_FORCE_V);
    const double bandwidth(*viter);

    double minBandwidth;
    double maxBandwidthI, maxBandwidthV;
    GetAllConstraints(minBandwidth, maxBandwidthI, maxBandwidthV);
    const double bandwidthMax((isForceV) ? maxBandwidthV : maxBandwidthI);

    if (bandwidth < minBandwidth || bandwidth > bandwidthMax) {
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Bandwidth frequency out of range.",
                      *pinItr,
                      "Value", FloatS(bandwidth),
                      "Type", EnumS<VI_FORCE_TYPE>(prForceType->GetCache(instance)),
                      (isForceV) ? "Minimum constraint for ForceV" : "Minimum constraint for ForceI", FloatS(minBandwidth),
                      (isForceV) ? "Maximum constraint for ForceV" : "Maximum constraint for ForceI", FloatS(bandwidthMax),
                      __FILE__, __LINE__);
      retState += false;
    }

    auto checkAwgIdleForBandwidthFreq = [&concernedBusyRsrcs, &pinItr, &instance, &bandwidth, &pinStr, &ssFreq, &numAwgError, this]() -> void {
      const Core::ResourceItem& rsrcItem = pinItr->GetTesterBusResourceItem();
      if (concernedBusyRsrcs.isExclusive(rsrcItem))
        return;
      
      Bandwidth const &promotedFreq(getHwBandwidth(bandwidth));
      if (!IsRedundant(instance, promotedFreq.maxFreq)) {
        if (numAwgError) {
          pinStr += ", "; // separate existing message
          ssFreq << ", "; // separate existing message
        }
        pinStr += rsrcItem.getName().c_str();
        ssFreq << promotedFreq.maxFreq;
        ++numAwgError;
      }
      return; // dont report an error here, do it with the error message.
    };

    if (hasAwgBusy) {
      checkAwgIdleForBandwidthFreq();
    }
  }

  if (numAwgError) {
    retState += false;
    UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                    "Cannot change bandwidth frequency on a pin that is used by an active waveform (HCVI/HCVI_PR_BANDWIDTH_FREQUENCY)",
                    *prMgr->GetCurrentPins(),
                    NO_SITES,
                    "Active pin resources", pinStr,
                    "Bandwidth frequency", StringS(ssFreq.str().c_str()),
                    __FILE__, __LINE__);
  }

  return retState.isNoError();
}

void HCVI_PR_BANDWIDTH_FREQUENCY::Write(const utl_IPinML& pins, const FloatM1D& value)
{
  Profiler profiler("HCVI_PR_BANDWIDTH_FREQUENCY::Write");

  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRFloatM1DIter viter(value, pinItr);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  for (; !pinItr.End(); ++pinItr) {
    int inst(pinItr->GetInstance());
    Bandwidth const &bandwidth(getHwBandwidth(*viter));  // master & slaves have same bandwidth
    if (!IsRedundant(inst, bandwidth.maxFreq)) {
      const Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
      Core::Resource rsrc(rsrcItem);
      if (ChannelGangMgr::getReference().isGanged(rsrcItem))
        ChannelGangMgr::getReference().expandRsrc(rsrc, rsrcItem);
      reg.setResource(rsrc);
      reg.write(CH_FMODE, CH_FMODE_BW_MUX_WE | (CH_FMODE_BW_MUX & (bandwidth.uval << CH_FMODE_BW_MUX_OFFSET)));
      for (int idx(ChannelGangMgr::getReference().getGangMultiplier(rsrcItem)); --idx >= 0; inst += NUM_RESOURCES_PER_CHANNEL_HCVI)
        SetCache(inst, bandwidth.maxFreq);
    }
  }
}

HCVI_PR_DEFAULT_BANDWIDTH::HCVI_PR_DEFAULT_BANDWIDTH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
  UTL_PROPERTY_INT_PINML(propertyId, description),
  prMgr(nullptr),
  prBandwidthFrequency(nullptr)
{
    // Intentionally left blank
}

void HCVI_PR_DEFAULT_BANDWIDTH::setProperties(UTL_PROPERTY_MANAGER const *lprMgr, HCVI_PR_BANDWIDTH_FREQUENCY *lprBandwidthFrequency)
{
  prMgr = lprMgr;
  prBandwidthFrequency = lprBandwidthFrequency;
}

bool HCVI_PR_DEFAULT_BANDWIDTH::Validate(const utl_IPinML& pins, const int& value) const
{
  Profiler profiler("HCVI_PR_DEFAULT_BANDWIDTH::Validate");

  ExitState retState;
  if (!ChannelGangMgr::getReference().isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to set bandwidth frequency while the pin is non-master, there is at least one non-master pin inside.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    retState += false;
  }
  return retState.isNoError();
}

void HCVI_PR_DEFAULT_BANDWIDTH::Write(const utl_IPinML& pins, const int& value)
{
  Profiler profiler("HCVI_PR_DEFAULT_BANDWIDTH::Write");

  utl_IPinMLIter pinItr(pins.Begin());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  double minBandwidth;
  prBandwidthFrequency->GetMinConstraints(minBandwidth);
  for (; !pinItr.End(); ++pinItr) {
    int const instance(pinItr->GetInstance());
    if (!prBandwidthFrequency->IsRedundant(instance, minBandwidth)) {
      Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
      Core::Resource rsrc(rsrcItem);
      if(ChannelGangMgr::getReference().isGanged(rsrcItem))
        ChannelGangMgr::getReference().expandRsrc(rsrc, rsrcItem);
      reg.setResource(rsrc);
      reg.write(CH_FMODE, CH_FMODE_BW_MUX_WE);
      int const multiplier(ChannelGangMgr::getReference().getGangMultiplier(pinItr->GetTesterBusResourceItem()));
      for (int idx(0), incr(instance); idx < multiplier; idx++, incr += NUM_RESOURCES_PER_CHANNEL_HCVI) {
        prBandwidthFrequency->SetCache(incr, minBandwidth);
      }
    }
  }
}
