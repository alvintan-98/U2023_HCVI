//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hummingbird
#include "DIGHBInstrument.h"
#include "DIGHBGlobals.h"

// config
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/independent/ICpiInstFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/InfrastrucSupport/caldata/No_calCalData.h"

#include "support_lib/rf_config/RFConfigManager.h"

// registers
#define INSTALL_REGTABLE
#include "registers/HBDIG.h"
#undef INSTALL_REGTABLE


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using namespace LTXC::DIGHB;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
	namespace DIGHB
	{
		Phoenix::ICpi::InstrumentFactory<DIGHBInstrument> DIGHBIFac("LTXC_DIGHB");
	}
}


static XDB::RegisterTable &DIGHBSeg1()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("DIGHBSeg1", HBDIG::SEG1::HBDIG::installRegTable);

	return *instance;
}


static XDB::RegisterTable &DIGHBSeg2()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("DIGHBSeg2", HBDIG::SEG2::HBDIG::installRegTable);

	return *instance;
}

static XDB::RegisterTable &cpldRegs()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("DIGHBCpld", HBDIG::CPLD::HBDCPLD::installRegTable);

	return *instance;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument methods
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument::DIGHBInstrument()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DIGHBInstrument::DIGHBInstrument(Core::InstrumentId const& instrument_id, Phoenix::ClaimablePciDevice& pci, const Phoenix::ClaimablePciDevice::PciMap& pci_map) :
	Instrument(instrument_id),
	_pci(_instrInfo, pci, pci_map, "DIGHBFE"),
	_cpin(_instrInfo, _pci.getFabric()),
	_seg1("SEG1", _instrInfo, _cpin.getRegisterBus("Seg1")),
	_seg2("SEG2", _instrInfo, _cpin.getRegisterBus("Seg2")),
	_cpld(_instrInfo, _cpin.allocateSpiPort(1), _cpin.getRegisterBus("Seg1"), cpldRegs())
{
	registerCore(_cpin, _cpin.idEeprom(), _cpin.instrHistory(), _cpin.calDataStore());
	registerModule(_pci);
	registerModule(_seg1);
	registerModule(_seg2);
	registerModule(_cpld);
	_cpin.detectedSlot(_cpld.getSlotId());
	_seg1.finalizeConstruction(new Core::JTagDevice(_cpin.getJTagPort("JTag1_1"), _seg1.getName(), 1, _seg1.getJTagDevControl()));
	_seg2.finalizeConstruction(new Core::JTagDevice(_cpin.getJTagPort("JTag2_0"), _seg2.getName(), 1, _seg2.getJTagDevControl()));
	_cpin.mergeSegRegTbl(1, DIGHBSeg1());
	_cpin.mergeSegRegTbl(2, DIGHBSeg2());
	_pci.finalizeConstruction();
	_cpin.finalizeConstruction(new Core::JTagDevice(_cpin.getJTagPort("JTag1_0"), "CPIn", 1, _cpin.getJTagDevControl()));
	_cpld.finalizeConstruction(new Core::JTagDevice(_cpin.getJTagPort("JTag2_1"), _cpld.getName(), 1, _cpld.getJTagDevControl()));
	
    // EEPROM section for storing switch count data
    // Each switch count is stored as an unsigned int (4 bytes)
    // There are 84 switches, so the total size of this section is 84 * 4 bytes = 336 bytes
    // This section starts at SWITCH_COUNT_START memory address of EEPROM, ends at SWITCH_COUNT_END
    registerEeprom(*new Core::EepromSection(*_cpin.findEeprom("Id"), "relayCount", DIGHB_EEPROM_SWITCH_COUNT_START, DIGHB_EEPROM_SWITCH_COUNT_END));
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument::getFactoryName()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::string const& DIGHBInstrument::getFactoryName() const
{
	return DIGHBIFac.name();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument::getInstallDir()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const std::string& DIGHBInstrument::getInstallDir() const
{
	return DIGHBIFac.findInstallDir();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument::getResourceSpaceSize()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int DIGHBInstrument::getResourceSpaceSize() const
{
	return LTXC::DIGHB::RESOURCES_PER_BOARD;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument::initialize()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBInstrument::initialize(Core::HWContext& hwc)
{
	if (isConfigured())
		Instrument::initSerial(hwc);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument::checkAndClearStatus()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool DIGHBInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus& estat)
{
	return _pci.checkAndClearStatus(estat) | _cpin.checkAndClearStatus(estat) | _seg1.checkAndClearStatus(estat) | _seg2.checkAndClearStatus(estat) | _cpld.checkAndClearStatus(estat);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument::fullReset()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBInstrument::fullReset(Core::HWContext& hwc)
{
	if (isConfigured())
		Instrument::resetSerial(hwc);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument::fastReset()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBInstrument::fastReset(Core::HWContext& hwc)
{
	if (_state >= Configured) {
		// Make sure the cal data object has been instantiated before cal expired
		// checking occurs.  This code should usually go in the selfInit() method,
		// but DIGHB doesn't have one.
		try { // catch the exception in case of bad calData reference and output the error message
			No_calCalData &caldata(No_calCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
			// No hardware cal to load.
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

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument::instantiateDrivers()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBInstrument::instantiateDrivers()
{
	_cpin.instantiateDrivers(_instrInfo.accessTypeInfo());

#ifdef DIGHB_PLUGIN
    // directly load associated PhysicalDrivers.
    std::string const &testerType("Xseries");
    std::string const &installDir(getInstallDir());
    CommonSys::PluginFinder::loadIDriver(testerType, "dighb", installDir);
#endif
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument::identifyUnisonIDrivers()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBInstrument::identifyUnisonIDrivers()
{
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument::getThreadableRsrcTable()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable& tTbl)
{
	_cpin.getThreadableRsrcTable(tTbl);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
	const Cosmos::PooledString psDIG("DIG");
	const Cosmos::PooledString psCOAX("COAX");
	const Cosmos::PooledString psSYSTEM("SYSTEM");
	const Cosmos::PooledString psUSER("USER");

	class XDigHBConfigHelper : public RFSystem::HwConfigTable::InstrHelper {
		~XDigHBConfigHelper() {} // Helpers are never deleted.
	public:
		XDigHBConfigHelper(const Core::InstrumentInfo &iInfo): InstrHelper(iInfo, psDIG) {}

		const Core::ResourceItem &getIDriverRsrcItem(const RFSystem::RfConnection &rcon, bool isSrc) { 
			if (isSrc) return rcon.getSrc();
			if (!getInstrInfo().getRsrcId().getMask()[rcon.getDest().getRsrcNum()])
				return rcon.getDest(); // Not our instrument, should not happen.

			int rId(rcon.getDest().getInstrRelativeId());
			rId %= 4; 
			rId += getInstrInfo().getBaseRsrc();
			return Core::ResourceManager::Reference().getResourceItem(rId);
		}

		XDigHBConfigHelper(const XDigHBConfigHelper&) = delete;
		XDigHBConfigHelper &operator=(const XDigHBConfigHelper&) = delete;
	};
}

// DIGHBInstrument::createSpecialGroups()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBInstrument::createSpecialGroups()
{
    // Create named ResourceGroups for usage by the driver. (Same Id's required in phx_dighb also).

    Core::ResourceManager &rMngr(Core::ResourceManager::Reference());
	Cosmos::BitMask mask;
	Cosmos::BitMask tmsk;
	std::string baseName("Slot"+std::to_string(getSlotId())+ ".DIG_");
	for(int index(0); index < RESOURCES_PER_BOARD; ++index) {  // DIG_1A .. 4D.  These are first for the default rsrcItem assignment.
		mask = 0; 
		mask += index + getBaseRsrc();
		rMngr.createResourceGroup(baseName+std::to_string((index%4)+1)+(char)('A'+index/4), mask);
        tmsk += mask;
	}
    rMngr.growResourceGroup("RF_CONTROLABLE", tmsk);
    rMngr.growResourceGroup("RF_CONTROL_DIG", tmsk);
    rMngr.growResourceGroup("DIGHB_ALL", tmsk); // All the DIGHB resources, the same for Phx and Xseries.

	Cosmos::BitMask cmsk;
	for(int index(0); index < CHANNELS_PER_BOARD; ++index) {
		mask = 0; 
		mask += index + getBaseRsrc(); // DIG_1..4 for Adapterboard usage
		rMngr.createResourceGroup(baseName+std::to_string(index+1), mask);
        cmsk += mask;
	}
    rMngr.growResourceGroup("DIGHB_CHANS", cmsk); // The primary DIGHB channels.
    cmsk = 0;
    cmsk += getBaseRsrc()+0;
    cmsk += getBaseRsrc()+1; 
    rMngr.growResourceGroup("DIGHB_CHANS_SEG1", cmsk); // The Seg1 DIGHB channels.a
    cmsk = 0;
    cmsk += getBaseRsrc()+2;
    cmsk += getBaseRsrc()+3; 
    rMngr.growResourceGroup("DIGHB_CHANS_SEG2", cmsk); // The Seg2 DIGHB channels.

	Cosmos::BitMask hmm;    // Define names matching jconnectors for usage in RFConnectionMap 
	Cosmos::BitMask dragon;
	Cosmos::BitMask userCoax;
	baseName = "DIGHB"+std::to_string(getSlotId())+"_J";
	mask = 0; 
	mask += getBaseRsrc(); // Create cal ports.
	rMngr.createResourceGroup(baseName+"4", mask);
	mask = 0; 
	mask += 2+getBaseRsrc();
	rMngr.createResourceGroup(baseName+"5", mask);

    unsigned int jconnArray[] = { 13,17,21,25, 12,16,20,24, 11,15,19,23, 10,14,18,22 };
	for(int index(0); index < RESOURCES_PER_BOARD; ++index) {
		mask = 0; 
		mask += index + getBaseRsrc();
		rMngr.createResourceGroup(baseName+std::to_string(jconnArray[index]), mask);
        if ((index % 4) < 2) dragon += mask;
        else                    hmm += mask;
		if (jconnArray[index] & 1) userCoax += mask;
	}
    rMngr.growResourceGroup("RF_CONNMAP_HMM",    hmm);
    rMngr.growResourceGroup("RF_CONNMAP_DRAGON", dragon);
    rMngr.growResourceGroup("RF_USERCOAX",       userCoax);

	_cpin.assignBusToModule(1, _seg1);
	_cpin.assignBusToModule(2, _seg2);

    // Create our rfConfigHelper.  It self registers upon instantiation.
	new XDigHBConfigHelper(getInstrInfo());
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument::hwProbe()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBInstrument::hwProbe(Core::HWContext& hwc)
{
	_cpin.validateJTag(hwc);
	Cosmos::BitMask seg1("0,1,4,5,8,9,12,13"), seg2("2,3,6,7,10,11,14,15");
	seg1.shift(getBaseRsrc());
	seg2.shift(getBaseRsrc());

	_cpin.initBus(0, Cosmos::BitMask::emptyMask());
	_cpin.initBus(1, seg1);
	_cpin.initBus(2, seg2);

	registerRsrcList(seg1 + seg2);
	_state = Instanciated;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument::configFinalize()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBInstrument::configFinalize(Core::HWContext& hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_cpin.isAlive(hwc))
		_state = ConfigError;
	else
		Instrument::configFinalize(hwc, cmode);

	if (isConfigured()) {
		Cosmos::BitMask pollerSegments;
		if (_seg1.isConfigured()) pollerSegments += 1;
		if (_seg2.isConfigured()) pollerSegments += 2;
		_cpin.initializeMirror(hwc, pollerSegments);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBInstrument::powerOnReset()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHBInstrument::powerOnReset(Core::HWContext& hwc)
{
	_cpin.powerOnReset(hwc);
}

