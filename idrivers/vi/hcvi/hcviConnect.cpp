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
#include "testerbus/resource/RsrcItemIter.h"
#include "UTLConnectionManager.h"
#include "vi/support/hcvi/idriver/hcviChannelSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"

using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

namespace {
  // Disconnect
  constexpr unsigned int HCVI_CONNECT_REG_RLY_DEF(RLY_RHS1_WE | RLY_RLS1_WE | RLY_FH1_WE | RLY_FL1_WE | RLY_GC_WE | RLY_GC); // close ground common
  // VI_MODE_LOCAL
  constexpr unsigned int HCVI_CONNECT_REG_RLY_LOCAL(RLY_RHS1_WE | // open RLY_HS_CH
                                                    RLY_RLS1_WE | // open RLY_LS_CH
                                                    RLY_FH1_WE  | RLY_FH1 |  // close RLY_FORCE_H
                                                    RLY_FL1_WE  | RLY_FL1 ); // close RLY_FORCE_L
  // VI_MODE_VM disconnect HS, disconnect LS
  constexpr unsigned int HCVI_CONNECT_REG_RLY_VM_REMOTE_SENSE_NONE(RLY_RHS1_WE |           // open RLY_HS_CH
                                                                   RLY_RLS1_WE |           // open RLY_LS_CH
                                                                   RLY_FH1_WE  |           // open RLY_FORCE_H
                                                                   RLY_FL1_WE  );          // open RLY_FORCE_L
  // VI_MODE_VM connect HS, disconnect LS
  constexpr unsigned int HCVI_CONNECT_REG_RLY_VM_REMOTE_SENSE_HS(RLY_RHS1_WE | RLY_RHS1 | // close RLY_HS_CH
                                                                 RLY_RLS1_WE |            // open RLY_LS_CH
                                                                 RLY_FH1_WE  |            // open RLY_FORCE_H
                                                                 RLY_FL1_WE  );           // open RLY_FORCE_L
  // VI_MODE_VM disconnect HS, connect LS
  constexpr unsigned int HCVI_CONNECT_REG_RLY_VM_REMOTE_SENSE_LS(RLY_RHS1_WE |            // open RLY_HS_CH
                                                                 RLY_RLS1_WE | RLY_RLS1 | // close RLY_LS_CH
                                                                 RLY_FH1_WE  |            // open RLY_FORCE_H
                                                                 RLY_FL1_WE  );           // open RLY_FORCE_L
  // VI_MODE_VM connect HS, connect LS
  constexpr unsigned int HCVI_CONNECT_REG_RLY_VM_REMOTE_SENSE_BOTH(RLY_RHS1_WE | RLY_RHS1 | // close RLY_HS_CH
                                                                   RLY_RLS1_WE | RLY_RLS1 | // close RLY_LS_CH
                                                                   RLY_FH1_WE  |            // open RLY_FORCE_H
                                                                   RLY_FL1_WE  );           // open RLY_FORCE_L

  // VI_MODE_REMOTE disconnect HS, disconnect LS
  constexpr unsigned int HCVI_CONNECT_REG_RLY_REMOTE_REMOTE_SENSE_NONE(RLY_RHS1_WE |            // open RLY_HS_CH
                                                                       RLY_RLS1_WE |            // open RLY_LS_CH
                                                                       RLY_FH1_WE  | RLY_FH1  | // close RLY_FORCE_H
                                                                       RLY_FL1_WE  | RLY_FL1 ); // close RLY_FORCE_L
  // VI_MODE_REMOTE connect HS, disconnect LS
  constexpr unsigned int HCVI_CONNECT_REG_RLY_REMOTE_REMOTE_SENSE_HS(RLY_RHS1_WE | RLY_RHS1 | // close RLY_HS_CH
                                                                     RLY_RLS1_WE |            // open RLY_LS_CH
                                                                     RLY_FH1_WE  | RLY_FH1  | // close RLY_FORCE_H
                                                                     RLY_FL1_WE  | RLY_FL1 ); // close RLY_FORCE_L
  // VI_MODE_REMOTE disconnect HS, connect LS
  constexpr unsigned int HCVI_CONNECT_REG_RLY_REMOTE_REMOTE_SENSE_LS(RLY_RHS1_WE |            // open RLY_HS_CH
                                                                     RLY_RLS1_WE | RLY_RLS1 | // close RLY_LS_CH
                                                                     RLY_FH1_WE  | RLY_FH1  | // close RLY_FORCE_H
                                                                     RLY_FL1_WE  | RLY_FL1 ); // close RLY_FORCE_L
  // VI_MODE_REMOTE connect HS, connect LS
  constexpr unsigned int HCVI_CONNECT_REG_RLY_REMOTE_REMOTE_SENSE_BOTH(RLY_RHS1_WE | RLY_RHS1 | // close RLY_HS_CH
                                                                       RLY_RLS1_WE | RLY_RLS1 | // close RLY_LS_CH
                                                                       RLY_FH1_WE  | RLY_FH1  | // close RLY_FORCE_H
                                                                       RLY_FL1_WE  | RLY_FL1 ); // close RLY_FORCE_L

  // PortA <-> PortB, PortAB no change
  inline const Core::ResourceItem& getAnotherPortRsrcItem(const Core::ResourceItem &rsrcItem) {
    Core::ResourceManager *rsrcMgr = &Core::ResourceManager::Reference();
    return (LTXC::PHX_HCVI::isPortAB(rsrcItem) ? rsrcItem : rsrcMgr->getResourceItem(rsrcItem.getRsrcNum() ^ 1));
  }

  inline bool isPortABInstance(int instance) {
    return ((instance % NUM_RESOURCES_PER_CHANNEL_HCVI) == 2) ? true : false;
  }

  const int getPortAInstance(const int instance) {
    switch (instance % NUM_RESOURCES_PER_CHANNEL_HCVI) {
      case 0: // instance = portA
        return instance;
      case 1: // instance = portB
        return instance - 1;
      case 2: // instance = portAB
        return instance - 2;
    }
    std::cout << "Cannot find corresponding portA instance" << std::endl;
    return 0;
  }

  const int getPortBInstance(const int instance) {
    switch (instance % NUM_RESOURCES_PER_CHANNEL_HCVI) {
      case 0: // instance = portA
        return instance + 1;
      case 1: // instance = portB
        return instance;
      case 2: // instance = portAB
        return instance - 1;
    }
    std::cout << "Cannot find corresponding portB instance" << std::endl;
    return 0;
  }

  const int getPortABInstance(const int instance) {
    switch (instance % NUM_RESOURCES_PER_CHANNEL_HCVI) {
      case 0: // instance = portA
        return instance + 2;
      case 1: // instance = portB
        return instance + 1;
      case 2: // instance = portAB
        return instance;
    }
    std::cout << "Cannot find corresponding portAB instance" << std::endl;
    return 0;
  }

  void writeClamps(Core::Register &reg, double clampMin, double clampMax, const RangeCalInfo &range) {
    reg.write(CH_CDAC, d2uCDAC(-clampMin, range));
    reg.write(CH_CDAC, CH_CDAC_R1 | d2uCDAC(clampMax, range));
    reg.write(CH_FMODE, CH_FMODE_LD);
  }
}

//-------------------------------------------------------------------------------
// Connect
HCVI_PR_CONNECT_SETUP::HCVI_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int maxResources):
  UTL_PROPERTY_STRUCT_PINML(propertyId, description), 
  prMgr(nullptr), delayMgr(nullptr), prHSConnectMode(nullptr), prLSConnectMode(nullptr), prConnectPath(nullptr), prGateState(nullptr), prRailsMode(nullptr), prForceType(nullptr), prForceI(nullptr), prRemoteSenseMode(nullptr), prForceIRange(nullptr), prClampVMin(nullptr), prClampVMax(nullptr), prMeasureVRange(nullptr)
{
  regRLYCacheVals = std::vector(maxResources, HCVI_CONNECT_REG_RLY_DEF);
}

void HCVI_PR_CONNECT_SETUP::setProperties(UTL_PROPERTY_MANAGER const *lprMgr, UTL_DELAY_MANAGER *ldelayMgr, HCVI_PR_HS_CONNECT_MODE *lprHSConnectMode, HCVI_PR_LS_CONNECT_MODE *lprLSConnectMode, HCVI_PR_CONNECT_PATH *lprConnectPath, HCVI_PR_GATE_STATE *lprGateState, HCVI_PR_RAILS_MODE *lprRailsMode, HCVI_PR_FORCE_TYPE *lprForceType, HCVI_PR_FLOAT_MUX_PM1D *lprForceI, HCVI_PR_REMOTE_SENSE_MODE *lprRemoteSenseMode, HCVI_PR_FLOAT_MUX_PM1D *lprForceIRange, HCVI_PR_FLOAT_MUX_PM1D *lprClampVMin, HCVI_PR_FLOAT_MUX_PM1D *lprClampVMax, HCVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange)
{
  prMgr = lprMgr;
  delayMgr = ldelayMgr;
  prHSConnectMode = lprHSConnectMode;
  prLSConnectMode = lprLSConnectMode;
  prConnectPath = lprConnectPath;
  prGateState = lprGateState;
  prRailsMode = lprRailsMode;
  prForceType = lprForceType;
  prForceI = lprForceI;
  prRemoteSenseMode = lprRemoteSenseMode;
  prForceIRange = lprForceIRange;
  prClampVMin = lprClampVMin;
  prClampVMax = lprClampVMax;
  prMeasureVRange = lprMeasureVRange;
}

void HCVI_PR_CONNECT_SETUP::updateConnectSettlingDelay(CONNECT_STATE state, VI_CONNECT_MODE mode, bool isGndRelayUpdate, double &settlingTime)
{
  double relaySettlingTimeUs(isGndRelayUpdate ? 1000.0 : 0.0);
  if (state == CONNECT_ON) {
    switch (mode) {
      case VI_MODE_LOCAL:
      case VI_MODE_REMOTE:
        relaySettlingTimeUs = std::max(relaySettlingTimeUs, 8000.0);
        break;
      case VI_MODE_VM:
        relaySettlingTimeUs = std::max(relaySettlingTimeUs, 3000.0);
        break;
      default:
        break;
    }
  }
  else {
    relaySettlingTimeUs = std::max(relaySettlingTimeUs, 3000.0);
  }
  if (relaySettlingTimeUs > settlingTime)
    settlingTime = relaySettlingTimeUs;
}

