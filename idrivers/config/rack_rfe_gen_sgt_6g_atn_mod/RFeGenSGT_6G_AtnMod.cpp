/*************************************************************************\    
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RFeGenSGT_6G_AtnMod.h" // 1st include to assure can build standalone
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/RackInfrastruc/InstrumentFactory.h"

#include "support_lib/rf_config/RFConfigManager.h"
#include "support_lib/rf_config/RSGenDetector.h"

using namespace LTXC;
using ExtRack::RFeGenSGT_6G_AtnMod;

//----------------------------------------------------------------------------------
namespace {
	ExtRack::InstrumentFactory<RFeGenSGT_6G_AtnMod> SGT6GAtnModInstrFac("LTXC_RFE_GEN_SGT_6G_ATN_MOD");
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSGT_6G_AtnMod::RFeGenSGT_6G_AtnMod(const Core::InstrumentId &id, ExtItf::BusInfo const &busInfo, const ExtItf::ExternalInstrument&):
	Instrument(id), _rfBus(_instrInfo, busInfo), _gen(_instrInfo)
{
	registerCore(_rfBus, _rfBus.idEeprom(), _rfBus.instrHistory(), _rfBus.calDataStore());
    registerModule(_gen);
}

RFeGenSGT_6G_AtnMod::~RFeGenSGT_6G_AtnMod()
{
}

//----------------------------------------------------------------------------------
bool RFeGenSGT_6G_AtnMod::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false; 				// No Error.
}

const std::string &RFeGenSGT_6G_AtnMod::getInstallDir() const 
{
	return SGT6GAtnModInstrFac.findInstallDir();
}

const std::string &RFeGenSGT_6G_AtnMod::getFactoryName() const 
{
	return SGT6GAtnModInstrFac.name();
}

//---------------------------------------------------------------------------------
// No Resources for now.  Our assigned getSlotId() is our only resource.
int RFeGenSGT_6G_AtnMod::getResourceSpaceSize() const
{
	return 0;
}

void RFeGenSGT_6G_AtnMod::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
{
}

//---------------------------------------------------------------------------------
void RFeGenSGT_6G_AtnMod::hwProbe(Core::HWContext& hwc)
{ // Nothing to probe.  GenId::configFinalize validates the generator ID.
}

// Create the special Resource Groups for the instrument.
void RFeGenSGT_6G_AtnMod::createSpecialGroups()
{
    Core::ResourceManager &rMngr(Core::ResourceManager::Reference());
	Cosmos::BitMask fullMsk;
    fullMsk += getSlotId(); // Our slot is our resource.
    rMngr.growResourceGroup("RF_CONTROLABLE", fullMsk);
    rMngr.growResourceGroup("RF_CONTROL_GEN", fullMsk);

	int devId(Core::TesterBusIf().getUserSystemTranslator("RACK").system2userSlot(getSlotId()));
    rMngr.createResourceGroup("RFGEN"+std::to_string(devId), fullMsk);

    // Create our rfConfigHelper.  It self registers upon instantiation.
    new RFSystem::RfGenConfigHelper(getInstrInfo(), devId);
}

void RFeGenSGT_6G_AtnMod::initialize(Core::HWContext&)
{
}

void RFeGenSGT_6G_AtnMod::fullReset(Core::HWContext&)
{
}

void RFeGenSGT_6G_AtnMod::fastReset(Core::HWContext&)
{
}

//----------------------------------------------------------------------------------
void RFeGenSGT_6G_AtnMod::instantiateDrivers()
{
}

void RFeGenSGT_6G_AtnMod::identifyUnisonIDrivers()
{
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSGT_6G_AtnMod::GenId::GenId(const Core::InstrumentInfo &iInfo):
    InstrumentModule(iInfo, "GEN")
{
}

void RFeGenSGT_6G_AtnMod::GenId::configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode cmode)
{								
    if (_state != Configured) return; // Do not redo other than first time.

    int handle(RFSystem::RSGenDetector::getHandle(std::stoi(getInstrInfo().getId().serialNum())));
    if (handle < 0)
        _state = ConfigError;
    else {
        _state = IsAlive;
        if (handle > 0) 
            RFSystem::RSGenDetector::getConfigInfo(handle, _id, true);
    }
}

//----------------------------------------------------------------------------------
