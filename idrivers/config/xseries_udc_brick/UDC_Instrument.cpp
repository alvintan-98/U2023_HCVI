/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "UDC_Instrument.h" // 1st include to assure can compile standalone.
#include "UDC_Globals.h"
#include "RS_UpDownConverter.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/InfrastrucSupport/caldata/RFGenericCalData.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"

#include "support_lib/rf_config/RFConfigManager.h"

#define INSTALL_REGTABLE 1
#include "registers/RF32Brick.h"

using namespace LTXC;
using Xseries::UDC_Instrument;

namespace {
	Xseries::InstrumentFactory<UDC_Instrument> UDCInstrumentFac((std::string("LTXC_")+UTL_BOARD_NAME_UDC).c_str());

    XDB::RegisterTable &UDCBig() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("UDC_Big", LTXC::PHX_RF32_BRICK::BIG::installRegTable, true);
        return *instance;
    }

    struct ModuleIds {
        Xseries::RF_ModuleSupportBoard::ModuleIdTable tbl; 

        ModuleIds(bool var20) {
            using Xseries::RF_BrickModule;
            tbl[0].i2cName="Spr0";     tbl[0].modState= RF_BrickModule::NameSimId::NotExpected;   // No Mod1 name so it is non-existent in config Display
            tbl[1].i2cName="UDC_FEM1"; tbl[1].modState= RF_BrickModule::NameSimId::OptionalPort; tbl[1].modName="Fem1";
            tbl[2].i2cName="UDC_FEM2"; tbl[2].modState= RF_BrickModule::NameSimId::OptionalPort; tbl[2].modName="Fem2";
            tbl[3].i2cName="Spr3";     tbl[3].modState= RF_BrickModule::NameSimId::NotExpected;   // No Mod3 name so it is non-existent in config Display
            tbl[4].i2cName="UDC_FEM3"; tbl[4].modState= RF_BrickModule::NameSimId::OptionalPort; tbl[4].modName="Fem3";
            tbl[5].i2cName="UDC_FEM4"; tbl[5].modState= RF_BrickModule::NameSimId::OptionalPort; tbl[5].modName="Fem4";
            tbl[6].i2cName="Spr6";     tbl[6].modState= RF_BrickModule::NameSimId::NotExpected;   // No Mod6 name so it is non-existent in config Display
            tbl[7].i2cName="Spr7";     tbl[7].modState= RF_BrickModule::NameSimId::NotExpected;   // No Mod7 name so it is non-existent in config Display

			if (var20) {
				tbl[1].simId= Core::InstrumentId("LTXC","UDC_FEM", "50","974-1804","00000000","AA");
				tbl[2].simId= Core::InstrumentId("LTXC","UDC_FEM", "51","974-1804","00000001","BA");
				tbl[4].simId= Core::InstrumentId("LTXC","UDC_FEM", "51","974-1804","00000002","DB");
				tbl[5].simId= Core::InstrumentId("LTXC","UDC_FEM", "52","974-1804","00000003","CA");
			}
			else {
				tbl[1].simId= Core::InstrumentId("LTXC","UDC_FEM", "00","974-1804","00000000","AA");
				tbl[2].simId= Core::InstrumentId("LTXC","UDC_FEM", "01","974-1804","00000001","BA");
				tbl[4].simId= Core::InstrumentId("LTXC","UDC_FEM", "01","974-1804","00000002","DB");
				tbl[5].simId= Core::InstrumentId("LTXC","UDC_FEM", "02","974-1804","00000003","CA");
			}
        }
    };
	ModuleIds inModIds(false); // Internal Cohu developed UpDown converters.
	ModuleIds rsModIds(true);  // Rhode&Schwarz UpDown converted (Usb controlled).

	bool isRsUdcBrick(const Core::InstrumentId &id) {
		return atoi(id.variationId().c_str()) >= 20;
	}
}

UDC_Instrument::UDC_Instrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
	Instrument(id),
    // This is a big bus-only instrument.  Ignore the passed-in huge bus arg, if any.
	_myBus(_instrInfo, bigBus, 0),
	_board(_instrInfo, "RFUDC", _myBus.getBigBus(), (isRsUdcBrick(id)?rsModIds:inModIds).tbl)
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(UDCBig());

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
	_board.finalizeConstruction();
}

UDC_Instrument::~UDC_Instrument()
{
}

const std::string &UDC_Instrument::getInstallDir() const
{
	return UDCInstrumentFac.findInstallDir();
}