double HCVI_PR_CONNECT_SETUP::connectRelays(bool openGnd, const Core::Resource &localRsrc, const Core::Resource vmRsrc[], const Core::Resource remoteRsrc[])
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register  &reg(hwc.getRegister());
  double settlingTimeus(0.0);

  const bool hasLocalRsrc(localRsrc.any());
  Core::Resource affectedRsrc;

  if (hasLocalRsrc) {
    affectedRsrc += localRsrc;
    for (Core::SegmentRsrcIter segItr(localRsrc); !segItr.atEnd(); ++segItr) {
      const Core::Resource &segRsrc(*segItr);

      reg.setResource(segRsrc);
      reg.write(RLY, HCVI_CONNECT_REG_RLY_LOCAL);
      reg.write(CH_CSR2, CH_CSR2_LLS_WE    | CH_CSR2_LLS |    // close RLY_LOCAL_LS_CH
                         CH_CSR2_HS_RLY_WE | CH_CSR2_HS_RLY); // close local high sense relay
    }
    updateConnectSettlingDelay(CONNECT_ON, VI_MODE_LOCAL, openGnd, settlingTimeus);
  }

  for (int senseMode = 0; senseMode < 4; ++senseMode) {
    const bool hasVmRsrc(vmRsrc[senseMode].any());
    const bool hasRemoteRsrc(remoteRsrc[senseMode].any());

    if (hasVmRsrc) {
      affectedRsrc += vmRsrc[senseMode];
      for (Core::SegmentRsrcIter segItr(vmRsrc[senseMode]); !segItr.atEnd(); ++segItr) {
        const Core::Resource &segRsrc(*segItr);

        reg.setResource(segRsrc);
        reg.write(CH_CSR2, CH_CSR2_LLS_WE |     // open RLY_LOCAL_LS_CH
                           CH_CSR2_HS_RLY_WE);  // open local high sense relay
        switch (senseMode) {
          case VI_REMOTE_SENSE_NONE: // disconnect HS, disconnect LS
            reg.write(RLY, HCVI_CONNECT_REG_RLY_VM_REMOTE_SENSE_NONE);
            break;
          case VI_REMOTE_SENSE_HS: // connect HS, disconnect LS
            reg.write(RLY, HCVI_CONNECT_REG_RLY_VM_REMOTE_SENSE_HS);
            break;
          case VI_REMOTE_SENSE_LS: // disconnect HS, connect LS
            reg.write(RLY, HCVI_CONNECT_REG_RLY_VM_REMOTE_SENSE_LS);
            break;
          case VI_REMOTE_SENSE_BOTH: // connect HS, connect LS
            reg.write(RLY, HCVI_CONNECT_REG_RLY_VM_REMOTE_SENSE_BOTH);
            break;
        }
      }
      updateConnectSettlingDelay(CONNECT_ON, VI_MODE_VM, openGnd, settlingTimeus);
    }

    if (hasRemoteRsrc) {
      affectedRsrc += remoteRsrc[senseMode];
      for (Core::SegmentRsrcIter segItr(remoteRsrc[senseMode]); !segItr.atEnd(); ++segItr) {
        const Core::Resource &segRsrc(*segItr);

        reg.setResource(segRsrc);
        reg.write(CH_CSR2, CH_CSR2_LLS_WE |     // open RLY_LOCAL_LS_CH
                           CH_CSR2_HS_RLY_WE);  // open local high sense relay
        switch (senseMode) {
          case VI_REMOTE_SENSE_NONE: // disconnect HS, disconnect LS
            reg.write(RLY, HCVI_CONNECT_REG_RLY_REMOTE_REMOTE_SENSE_NONE);
            break;
          case VI_REMOTE_SENSE_HS: // connect HS, disconnect LS
            reg.write(RLY, HCVI_CONNECT_REG_RLY_REMOTE_REMOTE_SENSE_HS);
            break;
          case VI_REMOTE_SENSE_LS: // disconnect HS, connect LS
            reg.write(RLY, HCVI_CONNECT_REG_RLY_REMOTE_REMOTE_SENSE_LS);
            break;
          case VI_REMOTE_SENSE_BOTH: // connect HS, connect LS
            reg.write(RLY, HCVI_CONNECT_REG_RLY_REMOTE_REMOTE_SENSE_BOTH);
            break;
        }
      }
      updateConnectSettlingDelay(CONNECT_ON, VI_MODE_REMOTE, openGnd, settlingTimeus);
    }
  }

  if (openGnd) {
    if (affectedRsrc.any()) {
      for (Core::SegmentRsrcIter segItr(affectedRsrc); !segItr.atEnd(); ++segItr) {
        const Core::Resource &segRsrc(*segItr);
        reg.setResource(segRsrc);
        reg.write(RLY, RLY_GC_WE); // open ground common
      }
    }
  }

  return settlingTimeus;
}

void HCVI_PR_CONNECT_SETUP::init(Core::HWContext &hwc, std::vector<int> &updateInstances)
{
  // This method is to reset the registers and caches relevant to connect activities.
  // list of registers
  // RLY, CH_CSR2
  Core::Register &reg(hwc.getRegister());
  double settlingTimeus = 0.0;

  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    const Core::Resource &segRsrc(*segItr);
    reg.setResource(segRsrc);
    reg.write(RLY, RLY_HHS_WE |
                   RLY_LHS_WE |
                   RLY_HFC_WE |
                   RLY_LFC_WE |
                   RLY_GC_WE | RLY_GC | //close RLY_GND_COMMON_CH
                   RLY_RHS1_WE | // open RLY_HS_CH
                   RLY_RLS1_WE | // open RLY_LS_CH
                   RLY_FH1_WE |  // open RLY_FORCE_H
                   RLY_FL1_WE);  // open RLY_FORCE_L
    reg.write(CH_CSR2, CH_CSR2_LLS_WE    | CH_CSR2_LLS | // close RLY_LOCAL_LS_CH
                       CH_CSR2_HS_RLY_WE | CH_CSR2_HS_RLY); // close local high sense relay
    updateConnectSettlingDelay(CONNECT_OFF, VI_MODE_LOCAL, true, settlingTimeus);
  }

  for (const int instance : updateInstances) {
    prConnectPath->SetCache(instance, prConnectPath->GetInitValue());
    prHSConnectMode->SetCache(instance, prHSConnectMode->GetInitValue());
    prLSConnectMode->SetCache(instance, prLSConnectMode->GetInitValue());
    regRLYCacheVals[instance] = HCVI_CONNECT_REG_RLY_DEF;
    // TODO: ConnectMS could be used for Hex sense. And this property might not be cache-only.
    // prMSConnectMode->SetCache(instance, prMSConnectMode->GetInitValue());
  }

  if (settlingTimeus != 0.0)
    delayMgr->QueueSystemDelay(settlingTimeus * 1.0e-6);  
}

void HCVI_PR_CONNECT_SETUP::loadboardErrorHandle(int instance)
{
  prConnectPath->SetCache(instance, VI_DISCONNECTED);
  prHSConnectMode->SetCache(instance, VI_MODE_LOCAL);
  regRLYCacheVals[instance] = HCVI_CONNECT_REG_RLY_DEF;
}

bool HCVI_PR_CONNECT_SETUP::isPortABConnected(int instance) const
{
  // input instance may be the instance of VI_x_A, VI_x_B or VI_x_AB
  // output is the relative channel port AB is connected or not
  const int instance_portAB((instance / NUM_RESOURCES_PER_CHANNEL_HCVI) * NUM_RESOURCES_PER_CHANNEL_HCVI + 2);
  return (prConnectPath->GetCache(instance_portAB) == VI_TO_DUT);
}

bool HCVI_PR_CONNECT_SETUP::isAllPortsDisconnected(int instance) const
{
  int portAInstance(instance), portBInstance(instance), portABInstance(instance);
  getRelativePortsInstance(instance, portAInstance, portBInstance, portABInstance);
  return (prConnectPath->GetCache(portAInstance) == VI_DISCONNECTED &&
          prConnectPath->GetCache(portBInstance) == VI_DISCONNECTED &&
          prConnectPath->GetCache(portABInstance) == VI_DISCONNECTED);
}

