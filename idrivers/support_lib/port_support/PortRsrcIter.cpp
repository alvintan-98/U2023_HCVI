/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "support_lib/port_support/PortRsrcIter.h" // 1st include to assure can compile standalone.
#include "config/phx_mp1/MP1Globals.h"

using namespace LTXC;

Core::ResourceManager::RsrcGroupMap portRsrcGroups;
PortRsrcGroupManager * PortRsrcGroupManager::_instance = NULL;

PortRsrcIter::PortRsrcIter(Core::Resource const &rsrc) :
  Core::GroupMapRsrcIter(rsrc, portRsrcGroups)
{
}

int PortRsrcIter::getInstrRelativeId() const
{
  return getFirstResourceItem().getInstrRelativeId() / MAX_CHANNELS_PER_PORT_MP1;
}

PortRsrcGroupManager::PortRsrcGroupManager()
{
}

PortRsrcGroupManager::~PortRsrcGroupManager()
{
  portRsrcGroups.clear();
}

PortRsrcGroupManager * PortRsrcGroupManager::instance()
{
  if (_instance == NULL)
    _instance = new PortRsrcGroupManager();
  return _instance;
}

void PortRsrcGroupManager::addPortRsrcGroup(int pdx, Core::ResourceId const &portRsrcGroup)
{
  portRsrcGroups.insert(Core::ResourceManager::RsrcGroupMap::value_type(pdx, static_cast<Core::ResourceGroup const *>(&portRsrcGroup)));
}
