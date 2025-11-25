/*************************************************************************\    
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RFeGenSGMA_12G_Atn.h" // 1st include to assure can build standalone
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/RackInfrastruc/InstrumentFactory.h"

#include "support_lib/rf_config/RFConfigManager.h"
#include "support_lib/rf_config/RSGenDetector.h"

using namespace LTXC;
using ExtRack::RFeGenSGMA_12G_Atn;

//----------------------------------------------------------------------------------
namespace {
	ExtRack::InstrumentFactory<RFeGenSGMA_12G_Atn> SGMA12GAtnInstrFac("LTXC_RFE_GEN_SGMA_12G_ATN");
	//const Core::InstrumentId dfltId("LTXC","RFE_GEN_SGMA_12G_ATN","A.1");
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSGMA_12G_Atn::RFeGenSGMA_12G_Atn(const Core::InstrumentId &id, ExtItf::BusInfo const &busInfo, const ExtItf::ExternalInstrument &):
	Instrument(id), _rfBus(_instrInfo, busInfo), _gen(_instrInfo)
{
	registerCore(_rfBus, _rfBus.idEeprom(), _rfBus.instrHistory(), _rfBus.calDataStore());
    registerModule(_gen);
}

RFeGenSGMA_12G_Atn::~RFeGenSGMA_12G_Atn()
{
}

//----------------------------------------------------------------------------------
bool RFeGenSGMA_12G_Atn::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false; 				// No Error.
}

const std::string &RFeGenSGMA_12G_Atn::getInstallDir() const 
{
	return SGMA12GAtnInstrFac.findInstallDir();
}

const std::string &RFeGenSGMA_12G_Atn::getFactoryName() const 
{
	return SGMA12GAtnInstrFac.name();
}

//---------------------------------------------------------------------------------
// No Resources for now.  Our assigned getSlotId() is our only resource.
int RFeGenSGMA_12G_Atn::getResourceSpaceSize() const
{
	return 0;
}

void RFeGenSGMA_12G_Atn::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
{
}

//---------------------------------------------------------------------------------
void RFeGenSGMA_12G_Atn::hwProbe(Core::HWContext& hwc)
{ // Nothing to probe.  GenId::configFinalize validates the generator ID.
}

// Create the special Resource Groups for the instrument.
void RFeGenSGMA_12G_Atn::createSpecialGroups()
{
	int devId(Core::TesterBusIf().getUserSystemTranslator("RACK").system2userSlot(getSlotId()));

    //don't allow RD6 to use 12G gens
    Core::Resource reddragon6("RED_DRAGON_6G");   
    if ( reddragon6.any() && devId != 5) //if RD6, only allowed gen to be 12G is 5 (LO)
    {
        COSMOS_THROW(Cosmos::RuntimeError, 
            "*** FATAL ERROR ****: RD6 does not support 12GHz source generators. System will not work.", "");
        return;
    }

    Core::ResourceManager &rMngr(Core::ResourceManager::Reference());
	Cosmos::BitMask fullMsk;
    fullMsk += getSlotId(); // Our slot is our resource.
    rMngr.growResourceGroup("RF_CONTROLABLE", fullMsk);
    rMngr.growResourceGroup("RF_CONTROL_GEN", fullMsk);


    rMngr.createResourceGroup("RFGEN"+std::to_string(devId), fullMsk);

    // Create our rfConfigHelper.  It self registers upon instantiation.
    new RFSystem::RfGenConfigHelper(getInstrInfo(), devId);
}

void RFeGenSGMA_12G_Atn::initialize(Core::HWContext&)
{
}

void RFeGenSGMA_12G_Atn::fullReset(Core::HWContext&)
{
}

void RFeGenSGMA_12G_Atn::fastReset(Core::HWContext&)
{
}

//----------------------------------------------------------------------------------
void RFeGenSGMA_12G_Atn::instantiateDrivers()
{
}

void RFeGenSGMA_12G_Atn::identifyUnisonIDrivers()
{
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSGMA_12G_Atn::GenId::GenId(const Core::InstrumentInfo &iInfo):
    InstrumentModule(iInfo, "GEN")
{
}

void RFeGenSGMA_12G_Atn::GenId::configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode cmode)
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