bool HCVI_PR_CONNECT_SETUP::Validate(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value) const
{
  Profiler profiler("HCVI_PR_CONNECT_SETUP::Validate");
  const UTL_VI_CONNECT_STRUCT& st(static_cast<const UTL_VI_CONNECT_STRUCT&>(value));
  ExitState retState;

  auto CheckConnectOnlyOnePortOfChannel = [&pins, &st]() -> bool {
    UsedChannelRecord usedChannelRecord;
    utl_IPinMLIter pinItr;
    bool bRet(true);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      const Core::ResourceItem &rsrcItem = pinItr->GetTesterBusResourceItem();
      const int instance = pinItr->GetInstance();

      if (!usedChannelRecord.insert(instance)) {
        bRet = false;
        std::ostringstream stm;
        stm << "Channel #" << pinItr->GetBoardChannel() << " of slot #" << rsrcItem.getSlotId() << " can not connect multiple ports at the same time.";
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
                        stm.str().c_str(),
                        *pinItr,
                        UTL_VOID,
                        __FILE__, __LINE__);
      }
    }
    return bRet;
  };

  //If a channel is in VM mode, changing LS to VI_MODE_LOCAL is forbidden since it breaks VM configuration.
  auto CheckNotBreakVmMode = [&pins, &st, this]() -> bool {
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter lsModeIter(st.LSMode, pinItr);
    bool bRet = true;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      const int instance = pinItr->GetInstance();
      int portAInstance(instance), portBInstance(instance), portABInstance(instance);

      getRelativePortsInstance(instance, portAInstance, portBInstance, portABInstance);
      if (prHSConnectMode->GetCache(portAInstance) == VI_MODE_VM || prHSConnectMode->GetCache(portBInstance) == VI_MODE_VM || prHSConnectMode->GetCache(portABInstance) == VI_MODE_VM) {
        VI_CONNECT_MODE requestedConnectMode(static_cast<VI_CONNECT_MODE>(*lsModeIter));
        if (requestedConnectMode == VI_MODE_LOCAL) {
          bRet = false;
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
                          "In voltmeter mode, the device zero line should stay VI_MODE_REMOTE (HCVI/HCVI_PR_CONNECT_SETUP)",
                          *pinItr,
                          "To mode", StringS("VI_MODE_LOCAL"),
                          __FILE__, __LINE__);
        }
      }
    }
    return bRet;
  };

  auto GetConnectPathStr = [](VI_CONNECT_PATH path) -> std::string {
    std::string rslt;
    switch (path) {
      case VI_TO_DUT:         rslt = "VI_TO_DUT";         break;
      case VI_DISCONNECTED:   rslt = "VI_DISCONNECTED";   break;
      default:                rslt = "Not Supported";     break;
    }
    return rslt;
  };

  auto GetConnectModeStr = [](VI_CONNECT_MODE mode) -> std::string {
    std::string rslt;
    switch (mode) {
      case VI_MODE_LOCAL:     rslt = "VI_MODE_LOCAL";     break;
      case VI_MODE_REMOTE:    rslt = "VI_MODE_REMOTE";    break;
      case VI_MODE_VM:        rslt = "VI_MODE_VM";        break;
      default:                rslt = "Not Supported";     break;
    }
    return rslt;
  };

  auto CheckAwgIdleForConnect = [&pins, &st, &GetConnectModeStr, &GetConnectPathStr, this]() -> bool {
    utl_IPinMLIter pinIter;
    Core::Resource concernedRsrc;
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
      const Core::ResourceItem& rsrcItem(pinIter->GetTesterBusResourceItem());
      // get portA rsrc for portAB
      concernedRsrc += LTXC::PHX_HCVI::isPortAB(rsrcItem) ? getPortARsrcItem(rsrcItem) : rsrcItem;
    }
    Core::Resource busyRsrcs = detectAllAwgBusyRsrcs(concernedRsrc);
    concernedRsrc &= busyRsrcs;

    if (concernedRsrc.empty()) {
      return true;
    }

    utl_IREnumM1DIter hsModeIter(st.HSMode, pinIter);
    utl_IREnumM1DIter lsModeIter(st.LSMode, pinIter);
    utl_IREnumM1DIter pathIter(st.Path, pinIter);
    unsigned numPathError(0);
    unsigned numModeError(0);
    StringS pathPinStr;
    StringS modePinStr;
    std::ostringstream ssPath;
    std::ostringstream ssMode;
    std::ostringstream ssCachePath;
    std::ostringstream ssCacheMode;
    StringS pathErrorStr;
    StringS modeErrorStr;
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
      const utl_PinSRec &pinSRec = *pinIter;
      //skip irrelevant pin
      const Core::ResourceItem& rsrcItem(pinSRec.GetTesterBusResourceItem());

      int instance(pinSRec.GetInstance());

      //illegal conditions - report user pin index
      switch (st.Task) {
        case UTL_VI_CONNECT_TASK:
        {
          VI_CONNECT_MODE requestedConnectMode(static_cast<VI_CONNECT_MODE>(*hsModeIter));
          VI_CONNECT_PATH requestedConnectPath(static_cast<VI_CONNECT_PATH>(*pathIter));
          VI_CONNECT_MODE cachedConnectMode(prHSConnectMode->GetCache(instance));
          VI_CONNECT_PATH cachedConnectPath(prConnectPath->GetCache(instance));
          if (requestedConnectPath == cachedConnectPath) {
            if (requestedConnectMode != cachedConnectMode) {
              if (numModeError) {
                modePinStr += ", ";     // separate existing message
                ssMode << ", ";         // separate existing message
                ssCacheMode << ", ";    // separate existing message
              } else {
                modeErrorStr += "Cannot Connect a pin that is used by an active waveform.";
              }
              modePinStr += rsrcItem.getName().c_str();
              ssMode << GetConnectModeStr(requestedConnectMode);
              ssCacheMode << GetConnectModeStr(cachedConnectMode);
              ++numModeError;
            }
          } else {  // Connect path is different
            if (numPathError) {
              pathPinStr += ", ";     // separate existing message
              ssPath << ", ";         // separate existing message
              ssCachePath << ", ";    // separate existing message
            } else {
              pathErrorStr += "Cannot Connect a pin that is used by an active waveform.";
            }
            pathPinStr += rsrcItem.getName().c_str();
            ssPath << GetConnectPathStr(requestedConnectPath);
            ssCachePath << GetConnectPathStr(cachedConnectPath);
            ++numPathError;
          }
          break;
        }
        case UTL_VI_DISCONNECT_TASK: {
          VI_CONNECT_PATH cachedConnectPath(prConnectPath->GetCache(instance));
          if (cachedConnectPath == VI_TO_DUT) {
            if (numPathError) {
              pathPinStr += ", ";     // separate existing message
              ssPath << ", ";         // separate existing message
              ssCachePath << ", ";    // separate existing message
            } else {
              pathErrorStr += "Cannot Disconnect a pin that is used by an active waveform.";
            }
            pathPinStr += rsrcItem.getName().c_str();
            ssPath << GetConnectPathStr(VI_DISCONNECTED);
            ssCachePath << GetConnectPathStr(cachedConnectPath);
            ++numPathError;
          }
          break;
        }
        case UTL_VI_CONNECT_DZ_TASK:
        default:
            break;
      }
    }

    bool ret(true);
    if (numPathError) {
      ret = false;
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
        pathErrorStr,
        *prMgr->GetCurrentPins(),
        NO_SITES,
          "Active pin resources", pathPinStr,
          "Requested path per resource", StringS(ssPath.str().c_str()),
          "Previous path per resource", StringS(ssCachePath.str().c_str()),
        __FILE__, __LINE__);
    }
    if (numModeError) {
      ret = false;
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
        modeErrorStr,
        *prMgr->GetCurrentPins(),
        NO_SITES,
          "Active pin resources", modePinStr,
          "Requested mode per resource", StringS(ssMode.str().c_str()),
          "Previous mode per resource", StringS(ssCacheMode.str().c_str()),
        __FILE__, __LINE__);
    }
    return ret;
  };

  auto CheckPortABBehaviors = [&pins, &st, this]() -> bool {
    utl_IPinMLIter pinItr;
    bool bRet(true);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      const Core::ResourceItem &rItm = pinItr->GetTesterBusResourceItem();
      const int instance = pinItr->GetInstance();
      // only portAB needs to check RemoteSenseMode
      if (st.Task == UTL_VI_CONNECT_TASK) {
        if (isPortAB(rItm)) {
          const int portAInstance(getPortAInstance(instance));
          const int portBInstance(getPortBInstance(instance));
          if (VI_REMOTE_SENSE_BOTH != (prRemoteSenseMode->GetCache(portAInstance) | prRemoteSenseMode->GetCache(portBInstance))) {
            bRet = false;
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
                            "The channel High Sense and Low Sense lines must be connected to at least a sense line of one port (HCVI/HCVI_PR_CONNECT_SETUP)",
                            *pinItr,
                            UTL_VOID,
                            __FILE__, __LINE__);
          }
        }
        // report error if trying to connect to portA or portB only in HIGH_CURRENT mode
        else {
          if (prGateState->GetCache(instance) == VI_GATE_ON && prForceType->GetCache(instance) == VI_FORCE_I && (std::fabs(prForceI->GetCache(instance)) > rangesFI[FI_RANGE_5A].dval)) {
            bRet = false;
            UTL_ReportError (UTL_ERR_INVALID_SETUP, 
                            "Cannot only connect portA or portB when high current mode is setup",
                            *pinItr,
                            UTL_VOID,
                            __FILE__, __LINE__);
          }
        }
      }
      else if (st.Task == UTL_VI_DISCONNECT_TASK) {
        const double gangMultiplier(ChannelGangMgr::getReference().getGangMultiplier(pinItr->GetTesterBusResourceItem()));
        const double chanForceI(prForceI->GetCache(instance) / gangMultiplier);
        if (prGateState->GetCache(instance) == VI_GATE_ON && prForceType->GetCache(instance) == VI_FORCE_I && (std::fabs(chanForceI) > rangesFI[FI_RANGE_5A].dval)) {
          bRet &= check30AmodeAvailable(pinItr, this, prRailsMode, true); // calHF and calLF must be open when forcing in high current with dut disconnected
        }
      }
    }
    return bRet;
  };

  if (!ChannelGangMgr::getReference().isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to connect while the pin is a slave pin.",
                    *prMgr->GetCurrentPins(), NO_SITES,
                    "Connect path", st.Path,
                    "Connect mode", st.HSMode,
                    __FILE__, __LINE__);
    retState += false;
  }

  switch (st.Task) {
  case UTL_VI_CONNECT_TASK: {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher push(hwc, pins.GetFilteredTesterBusResource());
    unsigned statusLbPresent(LbPresentChecker::getInstance().checkLbPresent(hwc));
    if (statusLbPresent) {
      std::ostringstream stm;
      if (statusLbPresent == STATUS_LB_PRESENT_ERR) {
        stm << "LoadBoard error is detected, changing connect state to non-disconnect is forbidden. Please use VI.ReadAlarms to clear the error.";
      }
      else {
        stm << "LoadBoard error is detected and LoadBoard is not docked, changing connect state to non-disconnect is forbidden. Please dock the LoadBoard and use VI.ReadAlarms to clear the error.";
      }
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
                      stm.str().c_str(),
                      *prMgr->GetCurrentPins(),
                      NO_SITES,
                      UTL_VOID,
                      __FILE__, __LINE__);
      retState += false;
    }

    retState += CheckConnectOnlyOnePortOfChannel();
    retState += CheckPortABBehaviors();
    retState += CheckAwgIdleForConnect();
    retState += prMgr->ValidateProperty(VI_PR_CONNECT_PATH, pins, st.Path);

    if (prMgr->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, st.HSMode)) {
      // Validate VClamps for VM mode only if HS mode validation passed
      utl_IPinMLIter pinItr;
      const bool isScalar(SV_SCALAR_S == st.HSMode.GetDataConfig());
      VI_CONNECT_MODE connectMode(isScalar ? st.HSMode.GetScalarValue() : VI_MODE_LOCAL);
      utl_IREnumM1DIter viterMode(isScalar ? utl_IREnumM1DIter() : utl_IREnumM1DIter(st.HSMode, pinItr));
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        if (!isScalar)
          connectMode = static_cast<VI_CONNECT_MODE>(*viterMode);
        if (connectMode != VI_MODE_VM)
          continue;
        const int instance(pinItr->GetInstance());
        if (prGateState->GetCache(instance) != VI_GATE_OFF_HIZ) { // if gated off hiz, should already validated mvrange within vclamps
          const double measureVrange(prMeasureVRange->GetCache(instance));
          const double maxVClamp(prClampVMax->GetCache(instance));
          const double minVClamp(prClampVMin->GetCache(instance));
          if ((maxVClamp > (measureVrange + EPSILON)) || (fabs(minVClamp) > (measureVrange + EPSILON))) {
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                            "In Voltmeter Mode the VClamp values should be within the MeasureVrange (HCVI/VI_PR_CONNECT_SETUP)",
                            *pinItr,
                            "Minimum Vclamp value", addUnitForVIvalue(minVClamp, "V"),
                            "Maximum Vclamp value", addUnitForVIvalue(maxVClamp, "V"),
                            "Measure Vrange value", addUnitForVIvalue(measureVrange , "V"),
                            __FILE__, __LINE__);
            retState += false;
          }
        }
      }
    }
    else {
      retState += false; // HS mode validation failed
    }
    break;
  }
  case UTL_VI_CONNECT_DZ_TASK: {
    retState += CheckNotBreakVmMode();
    retState += prMgr->ValidateProperty(VI_PR_LS_CONNECT_MODE, pins, st.LSMode);
    break;
  }
  case UTL_VI_DISCONNECT_TASK: {
    retState += CheckPortABBehaviors();
    retState += CheckAwgIdleForConnect();
    break;
  }
  default:
    return false;
  }

  return retState.isNoError();
}