const std::string &UDC_Instrument::getFactoryName() const
{
	return UDCInstrumentFac.name();
}

void UDC_Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool UDC_Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void UDC_Instrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void UDC_Instrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void UDC_Instrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------
// This method installs the UDC RF-IDriver which implements all the UDC RF properties.
void UDC_Instrument::instantiateDrivers()
{
    CommonSys::PluginFinder::loadIDriver("Xseries", "udc", getInstallDir());
}

void UDC_Instrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int UDC_Instrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_UDC;
}

void UDC_Instrument::hwProbe(Core::HWContext &hwc)
{
    _board.hwProbe(hwc);

	Cosmos::BitMask xMsk; // The UDC is on the XSeries register bus.
	int jdx(getBaseRsrc());
	for (int idx(MAX_CHANNELS_PER_UDC); --idx >= 0; ++jdx) // UDC Brick ports.
		xMsk += jdx;

	if (isRsUdcBrick(getInstrInfo().getId())) // Add in resources to map to RsUdc modules also.
		for (int idx(MAX_RS_MODULES_PER_UDC); --idx >= 0; ++jdx)
			xMsk += jdx;

	_myBus.initBus(xMsk);

	registerRsrcList(xMsk);
	_state = Instanciated;
}

//------------------------------------------------------------------------------------------
// The UDC BrickConfiguration helper.  This owns the setup of how the UDC instrument
//  connects to the Generators and Dig's in the system.
//  This is customized per brick type to handle it's paticulars.
//  For UDC, this is:  
//  . parseConfig: Use default rfmsb connection parsing.
//  . addDependencies: Assign all Lo and Generators to Brick inputs.
//  . finalizeConfig:  Verify RF configuration is correct.
namespace {
	Cosmos::PooledString psLO   ("LO");
	Cosmos::PooledString psBRICK("BRICK");

	bool isLoConn(int jNum) {
		if (jNum == 3) return true; // Source  LO.
		if (jNum == 4) return true; // Measure LO.
		return false;
	}

	int getChanId(int jNum) {
		switch(jNum) {
		case 8:  return 1;
		case 9:  return 2;
		case 10: return 3;
		case 11: return 4;
		case 26: return 5;
		case 27: return 6;
		case 28: return 7;
		case 29: return 8;
		default:
			return -1;
		}
	}

	int getFemModId(int jNum) {
		if (jNum == 12) return 1;
		if (jNum == 16) return 2;
		if (jNum == 20) return 3;
		if (jNum == 24) return 4;
		return -1;
	}

	class UDCConfigHelper : public RFSystem::RfBrickConfigHelper {
		~UDCConfigHelper() {} // Helpers are never deleted.
	public:
		UDCConfigHelper(const Core::InstrumentInfo &iInfo): RfBrickConfigHelper(iInfo) {}
		UDCConfigHelper(const UDCConfigHelper&) = delete;  // No copies.
		UDCConfigHelper &operator=(const UDCConfigHelper&) = delete; // No assignment.

		bool isValidConfigString(const std::string &rfStr) {
			const char* cptr(caselessCompare(rfStr.c_str(), "udc"));
			if (!cptr) return false; // Not a udc item.
			if (!isdigit(*cptr++))       return false; // 1 digit BrickId
			if (*cptr++          != '_') return false;
			if (toupper(*cptr++) != 'J') return false;
			if (!isdigit(*cptr++))       return false; // first digit of jNum
			char c;
			while(isdigit(c = *cptr++));
			while(isspace(c)) c = *cptr++;
			if (c != '=') return false;
			return true; // Valid UCD#_J# = xxx string.
		}

		bool needsRsUDmod(int jNum) {
			int modId(getFemModId(jNum));
			if ((modId > 0) && 	isRsUdcBrick(getInstrInfo().getId())) {
				const std::string rsModName(Xseries::RS_UpDownConverter::getModName(modId));
				return(getInstrInfo().getInstr().findModule(rsModName) == 0);
			}
			return false;
		}

