/*************************************************************************\    
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RFeGenSGMA_12G_AtnMod.h" // 1st include to assure can build standalone
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/RackInfrastruc/InstrumentFactory.h"

#include "support_lib/rf_config/RFConfigManager.h"
#include "support_lib/rf_config/RSGenDetector.h"
#include "rohde-schwarz/SGS/InstrumentDriver/rssgs.h"

using namespace LTXC;
using ExtRack::RFeGenSGMA_12G_AtnMod;

//----------------------------------------------------------------------------------
namespace {
	ExtRack::InstrumentFactory<RFeGenSGMA_12G_AtnMod> SGMA12GAtnModInstrFac("LTXC_RFE_GEN_SGMA_12G_ATN_MOD");

	const Cosmos::PooledString psGEN1V("RF_GEN_IQ_1V");
	const Cosmos::PooledString psGEN1VTrue("1");

    /// This is a specialized config helper allowing us to add the IQ 1V limit attribute to the RF-AWG connection
	class RFeGenSGMA_12G_Atn_Mod_ConfigHelper : public RFSystem::RfGenConfigHelper 
	{
		~RFeGenSGMA_12G_Atn_Mod_ConfigHelper() {} // Helpers are never deleted.
	public:
		RFeGenSGMA_12G_Atn_Mod_ConfigHelper(const Core::InstrumentInfo &iInfo, int devId): RfGenConfigHelper(iInfo, devId) {}

        /// Specialize this method to add attributes (e.g. the 1V I/Q level limit)
        /// 12G generators used on RedDragon will enable the awg cal modifications to suppress transients
        /// but will not utilize the 9dB output attenuator of the SWG because this creates DC offset issues on the coax outputs
        const Core::ResourceItem &translateConnectionRsrcItem (const Core::ResourceItem& rItm, 
                                                               const std::string&, RFSystem::AttributeMap& atMap)
        { 
            atMap[psGEN1V].insert(psGEN1VTrue);
            return rItm; 
        }


		RFeGenSGMA_12G_Atn_Mod_ConfigHelper(const RFeGenSGMA_12G_Atn_Mod_ConfigHelper&) = delete;
		RFeGenSGMA_12G_Atn_Mod_ConfigHelper &operator=(const RFeGenSGMA_12G_Atn_Mod_ConfigHelper&) = delete;
	};
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSGMA_12G_AtnMod::RFeGenSGMA_12G_AtnMod(const Core::InstrumentId &id, ExtItf::BusInfo const &busInfo, const ExtItf::ExternalInstrument&):
	Instrument(id), _rfBus(_instrInfo, busInfo), _gen(_instrInfo)
{
	registerCore(_rfBus, _rfBus.idEeprom(), _rfBus.instrHistory(), _rfBus.calDataStore());
    registerModule(_gen);
}

RFeGenSGMA_12G_AtnMod::~RFeGenSGMA_12G_AtnMod()
{
}

//----------------------------------------------------------------------------------
bool RFeGenSGMA_12G_AtnMod::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false; 				// No Error.
}

const std::string &RFeGenSGMA_12G_AtnMod::getInstallDir() const 
{
	return SGMA12GAtnModInstrFac.findInstallDir();
}

const std::string &RFeGenSGMA_12G_AtnMod::getFactoryName() const 
{
	return SGMA12GAtnModInstrFac.name();
}

//---------------------------------------------------------------------------------
// No Resources for now.  Our assigned getSlotId() is our only resource.
int RFeGenSGMA_12G_AtnMod::getResourceSpaceSize() const
{
	return 0;
}

void RFeGenSGMA_12G_AtnMod::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
{
}

//---------------------------------------------------------------------------------
void RFeGenSGMA_12G_AtnMod::hwProbe(Core::HWContext& hwc)
{ // Nothing to probe.  GenId::configFinalize validates the generator ID.
}

// Create the special Resource Groups for the instrument.
void RFeGenSGMA_12G_AtnMod::createSpecialGroups()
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
	Cosmos::BitMask slotMsk;
    slotMsk += getSlotId(); // Our slot is our resource.
    rMngr.growResourceGroup("RF_CONTROLABLE", slotMsk);
    rMngr.growResourceGroup("RF_CONTROL_GEN", slotMsk);

    rMngr.createResourceGroup("RFGEN"+std::to_string(devId), slotMsk);

	// Add I&Q inputs for ConfigMap parsing connections by the Pxi_X40872 MUX board.
    rMngr.createResourceGroup("RFGEN"+std::to_string(devId)+"_I", slotMsk);
    rMngr.createResourceGroup("RFGEN"+std::to_string(devId)+"_Q", slotMsk); 

    // Create our rfConfigHelper.  It self registers upon instantiation.
    new RFeGenSGMA_12G_Atn_Mod_ConfigHelper(getInstrInfo(), devId);
}

void RFeGenSGMA_12G_AtnMod::initialize(Core::HWContext &hwc)
{
}

#if 0
namespace { // Simple access speed check that can run in configDriver.
    void testAccess(Core::HWContext&, const Core::InstrumentInfo &iInfo) {
        int serialNum(std::stoi(iInfo.getId().serialNum()));
        int handle(RFSystem::RSGenDetector::getHandle(serialNum));

        Cosmos::CpuTickTime tag0a;
        ViStatus fsetStat = rssgs_UseFastSettings(handle, VI_TRUE, VI_FALSE);
        Cosmos::CpuTickTime tag0b;
        ViStatus outOnStat = rssgs_SetRFState(handle, VI_TRUE);
        Cosmos::CpuTickTime tag0c;

        Cosmos::MicroSecDelay::wait(1000);

        Cosmos::CpuTickTime tag1a;
        ViStatus alcStat = rssgs_SetLevelALCState(handle, 2); // ALC TableMode ON
        Cosmos::CpuTickTime tag1b;

        Cosmos::MicroSecDelay::wait(1000);

        Cosmos::CpuTickTime tag2a;
        ViStatus modStat = rssgs_ConfigureIQ(handle, VI_TRUE, VI_TRUE);
        Cosmos::CpuTickTime tag2b;

        Cosmos::MicroSecDelay::wait(1000);

        Cosmos::CpuTickTime tag3a;
        ViStatus frq1Stat = rssgs_SetFrequencyAndLevel(handle, 5.2e9, -36.0);
        Cosmos::CpuTickTime tag3b;
        ViStatus fsy1Stat = rssgs_FastSync(handle);
        Cosmos::CpuTickTime tag3c;

        Cosmos::MicroSecDelay::wait(1000);

        Cosmos::CpuTickTime tag4a;
        ViStatus frq2Stat = rssgs_SetFrequencyAndLevel(handle, 5.2e9, 1.0);
        Cosmos::CpuTickTime tag4b;
        ViStatus fsy2Stat = rssgs_FastSync(handle);
        Cosmos::CpuTickTime tag4c;

        Cosmos::MicroSecDelay::wait(1000);

        Cosmos::CpuTickTime tag5a;
        ViStatus frq3Stat = rssgs_SetFrequencyAndLevel(handle, 5.2e9, 1.0);
        Cosmos::CpuTickTime tag5b;
        ViStatus fsy3Stat = rssgs_FastSync(handle);
        Cosmos::CpuTickTime tag5c;

        Cosmos::MicroSecDelay::wait(1000);

        Cosmos::CpuTickTime tag6a;
        ViStatus frq4Stat = rssgs_SetFrequencyAndLevel(handle, 5.2e9, -36.0);
        Cosmos::CpuTickTime tag6b;
        ViStatus fsy4Stat = rssgs_FastSync(handle);
        Cosmos::CpuTickTime tag6c;

        std::cout<<"Rssgs raw timings: "
                 <<RFSystem::RSGenDetector::connectionTypeName(RFSystem::RSGenDetector::getConnectionType(serialNum))
                 <<"  "<<iInfo.getId()<<std::endl;
        std::cout<<" FastSet:  "<<Cosmos::SecondsValue(tag0b.time(tag0a))<<" stat="<<fsetStat<<std::endl;
        std::cout<<" OutputOn: "<<Cosmos::SecondsValue(tag0b.time(tag0a))<<" stat="<<outOnStat<<std::endl;
        std::cout<<" AlcMode:  "<<Cosmos::SecondsValue(tag1b.time(tag1a))<<" stat="<<alcStat<<std::endl;
        std::cout<<" ModOn:    "<<Cosmos::SecondsValue(tag2b.time(tag2a))<<" stat="<<modStat<<std::endl;
        std::cout<<" Freq1:    "<<Cosmos::SecondsValue(tag3b.time(tag3a))<<" stat="<<frq1Stat<<std::endl;
        std::cout<<"  Sync1:   "<<Cosmos::SecondsValue(tag3c.time(tag3b))<<" stat="<<fsy1Stat<<std::endl;
        std::cout<<" Freq2:    "<<Cosmos::SecondsValue(tag4b.time(tag4a))<<" stat="<<frq2Stat<<std::endl;
        std::cout<<"  Sync1:   "<<Cosmos::SecondsValue(tag4c.time(tag4b))<<" stat="<<fsy2Stat<<std::endl;
        std::cout<<" Freq3:    "<<Cosmos::SecondsValue(tag5b.time(tag5a))<<" stat="<<frq3Stat<<std::endl;
        std::cout<<"  Sync3:   "<<Cosmos::SecondsValue(tag5c.time(tag5b))<<" stat="<<fsy3Stat<<std::endl;
        std::cout<<" Freq4:    "<<Cosmos::SecondsValue(tag6b.time(tag6a))<<" stat="<<frq4Stat<<std::endl;
        std::cout<<"  Sync4:   "<<Cosmos::SecondsValue(tag6c.time(tag6b))<<" stat="<<fsy4Stat<<std::endl;
    }
}
#endif

void RFeGenSGMA_12G_AtnMod::fullReset(Core::HWContext &hwc)
{
    //testAccess(hwc, getInstrInfo());
}

void RFeGenSGMA_12G_AtnMod::fastReset(Core::HWContext&)
{
}

//----------------------------------------------------------------------------------
void RFeGenSGMA_12G_AtnMod::instantiateDrivers()
{
}

void RFeGenSGMA_12G_AtnMod::identifyUnisonIDrivers()
{
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSGMA_12G_AtnMod::GenId::GenId(const Core::InstrumentInfo &iInfo):
    InstrumentModule(iInfo, "GEN")
{
}

void RFeGenSGMA_12G_AtnMod::GenId::configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode cmode)
{								
    if (_state != Configured) return; // Do not redo other than first time.

    int handle(RFSystem::RSGenDetector::getHandle(std::stoi(getInstrInfo().getId().serialNum())));
    if (handle < 0)
        _state = ConfigError;
    else {
        _state = IsAlive;
        if (handle > 0) {
            RFSystem::RSGenDetector::getConfigInfo(handle, _id, true);
            //testAccess(hwc, getInstrInfo());
        }
    }
}

//----------------------------------------------------------------------------------