void HCVI_PR_CONNECT_SETUP::Write(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value)
{
  Profiler profiler("HCVI_PR_CONNECT_SETUP::Write");

  const UTL_VI_CONNECT_STRUCT& st(static_cast<const UTL_VI_CONNECT_STRUCT&>(value));

  // TODO: review settling time handling more, improve the settling delay similar to status poller but still using queued delayt: after wr reg, reg,getTag(0). At end of function, queue the remaining time for the local usdelay. Should do a proof of concept at integration time to see if we get better TTR.
  double settlingTimeus = 0.0;
  utl_IPinMLIter pinIter;
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  if (st.Task == UTL_VI_CONNECT_DZ_TASK) { // VI.ConnectDZ(PinML, VIConnectModeM1D)
    const bool isScalarMode(SV_SCALAR_S == st.LSMode.GetDataConfig());
    utl_IREnumM1DIter modeIter(st.LSMode, pinIter); // If the mode is scalar, the value iterator initialize is not required.
    UsedChannelRecord usedChannelRecord;

    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
      const utl_PinSRec& pinSRec(*pinIter);
      const int instance(pinSRec.GetInstance());
      if (usedChannelRecord.insert(instance)) {
        const VI_CONNECT_MODE mode(static_cast<VI_CONNECT_MODE>(isScalarMode ? st.LSMode.GetScalarValue() : *modeIter));
        if (!prLSConnectMode->IsRedundant(instance, mode)) {
          prLSConnectMode->SetCache(instance, mode);
        }
      }
    }
    return;
  }

  struct MinIRngSetRestore {
    void addSetRsrc(const Core::ResourceItem &rsrcItem){
      ChannelGangMgr::getReference().expandRsrc(setRsrc, rsrcItem);
    }

    void addRestoreRsrc(const Core::ResourceItem &rsrcItem){
      restoreRsrc += rsrcItem; // only save master pins
    }

    // TODO: consider to adopt setCacheDirty for FIRnage cache value in order to improve the TTR
    void setRestoreIRng(Core::HWContext &hwc, Core::Register &reg, HCVI_PR_FLOAT_MUX_PM1D *prForceIRange) {
      // non-VM to VM, set FI range register as 5uA
      if (setRsrc.any()) {
        for (Core::SegmentRsrcIter segItr(setRsrc); !segItr.atEnd(); ++segItr) {
          Core::Resource segRsrc(*segItr);
          reg.setResource(segRsrc);
          reg.write(CH_FMODE, CH_FMODE_LD | rangesFI[FI_RANGE_5UA].uval);
        }
      }
      // VM to non-VM, restore FI range register as the cached value
      if (restoreRsrc.any()) {
        for (Core::RsrcItemIter rItr(restoreRsrc); !rItr.atEnd(); ++rItr) {
          const Core::ResourceItem& masterItem = rItr->getFirstResourceItem();
          int instance(getInstanceFromRsrcItem(masterItem));
          int gangFactor = ChannelGangMgr::getReference().getGangMultiplier(masterItem);
          RangeInfo const &rangeFI(getHwRange(prForceIRange->GetCache(instance) / gangFactor, rangesFI));
          Core::Resource expandedRsrc;
          ChannelGangMgr::getReference().expandRsrc(expandedRsrc, masterItem);
          for (Core::RsrcItemIter rItr(expandedRsrc); !rItr.atEnd(); ++rItr) {
            reg.setResource(rItr.getFirstResourceItem());
            reg.write(CH_FMODE, CH_FMODE_LD | rangeFI.uval);
          }
        }
      }
    }

    Core::Resource setRsrc;      // resource which need to set min FIRange
    Core::Resource restoreRsrc;  // resource which need to restore cached FIRange
  };

  struct GateOffOnResource {
    // push affected (currently gate on) resource
    void addGateOffRsrc(const Core::ResourceItem &rsrcItem, bool isModeVM) {
      if (isModeVM) {
        ChannelGangMgr::getReference().expandRsrc(hizRsrc, rsrcItem);
      }
      else {
        ChannelGangMgr::getReference().expandRsrc(offRsrc, rsrcItem);
        ChannelGangMgr::getReference().expandRsrc(onRsrc, rsrcItem);
      }
    }

    Core::Resource offRsrc; // resource which need set to VI_GATE_OFF_LOZ or VI_GATE_OFF_HIZ
    Core::Resource hizRsrc; // resource which need set to VI_GATE_OFF_HIZ due to VI_MODE_VM
    Core::Resource onRsrc;  // resource which need set to VI_GATE_ON
  };

  struct GateOffOnMgr {
    GateOffOnMgr(HCVI_PR_GATE_STATE *prGateState, const GateOffOnResource &gateOffOnRsrc) : 
      prGateState(prGateState), gateOffOnRsrc(gateOffOnRsrc), hasGateOff(false) {
      const Core::Resource &offRsrc(gateOffOnRsrc.offRsrc);
      const Core::Resource &hizRsrc(gateOffOnRsrc.hizRsrc);
      if (offRsrc.any() || hizRsrc.any()) {
        prGateState->connectGateOff(offRsrc, hizRsrc);
        hasGateOff = true;
      }
    }

    ~GateOffOnMgr() {
      if (hasGateOff) {
        prGateState->connectGateOn(gateOffOnRsrc.onRsrc);
      }
    }

    HCVI_PR_GATE_STATE *prGateState;
    const GateOffOnResource &gateOffOnRsrc;
    bool hasGateOff;
  };

  // VI Connect / Disconnect task. 
  bool isConnect(st.Task == UTL_VI_CONNECT_TASK);
  GateOffOnResource gateOffOnResource;

  if (!isConnect) { // disconnect
    // write register to open relay connection
    Core::Resource updateRsrc; // resources need update relays
    std::vector<int> updateInstances;
    UsedChannelRecord usedChannelRecord;
    MinIRngSetRestore minIRngManager;

    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
      const utl_PinSRec& pinSRec(*pinIter);
      const Core::ResourceItem &rItm(pinSRec.GetTesterBusResourceItem());
      const int gangFactor = ChannelGangMgr::getReference().getGangMultiplier(rItm);
      const int instance = pinSRec.GetInstance();
      bool IsPrevVMMode(false);

      if (usedChannelRecord.insert(instance)) {
        int portAInstance(instance), portBInstance(instance), portABInstance(instance);

        getRelativePortsInstance(instance, portAInstance, portBInstance, portABInstance);
        IsPrevVMMode = (prHSConnectMode->IsRedundant(portAInstance, VI_MODE_VM) || prHSConnectMode->IsRedundant(portBInstance, VI_MODE_VM) || prHSConnectMode->IsRedundant(portABInstance, VI_MODE_VM));
        // VI.Disconnect will disconnect for both portA & portB
        if (!prConnectPath->IsRedundant(portAInstance, VI_DISCONNECTED) || !prConnectPath->IsRedundant(portBInstance, VI_DISCONNECTED) || !prConnectPath->IsRedundant(portABInstance, VI_DISCONNECTED)) {
          const Core::ResourceItem &portABRsrcItm = getPortABRsrcItem(rItm);
          ChannelGangMgr::getReference().expandRsrc(updateRsrc, portABRsrcItm);
          updateInstances.push_back(portAInstance);
          updateInstances.push_back(portBInstance);
          updateInstances.push_back(portABInstance);
          for (int i = 0; i < gangFactor; ++i) {
            const int viInstanceA = portAInstance + i * NUM_RESOURCES_PER_CHANNEL_HCVI;
            const int viInstanceB = portBInstance + i * NUM_RESOURCES_PER_CHANNEL_HCVI;
            regRLYCacheVals[viInstanceA] = HCVI_CONNECT_REG_RLY_DEF;
            regRLYCacheVals[viInstanceB] = HCVI_CONNECT_REG_RLY_DEF;
          }
        }

        if (prGateState->GetCache(instance) == VI_GATE_ON) {
          gateOffOnResource.addGateOffRsrc(rItm, false);
        }
        // VM(GateOffHiz) to non-VM, restore to cached FI range
        if (IsPrevVMMode) {
          minIRngManager.addRestoreRsrc(rItm);
        }
      }
    }

    if (updateRsrc.any()) {
      GateOffOnMgr gateOffOnMgr(prGateState, gateOffOnResource); // Gate off to prevent hot switching of VI relays
      minIRngManager.setRestoreIRng(hwc, reg, prForceIRange);

      for (Core::SegmentRsrcIter segItr(updateRsrc); !segItr.atEnd(); ++segItr) {
        const Core::Resource &segRsrc(*segItr);
        reg.setResource(segRsrc);
        reg.write(RLY, RLY_RHS1_WE | // open RLY_HS_CH
                       RLY_RLS1_WE | // open RLY_LS_CH
                       RLY_FH1_WE |  // open RLY_FORCE_H
                       RLY_FL1_WE |  // open RLY_FORCE_L
                       RLY_GC_WE | RLY_GC); // close ground common
        reg.write(CH_CSR2, CH_CSR2_LLS_WE    | CH_CSR2_LLS |    // close RLY_LOCAL_LS_CH
                           CH_CSR2_HS_RLY_WE | CH_CSR2_HS_RLY); // close local high sense relay
        updateConnectSettlingDelay(CONNECT_OFF, VI_MODE_LOCAL, true, settlingTimeus);
      }

      for (const int instance : updateInstances) {
        prConnectPath->SetCache(instance, VI_DISCONNECTED);
        prHSConnectMode->SetCache(instance, VI_MODE_LOCAL);
      }
    }
  }
  else { // connect
    // to remember necessary values to update cache after reg write
    // for connect, keeps instance and according mode (one of VI_MODE_REMOTE, VI_MODE_VM and VI_MODE_LOCAL)
    // for disconnect, keeps instance (disconnect sets mode to VI_MODE_LOCAL)
    struct InstanceMode {
      int instance;
      VI_CONNECT_MODE mode;
    };
    std::vector<InstanceMode> instanceModes;
    instanceModes.reserve(pins.GetNumPins()); // reserve a large enough space to avoid realloc

    bool disconnectToConnect(false);     // for connect from disconnect
    Core::Resource localRsrc;     // for connect, VI_MODE_LOCAL resource for relays operation 
    Core::Resource vmRsrc[4];     // for connect, VI_MODE_VM resource for relays operation [VI_REMOTE_SENSE_NONE, VI_REMOTE_SENSE_HS, VI_REMOTE_SENSE_LS, VI_REMOTE_SENSE_BOTH]
    Core::Resource remoteRsrc[4]; // for connect, VI_MODE_REMOTE resource for relays operation [VI_REMOTE_SENSE_NONE, VI_REMOTE_SENSE_HS, VI_REMOTE_SENSE_LS, VI_REMOTE_SENSE_BOTH]
    Core::Resource anotherPortRsrc;
    std::vector<int> anotherPortInstances;
    anotherPortInstances.reserve(pins.GetNumPins());

    const bool isScalarMode(SV_SCALAR_S == st.HSMode.GetDataConfig());
    VI_CONNECT_MODE scalarMode((VI_CONNECT_MODE)-1);
    utl_IREnumM1DIter modeIter(st.HSMode, pinIter); // If the mode is scalar, the value iterator initialize is not required.
    MinIRngSetRestore minIRngManager;

    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) { 
      const utl_PinSRec& pinSRec(*pinIter);
      const int instance = pinSRec.GetInstance();
      const Core::ResourceItem &rItm(pinSRec.GetTesterBusResourceItem());
      const int gangFactor = ChannelGangMgr::getReference().getGangMultiplier(rItm);
      bool hasApplyConnect(false);
      bool IsPrevVMMode(false);

      VI_CONNECT_MODE mode = [&] () -> VI_CONNECT_MODE {
        if (isScalarMode) {
          if (scalarMode == -1) {
            scalarMode = st.HSMode.GetScalarValue();
          }
          return scalarMode;
        }
        return (VI_CONNECT_MODE)*modeIter;
      } ();

      auto getRLYSetting = [=](unsigned remotesSenseMode) -> unsigned int {
        if (mode == VI_MODE_LOCAL)
          return HCVI_CONNECT_REG_RLY_LOCAL;
        else {
          switch (remotesSenseMode) {
            case VI_REMOTE_SENSE_BOTH:
              return (mode == VI_MODE_VM) ? HCVI_CONNECT_REG_RLY_VM_REMOTE_SENSE_BOTH : HCVI_CONNECT_REG_RLY_REMOTE_REMOTE_SENSE_BOTH;
            case VI_REMOTE_SENSE_HS:
              return (mode == VI_MODE_VM) ? HCVI_CONNECT_REG_RLY_VM_REMOTE_SENSE_HS : HCVI_CONNECT_REG_RLY_REMOTE_REMOTE_SENSE_HS;
            case VI_REMOTE_SENSE_LS:
              return (mode == VI_MODE_VM) ? HCVI_CONNECT_REG_RLY_VM_REMOTE_SENSE_LS : HCVI_CONNECT_REG_RLY_REMOTE_REMOTE_SENSE_LS;
            case VI_REMOTE_SENSE_NONE:
              return (mode == VI_MODE_VM) ? HCVI_CONNECT_REG_RLY_VM_REMOTE_SENSE_NONE : HCVI_CONNECT_REG_RLY_REMOTE_REMOTE_SENSE_NONE;
            default:
              return HCVI_CONNECT_REG_RLY_DEF;
          }
        }
      };

      if (isPortAB(rItm)) {
        // Handle portAB connection, set portA or portB cache value as disconnect, collect the relays need to disconnect based on RemoteSenseMode setting
        const int portAInstance(getPortAInstance(instance));
        const int portBInstance(getPortBInstance(instance));
        const unsigned remotesSenseModePortA(prRemoteSenseMode->GetCache(portAInstance));
        const unsigned remotesSenseModePortB(prRemoteSenseMode->GetCache(portBInstance));

        if (!prHSConnectMode->IsRedundant(instance, mode) ||
            !prConnectPath->IsRedundant(instance, VI_TO_DUT)) {
          instanceModes.push_back(InstanceMode{instance, mode});
        }

        IsPrevVMMode = (prHSConnectMode->IsRedundant(instance, VI_MODE_VM) || prHSConnectMode->IsRedundant(portAInstance, VI_MODE_VM) || prHSConnectMode->IsRedundant(portBInstance, VI_MODE_VM));

        for (int p = 0; p < 2; ++p) {
          const int relativePortInstance ((p == 0) ? portAInstance : portBInstance);
          const Core::ResourceItem &relativePortRsrcItm((p == 0) ? getPortARsrcItem(rItm) : getPortBRsrcItem(rItm));
          const unsigned remotesSenseMode = (p == 0) ? remotesSenseModePortA : remotesSenseModePortB;

          if (!prConnectPath->IsRedundant(relativePortInstance, VI_DISCONNECTED)) {
            //if another port is not disconnected, set its cache value as disconnect
            anotherPortInstances.push_back(relativePortInstance);
          }
        
          const unsigned nextRLYsetting(getRLYSetting(remotesSenseMode));
          for (int i = 0; i < gangFactor; ++i) {
            const int viInstance = relativePortInstance + i * NUM_RESOURCES_PER_CHANNEL_HCVI;
            if (regRLYCacheVals[viInstance] != nextRLYsetting) {
              if ((regRLYCacheVals[viInstance] & RLY_GC) == RLY_GC)
                disconnectToConnect = true;
              regRLYCacheVals[viInstance] = nextRLYsetting;
              hasApplyConnect = true;
            }
          }
          if (hasApplyConnect) {
            if ((p == 0 && remotesSenseModePortA == remotesSenseModePortB) || (remotesSenseModePortA != remotesSenseModePortB)) {
              //  if portASenseMode = portBSenseMode, write portAB directly
              const Core::ResourceItem &handleRsrc((remotesSenseModePortA == remotesSenseModePortB) ? rItm : relativePortRsrcItm);
              
              if (mode == VI_MODE_LOCAL) {
                ChannelGangMgr::getReference().expandRsrc(localRsrc, handleRsrc);
              }
              else if (mode == VI_MODE_VM) {
                ChannelGangMgr::getReference().expandRsrc(vmRsrc[remotesSenseMode], handleRsrc);
              }
              else if (mode == VI_MODE_REMOTE) {
                ChannelGangMgr::getReference().expandRsrc(remoteRsrc[remotesSenseMode], handleRsrc);
              }
            }
          }
        }
      }
      else {
        if (!prHSConnectMode->IsRedundant(instance, mode) ||
            !prConnectPath->IsRedundant(instance, VI_TO_DUT)) {
          instanceModes.push_back(InstanceMode{instance, mode});

          // Handle portA or portB connection, set portA or portB cache value as disconnect, collect the relays need to disconnect based on RemoteSenseMode setting
          const int anotherInstance = getAnotherPortInstance(instance);
          const int portABInstance(getPortABInstance(instance));

          IsPrevVMMode = (prHSConnectMode->IsRedundant(instance, VI_MODE_VM) || prHSConnectMode->IsRedundant(anotherInstance, VI_MODE_VM) || prHSConnectMode->IsRedundant(portABInstance, VI_MODE_VM));

          if (!prConnectPath->IsRedundant(anotherInstance, VI_DISCONNECTED)) {
            //if another port is not disconnected, do disconnect first before doing connecting
            anotherPortInstances.push_back(anotherInstance);
            ChannelGangMgr::getReference().expandRsrc(anotherPortRsrc, getAnotherPortRsrcItem(rItm));
            for (int i = 0; i < gangFactor; ++i) {
              const int viInstance = anotherInstance + i * NUM_RESOURCES_PER_CHANNEL_HCVI;
              regRLYCacheVals[viInstance] = RLY_RHS1_WE | RLY_RLS1_WE | RLY_FH1_WE | RLY_FL1_WE;
            }
          }
          else if (!prConnectPath->IsRedundant(portABInstance, VI_DISCONNECTED)) {
            //if portAB is not disconnected, do disconnect another port first before doing connecting
            anotherPortInstances.push_back(portABInstance);
            ChannelGangMgr::getReference().expandRsrc(anotherPortRsrc, getAnotherPortRsrcItem(rItm));
            for (int i = 0; i < gangFactor; ++i) {
              const int viInstance = portABInstance + i * NUM_RESOURCES_PER_CHANNEL_HCVI;
              regRLYCacheVals[viInstance] = RLY_RHS1_WE | RLY_RLS1_WE | RLY_FH1_WE | RLY_FL1_WE;
            }
          }

          if (mode == VI_MODE_LOCAL) {
            ChannelGangMgr::getReference().expandRsrc(localRsrc, rItm);
          }
          else if (mode == VI_MODE_VM) {
            ChannelGangMgr::getReference().expandRsrc(vmRsrc[VI_REMOTE_SENSE_BOTH], rItm);
          }
          else if (mode == VI_MODE_REMOTE) {
            ChannelGangMgr::getReference().expandRsrc(remoteRsrc[VI_REMOTE_SENSE_BOTH], rItm);
          }
          for (int i = 0; i < gangFactor; ++i) {
            const int viInstance = instance + i * NUM_RESOURCES_PER_CHANNEL_HCVI;
            if ((regRLYCacheVals[viInstance] & RLY_GC) == RLY_GC)
              disconnectToConnect = true;
          }
          regRLYCacheVals[instance] = getRLYSetting(VI_REMOTE_SENSE_BOTH);
          hasApplyConnect = true;
        }
      }

      // To avoid hot switching, gate off first before connecting, gate property is per-channel
      if (hasApplyConnect) {
        if (mode == VI_MODE_VM) {
          // for VI_MODE_VM, force zero current
          if (prGateState->GetCache(instance) != VI_GATE_OFF_HIZ) {
            gateOffOnResource.addGateOffRsrc(rItm, true);
          }
          // non-VM to VM, save vm rsrc to write min FI range after calling GateOffHiz
          if (!IsPrevVMMode)
            minIRngManager.addSetRsrc(rItm);
        }
        else {
          if (prGateState->GetCache(instance) == VI_GATE_ON) {
            gateOffOnResource.addGateOffRsrc(rItm, false);
          }
          // VM(GateOffHiz) to non-VM, restore to cached FI range
          if (IsPrevVMMode) {
            minIRngManager.addRestoreRsrc(rItm);
          }
        }
      }
    }

    // disconnect another port for HS/LS/FORCE_H/FORCE_L
    if (anotherPortRsrc.any()) {
      for (Core::SegmentRsrcIter segItr(anotherPortRsrc); !segItr.atEnd(); ++segItr) {
        const Core::Resource &segRsrc(*segItr);
        reg.setResource(segRsrc);
        reg.write(RLY, RLY_RHS1_WE | // open RLY_HS_CH
                       RLY_RLS1_WE | // open RLY_LS_CH
                       RLY_FH1_WE |  // open RLY_FORCE_H
                       RLY_FL1_WE);  // open RLY_FORCE_L
      }
    }
    for (const int instance : anotherPortInstances) {
      prConnectPath->SetCache(instance, VI_DISCONNECTED);
      prHSConnectMode->SetCache(instance, VI_MODE_LOCAL);
    }

    GateOffOnMgr gateOffOnMgr(prGateState, gateOffOnResource); // Gate off to prevent hot switching of VI relays
    minIRngManager.setRestoreIRng(hwc, reg, prForceIRange);

    settlingTimeus = connectRelays(disconnectToConnect, localRsrc, vmRsrc, remoteRsrc);
    for (const InstanceMode &instanceMode : instanceModes) {
      prHSConnectMode->SetCache(instanceMode.instance, instanceMode.mode);
      prConnectPath->SetCache(instanceMode.instance, VI_TO_DUT);
    }
  }
  if (settlingTimeus != 0.0)
    delayMgr->QueueSystemDelay(settlingTimeus * 1.0e-6);
}

