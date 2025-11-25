/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "HMM_Instrument.h" // 1st include to assure can compile standalone.
#include "HMM_Globals.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/InfrastrucSupport/caldata/RFGenericCalData.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "testerbus/resource/RsrcItemIter.h"
#include <iomanip>

#include "support_lib/rf_config/RFConfigManager.h"

#define INSTALL_REGTABLE 1
#include "registers/RF32Brick.h"
#include "registers/HMM_BRICK.h"

using namespace LTXC;
using Xseries::HMM_Instrument;

namespace {
	Xseries::InstrumentFactory<HMM_Instrument> HMMInstrumentFac("LTXC_RF_HMM");
	Xseries::InstrumentFactory<HMM_Instrument> HMMInstrumentOldSim("LTXC_RF32_HMM");
	Core::InstrumentId _simFRUId("LTXC","HMM", "01","979-1626","00000000","AA");

    // "LEGACY_HMM_REGS" environment variable set -> U1709 register names are used.
    // Remove once integration complete
    XDB::RegisterTable &HMMBigRF32() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("HMM_Big", LTXC::PHX_RF32_BRICK::BIG::installRegTable, true);
        return *instance;
    }

    XDB::RegisterTable &HMMBig() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("HMM_Big", LTXC::Xseries_HMM::BIG::installRegTable, true);
        return *instance;
    }

    Core::InstrumentId santizeId(const Core::InstrumentId &id) {
        Core::InstrumentId myId(id);
        if (myId.getFullName() == HMMInstrumentOldSim.name()) {
            Core::InstrumentId::Updater upd(myId);
            upd.setPartName("RF_HMM");
        }
        return myId;
    }

    struct ModuleIds {
		// Variation 02 = 2 modules, 4Ports.  04 = 4 modules, 8Ports
        Xseries::RF_ModuleSupportBoard::ModuleIdTable tbl04;
        Xseries::RF_ModuleSupportBoard::ModuleIdTable tbl02;

        ModuleIds() {
            using Xseries::RF_BrickModule;
            tbl04[0].i2cName="Spr0";     tbl04[0].modState= RF_BrickModule::NameSimId::NotExpected;   // No Mod1 name so it is non-existent in config Display
            tbl04[1].i2cName="HMM_FEM1"; tbl04[1].modState= RF_BrickModule::NameSimId::Required;  tbl04[1].modName="HMM1"; // Odd chans 1,3
            tbl04[2].i2cName="HMM_FEM2"; tbl04[2].modState= RF_BrickModule::NameSimId::Required;  tbl04[2].modName="HMM2"; // Odd chans 5,7
            tbl04[3].i2cName="Spr3";     tbl04[3].modState= RF_BrickModule::NameSimId::NotExpected;   // No Mod3 name so it is non-existent in config Display
            tbl04[4].i2cName="HMM_FEM3"; tbl04[4].modState= RF_BrickModule::NameSimId::Required;  tbl04[4].modName="HMM3"; // Even chans 2,4
            tbl04[5].i2cName="HMM_FEM4"; tbl04[5].modState= RF_BrickModule::NameSimId::Required;  tbl04[5].modName="HMM4"; // Even chans 6,8
            tbl04[6].i2cName="Spr6";     tbl04[6].modState= RF_BrickModule::NameSimId::NotExpected;   // No Mod6 name so it is non-existent in config Display
            tbl04[7].i2cName="Spr7";     tbl04[7].modState= RF_BrickModule::NameSimId::NotExpected;   // No Mod7 name so it is non-existent in config Display

            tbl04[1].simId= Core::InstrumentId("LTXC","HMM_FEM", "02","974-1627","00000000","AA");
            tbl04[2].simId= Core::InstrumentId("LTXC","HMM_FEM", "01","974-1627","00000001","BA");
            tbl04[4].simId= Core::InstrumentId("LTXC","HMM_FEM", "01","974-1627","00000002","DB");
            tbl04[5].simId= Core::InstrumentId("LTXC","HMM_FEM", "02","974-1627","00000003","CA");

            tbl02[0].i2cName="Spr0";     tbl02[0].modState= RF_BrickModule::NameSimId::NotExpected;   // No Mod1 name so it is non-existent in config Display
            tbl02[1].i2cName="HMM_FEM1"; tbl02[1].modState= RF_BrickModule::NameSimId::Required;  tbl02[1].modName="HMM1"; // Odd chans 1,3
            tbl02[2].i2cName="HMM_FEM2"; tbl02[2].modState= RF_BrickModule::NameSimId::Required;  tbl02[2].modName="HMM2"; // Odd chans 5,7
            tbl02[3].i2cName="Spr3";     tbl02[3].modState= RF_BrickModule::NameSimId::NotExpected;   // No Mod3 name so it is non-existent in config Display
            tbl02[4].i2cName="HMM_FEM3"; tbl02[4].modState= RF_BrickModule::NameSimId::NotExpected;  tbl02[4].modName="HMM3"; // Var02 does not expect Mod3/4
            tbl02[5].i2cName="HMM_FEM4"; tbl02[5].modState= RF_BrickModule::NameSimId::NotExpected;  tbl02[5].modName="HMM4";
            tbl02[6].i2cName="Spr6";     tbl02[6].modState= RF_BrickModule::NameSimId::NotExpected;   // No Mod6 name so it is non-existent in config Display
            tbl02[7].i2cName="Spr7";     tbl02[7].modState= RF_BrickModule::NameSimId::NotExpected;   // No Mod7 name so it is non-existent in config Display

            tbl02[1].simId= Core::InstrumentId("LTXC","HMM_FEM", "02","974-1627","00000000","AA");
            tbl02[2].simId= Core::InstrumentId("LTXC","HMM_FEM", "01","974-1627","00000001","BA");
        }

        const Xseries::RF_ModuleSupportBoard::ModuleIdTable &getTable(const Core::InstrumentId &id) {
			return (atoi(id.variationId().c_str()) == 4) ? tbl04 : tbl02;
		}
    };
    ModuleIds modIds;
}

