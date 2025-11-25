/*************************************************************************\    
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RFeGenSMA.h" // 1st include to assure can build standalone
#include "config/infrastructures/RackInfrastruc/InstrumentFactory.h"

#include "support_lib/rf_config/RFConfigManager.h"
#include "support_lib/rf_config/RSGenDetector.h"

using namespace LTXC;
using ExtRack::RFeGenSMA;

namespace {
	ExtRack::InstrumentFactory<RFeGenSMA> SMAInstrFac("LTXC_RFE_GEN_SMA");
	//Core::InstrumentId const dfltId("LTXC","RFE_GEN_SMA","A.1");
}

RFeGenSMA::RFeGenSMA(const Core::InstrumentId &id, ExtItf::BusInfo const &busInfo, const ExtItf::ExternalInstrument&):
	Instrument(id), _rfBus(_instrInfo, busInfo), _gen(_instrInfo)
{
	registerCore(_rfBus, _rfBus.idEeprom(), _rfBus.instrHistory(), _rfBus.calDataStore());
    registerModule(_gen);
}

RFeGenSMA::~RFeGenSMA()
{
}

bool RFeGenSMA::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false; // No Error.
}

const std::string &RFeGenSMA::getInstallDir() const 
{
	return SMAInstrFac.findInstallDir();
}

const std::string &RFeGenSMA::getFactoryName() const 
{
	return SMAInstrFac.name();
}

// No Resources for now.  Our assigned getSlotId() is our only resource.
int RFeGenSMA::getResourceSpaceSize() const
{
	return 0;
}

void RFeGenSMA::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
{
}

void RFeGenSMA::hwProbe(Core::HWContext & hwc)
{ // Nothing to probe.  GenId::configFinalize validates the generator ID.
}

// Create the special Resource Groups for the instrument.
void RFeGenSMA::createSpecialGroups()
{
    Core::ResourceManager &rMngr(Core::ResourceManager::Reference());
	Cosmos::BitMask fullMsk;
    fullMsk += getSlotId(); // Our slot is our resource.
    rMngr.growResourceGroup("RF_CONTROLABLE", fullMsk);
    rMngr.growResourceGroup("RF_CONTROL_LO",  fullMsk); // Can be a LO also.

    // Create our ConfigHelper.  It self registers upon instantiation.
    static Cosmos::PooledString psLO("LO");
    new RFSystem::HwConfigTable::InstrHelper(getInstrInfo(), psLO);
}

void RFeGenSMA::initialize(Core::HWContext &)
{
}

void RFeGenSMA::fullReset(Core::HWContext &)
{
}

void RFeGenSMA::fastReset(Core::HWContext &)
{
}

//----------------------------------------------------------------------------------
void RFeGenSMA::instantiateDrivers()
{
}

void RFeGenSMA::identifyUnisonIDrivers()
{
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSMA::GenId::GenId(const Core::InstrumentInfo &iInfo):
    InstrumentModule(iInfo, "LO")
{
}

void RFeGenSMA::GenId::configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode cmode)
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
