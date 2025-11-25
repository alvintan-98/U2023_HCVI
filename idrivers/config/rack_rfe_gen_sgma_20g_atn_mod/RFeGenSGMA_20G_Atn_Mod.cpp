/*************************************************************************\    
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RFeGenSGMA_20G_Atn_Mod.h" // 1st include to assure can build standalone
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/RackInfrastruc/InstrumentFactory.h"

#include "support_lib/rf_config/RFConfigManager.h"
#include "support_lib/rf_config/RSGenDetector.h"

using namespace LTXC;
using ExtRack::RFeGenSGMA_20G_Atn_Mod;

//----------------------------------------------------------------------------------
namespace {
	ExtRack::InstrumentFactory<RFeGenSGMA_20G_Atn_Mod> SGMA20GAtnModInstrFac("LTXC_RFE_GEN_SGMA_20G_ATN_MOD");

	const Cosmos::PooledString psGEN1V("RF_GEN_IQ_1V");
	const Cosmos::PooledString psGENOUTATN("RF_GEN_IQ_OUT_ATN");
	const Cosmos::PooledString psGEN1VTrue("1");
	const Cosmos::PooledString psGENOUTATNTrue("1");


    /// This is a specialized config helper allowing us to add the IQ 1V limit attribute to the RF-AWG connection
	class RFeGenSGMA_20G_Atn_Mod_ConfigHelper : public RFSystem::RfGenConfigHelper 
	{
		~RFeGenSGMA_20G_Atn_Mod_ConfigHelper() {} // Helpers are never deleted.
	public:
		RFeGenSGMA_20G_Atn_Mod_ConfigHelper(const Core::InstrumentInfo &iInfo, int devId): RfGenConfigHelper(iInfo, devId) {}

        /// Specialize this method to add attributes (e.g. the 1V I/Q level limit)
        /// Also enable use of the SWG 9dB output attenator to further reduce transient levels on the baseband inputs to the generator
        /// The SGU upconverter has tighter limits on it's protection circuit compared to the 12G sgs, and therefore we need this 
        /// additional output attenuator on SWG to prevent tripping the baseband protection circuit. 
        const Core::ResourceItem &translateConnectionRsrcItem (const Core::ResourceItem& rItm, 
                                                               const std::string&, RFSystem::AttributeMap& atMap)
        { 
            atMap[psGEN1V].insert(psGEN1VTrue);
            atMap[psGENOUTATN].insert(psGENOUTATNTrue);
            return rItm; 
        }

		RFeGenSGMA_20G_Atn_Mod_ConfigHelper(const RFeGenSGMA_20G_Atn_Mod_ConfigHelper&) = delete;
		RFeGenSGMA_20G_Atn_Mod_ConfigHelper &operator=(const RFeGenSGMA_20G_Atn_Mod_ConfigHelper&) = delete;
	};
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSGMA_20G_Atn_Mod::RFeGenSGMA_20G_Atn_Mod(const Core::InstrumentId &id, ExtItf::BusInfo const &busInfo,
                                               const ExtItf::ExternalInstrument &):
	Instrument(id), 
    _rfBus(_instrInfo, busInfo), 
    _extension(_instrInfo, 0),
    _gen(_instrInfo, &_extension)
{
	registerCore(_rfBus, _rfBus.idEeprom(), _rfBus.instrHistory(), _rfBus.calDataStore());
    registerModule(_gen); // Register the generator first
    registerModule(_extension); // Then the extension.
}

RFeGenSGMA_20G_Atn_Mod::~RFeGenSGMA_20G_Atn_Mod()
{
}

//----------------------------------------------------------------------------------
bool RFeGenSGMA_20G_Atn_Mod::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false; 				// No Error.
}

const std::string &RFeGenSGMA_20G_Atn_Mod::getInstallDir() const 
{
	return SGMA20GAtnModInstrFac.findInstallDir();
}

const std::string &RFeGenSGMA_20G_Atn_Mod::getFactoryName() const 
{
	return SGMA20GAtnModInstrFac.name();
}

//---------------------------------------------------------------------------------
// No Resources for now.  Our assigned getSlotId() is our only resource.
int RFeGenSGMA_20G_Atn_Mod::getResourceSpaceSize() const
{
	return 0;
}

void RFeGenSGMA_20G_Atn_Mod::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
{
}

//---------------------------------------------------------------------------------
void RFeGenSGMA_20G_Atn_Mod::hwProbe(Core::HWContext& hwc)
{ // Nothing to probe.  GenId::configFinalize validates the generator/extension ID.
}

// Create the special Resource Groups for the instrument.
void RFeGenSGMA_20G_Atn_Mod::createSpecialGroups()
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

    // Create our rfConfigHelper.  It self registers upon instantiation.
    new RFeGenSGMA_20G_Atn_Mod_ConfigHelper(getInstrInfo(), devId);
}

void RFeGenSGMA_20G_Atn_Mod::initialize(Core::HWContext&)
{
}

void RFeGenSGMA_20G_Atn_Mod::fullReset(Core::HWContext&)
{
}

void RFeGenSGMA_20G_Atn_Mod::fastReset(Core::HWContext&)
{
}

void RFeGenSGMA_20G_Atn_Mod::instantiateDrivers()
{
}

void RFeGenSGMA_20G_Atn_Mod::identifyUnisonIDrivers()
{
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSGMA_20G_Atn_Mod::GenId::GenId(const Core::InstrumentInfo &iInfo, RFeGenSGMA_20G_Atn_Mod::GenId *ext):
    InstrumentModule(iInfo, (ext!=0)?"GEN":"EXT"), _extModule(ext)
{
}

void RFeGenSGMA_20G_Atn_Mod::GenId::configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode cmode)
{								
    if (!_extModule) return; // Gen module does R&S handle connection for both Gen and Ext modules.
    if (_state != Configured) return; // Do not redo other than first time.

    int handle(RFSystem::RSGenDetector::getHandle(std::stoi(getInstrInfo().getId().serialNum())));
    if (handle < 0) {
        _state = ConfigError;
        setState(*_extModule, ConfigError); // Both gen and ext have configError if handle is not valid.
    }
    else {
        _state = IsAlive;
        setState(*_extModule, IsAlive); 
        if (handle > 0) {
            RFSystem::RSGenDetector::getConfigInfo(handle, _id, false); // GetId, keep handle active.
            if (!RFSystem::RSGenDetector::getExtensionInfo(handle, _extModule->accessId(), true)) // Close handle after extension.
                setState(*_extModule, ConfigError); // Error getting extension module Id.
        }
    }
}

//----------------------------------------------------------------------------------