HMM_Instrument::HMM_Instrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
	Instrument(santizeId(id)),
	// This is a big bus-only instrument.  Ignore the passed-in huge bus arg, if any.
	_myBus(_instrInfo, bigBus, 0),
	_board(_instrInfo, _myBus.getBigBus(), _myBus.idEeprom()),
	_fruIdEeprom(new Core::EepromSection(*_myBus.findEeprom("Id"), "XseriesFRUId", 256, 256), _simFRUId),
	_msbHelper(_board)
{
	registerCore(_myBus, _fruIdEeprom, _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Update / Install XDB register table(s).
	if (getenv("LEGACY_HMM_REGS"))
	{
		_myBus.updateRegTbl(HMMBigRF32());
	}
	else
	{
		_myBus.updateRegTbl(HMMBig());
	}

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
	_board.finalizeConstruction(RF_ModuleSupportBoardV2::ModTable::getDefault(_board, modIds.getTable(getId())));

	// HMM MSB disables I2C and access to mux modules
	setState(_board.getBrickModule(0), InstrumentConfig::NonExistent);
	setState(_board.getBrickModule(3), InstrumentConfig::NonExistent);
	setState(_board.getBrickModule(6), InstrumentConfig::NonExistent);
	setState(_board.getBrickModule(7), InstrumentConfig::NonExistent);
}

HMM_Instrument::~HMM_Instrument()
{
}

const std::string &HMM_Instrument::getInstallDir() const
{
	return HMMInstrumentFac.findInstallDir();
}

const std::string &HMM_Instrument::getFactoryName() const
{
	return HMMInstrumentFac.name();
}

void HMM_Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool HMM_Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void HMM_Instrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void HMM_Instrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void HMM_Instrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------
// This method installs the HMM RF-IDriver which implements all the HMM RF properties.
void HMM_Instrument::instantiateDrivers()
{
    CommonSys::PluginFinder::loadIDriver("Xseries", "hmm", getInstallDir());
}

void HMM_Instrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int HMM_Instrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_CHANNELS_PER_HMM;
}

void HMM_Instrument::hwProbe(Core::HWContext &hwc)
{
    _fruIdEeprom.updateInstrId(hwc); // Assure our FRU id becomes the Instrument ID if it is available.
    _board.hwProbe(hwc);
    
	Cosmos::BitMask xMsk; // The HMM is on the XSeries register bus.
	for(int idx(0); idx < MAX_CHANNELS_PER_HMM; ++idx) {
		Core::InstrumentModule *mod(findModule("HMM"+std::to_string(idx/2+1)));
		if (mod && mod->isConfigured()) // Only add pogo's for HW that actually exists.
			xMsk += idx + getBaseRsrc();
	}
	_myBus.initBus(xMsk);

	registerRsrcList(xMsk);
	_state = Instanciated;
}

