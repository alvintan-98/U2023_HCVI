/*************************************************************************\    
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "HP34461A.h" // 1st include to assure can build standalone
#include "rack_hp34401/DMMGlobals.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/RackInfrastruc/InstrumentFactory.h"

using namespace LTXC;
using ExtRack::HP34461A;

namespace {
  ExtRack::InstrumentFactory<HP34461A> HP34461AInstrFac("LTXC_HP34461A");
}

HP34461A::HP34461A(const Core::InstrumentId &id, ExtItf::BusInfo const &busInfo, const ExtItf::ExternalInstrument &extInstr) :
  Instrument(id), bus(_instrInfo, busInfo, extInstr)
{
  registerCore(bus, bus.idEeprom(), bus.instrHistory(), bus.calDataStore());
}

HP34461A::~HP34461A()
{
}

bool HP34461A::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
  return false; // No Error.
}

const std::string &HP34461A::getInstallDir() const 
{
  return HP34461AInstrFac.findInstallDir();
}

const std::string &HP34461A::getFactoryName() const 
{
  return HP34461AInstrFac.name();
}

// Our assigned getSlotId() is our only resource.
int HP34461A::getResourceSpaceSize() const
{
  return 1;
}

void HP34461A::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
{
}

void HP34461A::hwProbe(Core::HWContext &hwc)
{
  Cosmos::BitMask rsrcMsk; // Establish our resource / bus assignment.
  rsrcMsk += getBaseRsrc();
  bus.initBus(rsrcMsk); // Update rsrc masks.
  registerRsrcList(rsrcMsk); // Report total to our parent.
  _state = Instanciated;
}

void HP34461A::initialize(Core::HWContext &)
{
}

void HP34461A::fullReset(Core::HWContext &)
{
}

void HP34461A::fastReset(Core::HWContext &)
{
}

//----------------------------------------------------------------------------------
void HP34461A::instantiateDrivers()
{
}

void HP34461A::identifyUnisonIDrivers()
{
}

//----------------------------------------------------------------------------------
// Create the special Resoruce Groups for the instrument.
void HP34461A::createSpecialGroups()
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
  rMgr.growResourceGroup(UTL_DMM_HWTYPE_DMM34461A, tMsk);

  if ((slot == 208 || slot == 210 || slot == 212) && Core::Resource(SYSTEM_METER_NAME).empty()) {
    // Create the SYSTEM_METER resource group only for the system meter, only if
    // another meter instance has not already declared itself as the system meter.
    rMgr.growResourceGroup(SYSTEM_METER_NAME, tMsk);
  }
}