		ParseState parseConfig(const std::string &rfStr) {
			const char* cptr(caselessCompare(rfStr.c_str(), "udc"));
			if (!cptr) return NotMine; // Not a udc brick item.
			if (*cptr++ != ('0'+getConfigTypeId())) return NotMine; // Not our Id item.

			if (        *cptr++  != '_') return BadParse;
			if (tolower(*cptr++) != 'j') return BadParse;
			char c;
			if (!isdigit(c = *cptr++))   return BadParse;
			unsigned int jnum(c-'0');
			for(; isdigit(c = *cptr++); jnum += c-'0') jnum *= 10;
			std::string udcStr(rfStr.substr(0, (int)(cptr-rfStr.c_str()-1)));
			while((c != 0) && (c != '=') && isspace(c)) c = *cptr++;
			if (c != '=') return BadParse;

			Core::Resource portChannels("RF_CONTROL_PORT");
			int rfChan(getChanId(jnum));
			if (rfChan > 0) {
				std::string rsrcName;
				while(((c = *cptr++) != 0) && isspace(c));
				for(; isprint(c) && !isspace(c) && (c != ';'); c = *cptr++) rsrcName += c;
				Core::Resource overlayPort(rsrcName);
				InstrHelper *bCfg(RFSystem::HwConfigTable::get().getHelper(overlayPort));
				if (bCfg && (bCfg->getConfigType() == psBRICK) && 
					portChannels.hasIntersect(overlayPort) && overlayPort.isSingle()) {
					// We have parsed a valid Port overlay connection.
					std::string portName("Slot"+std::to_string(getInstrInfo().getSlotId())+".UDC_"+std::to_string(rfChan));
					Core::Resource udcPort(portName);
					if (!udcPort.isSingle()) return MissingHardware;
					
					RFSystem::AttributeMap atMap;
					RFSystem::PooledStringList plist;
					plist.push_back(Cosmos::PooledString(portName.c_str()));
					plist.push_back(Cosmos::PooledString(rsrcName.c_str()));
					const Core::ResourceItem &src(translateConnectionRsrcItem(udcPort.getFirstResourceItem(),portName,atMap));
					const Core::ResourceItem &dst(bCfg->translateConnectionRsrcItem(overlayPort.getFirstResourceItem(),rsrcName,atMap));
					Core::ResourceManager::Reference().growResourceGroup("RF_OVERLAID_PORT", dst.getMask());
					registerConn(new RFSystem::RfConnectionSequence(src,dst,plist,atMap));
					return ParseOk;
				}
				return MissingHardware;
			}
			else if (isLoConn(jnum)) {
				std::string rsrcName;
				while(((c = *cptr++) != 0) && isspace(c));
				for(; isprint(c) && !isspace(c) && (c != ';'); c = *cptr++) rsrcName += c;
				Core::Resource rsrc(rsrcName);
				InstrHelper *loCfg(RFSystem::HwConfigTable::get().getHelper(rsrc));
				if (loCfg && (loCfg->getConfigType() == psLO) && rsrc.isSingle()) {
					// We have parsed a valid Brick to LO Connection.
					RFSystem::AttributeMap atMap;
					RFSystem::PooledStringList plist;
					plist.push_back(Cosmos::PooledString(rsrcName.c_str()));
					plist.push_back(Cosmos::PooledString(udcStr.c_str()));
					const Core::ResourceItem &src(loCfg->translateConnectionRsrcItem(rsrc.getFirstResourceItem(),rsrcName,atMap));
					const Core::ResourceItem &dst(translateConnectionRsrcItem(getSlotRsrcItem(getInstrInfo()),udcStr,atMap));
					registerConn(new RFSystem::RfConnectionSequence(src,dst,plist,atMap));
					return ParseOk;
				}
				return MissingHardware;
			}
			else if (needsRsUDmod(jnum)) {
				while(isspace(*cptr)) ++cptr;
//				const char *nptr(cptr);
				cptr = caselessCompare(cptr, "rsudc_");
				if (!cptr) return BadParse; // Not recognized RsUdc module id reference.
				
				std::string serialNum;
				for(; isprint(c = *cptr++) && !isspace(c) && (c != ';'); ) serialNum += c;

				UDC_Instrument *myInstr(dynamic_cast<UDC_Instrument*>(&getInstrInfo().getInstr()));
				if (!myInstr || !myInstr->addRsUdcModule(getFemModId(jnum), serialNum))
					return MissingHardware;

				return ParseOk;
			}
			return BadParse;
		}

		void addDependencies() {
			return; // All dependencies handled in parse.
		}
	};
}