//------------------------------------------------------------------------------------------
namespace {
	// Rem HMM overlays 2 slots.
	//  RelId   ConnId  RF-Port  
	//    0     HMM_5   RF_13    FEM1-1     DigHB(2).10
	//    1     HMM_1   RF_9     FEM1-2     DigHB(1).11
	//    2     HMM_3   RF_11    FEM2-1     DigHB(1).15
	//    3     HMM_7   RF_15    FEM2-2     DigHB(2).14
	//    4     HMM_2   RF_10    FEM3-1     DigHB(1).19      Variation 04
	//    5     HMM_8   RF_16    FEM3-2     DigHB(2).22
	//    6     HMM_6   RF_14    FEM4-1     DigHB(2).18
	//    7     HMM_4   RF_12    FEM4-2     DigHB(1).23
	int getRfConnId(int relId) { 
		// HMM connector == AdapterBoard - silkscreen value: 1..8.
		static int connId[MAX_CHANNELS_PER_HMM] = { 5, 1, 3, 7, 2, 8, 6, 4 };
		return connId[relId % MAX_CHANNELS_PER_HMM];
	}
	int getRfPortId(int relId) {
		static int portId[MAX_CHANNELS_PER_HMM]  = { 13,9,11,15, 10,16,14,12 };
		return portId[relId % MAX_CHANNELS_PER_HMM];
	}
	int getDigHbJ(int relId) { 
		static int digHbJ[]  = { 10,11,15,14,19,22,18,23 };
		return digHbJ[relId % MAX_CHANNELS_PER_HMM];
	}
	
	int getWdspChan(int relId) { 
		static int chan[]  = { 3, 1, 2, 4, 3, 1, 2, 4 };
		return chan[relId % MAX_CHANNELS_PER_HMM];
	}

	// The HMM BrickConfiguration helper.  This owns the setup of how the HMM instrument
	//  connects to the Generators and Dig's in the system.
	//  This is customized per brick type to handle it's paticulars.
	//  For HMM, this is:  
	//  . parseConfig: Use default rfmsb connection parsing.
	//  . addDependencies: Assign all Lo and Generators to Brick inputs.
	//  . finalizeConfig:  Verify RF configuration is correct.
	Cosmos::PooledString psBRICK("BRICK");
	Cosmos::PooledString psDIG("DIG");

	class HMMConfigHelper : public RFSystem::RfBrickConfigHelper {
		~HMMConfigHelper() {} // Helpers are never deleted.
	public:
		HMMConfigHelper(const Core::InstrumentInfo &iInfo): RfBrickConfigHelper(iInfo) {}
		HMMConfigHelper(const HMMConfigHelper&) = delete;  // No copies.
		HMMConfigHelper &operator=(const HMMConfigHelper&) = delete; // No assignment.