//-------------------------------------------------------------------------------
// RemoteSenseMode
HCVI_PR_REMOTE_SENSE_MODE::HCVI_PR_REMOTE_SENSE_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, VI_REMOTE_SENSE_MODE initVal, const UTL_PROPERTY_PINBASE_INDEXER &idxer, const std::vector<VI_REMOTE_SENSE_MODE> &constraints):
  UTL_PROPERTY_ENUM_PM1D<VI_REMOTE_SENSE_MODE>(propertyId, description, numRsrcPerBucket, initVal, idxer, constraints),
  prMgr(nullptr),
  maxInstances(numRsrcPerBucket)
{
}

void HCVI_PR_REMOTE_SENSE_MODE::setProperties(UTL_PROPERTY_MANAGER const *lprMgr)
{
  prMgr = lprMgr;
}

void HCVI_PR_REMOTE_SENSE_MODE::InitializeCache(const int instance = -1)
{
  // write VI_REMOTE_SENSE_DEFAULT to portAB -> portA = VI_REMOTE_SENSE_BOTH, portB = VI_REMOTE_SENSE_NONE
  for (int instance = 2; instance < maxInstances; instance += NUM_RESOURCES_PER_CHANNEL_HCVI) {
    SetCache(instance, VI_REMOTE_SENSE_DEFAULT);
  }
}

void HCVI_PR_REMOTE_SENSE_MODE::SetCache(const utl_IPinML& pins, const VIRemoteSenseModeM1D& value)
{
  utl_IPinMLIter pinItr;
  const bool isScalar(SV_SCALAR_S == value.GetDataConfig());
  utl_IREnumM1DIter vItr(isScalar ? utl_IREnumM1DIter() : utl_IREnumM1DIter(value, pinItr));
  VI_REMOTE_SENSE_MODE remoteSenseMode(isScalar ? value.GetScalarValue() : GetInitValue());
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    const int instance = pinItr->GetInstance();
    if (!isScalar)
      remoteSenseMode = static_cast<VI_REMOTE_SENSE_MODE>(*vItr);
    SetCache(instance, remoteSenseMode);
  }
}

void HCVI_PR_REMOTE_SENSE_MODE::SetCache(int instance, const int value)
{
  const VI_REMOTE_SENSE_MODE remoteSenseMode(static_cast<VI_REMOTE_SENSE_MODE>(value));
  if ((remoteSenseMode == VI_REMOTE_SENSE_DEFAULT) || isPortABInstance(instance)){
    const int portAInstance(getPortAInstance(instance));
    const int portBInstance(getPortBInstance(instance));
    if (remoteSenseMode == VI_REMOTE_SENSE_DEFAULT) {
      UTL_PROPERTY_ENUM_PM1D::SetCache(portAInstance, VI_REMOTE_SENSE_BOTH);
      UTL_PROPERTY_ENUM_PM1D::SetCache(portBInstance, VI_REMOTE_SENSE_NONE);
    }
    else {
      UTL_PROPERTY_ENUM_PM1D::SetCache(portAInstance, value);
      UTL_PROPERTY_ENUM_PM1D::SetCache(portBInstance, value);
    }
  }
  else
    UTL_PROPERTY_ENUM_PM1D::SetCache(instance, value);
}

