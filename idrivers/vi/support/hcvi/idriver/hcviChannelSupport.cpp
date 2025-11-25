/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "hcviChannelSupport.h"
#include "dev/PinSupport.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "config/phx_hcvi/HCVIGlobals.h"

using namespace LTXC;
using namespace PHX_HCVI;

namespace LTXC {
  namespace PHX_HCVI {

    ChannelGangMgr& ChannelGangMgr::getReference() {
      static ChannelGangMgr instance;
      return instance;
    }
    
    const std::vector<int>& ChannelGangMgr::getGangOffsetList(int gangFactor)
    {
      static const std::vector<int> vecGang1{0};
      static const std::vector<int> vecGang2{0, 1};
      static const std::vector<int> vecGangInvalid{};
      switch (gangFactor) {
      case 1: return vecGang1;
      case 2: return vecGang2;
      default: return vecGangInvalid;
      }
      return vecGangInvalid;
    }
    
    int ChannelGangMgr::getGangMultiplier(Core::ResourceItem const &rItem) const
    {
      if (rsrcGangAll.empty()) return 1;
      
      const auto rsrcGangItr(rsrcGangMap.find(rItem.getRsrcNum()));
      if (rsrcGangItr == rsrcGangMap.end())
        return 1;
    
      Core::Resource const &rsrc(rsrcGangItr->second);
      int num(rsrc.getNumResourceItems());
      return std::max(num, 1);
    }
    
    bool ChannelGangMgr::isAllMasterPins(utl_IPinML const &pins) const
    {
      if (rsrcGangAll.empty()) return true;

      Cosmos::BitMask usedChannels;
      for (utl_IPinMLIter piter(pins.RBegin()); !piter.End(); --piter) {
        const int instance(piter->GetInstance());
        const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_HCVI);
    
        if (usedChannels[channelIndex]) continue;
        usedChannels += channelIndex;
    
        Core::ResourceItem const &rsrcItem(piter->GetTesterBusResourceItem());
        
        if (!isMaster(rsrcItem)) return false;
      }
      return true;
    }
    
    bool ChannelGangMgr::isGanged(Core::ResourceItem const &rItem) const
    {
      if (rsrcGangAll.empty()) return false;

      return rsrcGangAll.hasIntersect(rItem);
    }
    
    bool ChannelGangMgr::isMaster(Core::ResourceItem const &rItem) const
    {
      if (rsrcGangAll.empty()) return true;

      return isGanged(rItem) ? rsrcGangMasterAll.hasIntersect(rItem) : true;
    }
    
    bool ChannelGangMgr::isNotGangedAtAll() const
    {
      return rsrcGangAll.empty();
    }
    
    void ChannelGangMgr::expandRsrc(Core::Resource &expandedRsrc, Core::ResourceItem const &rItem) const
    {
      if (isNotGangedAtAll()) {
        expandedRsrc += rItem;
        return;
      }

      if (isGanged(rItem)) {
        const auto rsrcGangItr(rsrcGangMap.find(rItem.getRsrcNum()));
        if (rsrcGangItr != rsrcGangMap.end()) {
          expandedRsrc += rsrcGangItr->second;
        }
      }
      else {
        expandedRsrc += rItem;
      }
    }
    