		void addDependencies() {
			RFSystem::HwConfigTable &rfTbl(RFSystem::HwConfigTable::get());

			Core::Resource portChannels("RF_CONTROL_PORT");
			Core::Resource ourRsrcs(getInstrInfo().getManagedResources());

			std::string hmmBase("Slot"+std::to_string(getInstrInfo().getSlotId())+".HMM_");
			int odSlot(Core::Resource("RF_BRICK1").getSlotId());
			int evSlot(Core::Resource("RF_BRICK2").getSlotId());
			if (odSlot == getInstrInfo().getSlotId()) odSlot = -1;
			if (evSlot == getInstrInfo().getSlotId()) evSlot = -2;
			std::string rfOBase("Slot"+std::to_string(odSlot)+".RF_");
			std::string rfEBase("Slot"+std::to_string(evSlot)+".RF_");
			const Core::ResourceItem &hmmBrick(getSlotRsrcItem(getInstrInfo()));
            int digSlot(-1);
			for(Core::RsrcItemIter rItr(ourRsrcs); !rItr.atEnd(); ++rItr) {
				int rId(rItr.getInstrRelativeId());
				if (rId > 7) break; // Should not happen, but force loop termination if it does.
				if (rId == 4) digSlot = -1; // Redetermine the Dig Slot on switch to even Brick overlay
				bool isEven(rId>3);
				std::string rfName(isEven?rfEBase:rfOBase);
				rfName += std::to_string(getRfPortId(rId));
				Core::Resource overlayPort(rfName);
				InstrHelper *bCfg(RFSystem::HwConfigTable::get().getHelper(overlayPort));
				if (bCfg && (bCfg->getConfigType() == psBRICK) && 
					portChannels.hasIntersect(overlayPort) && overlayPort.isSingle()) {
					// We have parsed a valid Port overlay connection.
					std::string hmmName(hmmBase);
					hmmName+=std::to_string(getRfConnId(rId));
					Core::Resource hmmPort(hmmName);
					if (hmmPort.fullyContains(*rItr)) { // Our parsed names all match, make the connection.
						RFSystem::AttributeMap atMap;
						RFSystem::PooledStringList plist;
						plist.push_back(Cosmos::PooledString(hmmName.c_str()));
						plist.push_back(Cosmos::PooledString(rfName.c_str()));
						const Core::ResourceItem &src(translateConnectionRsrcItem(hmmPort.getFirstResourceItem(),hmmName,atMap));
						const Core::ResourceItem &dst(bCfg->translateConnectionRsrcItem(overlayPort.getFirstResourceItem(),rfName,atMap));
						Core::ResourceManager::Reference().growResourceGroup("RF_OVERLAID_PORT", dst.getMask());
						registerConn(new RFSystem::RfConnectionSequence(src,dst,plist,atMap));
						if (digSlot < 0) {
							const RFSystem::RfConnectionList &digList(rfTbl.getBrickDigList(overlayPort.getFirstResourceItem()));
							if (!digList.empty()) digSlot = digList[0]->getDest().getSlotId();
						}
					}
					if (digSlot >= 0) { // channel mapping from HMM to DSP is hardcoded for both DIGHB and WDSP
                        const RFSystem::RfConnectionList &digList(rfTbl.getBrickDigList(overlayPort.getFirstResourceItem()));
                        const std::string instrTypeName(digList[0]->getDest().getInstrInfo().getName());
                        if (std::string::npos != instrTypeName.find("DIGHB"))
                        {
                            std::string digName("DIGHB"+std::to_string(digSlot)+"_J"+std::to_string(getDigHbJ(rId)));
                            Core::Resource digRsrc(digName);
                            InstrHelper *dCfg(RFSystem::HwConfigTable::get().getHelper(digRsrc));
                            if (dCfg && (dCfg->getConfigType() == psDIG) && digRsrc.isSingle()) {
                                RFSystem::AttributeMap atMap;
                                RFSystem::PooledStringList plist;
                                plist.push_back(Cosmos::PooledString(hmmName.c_str()));
                                plist.push_back(Cosmos::PooledString(digName.c_str()));
                                const Core::ResourceItem &dst(dCfg->translateConnectionRsrcItem(digRsrc.getFirstResourceItem(),digName,atMap));
                                registerConn(new RFSystem::RfConnectionSequence(hmmBrick,dst,plist,atMap));
                            }
                        } else if (std::string::npos != instrTypeName.find("WDSP"))
                        {
                            std::string digName("Slot"+std::to_string(digSlot)+".DIG_"+std::to_string(getWdspChan(rId))+"_B");
                            Core::Resource digRsrc(digName);
                            InstrHelper *dCfg(RFSystem::HwConfigTable::get().getHelper(digRsrc));
                            if (dCfg && (dCfg->getConfigType() == psDIG) && digRsrc.isSingle()) {
                                RFSystem::AttributeMap atMap;
                                RFSystem::PooledStringList plist;
                                plist.push_back(Cosmos::PooledString(hmmName.c_str()));
                                plist.push_back(Cosmos::PooledString(digName.c_str()));
                                const Core::ResourceItem &dst(dCfg->translateConnectionRsrcItem(digRsrc.getFirstResourceItem(),digName,atMap));
                                registerConn(new RFSystem::RfConnectionSequence(hmmBrick,dst,plist,atMap));
                            }
                        
                        }
					}
                }
            }
			addSystemLoDependency(); // Connect System LO to our brick;
		}

        bool validateConfig(std::ostream &ostr) { // Runs once after finalize.
            bool cfgErr(false);
			const Core::ResourceItem &myRItm(getSlotRsrcItem(getInstrInfo()));
			RFSystem::HwConfigTable &rfTbl(RFSystem::HwConfigTable::get());
            const RFSystem::RfConnectionList &rfDigs(rfTbl.getBrickDigList(myRItm));
            for(unsigned int i(0); i < rfDigs.size(); ++i) {
                InstrHelper *digHelper(rfTbl.getHelper(rfDigs[i]->getDest()));
                if (!digHelper) { // Should never happen but crash protect.
                    cfgErr = true;
                    ostr<<getConfigType()<<getConfigTypeId()<<" "<<getInstrInfo().getId().partName()
                        <<" DigRsrc:"<<rfDigs[i]->getDest()<<" is an undefined RF Digitzer"<<std::endl;
                    continue;
                }
            }
            return cfgErr; 
        }
	};
}