VI_REMOTE_SENSE_MODE HCVI_PR_REMOTE_SENSE_MODE::GetCache(int instance) const
{
  // not support portAB GetRemoteSenseMode
  if (isPortABInstance(instance)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to get Remote Sense Mode for portAB.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID,
                    __FILE__, __LINE__);
    return UTL_PROPERTY_ENUM_PM1D::GetCache(getPortAInstance(instance));
  }

  return UTL_PROPERTY_ENUM_PM1D::GetCache(instance);
}

void HCVI_PR_REMOTE_SENSE_MODE::Get(const utl_IPinML& pins, VIRemoteSenseModeM1D& value)
{
  // not support portAB GetRemoteSenseMode
  for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    const int instance = pinItr->GetInstance();
    if (isPortABInstance(instance)) {
      UTL_ReportError(UTL_ERR_INVALID_PIN,
                      "It is not allowed to get Remote Sense Mode for portAB.",
                      *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID,
                      __FILE__, __LINE__);
    }
  }

  UTL_PROPERTY_ENUM_PM1D::Get(pins, value);
}

void HCVI_PR_REMOTE_SENSE_MODE::init(std::vector<int> &updateInstances)
{
  // This method is to reset the caches relevant to remote sense mode settings.
  for (const int instance : updateInstances) {
    // write VI_REMOTE_SENSE_DEFAULT to portAB -> portA = VI_REMOTE_SENSE_BOTH, portB = VI_REMOTE_SENSE_NONE
    if (isPortABInstance(instance))
      SetCache(instance, VI_REMOTE_SENSE_DEFAULT);
  }
}

//-------------------------------------------------------------------------------
// Gate
HCVI_PR_GATE_STATE::HCVI_PR_GATE_STATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, VI_GATE_STATE initVal, int numRsrcPerChannel, const std::vector<VI_GATE_STATE> &constraints):
  UTL_PROPERTY_ENUM_MUX_PM1D<VI_GATE_STATE>(propertyId, description, numRsrcPerBucket, initVal, numRsrcPerChannel, constraints),
  prHSConnectMode(nullptr),
  prevGateOffState(nullptr),
  prForceType(nullptr),
  prConnectSetup(nullptr),
  prRailsMode(nullptr),
  prForceI(nullptr)
{
  // Intentionally left blank
}

void HCVI_PR_GATE_STATE::setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                                       UTL_DELAY_MANAGER *ldelayMgr,
                                       HCVI_PR_HS_CONNECT_MODE *lprHSConnectMode,
                                       UTL_PROPERTY_ENUM_MUX_PM1D<VI_GATE_STATE> *lprevGateOffState,
                                       HCVI_PR_CONNECT_SETUP *lprConnectSetup,
                                       HCVI_PR_RAILS_MODE *lprRailsMode,
                                       HCVI_PR_FORCE_TYPE *lprForceType,
                                       HCVI_PR_FLOAT_MUX_PM1D *lprForceI,
                                       HCVI_PR_FLOAT_MUX_PM1D *lprForceV,
                                       HCVI_PR_FLOAT_MUX_PM1D *lprClampVMin,
                                       HCVI_PR_FLOAT_MUX_PM1D *lprClampVMax,
                                       HCVI_PR_FLOAT_MUX_PM1D *lprClampIMin,
                                       HCVI_PR_FLOAT_MUX_PM1D *lprClampIMax,
                                       HCVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                                       HCVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                                       HCVI_PR_BANDWIDTH_FREQUENCY *lprBandwidthFrequency)
{
  prMgr = lprMgr;
  delayMgr = ldelayMgr;
  prHSConnectMode = lprHSConnectMode;
  prevGateOffState = lprevGateOffState;
  prConnectSetup = lprConnectSetup;
  prRailsMode = lprRailsMode;
  prForceType = lprForceType;
  prForceI = lprForceI;
  prForceV = lprForceV;
  prClampVMin = lprClampVMin;
  prClampVMax = lprClampVMax;
  prClampIMin = lprClampIMin;
  prClampIMax = lprClampIMax;
  prMeasureIRange =lprMeasureIRange;
  prMeasureVRange = lprMeasureVRange;
  prBandwidthFrequency = lprBandwidthFrequency;
}

void HCVI_PR_GATE_STATE::SetCache(int instance, const int value)
{
  const VI_GATE_STATE gateState(static_cast<VI_GATE_STATE>(value));
  if (VI_GATE_ON != gateState) {
    prevGateOffState->SetCache(instance, value);
  }
  UTL_PROPERTY_ENUM_MUX_PM1D::SetCache(instance, value);
}

bool HCVI_PR_GATE_STATE::Validate(utl_IPinML const &pins, VIGateStateM1D const &value) const
{
  Profiler profiler("HCVI_PR_GATE_STATE::Validate");

  bool ret(true);
  if (!ChannelGangMgr::getReference().isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to change gate state while the pin is a slave pin.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID,
                    __FILE__, __LINE__);
    ret &= false;
  }

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::HWContext::ResourcePusher push(hwc, pins.GetFilteredTesterBusResource());
  unsigned statusLbPresent(LbPresentChecker::getInstance().checkLbPresent(hwc));

  const bool isScalar(SV_SCALAR_S == value.GetDataConfig());
  utl_IPinMLIter pinItr;  
  utl_IREnumM1DIter vItr(isScalar ? utl_IREnumM1DIter() : utl_IREnumM1DIter(value, pinItr));
  VI_GATE_STATE gateState(isScalar ? value.GetScalarValue() : GetInitValue());

  //for waveform glitch error
  unsigned numError(0);
  StringS pinStrError;

  UsedChannelRecord usedChannelRecord;
  for (pinItr = pins.RBegin(); !pinItr.End(); --pinItr) {
    const int instance = pinItr->GetInstance();
    if (!usedChannelRecord.insert(instance)) continue;

    if (!isScalar)
      gateState = static_cast<VI_GATE_STATE>(*vItr);

    // Loadboard present and error check
    if (gateState == VI_GATE_ON || gateState == VI_GATE_OFF_HIZ) {
      if (statusLbPresent) {
        std::ostringstream stm;
        if (statusLbPresent == STATUS_LB_PRESENT_ERR) {
          stm << "LoadBoard error is detected, changing gate state to non-gate-off-LoZ is forbidden. Please use VI.ReadAlarms to clear the error.";
        }
        else {
          stm << "LoadBoard error is detected and LoadBoard is not docked, changing gate state to non-gate-off-LoZ is forbidden. Please dock the LoadBoard and use VI.ReadAlarms to clear the error.";
        }
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        stm.str().c_str(),
                        *pinItr,
                        UTL_VOID,
                        __FILE__, __LINE__);
        ret &= false;
      }
    }

    if (gateState == VI_GATE_OFF_LOZ || gateState == VI_GATE_OFF_HIZ) {
      Core::Resource busyRsrcs = detectAllAwgBusyRsrcs(pins.GetFilteredTesterBusResource());
      if (busyRsrcs.any()) {
        for (Core::RsrcItemIter rItr(busyRsrcs); !rItr.atEnd(); ++rItr) {
          if (numError) {
            pinStrError += ", "; // separate existing message
          }
          pinStrError += rItr.getFirstResourceItem().getName().c_str();
          ++numError;
        }
      }
    }

    switch(gateState) {
      case VI_GATE_ON: {
        int portAInstance(instance), portBInstance(instance), portABInstance(instance);

        getRelativePortsInstance(instance, portAInstance, portBInstance, portABInstance);
        // can't gate on in VM mode, we're supposed to force 0A
        if (prHSConnectMode->GetCache(portAInstance) == VI_MODE_VM || prHSConnectMode->GetCache(portBInstance) == VI_MODE_VM || prHSConnectMode->GetCache(portABInstance) == VI_MODE_VM) {
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                          "It is not allowed to gate on in VI_MODE_VM",
                          *pinItr, "State", VIGateStateS(gateState), __FILE__, __LINE__);
          ret &= false;
        }

        const double gangMultiplier(ChannelGangMgr::getReference().getGangMultiplier(pinItr->GetTesterBusResourceItem()));
        const double chanForceI(prForceI->GetCache(instance) / gangMultiplier);
        if (prForceType->GetCache(instance) == VI_FORCE_I && (std::fabs(chanForceI) > rangesFI[FI_RANGE_5A].dval)) {
          ret &= check30AmodeAvailable(pinItr, prConnectSetup, prRailsMode);
        }
      }
      break;
      case VI_GATE_OFF_HIZ: {
        const int instance(pinItr->GetInstance());
        const double measureVrange(prMeasureVRange->GetCache(instance));
        const double maxVClamp(prClampVMax->GetCache(instance));
        const double minVClamp(prClampVMin->GetCache(instance));
        if ((maxVClamp > (measureVrange + EPSILON)) || (fabs(minVClamp) > (measureVrange + EPSILON))) {
          ret &= false;
          UTL_ReportError (changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                          "In Gate Off Hiz the VClamp values should be within the MeasureVrange (HCVI/HCVI_PR_GATE_STATE)",
                          *pinItr,
                          "Minimum Vclamp value", addUnitForVIvalue(minVClamp, "V"),
                          "Maximum Vclamp value", addUnitForVIvalue(maxVClamp, "V"),
                          "Measure Vrange value", addUnitForVIvalue(measureVrange , "V"),
                          __FILE__, __LINE__);
        }
      }
      break;
      case VI_GATE_OFF_LOZ:
      break;
      default:
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                        "Gate state is invalid. Valid values are VI_GATE_ON, VI_GATE_OFF_LOZ or VI_GATE_OFF_HIZ.",
                        *prMgr->GetCurrentPins(), NO_SITES, 
                        "State", VIGateStateS(gateState), __FILE__, __LINE__);
        return false;
    } // end of case
  } // end of pinItr

  if (numError) {
    ret &= false;
    UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                    "Cannot change gate state to GATE OFF on a pin that is used by an active waveform. (HCVI/HCVI_PR_GATE_STATE)",
                    *prMgr->GetCurrentPins(),
                    NO_SITES,
                    "Active pin resources", pinStrError,
                    __FILE__, __LINE__);
  }

  return ret;
}

