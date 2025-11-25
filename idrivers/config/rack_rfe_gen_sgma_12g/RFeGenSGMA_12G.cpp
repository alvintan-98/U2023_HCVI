/*************************************************************************\    
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RFeGenSGMA_12G.h" // 1st include to assure can build standalone
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/RackInfrastruc/InstrumentFactory.h"

#include "support_lib/rf_config/RFConfigManager.h"
#include "support_lib/rf_config/RSGenDetector.h"
#include "rohde-schwarz/SGS/InstrumentDriver/rssgs.h"

using namespace LTXC;
using ExtRack::RFeGenSGMA_12G;

//----------------------------------------------------------------------------------
namespace {
	ExtRack::InstrumentFactory<RFeGenSGMA_12G> SGMA12GInstrFac("LTXC_RFE_GEN_SGMA_12G");
	//const Core::InstrumentId dfltId("LTXC","RFE_GEN_SGMA_12G","A.1");
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSGMA_12G::RFeGenSGMA_12G(const Core::InstrumentId &id, ExtItf::BusInfo const &busInfo, const ExtItf::ExternalInstrument&):
	Instrument(id), _rfBus(_instrInfo, busInfo), _gen(_instrInfo)
{
	registerCore(_rfBus, _rfBus.idEeprom(), _rfBus.instrHistory(), _rfBus.calDataStore());
    registerModule(_gen);
}

RFeGenSGMA_12G::~RFeGenSGMA_12G()
{
}

//----------------------------------------------------------------------------------
bool RFeGenSGMA_12G::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false; 				// No Error.
}

const std::string &RFeGenSGMA_12G::getInstallDir() const 
{
	return SGMA12GInstrFac.findInstallDir();
}

const std::string &RFeGenSGMA_12G::getFactoryName() const 
{
	return SGMA12GInstrFac.name();
}

//---------------------------------------------------------------------------------
// No Resources for now.  Our assigned getSlotId() is our only resource.
int RFeGenSGMA_12G::getResourceSpaceSize() const
{
	return 0;
}

void RFeGenSGMA_12G::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
{
}

//---------------------------------------------------------------------------------
void RFeGenSGMA_12G::hwProbe(Core::HWContext &hwc)
{ // Nothing to probe.  GenId::configFinalize validates the generator ID.
}

//---------------------------------------------------------------------------------
// Create the special Resource Groups for the instrument.
void RFeGenSGMA_12G::createSpecialGroups()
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
    rMngr.growResourceGroup("RF_CONTROL_LO",  fullMsk);

    rMngr.createResourceGroup("LOGEN"+std::to_string(devId), fullMsk);

    // Create our ConfigHelper.  It self registers upon instantiation.
    static Cosmos::PooledString psLO("LO");
    new RFSystem::HwConfigTable::InstrHelper(getInstrInfo(), psLO);
}

void RFeGenSGMA_12G::initialize(Core::HWContext&)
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

        Cosmos::CpuTickTime tag3a;
        ViStatus frq1Stat = rssgs_SetFrequencyAndLevel(handle, 5.45e9, -5.0);
        Cosmos::CpuTickTime tag3b;
        ViStatus fsy1Stat = rssgs_FastSync(handle);
        Cosmos::CpuTickTime tag3c;

        Cosmos::MicroSecDelay::wait(1000);

        Cosmos::CpuTickTime tag4a;
        ViStatus frq2Stat = rssgs_SetFrequencyAndLevel(handle, 5.45e9, 19.0);
        Cosmos::CpuTickTime tag4b;
        ViStatus fsy2Stat = rssgs_FastSync(handle);
        Cosmos::CpuTickTime tag4c;

        Cosmos::MicroSecDelay::wait(1000);

        Cosmos::CpuTickTime tag5a;
        ViStatus frq3Stat = rssgs_SetFrequencyAndLevel(handle, 5.45e9, 19.0);
        Cosmos::CpuTickTime tag5b;
        ViStatus fsy3Stat = rssgs_FastSync(handle);
        Cosmos::CpuTickTime tag5c;

        Cosmos::MicroSecDelay::wait(1000);

        Cosmos::CpuTickTime tag6a;
        ViStatus frq4Stat = rssgs_SetFrequencyAndLevel(handle, 5.45e9, -5.0);
        Cosmos::CpuTickTime tag6b;
        ViStatus fsy4Stat = rssgs_FastSync(handle);
        Cosmos::CpuTickTime tag6c;

        std::cout<<"Rssgs raw timings: "
                 <<RFSystem::RSGenDetector::connectionTypeName(RFSystem::RSGenDetector::getConnectionType(serialNum))
                 <<"  "<<iInfo.getId()<<std::endl;
        std::cout<<" FastSet:  "<<Cosmos::SecondsValue(tag0b.time(tag0a))<<" stat="<<fsetStat<<std::endl;
        std::cout<<" OutputOn: "<<Cosmos::SecondsValue(tag0b.time(tag0a))<<" stat="<<outOnStat<<std::endl;
        std::cout<<" AlcMode:  "<<Cosmos::SecondsValue(tag1b.time(tag1a))<<" stat="<<alcStat<<std::endl;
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

void RFeGenSGMA_12G::fullReset(Core::HWContext &hwc)
{
    //testAccess(hwc, getInstrInfo());
}

void RFeGenSGMA_12G::fastReset(Core::HWContext&)
{
}

void RFeGenSGMA_12G::instantiateDrivers()
{
}

void RFeGenSGMA_12G::identifyUnisonIDrivers()
{
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
RFeGenSGMA_12G::GenId::GenId(const Core::InstrumentInfo &iInfo):
    InstrumentModule(iInfo, "LO")
{
}

void RFeGenSGMA_12G::GenId::configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode cmode)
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