// Create the special Resource Groups for the instrument.
void HMM_Instrument::createSpecialGroups()
{
    Core::ResourceManager &rMngr(Core::ResourceManager::Reference());
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
    int slot(getSlotId());
    std::string baseName("Slot"+std::to_string(slot)+"."+UTL_HWTYPE_HMM+"_");
	Cosmos::BitMask tMsk, fullMsk;
	std::string portName;
	for(int idx(0); idx < MAX_CHANNELS_PER_HMM; ++idx) {
		Core::InstrumentModule *mod(findModule("HMM"+std::to_string(idx/2+1)));
		if (mod && mod->isConfigured()) { // Only add pogo's for HW that actually exists.
			tMsk = 0; 
			tMsk += idx + getBaseRsrc();
			portName = baseName+std::to_string(getRfConnId(idx));
			rMngr.createResourceGroup(portName, tMsk);
			fullMsk |= tMsk;
		}
	}
    baseName.pop_back();
    rMngr.growResourceGroup(baseName, fullMsk);
    rMngr.growResourceGroup(UTL_HWTYPE_HMM, fullMsk);
    rMngr.growResourceGroup("RF_CONTROL_PORT",  fullMsk);
    rMngr.growResourceGroup("RF_CONTROL_INTERPOSER", fullMsk);

    std::string slotRName(getIndexName());
    Core::Resource cRsrc(slotRName); 
    if (cRsrc.any()) slotRName += "_HMM"; // Create a unique name, do not overwrite
    tMsk = 0; tMsk += getSlotId(); // Rem Brick id is the Slot# not the ports.
    rMngr.createResourceGroup(slotRName, tMsk);
    rMngr.growResourceGroup("RF_CONTROL_BRICK", tMsk);
    fullMsk += tMsk;
    rMngr.growResourceGroup("RF_CONTROLABLE",   fullMsk); // Both Brick and port items.

    // Create our rfConfigHelper.  It self registers upon instantiation.
	//  The RFSystem::HwConfigTable::RfBrickConfigHelper owns brick ID assignment.
	HMMConfigHelper *cfgHelper(new HMMConfigHelper(getInstrInfo()));
    rMngr.createResourceGroup(_board.getName() + std::to_string(cfgHelper->getConfigTypeId()), fullMsk);
    rMngr.createResourceGroup("RF_BRICK"+std::to_string(cfgHelper->getConfigTypeId()), fullMsk);
}

void HMM_Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}

//-----------------------------------------------------------------------
// Initalize the BRICK (may occur multiple times after power-on).
void HMM_Instrument::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			std::string calName("HMM_"+getId().serialNum()+"Calibration");
			RFGenericCalData &caldata(RFGenericCalData::reference(getInstrInfo(),
				calName, Core::InstrCal::READONLY_CAL));
			if(0) caldata.isValid(); // Hack to get around unused-variable warning
		}
		catch (Cosmos::BaseException &exc) {
			std::cout<<std::endl
				<<"**** Warning: Failed to reference calData."<<std::endl
				<<" Instrument="<<getInstrInfo().getName()
				<<" Slot="<<getInstrInfo().getSlotId()
				<<", error:"<<exc.getErrorData().getDetail()
				<<std::endl;
		}
		Cosmos::BaseException::clearException();
	}
}



//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
namespace {
    // ADC is AD7949 14 bit 250kSPS 8 channel.  Used on HMM Port boards.
    // Fpga/Cpld converts register read/write to SPI transfer to ADC device transparently.
    using namespace LTXC::Xseries_HMM::MOD_ONLY::PORT;
    enum { ADC_SETUP_DATA = 0x3C49, // Unipolar Gnd Ref, Internal 4.096V Fullscale, full BW
           ADC_TEMP_SEL   = 0x2C49, // Temp select, Unipolar Gnd Ref, Internal 4.096V Fullscale, full BW
           ADC_DATA_VALID = (ADC_DATA_SOFTINIT | ADC_DATA_DATVAL),
           ADC_DATA_ADOFS = (ADC_DATA - ADC_CSR)
    };

