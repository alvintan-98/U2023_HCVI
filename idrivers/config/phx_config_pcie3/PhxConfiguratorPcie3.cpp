/*************************************************************************\
* (c) Copyright 2020-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "cosmlib/autolog/AutoLog.h"
#include "PhxConfiguratorPcie3.h"

using namespace LTXC;
using namespace Phoenix;

using Phoenix::PhxConfiguratorPcie3;

namespace {
        BaseConfigurator::PhoenixTranslator _phxTranslator(20);
        Cosmos::PooledString phxName("PHX"); // Must be before the singleton constructor
        Cosmos::PooledString phx3Name("PHX3"); // Must be before the singleton constructor
	PhxConfiguratorPcie3 _singletonSelf;
}

//-----------------------------------------------------------------------------
PhxConfiguratorPcie3::PhxConfiguratorPcie3() :
    BaseConfigurator(phxName, phx3Name, "Diamondx")
{
	if (this != &_singletonSelf)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phoenix::PhxConfigurator multiple copies not allowed", "");
}

PhxConfiguratorPcie3::~PhxConfiguratorPcie3()
{
}

PciFabric *PhxConfiguratorPcie3::newFabric()
{
  return new PciFabricDmdxPcie3;
};

const Core::TesterBus::UserSystemTranslator &PhxConfiguratorPcie3::getUserSystemTranslator() const
{
	return _phxTranslator;
}

//----------------------------------------------------------------------------------- 
bool PhxConfiguratorPcie3::hasSimFabric(const CpiDevTree::SimIDTable &simTbl, const Cosmos::BitMask &imaMap)
{
    for(auto iItr(imaMap.begin()); !iItr.atEnd(); ++iItr) {
        auto thInstr(simTbl.find(PciFabricDmdxPcie3::getThctlInstrSlot()+(*iItr*MaxLogicalSlotsPerCage)));
        if (thInstr == simTbl.end()) continue;
        if (thInstr->second->partName() == ("PHX_"+PciFabricDmdxPcie3::getThctlInstrName()))
            return true;
    }
    return false;
}

bool PhxConfiguratorPcie3::hasFabricDevice(const ClaimablePciDevice::PciMap &devMap)
{
    for(auto const &mapItm : devMap)
	    if ((mapItm.second->getType() == ClaimablePciDevice::Ima2Switch) && (mapItm.second->getNumBars() > 0))
            return true; // Found fabric switch.
    return false; // No switch device.
}

void PhxConfiguratorPcie3::stuffSimSystemInfo(const CpiDevTree::SimIDTable &simTbl, const Cosmos::BitMask &imaMap)
{
    PciFabricDmdxPcie3::stuffSimSystemInfo(simTbl, imaMap);
}

//-----------------------------------------------------------------------------