    void ChannelGangMgr::expandRsrc(Core::Resource &expandedRsrc, Core::Resource const &rsrc) const
    {
      for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
        Core::ResourceItem const &rItem(rItr.getFirstResourceItem());
        expandRsrc(expandedRsrc, rItem);
      }
    }
    
    bool ChannelGangMgr::isLegalMasterChannel(const int channel, const int multiplier) {
      if (multiplier == 3 || multiplier == 4) {
        return channel == 1;
      }
    
      if (multiplier == 2) {
        return channel == 1 || channel == 3;
      }
    
      if (multiplier == 1) {
        return true;
      }
      return false;
    }
    
    bool ChannelGangMgr::isResourceUsed(Core::Resource const &rsrcs) const {
      return rsrcGangAll.hasIntersect(rsrcs);
    }
    
    const Core::ResourceItem& ChannelGangMgr::getMasterResource(Core::Resource &rsrcs) const {
      Core::Resource tmpRsrc(rsrcs);
      tmpRsrc &= rsrcGangMasterAll;
      return tmpRsrc.getFirstResourceItem();
    }
    
    void ChannelGangMgr::clear() {
      Core::ResourceManager *rsrcMgr = &Core::ResourceManager::Reference();
      rsrcGangAll = rsrcMgr->getNullResource();
      rsrcGangMasterAll = rsrcMgr->getNullResource();
      rsrcGangMap.clear();
    }
    
    void ChannelGangMgr::insertGangedResource(Core::ResourceItem const &masterRsrc, const int gangFactor) {
      if (gangFactor <= 1 ||
          rsrcGangMap.find(masterRsrc.getRsrcNum()) != rsrcGangMap.end()) // should always be false, because masterRsrc should be validated that has no ganged before calling this method
        return;

      for (int portIdx = 0; portIdx <= +PORT_MAX; ++portIdx) {
        const PORT port = static_cast<PORT>(portIdx);
        const Core::ResourceItem &master = getPortRsrcItem(masterRsrc, port);
        Core::Resource slaves;
        for (int gangIdx = 1; gangIdx < gangFactor; ++gangIdx) {
          slaves += getChannelOffsetRsrcItem(master, gangIdx);
        }
        Core::Resource rsrcAll = master;
        rsrcAll += slaves;
        rsrcGangAll += rsrcAll;
        rsrcGangMasterAll += master;
        rsrcGangMap.insert(RsrcGangMap::value_type(master.getRsrcNum(), rsrcAll));
      }
    }
    
    void ChannelGangMgr::removeGangedResource(Core::ResourceItem const &masterRsrc) {
      for (int portIdx = 0; portIdx <= +PORT_MAX; ++portIdx) {
        const PORT port = static_cast<PORT>(portIdx);
        const Core::ResourceItem &master = getPortRsrcItem(masterRsrc, port);        
        int const rsrcItemId(master.getRsrcNum()); 
        const auto rsrcGangItr(rsrcGangMap.find(rsrcItemId));
        if (rsrcGangItr != rsrcGangMap.end()) {
          rsrcGangAll -= rsrcGangItr->second;
        }
        rsrcGangMasterAll -= master;
        rsrcGangMap.erase(rsrcItemId);
      }
    }

    int getchannelId(int relativeId)
    {
      for (auto &chnPort : chnPortRelativeId) {
        auto it = std::find(chnPort.second.begin(), chnPort.second.end(), relativeId);
        if (it != chnPort.second.end()) {
          return chnPort.first;
        }
      }
      return -1;
    }

    PORT getPort(const Core::ResourceItem &rsrcItem)
    {
      const int relativeId(rsrcItem.getInstrRelativeId());
      auto rsrcIds = chnPortRelativeId.find(getchannelId(relativeId));
      auto it = std::find(rsrcIds->second.begin(), rsrcIds->second.end(), relativeId);
      return static_cast<PORT>(it - rsrcIds->second.begin());
    }

    std::string getPortStr(const Core::ResourceItem &rsrcItem)
    {
      switch (getPort(rsrcItem)) {
        case PORT_A:
          return "A";
        case PORT_B:
          return "B";
        case PORT_AB:
          return "AB";
        default:
          return "Unknown";
      }
    }

    bool isPortA(const Core::ResourceItem &rsrcItem)
    {
      return (getPort(rsrcItem) == PORT_A);
    }

    bool isPortB(const Core::ResourceItem &rsrcItem)
    {
      return (getPort(rsrcItem) == PORT_B);
    }

    // FIXME, use the second isPortAB when HexSense is supported
    bool isPortAB(const LTXC::Core::ResourceItem &rsrcItem)
    {
      // portAB TbRsc RelId are (4 and 5) mod 8
      return (rsrcItem.getInstrRelativeId() & 0x4);
    }
    // bool isPortAB(const Core::ResourceItem &rsrcItem) const
    // {
    //   return (getPort(rsrcItem) == PORT_AB);
    // }

    const Core::ResourceItem& getPortRsrcItem(const Core::ResourceItem &rsrcItem, const PORT targetPort)
    {
      Core::ResourceManager *rsrcMgr = &Core::ResourceManager::Reference();
      const int relativeId= rsrcItem.getInstrRelativeId();
      const int chnId = getchannelId(relativeId);
      const PORT port = getPort(rsrcItem);
      auto iter = chnPortRelativeId.find(chnId);
      const int rsrcOffset = iter->second[+targetPort] - iter->second[+port];

      return rsrcMgr->getResourceItem(rsrcItem.getRsrcNum() + rsrcOffset);
    }
    
    const Core::ResourceItem& getPortARsrcItem(const Core::ResourceItem &rsrcItem)
    {
      return getPortRsrcItem(rsrcItem, PORT_A);
    }
    
    const Core::ResourceItem& getPortBRsrcItem(const Core::ResourceItem &rsrcItem)
    {
      return getPortRsrcItem(rsrcItem, PORT_B);
    }
    
    const Core::ResourceItem& getPortABRsrcItem(const Core::ResourceItem &rsrcItem)
    {
      return getPortRsrcItem(rsrcItem, PORT_AB);
    }

    const Core::ResourceItem& getChannelOffsetRsrcItem(const Core::ResourceItem &rsrcItem, const int offset, const PORT tarPort)
    {
      Core::ResourceManager *rsrcMgr = &Core::ResourceManager::Reference();
      const int relativeId(rsrcItem.getInstrRelativeId());
      const int chnId = getchannelId(relativeId);
      if (chnId + offset < 1 || chnId + offset > NUM_CHANNELS_PER_BOARD_HCVI)
        return rsrcItem; // invalid offset value

      PORT port = getPort(rsrcItem);
      PORT targetPort = tarPort == PORT_INVALID ? port : tarPort;
      auto iter = chnPortRelativeId.find(chnId);
      auto iter_tar = chnPortRelativeId.find(chnId + offset);
      int rsrcOffset = iter_tar->second[+targetPort] - iter->second[+port];
      return rsrcMgr->getResourceItem(rsrcItem.getRsrcNum() + rsrcOffset);
    }
  } // namespace PHX_HCVI
} // namespace LTXC