    class MonitorNames {
        std::map<int, std::string> monIds;
        MonitorNames() {
            monIds[ 0] = "IMsPA1";
            monIds[ 1] = "IMsPA2";
            monIds[ 2] = "Spar1X";
            monIds[ 3] = "DetLo1";
            monIds[ 4] = "DetLo2";
            monIds[ 5] = "ILoPA1";
            monIds[ 6] = "ILoPA2";
            monIds[ 7] = "V2p7C2";
            monIds[ 8] = "V5p0Bd";
            monIds[ 9] = "V3p0C1";
            monIds[10] = "V3p3C1";
            monIds[11] = "TempC1";
            monIds[12] = "TempC2";
            monIds[13] = "TempLn";
            monIds[14] = "Spar2X";
            monIds[15] = "TempAd";
        }
        const std::string &name(int monCode) {
            auto itr(monIds.find(monCode));
            if (itr != monIds.end()) return itr->second;
            static std::string unkn("Unknown");
            return unkn;
        }
        ~MonitorNames() {}
    public:
        static const std::string &get(int monCode) {
            static MonitorNames *self(new MonitorNames);
            return self->name(monCode);
        }
    };
    int debugFlags(Cosmos::EnvAccess::getInt("UTL_RFConfigDebug",0));

    unsigned int rawAdcRead(Core::Register &reg, int csrAddr, int inp, int inId) {
        if (inp > 7) reg.write(csrAddr, ADC_TEMP_SEL);
        else reg.write(csrAddr, ADC_SETUP_DATA | ((inp << ADC_CSR_CHAN_SEL_OFFSET) & ADC_CSR_CHAN_SEL));

        unsigned int frsVal(0), lstVal(0), minVal(0xffff), maxVal(0), sum(0), numC(0);
        int sampleDelay(500);
        for(int samples(10); --samples >= 0; ++numC) {
            Cosmos::MicroSecDelay::wait(sampleDelay);
            reg.write(csrAddr+ADC_DATA_ADOFS,  0); // Trigger ADC sample.
            unsigned int rval(0);
            for(int tcnt(20); --tcnt >= 0; ) {
                rval = reg.read(csrAddr+ADC_DATA_ADOFS);
                if ((rval & ADC_DATA_VALID) == ADC_DATA_VALID) 
                    break;
            }
            rval &= ADC_DATA_DATA;
            sum += rval;
            if (rval < minVal) minVal = rval;
            if (rval > maxVal) maxVal = rval;
            if (!numC) frsVal = rval;
            lstVal = rval;
        }
        unsigned int avg(sum / numC);
        if (numC > 8) {
            sum -= minVal;
            sum -= maxVal;
            numC -= 2;
        }
        unsigned int aavg(sum / numC); // Adjusted average, knocking off worst-case min / max value.
        if (debugFlags & 4) {
            int dval(maxVal-minVal);
            double mVal((double)aavg * 4.096 / ((1 << 14) - 1)); // Convert to 4V unipolar value.
            double noise((double)dval * 4.096 / ((1 << 14) - 1)); // Convert to 4V unipolar value.
            int fval((int)frsVal-(int)lstVal);
            std::cout<<" HMM-MonId:"<<MonitorNames::get(inId)
                     <<": aavg="<<aavg
                     <<" avg="<<avg
                     <<" min="<<minVal
                     <<" max="<<maxVal
                     <<" first="<<frsVal
                     <<" last="<<lstVal
                     <<std::dec
                     <<" diff="<<dval
                     <<" flst="<<fval
                     <<" numS="<<numC
                     <<" SmplDly="<<sampleDelay
                     <<" MeasVal="<<Cosmos::VoltageValue(mVal)
                     <<" Noise="<<Cosmos::VoltageValue(noise)
                     <<" Pcnt="<<((noise/mVal)*100.0)
                     <<std::endl;
        }
        return aavg;
    }
}

HMM_Instrument::MSBConfigHelper::MSBConfigHelper(RF_ModuleSupportBoard &par):
	ConfigHelper(&par) 
{
}

HMM_Instrument::MSBConfigHelper::~MSBConfigHelper()
{
}