void HCVI_PR_GATE_STATE::Write(utl_IPinML const &pins, VIGateStateM1D const &value)
{
  Profiler profiler("HCVI_PR_GATE_STATE::Write");

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  double settlingTime = 0.0;
  const bool isScalar(SV_SCALAR_S == value.GetDataConfig());
  utl_IPinMLIter pinItr;  
  utl_IREnumM1DIter vItr(isScalar ? utl_IREnumM1DIter() : utl_IREnumM1DIter(value, pinItr));
  VI_GATE_STATE gateState(isScalar ? value.GetScalarValue() : GetInitValue());
  UsedChannelRecord usedChannelRecord;
  for (pinItr = pins.RBegin(); !pinItr.End(); --pinItr) {
    const Core::ResourceItem& rsrcItem = pinItr->GetTesterBusResourceItem();
    const int gangMultiplier = ChannelGangMgr::getReference().getGangMultiplier(pinItr->GetTesterBusResourceItem());
    const int instance = pinItr->GetInstance();
    const VI_FORCE_TYPE forceType = prForceType->GetCache(instance);

    if (!usedChannelRecord.insert(instance)) continue;

    if (!isScalar)
      gateState = static_cast<VI_GATE_STATE>(*vItr);

    if (this->IsRedundant(instance, gateState))
      continue; // No-op

    Core::Resource expandedRsrc;
    ChannelGangMgr::getReference().expandRsrc(expandedRsrc, rsrcItem);

    switch (gateState) {
      case VI_GATE_ON: {
        // Restore appropriate clamp before gating on
        const VI_GATE_STATE prevGateState = GetCache(instance);
        if (prevGateState != VI_GATE_OFF_LOZ && forceType == VI_FORCE_V) {
          const double clampIMin = prClampIMin->GetCache(instance);
          const double clampIMax = prClampIMax->GetCache(instance);
          const double rangeMI = prMeasureIRange->GetCache(instance);
          const RangeCalInfo &rangeCI(getHwRange(rangeMI, rangesCI));

          for (Core::SegmentRsrcIter segItr(expandedRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            writeClamps(reg, clampIMin, clampIMax, rangeCI);
          }
        }
        else if (prevGateState != VI_GATE_OFF_HIZ && forceType == VI_FORCE_I) {
          const double clampVMin = prClampVMin->GetCache(instance);
          const double clampVMax = prClampVMax->GetCache(instance);

          for (Core::SegmentRsrcIter segItr(expandedRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            writeClamps(reg, clampVMin, clampVMax, rangeC60V);
          }
        }

        for (Core::SegmentRsrcIter segItr(expandedRsrc); !segItr.atEnd(); ++segItr) {
          reg.setResource(*segItr);
          reg.write(GATE_ON, GATE_ON_GATE_ON_WE | (1 << GATE_ON_GATE_ON_OFFSET));
        }
        break;
      }
      case VI_GATE_OFF_LOZ:
      case VI_GATE_OFF_HIZ: {
        const unsigned gateOffMode(gateState == VI_GATE_OFF_LOZ ? 0 : 1);

        // Write clamps only if current force type differs from what gate mode requires
        // LOZ: FV 0V requires IClamp
        // Continous mode not to be considered as LOZ will Force 0V
        if (gateState == VI_GATE_OFF_LOZ && forceType != VI_FORCE_V) {
          const double clampIMin = prClampIMin->GetCache(instance);
          const double clampIMax = prClampIMax->GetCache(instance);
          const double rangeMI = prMeasureIRange->GetCache(instance);
          const RangeCalInfo &rangeCI(getHwRange(rangeMI, rangesCI));

          for (Core::SegmentRsrcIter segItr(expandedRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            writeClamps(reg, clampIMin, clampIMax, rangeCI);
          }

          // Set VClamps dirty to force re-write when switching back to FI
          prClampVMin->SetCacheDirty(instance);
          prClampVMax->SetCacheDirty(instance);
        }
        // HIZ: FI 0A requires VClamp
        else if (gateState == VI_GATE_OFF_HIZ && forceType != VI_FORCE_I) {
          const double clampVMin = prClampVMin->GetCache(instance);
          const double clampVMax = prClampVMax->GetCache(instance);

          for (Core::SegmentRsrcIter segItr(expandedRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            writeClamps(reg, clampVMin, clampVMax, rangeC60V);
          }

          // Set IClamps dirty to force re-write when switching back to FV
          prClampIMin->SetCacheDirty(instance);
          prClampIMax->SetCacheDirty(instance);
        }
        else {
          // same force type as before, no clamp update needed
        }

        for (Core::SegmentRsrcIter segItr(expandedRsrc); !segItr.atEnd(); ++segItr) {
          reg.setResource(*segItr);
          reg.write(CH_GATE_OFF, CH_GATE_OFF_G_OFF_MODE_WE | (gateOffMode << CH_GATE_OFF_G_OFF_MODE_OFFSET));
          if (this->GetCache(instance) == VI_GATE_ON) // don't use IsRedundant, need to write the register if gated on or cache value is dirty
            reg.write(GATE_ON, GATE_ON_GATE_ON_WE); // gateoff
        }
        break;
      }
    }

    SetCache(instance, gateState);

    calculateSettlingTime(instance, gangMultiplier, settlingTime);
  } // end of pinItr

  if (settlingTime != 0.0) {
    delayMgr->QueueSystemDelay(settlingTime);
  }
}

void HCVI_PR_GATE_STATE::connectGateOff(const Core::Resource &offRsrc, const Core::Resource &hizRsrc)
{
  Profiler profiler("HCVI_PR_GATE_STATE::connectGateOff");

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register  &reg(hwc.getRegister());
  double settlingTime = 0.0;

  for (Core::RsrcItemIter rItr(offRsrc); !rItr.atEnd(); ++rItr) {
    const Core::ResourceItem& rsrcItem = rItr->getFirstResourceItem();
    const int gangMultiplier = ChannelGangMgr::getReference().getGangMultiplier(rItr->getFirstResourceItem());
    const int instance = getInstanceFromRsrcItem(rsrcItem);
    const VI_FORCE_TYPE forceType = prForceType->GetCache(instance);

    reg.setResource(rsrcItem);
    if (prevGateOffState->IsRedundant(instance, VI_GATE_OFF_LOZ)) {
      // LOZ: Forces FV=0V, requires IClamps
      if (forceType != VI_FORCE_V) {
        const double clampIMin = prClampIMin->GetCache(instance);
        const double clampIMax = prClampIMax->GetCache(instance);
        const double rangeMI = prMeasureIRange->GetCache(instance);
        const RangeCalInfo &rangeCI(getHwRange(rangeMI, rangesCI));

        writeClamps(reg, clampIMin, clampIMax, rangeCI);
        
        // Set VClamps dirty so they'll be restored when switching back to FI
        prClampVMin->SetCacheDirty(instance);
        prClampVMax->SetCacheDirty(instance);
      }

      reg.write(CH_GATE_OFF, CH_GATE_OFF_G_OFF_MODE_WE | (0 << CH_GATE_OFF_G_OFF_MODE_OFFSET));
      SetCache(instance, VI_GATE_OFF_LOZ);
    }
    else { // VI_GATE_OFF_HIZ
      // HIZ: Forces FI=0A, requires VClamps
      if (forceType != VI_FORCE_I) {
        const double clampVMin = prClampVMin->GetCache(instance);
        const double clampVMax = prClampVMax->GetCache(instance);

        writeClamps(reg, clampVMin, clampVMax, rangeC60V);

        // Set IClamps dirty so they'll be restored when switching back to FV
        prClampIMin->SetCacheDirty(instance);
        prClampIMax->SetCacheDirty(instance);
      }

      reg.write(CH_GATE_OFF, CH_GATE_OFF_G_OFF_MODE_WE | (1 << CH_GATE_OFF_G_OFF_MODE_OFFSET));
      SetCache(instance, VI_GATE_OFF_HIZ);
    }
    reg.write(GATE_ON, GATE_ON_GATE_ON_WE); // gateoff

    calculateSettlingTime(instance, gangMultiplier, settlingTime);
  }

  for (Core::RsrcItemIter rItr(hizRsrc); !rItr.atEnd(); ++rItr) {
    const Core::ResourceItem& rsrcItem = rItr->getFirstResourceItem();
    const int gangMultiplier = ChannelGangMgr::getReference().getGangMultiplier(rItr->getFirstResourceItem());
    const int instance = getInstanceFromRsrcItem(rsrcItem);
    const VI_FORCE_TYPE forceType = prForceType->GetCache(instance);

    reg.setResource(rsrcItem);

    // VM mode always requires HIZ: Forces FI=0A, requires VClamps
    if (forceType != VI_FORCE_I) {
      const double clampVMin = prClampVMin->GetCache(instance);
      const double clampVMax = prClampVMax->GetCache(instance);

      writeClamps(reg, clampVMin, clampVMax, rangeC60V);

      // Set IClamps dirty so they'll be restored if exiting VM mode later
      prClampIMin->SetCacheDirty(instance);
      prClampIMax->SetCacheDirty(instance);
    }

    reg.write(CH_GATE_OFF, CH_GATE_OFF_G_OFF_MODE_WE | (1 << CH_GATE_OFF_G_OFF_MODE_OFFSET));
    reg.write(GATE_ON, GATE_ON_GATE_ON_WE); // gateoff

    calculateSettlingTime(instance, gangMultiplier, settlingTime);
    UTL_PROPERTY_ENUM_MUX_PM1D::SetCache(instance, VI_GATE_OFF_HIZ);
  }

  if (settlingTime != 0) {
    delayMgr->QueueSystemDelay(settlingTime);
  }
}

void HCVI_PR_GATE_STATE::connectGateOn(const Core::Resource &onRsrc)
{
  Profiler profiler("HCVI_PR_GATE_STATE::connectGateOn");

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register  &reg(hwc.getRegister());
  double settlingTime = 0.0;

  for (Core::RsrcItemIter rItr(onRsrc); !rItr.atEnd(); ++rItr) {
    const Core::ResourceItem& rsrcItem = rItr->getFirstResourceItem();
    const int gangMultiplier = ChannelGangMgr::getReference().getGangMultiplier(rItr->getFirstResourceItem());
    const int instance = getInstanceFromRsrcItem(rsrcItem);
    const VI_GATE_STATE gateState = GetCache(instance);
    const VI_FORCE_TYPE forceType = prForceType->GetCache(instance);

    reg.setResource(rsrcItem);

    // Restore appropriate clamps based on force type
    if (gateState != VI_GATE_OFF_LOZ && forceType == VI_FORCE_V) {
      const double clampIMin = prClampIMin->GetCache(instance);
      const double clampIMax = prClampIMax->GetCache(instance);
      const double rangeMI = prMeasureIRange->GetCache(instance);
      const RangeCalInfo &rangeCI(getHwRange(rangeMI, rangesCI));

      writeClamps(reg, clampIMin, clampIMax, rangeCI);
    }
    else if (gateState != VI_GATE_OFF_HIZ && forceType == VI_FORCE_I) {
      const double clampVMin = prClampVMin->GetCache(instance);
      const double clampVMax = prClampVMax->GetCache(instance);

      writeClamps(reg, clampVMin, clampVMax, rangeC60V);
    }

    reg.write(GATE_ON, GATE_ON_GATE_ON_WE | (1 << GATE_ON_GATE_ON_OFFSET));

    calculateSettlingTime(instance, gangMultiplier, settlingTime);

    SetCache(instance, VI_GATE_ON);
  }

  if (settlingTime != 0) {
    delayMgr->QueueSystemDelay(settlingTime);
  }
}

void HCVI_PR_GATE_STATE::init(Core::HWContext &hwc, std::vector<int> &updateInstances)
{
  // This method is to reset the registers and caches relevant to connect activities.
  // list of registers
  // GATE_ON, CH_GATE_OFF
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    Core::Resource segRsrc(*segItr);
    reg.setResource(segRsrc);
    reg.write(GATE_ON, GATE_ON_GATE_ON_WE); // gate off
    reg.write(CH_GATE_OFF, CH_GATE_OFF_G_OFF_MODE_WE); // VI_GATE_OFF_LOZ
  }
  for (const int instance : updateInstances) {
    SetCache(instance, GetInitValue());
    // TODO: Not supported yet, need to revisit and reset the value if GateMode and GateTime are implemented in the future.
    // prGateMode->SetCache(instance, prGateMode->GetInitValue());
    // prGateTime->SetCache(instance, prGateTime->GetInitValue());
  }
}

void HCVI_PR_GATE_STATE::calculateSettlingTime(const int instance, const int gangMultiplier, double &settlingTime)
{
  if (prForceType->GetCache(instance) == VI_FORCE_V) { //settling time is only calculated for FV mode
    const HCVICompensationMap& pCompMap = HCVICompensationMap::getInstance();
    const double vforce = prForceV->GetCache(instance);
    const double vrange = getActualRange(vforce, 1.0, rangesFV);
    double settlingTimeTemp = pCompMap.getFVSettlingTime(vforce,
                                                         0.0,
                                                         prBandwidthFrequency->GetCache(instance), 
                                                         vrange,
                                                         prMeasureIRange->GetCache(instance) / static_cast<double> (gangMultiplier));

    if (settlingTime < settlingTimeTemp) { //settling time will be updated to larger value
      settlingTime = settlingTimeTemp;
    }
  }
}

//-------------------------------------------------------------------------------
// Calibration Bus and Analog Bus - only support calbus
HCVI_PR_ABUS_CONNECT_QUERY::HCVI_PR_ABUS_CONNECT_QUERY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
  prMgr(nullptr),
  prAbusConnectSetup(nullptr)
{
  // Intentionally left blank
}

void HCVI_PR_ABUS_CONNECT_QUERY::setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                                               HCVI_PR_ABUS_CONNECT_SETUP *lprAbusConnectSetup)
{
  prMgr = lprMgr;
  prAbusConnectSetup = lprAbusConnectSetup;
}

void HCVI_PR_ABUS_CONNECT_QUERY::Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value)
{
  Profiler profiler("HCVI_PR_ABUS_CONNECT_QUERY::Read");

  const UTL_ABUS_CONNECT_QUERY_STRUCT& val(static_cast<const UTL_ABUS_CONNECT_QUERY_STRUCT&>(value));

  // Validation will be done here since this is a Read property and the Validate method is not called.
  // This function would be called before HCVI_PR_ABUS_CONNECT_SETUP::Write

  if (val.Path != SYS_PATH_INSTRUMENT_REPLACE) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path specified. Supported Path1/Path2 is SYS_PATH_INSTRUMENT_REPLACE.",
                    *prMgr->GetCurrentPins(), NO_SITES, "Path", val.Path, __FILE__, __LINE__);
    return;
  }

  // check the mode only has SE modes for now
  if (val.Mode != SYS_VI_MODE_SE) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect mode specified. Supported Mode1/Mode2 is SYS_VI_MODE_SE.",
                    *prMgr->GetCurrentPins(), NO_SITES, "Mode", val.Mode, __FILE__, __LINE__);
    return;
  }

  const Core::Resource& rsrcs = pins.GetFilteredTesterBusResource();
  if (rsrcs.getNumResourceItems() != 1) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Size of pins is invalid. In path SYS_PATH_INSTRUMENT_REPLACE, size of pins must be one.",
                      *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
  }

  const Core::ResourceItem& rsrcItem = rsrcs.getFirstResourceItem();
  const int slot = rsrcItem.getSlotId();
  const int prevSlot = prAbusConnectSetup->getConnectedSlot();
  if (prevSlot >= 0 && prevSlot != slot) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid slot of pins, existing connection can only be replaced within pins of the same board.",
                    *prMgr->GetCurrentPins(), NO_SITES,
                    "Connected slot", IntS(prevSlot),
                    "Requested slot", IntS(slot),
                    __FILE__, __LINE__);
    return;
  }

  switch (val.Mode) {
  case SYS_VI_MODE_SE:
    for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const int pinIndex = pinItr->GetPinIndex();
        const SITE site = pinItr->GetSite();
        val.ConnectionNum[site][pinIndex] = 1;
        val.ConnectionPoints[site][pinIndex][0] = UTL_CALBUS_HS | UTL_CALBUS_LS;
    }
    break;
  default: // should not reach here due to prior validation
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid mode for ABUS connect setup.",
                   *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }
}

