#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include <vector>
#include <string>
#include <unordered_map>
#include "dev/UnisonDriver.h"


// forward declaration
class utl_IPinML;

namespace LTXC {
  namespace Core {
    class Resource;
    class ResourceItem;
  }

  namespace PHX_HCVI {

    class ChannelGangMgr {
    public:
      static ChannelGangMgr& getReference();

      static const std::vector<int>& getGangOffsetList(int gangFactor);
      int getGangMultiplier(Core::ResourceItem const &rItem) const; // return 1 if non-ganged 
      bool isAllMasterPins(utl_IPinML const &pins) const;
      bool isGanged(Core::ResourceItem const &rItem) const;
      bool isMaster(Core::ResourceItem const &rItem) const;
      bool isNotGangedAtAll() const;
      void expandRsrc(Core::Resource &expandedRsrc, Core::Resource const &rsrc) const;
      void expandRsrc(Core::Resource &expandedRsrc, Core::ResourceItem const &rItem) const;

      static bool isLegalMasterChannel(const int channel, const int multiplier);
      bool isResourceUsed(Core::Resource const &rsrcs) const;
      const Core::ResourceItem& getMasterResource(Core::Resource &rsrcs) const;
      void clear();
      void insertGangedResource(Core::ResourceItem const &masterRsrc, const int gangFactor);
      void removeGangedResource(Core::ResourceItem const &masterRsrc);

    private:
      ~ChannelGangMgr() = default;
      ChannelGangMgr() = default;
      ChannelGangMgr(const ChannelGangMgr&) = delete;
      ChannelGangMgr& operator = (const ChannelGangMgr&) = delete;

      Core::Resource rsrcGangAll;       // contains all ports resources of master and slaves
      Core::Resource rsrcGangMasterAll; // only contains all ports resources of master
      typedef std::unordered_map<int, Core::Resource> RsrcGangMap; // <master resNum, all ganged resources>
      RsrcGangMap rsrcGangMap; // each port has a group of <master resNum, all ganged resources>
    };

    enum PORT {
      PORT_A = 0,
      PORT_B,
      PORT_AB,
      PORT_MAX = PORT_AB,
      PORT_INVALID = -1,
    };

    static const std::map<int, std::vector<int>> chnPortRelativeId = { // <channelId, <port relative ids>>
      {1, {0 , 1 ,  4}},
      {2, {2 , 3 ,  5}},
      {3, {8 , 9 , 12}},
      {4, {10, 11, 13}}
    };

    int getchannelId(int relativeId); // relativeId: instrument relative id, return 1-base channel id
    PORT getPort(const Core::ResourceItem &rsrcItem);
    std::string getPortStr(const Core::ResourceItem &rsrcItem);
    bool isPortA(const LTXC::Core::ResourceItem &rsrcItem);
    bool isPortB(const LTXC::Core::ResourceItem &rsrcItem);
    bool isPortAB(const LTXC::Core::ResourceItem &rsrcItem);
    const Core::ResourceItem& getPortRsrcItem(const Core::ResourceItem &rsrcItem, const PORT targetPort);
    const Core::ResourceItem& getPortARsrcItem(const Core::ResourceItem &rsrcItem);
    const Core::ResourceItem& getPortBRsrcItem(const Core::ResourceItem &rsrcItem);
    const Core::ResourceItem& getPortABRsrcItem(const Core::ResourceItem &rsrcItem);
    const Core::ResourceItem& getChannelOffsetRsrcItem(const Core::ResourceItem &rsrcItem, const int offset, const PORT targetPort = PORT_INVALID);
  }
}