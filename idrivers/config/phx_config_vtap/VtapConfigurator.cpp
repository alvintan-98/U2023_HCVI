/*************************************************************************\
* (c) Copyright 2009-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "cosmlib/autolog/AutoLog.h"
#include "VtapConfigurator.h"

using namespace LTXC;
using namespace Phoenix;

using Phoenix::VtapConfigurator;

namespace {
    BaseConfigurator::PhoenixTranslator _phxTranslator(5);
    Cosmos::PooledString phxName("PHX"); // Must be before the singleton constructor
    Cosmos::PooledString vtapName("VTAP"); // Must be before the singleton constructor
	VtapConfigurator _singletonSelf;
}

//-----------------------------------------------------------------------------
// Configurator type is PHX, but needs unique name for Factory Silo
// Uses same plugins as regular DMDx (PHX), byt actual system type is "VTAP"
VtapConfigurator::VtapConfigurator() :
    BaseConfigurator(phxName, vtapName, "VTAP")
{
	if (this != &_singletonSelf)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phoenix::PhxConfigurator multiple copies not allowed", "");
}

VtapConfigurator::~VtapConfigurator()
{
}

PciFabric *VtapConfigurator::newFabric()
{
  return new PciFabricVTAP;
};

const Core::TesterBus::UserSystemTranslator &VtapConfigurator::getUserSystemTranslator() const
{
	return _phxTranslator;
}

//----------------------------------------------------------------------------------- 
bool VtapConfigurator::hasSimFabric(const CpiDevTree::SimIDTable &simTbl, const Cosmos::BitMask &imaMap)
{
    for(auto iItr(imaMap.begin()); !iItr.atEnd(); ++iItr) {
        auto thInstr(simTbl.find(PciFabricVTAP::getThctlInstrSlot()+(*iItr*MaxLogicalSlotsPerCage)));
        if (thInstr == simTbl.end()) continue;
        if (thInstr->second->partName() == ("PHX_"+PciFabricVTAP::getThctlInstrName()))
            return true;
    }
    return false;
}

bool VtapConfigurator::hasFabricDevice(const ClaimablePciDevice::PciMap &devMap)
{
    for(auto const &mapItm : devMap)
	    if ((mapItm.second->getType() == ClaimablePciDevice::VtapSwitch) && (mapItm.second->getNumBars() > 0))
            return true; // Found fabric switch.
    return false; // No switch device.
}

void VtapConfigurator::stuffSimSystemInfo(const CpiDevTree::SimIDTable &simTbl, const Cosmos::BitMask &imaMap)
{
    PciFabricVTAP::stuffSimSystemInfo(simTbl, imaMap);
}

//----------------------------------------------------------------------------------- 
