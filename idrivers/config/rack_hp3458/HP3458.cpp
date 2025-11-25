/*************************************************************************\    
* (c) Copyright 2011-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "HP3458.h" // 1st include to assure can build standalone
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/RackInfrastruc/InstrumentFactory.h"
#include "config/rack_hp34401/DMMGlobals.h"

using namespace LTXC;
using ExtRack::HP3458A;

namespace {
  ExtRack::InstrumentFactory<HP3458A> HP3458AInstrFac("LTXC_HP3458A");
}

HP3458A::HP3458A(const Core::InstrumentId &id, ExtItf::BusInfo const &busInfo, const ExtItf::ExternalInstrument &extInstr) :
  Instrument(id), bus(_instrInfo, busInfo, extInstr)
{
  registerCore(bus, bus.idEeprom(), bus.instrHistory(), bus.calDataStore());
}

HP3458A::~HP3458A()
{
}

bool HP3458A::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
  return false; // No Error.
}

const std::string &HP3458A::getInstallDir() const 
{
  return HP3458AInstrFac.findInstallDir();
}

const std::string &HP3458A::getFactoryName() const 
{
  return HP3458AInstrFac.name();
}

// Our assigned getSlotId() is our only resource.
int HP3458A::getResourceSpaceSize() const
{
  return 1;
}

void HP3458A::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
{
}

void HP3458A::hwProbe(Core::HWContext &hwc)
{
  Cosmos::BitMask rsrcMsk; // Establish our resource / bus assignment.
  rsrcMsk += getBaseRsrc();
  bus.initBus(rsrcMsk); // Update rsrc masks.
  registerRsrcList(rsrcMsk); // Report total to our parent.
  _state = Instanciated;
}

void HP3458A::initialize(Core::HWContext &)
{
}

void HP3458A::fullReset(Core::HWContext &)
{
}

void HP3458A::fastReset(Core::HWContext &)
{
}

//----------------------------------------------------------------------------------
void HP3458A::instantiateDrivers()
{
}

void HP3458A::identifyUnisonIDrivers()
{
}

//----------------------------------------------------------------------------------
// Create the special Resoruce Groups for the instrument.
void HP3458A::createSpecialGroups()
{
  int const busId(bus.getBusInfo().getBusId());
  int const slot(bus.getSlotId());
  int const chnIdx(1);

  // Create uniquely numbered pre-defined names for resources's.
  //  ** Do the individual Names first so the Resources pick up these names.
  //     Then do the groups.
  Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
  Cosmos::BitMask tMsk;
  tMsk += getBaseRsrc();
  rMgr.createResourceGroup(Phoenix::PHXResourceHelper::getSlotChannelSyntax(chnIdx, slot, UTL_DMM_PIN_NAME_PREFIX), tMsk);

  // Create un-numbered pre-defined names for resources.
  rMgr.growResourceGroup(UTL_DMM_HWTYPE_DMM3458A, tMsk);

  if ((slot == 208 || slot == 210 || slot == 212) && Core::Resource(SYSTEM_METER_NAME).empty()) {
    // Create the SYSTEM_METER resource group only for the system meter, only if
    // another meter instance has not already declared itself as the system meter.
    rMgr.growResourceGroup(SYSTEM_METER_NAME, tMsk);
  }
  if ((slot == 214) && Core::Resource("DCTM_METER").empty()) {
    // Create the DCTM_METER resource group only for the 3458A on slot 214, only if
    // another meter instance has not already declared itself as the dctm meter.
    rMgr.growResourceGroup("DCTM_METER", tMsk);
  }
}