HCVI_PR_ABUS_CONNECT_SETUP::HCVI_PR_ABUS_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
  : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
    prMgr(nullptr), delayMgr(nullptr)
{
  // Intentionally left blank
}

void HCVI_PR_ABUS_CONNECT_SETUP::setProperties(UTL_PROPERTY_MANAGER const *lprMgr, UTL_DELAY_MANAGER *ldelayMgr)
{
  prMgr = lprMgr;
  delayMgr = ldelayMgr;
}

void HCVI_PR_ABUS_CONNECT_SETUP::updateConnectSettlingDelay(CONNECT_STATE state, double &settlingTime)
{
  // TODO: verify if HCVI still needs the delay
  const double relaySettlingTimeUs = (state == CONNECT_ON) ? 1000.0 : 3000.0;
  if (relaySettlingTimeUs > settlingTime)
    settlingTime = relaySettlingTimeUs;
}

//---------------------------------------------------------------------------------------
//   The precondition for this function is HCVI_PR_ABUS_CONNECT_QUERY::Read()
//   No validation is required here because it's done in the precondtion.
//---------------------------------------------------------------------------------------
void HCVI_PR_ABUS_CONNECT_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  Profiler profiler("HCVI_PR_ABUS_CONNECT_SETUP::Write");
  const UTL_ABUS_CONNECT_SETUP_STRUCT& val(static_cast<const UTL_ABUS_CONNECT_SETUP_STRUCT&>(value));
  double settlingTime(0);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  using namespace SEG0::CPIN;

  // setup the cal bus relays, which are per-board resources.
  auto perBoardWrite = [&](int slot, auto&& fnPerBoard) {
    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    if (!instr) {
      std::stringstream detail; detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
      COSMOS_THROW(Cosmos::RuntimeError, "Core::Instrument object not found", detail.str());
    }
    Core::RegisterBus &regBus = instr->getRegisterBusByIndex(0); // seg0
    reg.setRegisterBus(regBus);
    fnPerBoard();
  };

  auto connectCalBusToBackplane = [&](int slot, int mode, int& outCalbusMask) {
    int chSwState(0);
    switch (mode) {
      case SYS_VI_MODE_SE:
        chSwState = (CALBUS_HS | CALBUS_HS_WE) | (CALBUS_LS | CALBUS_LS_WE);
        break;
      default:
        outCalbusMask = 0;
        return;
    }
    perBoardWrite(slot, [&]{ reg.write(CALBUS, chSwState); });
    outCalbusMask = chSwState;
  };

  auto disconnectPrevConnect = [&, this]() {
    // board-base： Calbus relays
    if (connectCache.calbusMask) {
      int calbusRly = 0;
      if (connectCache.calbusMask & CALBUS_HF) calbusRly |= CALBUS_HF_WE;
      if (connectCache.calbusMask & CALBUS_LF) calbusRly |= CALBUS_LF_WE;
      if (connectCache.calbusMask & CALBUS_HS) calbusRly |= CALBUS_HS_WE;
      if (connectCache.calbusMask & CALBUS_LS) calbusRly |= CALBUS_LS_WE;
      if (calbusRly)
        perBoardWrite(connectCache.slot, [&]{ reg.write(CALBUS, calbusRly); });
    }

    if (connectCache.rlyMask || connectCache.hslsMask)
      reg.setResource(connectCache.rsrc);

    // channel-base： HFC/LFC
    if (connectCache.rlyMask) {
      int rly = 0;
      if (connectCache.rlyMask & RLY_HFC) rly |= RLY_HFC_WE;
      if (connectCache.rlyMask & RLY_LFC) rly |= RLY_LFC_WE;
      reg.write(RLY, rly);
      settlingTime = std::max(settlingTime, 3000.0);
    }

    // channel-base： HSC/LSC
    if (connectCache.hslsMask) {
      int hslsRly = 0;
      if (connectCache.hslsMask & DBG_IO_HSLS_HS_CAL) hslsRly |= DBG_IO_HSLS_HS_CAL_WE;
      if (connectCache.hslsMask & DBG_IO_HSLS_LS_CAL) hslsRly |= DBG_IO_HSLS_LS_CAL_WE;
      reg.write(DBG_IO_HSLS, hslsRly);
      settlingTime = std::max(settlingTime, 1000.0);
    }

    // reset the cache for new connection
    connectCache = connCacheEntry{};
  };

  switch (val.Task) {
  case UTL_ABUS_CONNECT_TASK:
  {
    const Core::ResourceItem& rsrcItem = pins.GetFilteredTesterBusResource().getFirstResourceItem();
    const int slot = rsrcItem.getSlotId();

    // only disconnect when the slot is the same as existing connection (replace)
    // and prevent disconnect other board's connection (for 2 boards connection)
    // consider to expand connectCache to store multiple connections if required
    if (slot == connectCache.slot) { 
      disconnectPrevConnect();
    }

    Core::Resource expandedRsrc;
    ChannelGangMgr::getReference().expandRsrc(expandedRsrc, rsrcItem);

    int calbusMask = 0;
    int rlyMask = 0;
    int hslsRly = 0;
    connectCalBusToBackplane(slot, val.Mode, calbusMask);

    switch (val.Mode) {
      case SYS_VI_MODE_SE:
        hslsRly = ((DBG_IO_HSLS_HS_CAL_WE | DBG_IO_HSLS_HS_CAL) |
                   (DBG_IO_HSLS_LS_CAL_WE | DBG_IO_HSLS_LS_CAL));
        for (Core::RsrcItemIter rItr(expandedRsrc); !rItr.atEnd(); ++rItr) {
          reg.setResource(rItr.getFirstResourceItem());
          reg.write(DBG_IO_HSLS, hslsRly);
        }
        break;

      default: // should not reach here, validated in HCVI_PR_ABUS_CONNECT_QUERY::Read()
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid mode for ABUS connect setup.",
                        *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    // save the connection cache for future disconnect(replace)
    connectCache.slot = slot;
    connectCache.calbusMask = calbusMask;
    connectCache.rlyMask = rlyMask;
    connectCache.hslsMask = hslsRly;
    connectCache.rsrc = expandedRsrc;

    updateConnectSettlingDelay(CONNECT_ON, settlingTime);
    break;
  }

  case UTL_ABUS_DISCONNECT_TASK:
  {
    for (Core::SlotRsrcIter slotItr(pins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
      const int slot = (*slotItr).getSlotId();
      // disconnect board-base relays
      const int calbusRly  = (CALBUS_HF_WE | CALBUS_LF_WE | CALBUS_HS_WE | CALBUS_LS_WE);
      perBoardWrite(slot, [&]{ reg.write(CALBUS, calbusRly); });
    }

    for (utl_IPinMLIter pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
      // disconnect channel-base relays
      const Core::ResourceItem &rsrcItem = pinItr->GetTesterBusResourceItem();
      reg.setResource(rsrcItem);
      reg.write(RLY, (RLY_LFC_WE | RLY_HFC_WE));
      reg.write(DBG_IO_HSLS, (DBG_IO_HSLS_HS_CAL_WE | DBG_IO_HSLS_LS_CAL_WE | DBG_IO_HSLS_GND_COMM_WE));
    }

    updateConnectSettlingDelay(CONNECT_OFF, settlingTime);

    // reset the cache after disconnect
    connectCache = connCacheEntry{};
    break;
  }

  default: // Should not reach here, but in case new tasks are added in generic layer it would be caught here.
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task for ABUS connect setup.",
                   *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  } // switch

  if (settlingTime != 0)
    delayMgr->QueueSystemDelay(settlingTime * 1e-6); //us -> s
}