// Create the special Resource Groups for the instrument.
void UDC_Instrument::createSpecialGroups()
{
    Core::ResourceManager &rMngr(Core::ResourceManager::Reference());
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
    int slot(getSlotId());
	//bool even(slot&1); // Brick 22 or 230 is odd, Brick 23 or 231 is even.
    std::string baseName("Slot"+std::to_string(slot)+"."+UTL_HWTYPE_UDC+"_");
	Cosmos::BitMask tMsk, fullMsk;
	std::string portName;
	int jdx(getBaseRsrc());
	for(int idx(0); idx < MAX_CHANNELS_PER_UDC; ++idx, ++jdx) {
		tMsk = 0; 
        tMsk += jdx;
        portName = baseName+std::to_string(idx+1); //even ? ((idx+1) *2) : ((idx*2)+1) );
		rMngr.createResourceGroup(portName, tMsk);
        fullMsk |= tMsk;
	}
	Cosmos::BitMask portMsk(fullMsk);
	if (isRsUdcBrick(getInstrInfo().getId())) // Add in resources to map to RsUdc modules also.
		for (int idx(0); idx < MAX_RS_MODULES_PER_UDC; ++idx, ++jdx) {
			tMsk = 0; 
			tMsk += jdx;
			portName = baseName+"RsMod"+std::to_string(idx+1);
			rMngr.createResourceGroup(portName, tMsk);
			fullMsk |= tMsk;
		}
    baseName.pop_back();
    rMngr.growResourceGroup(baseName, fullMsk); // FullMask includes RsMod resources.

    rMngr.growResourceGroup(UTL_HWTYPE_UDC, portMsk);  // Unison control only maps to User based ports.
    rMngr.growResourceGroup("RF_CONTROL_PORT", portMsk);
    rMngr.growResourceGroup("RF_CONTROL_INTERPOSER", portMsk);

    std::string slotRName(getIndexName());
    Core::Resource cRsrc(slotRName); 
    if (cRsrc.any()) slotRName += "_BRICK"; // Create a unique name, do not overwrite
    tMsk = 0; tMsk += getSlotId(); // Rem Brick id is the Slot# not the ports.
    rMngr.createResourceGroup(slotRName, tMsk);
    rMngr.growResourceGroup("RF_CONTROL_BRICK", tMsk);
    fullMsk += tMsk;
    rMngr.growResourceGroup("RF_CONTROLABLE", fullMsk); // Both Brick, port, and RsMod items.

    // Create our rfConfigHelper.  It self registers upon instantiation.
	//  The RFSystem::HwConfigTable::RfBrickConfigHelper owns brick ID assignment.
	UDCConfigHelper *cfgHelper(new UDCConfigHelper(getInstrInfo()));
    rMngr.createResourceGroup(_board.getName() + std::to_string(cfgHelper->getConfigTypeId()), fullMsk);
    rMngr.createResourceGroup("RF_BRICK"+std::to_string(cfgHelper->getConfigTypeId()), fullMsk);
}

void UDC_Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}

//---------------------------------------------------------------------------
// This adds the Rhode&Schwarz UpDown converter module.
// This runs during the RFConnectionMap parsing, 
//  after the initial instantiation / hwprobe / config sequence
//  So this must perform the hwProbe / config methods to get the module properly registered and configured.
bool UDC_Instrument::addRsUdcModule(unsigned int modId, const std::string &serialNum)
{
	// Connect to Usb module.
	Core::I2C_Bus *usbLink(&Core::I2C_Bus::getNullBus());
	if (!usbLink) return false;		

	Cosmos::BitMask tMsk;
	tMsk += (getBaseRsrc() + MAX_CHANNELS_PER_UDC + modId -1);
    Core::ResourceManager &rMngr(Core::ResourceManager::Reference());
	Core::Resource modRsrc(rMngr.createResourceGroup("RSUDC_USB_"+serialNum, tMsk));
	rMngr.growResourceGroup("RSUDC_USB_Channels", tMsk);
	
	// Create new RS_UpDownConverter module. It self attaches to instrument.
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::HWContext::ResourcePusher push(hwc, modRsrc);
	Core::InstrumentModule *rsMod(new Xseries::RS_UpDownConverter(getInstrInfo(), *usbLink, serialNum, modId));
	getInstrInfo().getInstr().registerModule(*rsMod);
	doHwProbe    (*rsMod, hwc);
	doConfigInit (*rsMod, hwc, Core::InstrumentConfig::Update);
	doConfigFinal(*rsMod, hwc, Core::InstrumentConfig::Update);
	return true;
}

//-----------------------------------------------------------------------
// Initalize the RF32_BRICK (may occur multiple times after power-on).
void UDC_Instrument::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
//		RFGenericCalData &caldata(RFGenericCalData::reference(getInstrInfo(),
//			"RF32Calibration", Core::InstrCal::READONLY_CAL));
	}
}

