/*************************************************************************\    
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RFeGenSGMA_6G.h" // 1st include to assure can build standalone
#include "cosmlib/exception/Exceptions.h"
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/RackInfrastruc/InstrumentFactory.h"

#include "support_lib/rf_config/RFConfigManager.h"
#include "support_lib/rf_config/RSGenDetector.h"

using namespace LTXC;
using ExtRack::RFeGenSGMA_6G;

//----------------------------------------------------------------------------------
namespace {
	ExtRack::InstrumentFactory<RFeGenSGMA_6G> SGMA6GInstrFac("LTXC_RFE_GEN_SGMA_6G");
	//const Core::InstrumentId dfltId("LTXC","RFE_GEN_SGMA_6G","A.1");
	
	//1V IQ Flag implemented for 6GHz RedDragon systems only.  See createSpecialGroups for switch based on RF subsystem
	const Cosmos::PooledString psGEN1V("RF_GEN_IQ_1V");
	const Cosmos::PooledString psGEN1VTrue("1");

    /// This is a specialized config helper allowing us to add the IQ 1V limit attribute to the RF-AWG connection
	class RFeGenSGMA_6G_ConfigHelper : public RFSystem::RfGenConfigHelper 
	{
		~RFeGenSGMA_6G_ConfigHelper() {} // Helpers are never deleted.
	public:
		RFeGenSGMA_6G_ConfigHelper(const Core::InstrumentInfo &iInfo, int devId): RfGenConfigHelper(iInfo, devId) {}

        /// Specialize this method to add attributes (e.g. the 1V I/Q level limit)
        /// 6G generators used on RedDragon will enable the awg cal modifications to suppress transients
        /// but will not utilize the 9dB output attenuator of the SWG because this creates DC offset issues on the coax outputs
        const Core::ResourceItem &translateConnectionRsrcItem (const Core::ResourceItem& rItm, 
                                                               const std::string&, RFSystem::AttributeMap& atMap)
        { 
            atMap[psGEN1V].insert(psGEN1VTrue);
            return rItm; 
        }


		RFeGenSGMA_6G_ConfigHelper(const RFeGenSGMA_6G_ConfigHelper&) = delete;
		RFeGenSGMA_6G_ConfigHelper &operator=(const RFeGenSGMA_6G_ConfigHelper&) = delete;
	};
	
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSGMA_6G::RFeGenSGMA_6G(const Core::InstrumentId &id, ExtItf::BusInfo const &busInfo, const ExtItf::ExternalInstrument&):
	Instrument(id), _rfBus(_instrInfo, busInfo), _gen(_instrInfo)
{
	registerCore(_rfBus, _rfBus.idEeprom(), _rfBus.instrHistory(), _rfBus.calDataStore());
    registerModule(_gen);
}

RFeGenSGMA_6G::~RFeGenSGMA_6G()
{
}

//----------------------------------------------------------------------------------
bool RFeGenSGMA_6G::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false; 				// No Error.
}

const std::string &RFeGenSGMA_6G::getInstallDir() const 
{
	return SGMA6GInstrFac.findInstallDir();
}

const std::string &RFeGenSGMA_6G::getFactoryName() const 
{
	return SGMA6GInstrFac.name();
}

//---------------------------------------------------------------------------------
// No Resources for now.  Our assigned getSlotId() is our only resource.
int RFeGenSGMA_6G::getResourceSpaceSize() const
{
	return 0;
}

void RFeGenSGMA_6G::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
{
}

//---------------------------------------------------------------------------------
void RFeGenSGMA_6G::hwProbe(Core::HWContext& hwc)
{ // Nothing to probe.  GenId::configFinalize validates the generator ID.
}

// Create the special Resource Groups for the instrument.
void RFeGenSGMA_6G::createSpecialGroups()
{
    Core::ResourceManager &rMngr(Core::ResourceManager::Reference());
	Cosmos::BitMask slotMsk;
    slotMsk += getSlotId(); // Our slot is our resource.
    rMngr.growResourceGroup("RF_CONTROLABLE", slotMsk);
    rMngr.growResourceGroup("RF_CONTROL_GEN", slotMsk);

	int devId(Core::TesterBusIf().getUserSystemTranslator("RACK").system2userSlot(getSlotId()));
    rMngr.createResourceGroup("RFGEN"+std::to_string(devId), slotMsk);

	// Add I&Q inputs for ConfigMap parsing connections by the Pxi_X40872 MUX board.
    rMngr.createResourceGroup("RFGEN"+std::to_string(devId)+"_I", slotMsk);
    rMngr.createResourceGroup("RFGEN"+std::to_string(devId)+"_Q", slotMsk); 

    Core::Resource reddragon("RED_DRAGON");
    Core::Resource reddragon6("RED_DRAGON_6G");
    
    if ( reddragon.any() || reddragon6.any())
    {
        // For RedDragon we want to prevent the IQ tripping via 1V protection flag that the AWG will see
        // Create our rfConfigHelper.  It self registers upon instantiation.
        new RFeGenSGMA_6G_ConfigHelper(getInstrInfo(), devId);
    }
    else
    {
        // Create our rfConfigHelper.  It self registers upon instantiation.
        new RFSystem::RfGenConfigHelper(getInstrInfo(), devId);
    }
}

void RFeGenSGMA_6G::initialize(Core::HWContext&)
{
}

void RFeGenSGMA_6G::fullReset(Core::HWContext&)
{
}

void RFeGenSGMA_6G::fastReset(Core::HWContext&)
{
}

//----------------------------------------------------------------------------------
void RFeGenSGMA_6G::instantiateDrivers()
{
}

void RFeGenSGMA_6G::identifyUnisonIDrivers()
{
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSGMA_6G::GenId::GenId(const Core::InstrumentInfo &iInfo):
    InstrumentModule(iInfo, "GEN")
{
}

void RFeGenSGMA_6G::GenId::configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode cmode)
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