void HMM_Instrument::MSBConfigHelper::checkPower(Core::HWContext &hwc) 
{
    parent().enableDataBusClock(hwc, true);

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegBus());
    // No MSB FPGA-power control. It is always on when the main supplies are on.

    for(int mod(0); mod < 8; ++mod)  // For each port module:
        if (parent().getMsbModule(mod).doesExist()) {
            using namespace LTXC::Xseries_HMM::MOD_ONLY::PORT;
            reg.setOffs(parent().getMsbModule(mod).getRegOffset());

            rawAdcRead(reg, ADC_CSR, 0, 0); // Do dummy read to initialize ADC.

            // Disable unused section of Chan1/2 Digipots.
            reg.write(DIGIPOT0, DIGIPOT0_RDACBIT | DIGIPOT0_SHUTDOWN);
            reg.write(DIGIPOT1, DIGIPOT1_RDACBIT | DIGIPOT1_SHUTDOWN);

            const int HMM_DIG_POT_DFLT(185); // Set PA power to default.
            reg.write(DIGIPOT0, HMM_DIG_POT_DFLT); // Chan1 LO amp
            reg.write(DIGIPOT1, HMM_DIG_POT_DFLT); // Chan2 LO amp

            // Enable power to the Chan1 / 2 PA's
            reg.write(PWR_ENA, (PWR_ENA_10V_CH2_IF_WE | PWR_ENA_10V_CH2_IF |
                                PWR_ENA_4P5V_CH2_WE   | PWR_ENA_4P5V_CH2   |
                                PWR_ENA_10V_CH1_IF_WE | PWR_ENA_10V_CH1_IF |
                                PWR_ENA_4P5V_CH1_WE   | PWR_ENA_4P5V_CH1));
        }
}

void HMM_Instrument::MSBConfigHelper::selfReset(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegBus());
    // No MSB FPGA-rf setup control. HMM-MSB is simply a power/communication gateway.

    for(int mod(0); mod < 8; ++mod)  // For each port module:
        if (parent().getMsbModule(mod).doesExist()) {
            using namespace LTXC::Xseries_HMM::MOD_ONLY::PORT;
            reg.setOffs(parent().getMsbModule(mod).getRegOffset());

            // Set to max attenuation, both chan1&2
            reg.write(ATTEN, (ATTEN_ATEN2_LE | ATTEN_ATEN1_LE | ATTEN_ATEN_DAT));

            // Set filter to ground the signal path, both in / out, chan1&2
            reg.write(FILT_SEL, (FILT_SEL_IF1_WE | FILT_SEL_P2_AV2 | FILT_SEL_P2_AV1 | FILT_SEL_P2_BV2 |
                                 FILT_SEL_IF0_WE | FILT_SEL_P1_AV2 | FILT_SEL_P1_AV1 | FILT_SEL_P1_BV2));
        }
}

unsigned int HMM_Instrument::MSBConfigHelper::readAdc(Core::HWContext &hwc, int modId, int monId)
{
    // ModId matches numbering from RFDiag: RF_HMM_MONITOR enum.  We cannot reference this.
    //  This is a config driver.  Unison access is not allowed due to dependencies.
    int inId(monId);
    if (parent().getMsbModule(modId).doesExist()) { // No ADC on MSB board, go straight to modules.
        using namespace LTXC::Xseries_HMM::MOD_ONLY::PORT;
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(getRegBus()); 
        reg.setOffs(parent().getMsbModule(modId).getRegOffset()); // Point to our module.

        int edat(0);
        switch(monId) {
        case  3:  
        case 11:  edat = DET_ENA_DET_1; break; // Chan1 LO detector
        case  4:  
        case 12:  edat = DET_ENA_DET_2; break; // Chan2 LO detector
        default: break;
        }
        if (edat) {
            reg.write(DET_ENA, DET_ENA_DET_WE | edat);
            reg.waitForTag(reg.getTag(1500).get()); // Give monitor 1.5ms for wakeup.
        }
        // Enable / disable analog mux.
        if (monId < 15) { // 15 and above default to ADC tempSensor.
            int amux((monId >= 7 ? ((monId-7) & 0x7) : 0x8) << ANA_MUX_A_B_OFFSET);
            reg.write(ANA_MUX, ANA_MUX_B_WE | amux);
            if (monId > 7) monId = 7;
        }

        unsigned int rdat(rawAdcRead(reg, ADC_CSR, monId, inId));
        if (edat)
            reg.write(DET_ENA, DET_ENA_DET_WE); // Disable detector after read.
        return rdat;
    }
    return -1;
}

