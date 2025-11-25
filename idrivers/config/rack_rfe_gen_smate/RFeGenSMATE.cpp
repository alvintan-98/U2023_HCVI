/*************************************************************************\    
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RFeGenSMATE.h" // 1st include to assure can build standalone
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/RackInfrastruc/InstrumentFactory.h"

#include "support_lib/rf_config/RFConfigManager.h"
#include "support_lib/rf_config/RSGenDetector.h"

using namespace LTXC;
using ExtRack::RFeGenSMATE;

//----------------------------------------------------------------------------------
namespace {
	ExtRack::InstrumentFactory<RFeGenSMATE> SGMA6GInstrFac("LTXC_RFE_GEN_SMATE");
	//const Core::InstrumentId dfltId("LTXC","RFE_GEN_SMATE","A.1");
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSMATE::RFeGenSMATE(const Core::InstrumentId &id, ExtItf::BusInfo const &busInfo, const ExtItf::ExternalInstrument&):
	Instrument(id), _rfBus(_instrInfo, busInfo), _gen(_instrInfo)
{
	registerCore(_rfBus, _rfBus.idEeprom(), _rfBus.instrHistory(), _rfBus.calDataStore());
    registerModule(_gen);
}

RFeGenSMATE::~RFeGenSMATE()
{
}

//----------------------------------------------------------------------------------
bool RFeGenSMATE::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false; 				// No Error.
}

const std::string &RFeGenSMATE::getInstallDir() const 
{
	return SGMA6GInstrFac.findInstallDir();
}

const std::string &RFeGenSMATE::getFactoryName() const 
{
	return SGMA6GInstrFac.name();
}

//---------------------------------------------------------------------------------
// No Resources for now.  Our assigned getSlotId() is our only resource.
int RFeGenSMATE::getResourceSpaceSize() const
{
	return 0;
}

void RFeGenSMATE::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
{
}

//---------------------------------------------------------------------------------
void RFeGenSMATE::hwProbe(Core::HWContext& hwc)
{ // Nothing to probe.  GenId::configFinalize validates the generator ID.
}

// Create the special Resource Groups for the instrument.
void RFeGenSMATE::createSpecialGroups()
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

void RFeGenSMATE::initialize(Core::HWContext&)
{
}

void RFeGenSMATE::fullReset(Core::HWContext&)
{
}

void RFeGenSMATE::fastReset(Core::HWContext&)
{
}

//----------------------------------------------------------------------------------
void RFeGenSMATE::instantiateDrivers()
{
}

void RFeGenSMATE::identifyUnisonIDrivers()
{
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSMATE::GenId::GenId(const Core::InstrumentInfo &iInfo):
    InstrumentModule(iInfo, "GEN")
{
}

void RFeGenSMATE::GenId::configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode cmode)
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