double HMM_Instrument::MSBConfigHelper::readMonitor(Core::HWContext &hwc, int modId, int monId)
{
    unsigned int hwVal(readAdc(hwc, modId, monId));
    double adcVal((double)hwVal * 4.096 / ((1 << 14) - 1)); // Convert to 4V unipolar value.
    // ModId matches numbering from RFDiag: RF_HMM_MONITOR enum.  We cannot reference this.
    //  This is a config driver.  Unison access is not allowed due to dependencies.
    if (parent().getMsbModule(modId).doesExist()) {
        if (monId > 14)
            return (adcVal * 1000.0) - 258.0; // Adc internal Temp: 283mv = 25C + 1mv/C, return C.
        if (monId >= 7)
            switch(monId - 7) {
            case 1: return adcVal * 2;               // P5V0
            case 6: return (adcVal * 100.0) - 50.0;  // Temp LNA
            case 4:                                  // Temp Ch1
            case 5: return (adcVal * 500.0) - 275.0; // Temp Ch2
            case 0:                                  // P2V7
            case 2:                                  // P3V0_CH1
            case 3:                                  // P3V3_CH1
            case 7:                                  // unused
            default: return adcVal;
            }
        switch(monId & 7) {
        case 0:                                            // I Meas PA 1
        case 1: return adcVal * 0.5;  // Convert to Amps   // I Meas PA 2 
        case 5:                                            // I LO PA 1
        case 6: return adcVal * 0.05; // Convert to Amps   // I LO PA 2 
        case 3:                                            // Detect LO 1
        case 4:                                            // Detect LO 2
        case 2:                                            // unused
        case 7:  // AnaMux A above. Should not get here.
        default: return adcVal;
        }
    }
    return adcVal;
}

unsigned int HMM_Instrument::MSBConfigHelper::readFpgaRev(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegBus());
    using namespace LTXC::Xseries_HMM::BIG::MSB;
	unsigned int designRev = (reg.read(EEPROM) & EEPROM_REV) >> EEPROM_REV_OFFSET;
	return designRev;
}

void HMM_Instrument::MSBConfigHelper::addTestRegisters(Core::TestSupport::RegisterSet &rset)
{
	const Core::InstrumentTypeInfo &tInfo(parent().getInstrTypeInfo());
	const XDB::RegisterTable &rTbl(getRegBus().getRegisterTable());

 	using namespace Core::TestSupport;
 	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(tInfo,ModuleRegRsrcIter::ByModule,parent().getName()));
    using namespace LTXC::Xseries_HMM::BIG;
 	rset.insert(RegisterObj(tInfo, "MSB", 0x0000ffff, RegisterObj::DiagOnly, 
 							rTbl.getReg(MSB::TEST), 0, mItr));
 	rset.insert(RegisterObj(tInfo, "MSB", 0x0000ffff, RegisterObj::DiagOnly, 
 							rTbl.getReg(MSB::TEST_REG2),
							&rTbl.getReg(MSB::TEST_REG3), mItr));
 	rset.insert(RegisterObj(tInfo, "MSB", 0x0000ffff, RegisterObj::DiagOnly, 
 							rTbl.getReg(MSB::TEST_REG4),
							&rTbl.getReg(MSB::TEST_REG5), mItr));
 
	if (parent().getBrickModule(1).doesExist())
		rset.insert(RegisterObj(tInfo, "PD1", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(PORT::TEST_1), 0, mItr));

	if (parent().getBrickModule(2).doesExist())
		rset.insert(RegisterObj(tInfo, "PD2", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(PORT::TEST_2), 0, mItr));

	if (parent().getBrickModule(4).doesExist())
		rset.insert(RegisterObj(tInfo, "PD4", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(PORT::TEST_4), 0, mItr));

	if (parent().getBrickModule(5).doesExist())
		rset.insert(RegisterObj(tInfo, "PD5", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(PORT::TEST_5), 0, mItr));
}

//-----------------------------------------------------------------------------------------------------

HMM_Instrument::HMM_Msb::HMM_Msb(const Core::InstrumentInfo &iInfo, Core::RegisterBus &regBus, Core::IdEeprom &idEp):
	RF_ModuleSupportBoardV2(iInfo, "RF_HMM", regBus),
	_msbId(iInfo.getId()), // Need to enforce that instantiation id (eeprom[0-255]) is MSB id for prior SW releases to still work.
	_idEep(idEp)
    {
	_idEep.registerId(_msbId);
    }
HMM_Instrument::HMM_Msb::~HMM_Msb()
    {}
    
//-----------------------------------------------------------------------------------------------------
HMM_Instrument::FRU_IdEeprom::FRU_IdEeprom(Core::Eeprom *eeprom, Core::InstrumentId const &simId):
  XseriesIdTranslator(eeprom, simId)
{
}

HMM_Instrument::FRU_IdEeprom::~FRU_IdEeprom()
{
}

bool HMM_Instrument::FRU_IdEeprom::updateInstrId(Core::HWContext &hwc)
{
	Core::InstrumentId prevId(getParentId());
	bool idOk(XseriesIdTranslator::updateInstrId(hwc));
	if (!idOk)
		getParentId() = prevId; // Restore orignal (entry id, probably the MSB part#).
	return idOk;
}
