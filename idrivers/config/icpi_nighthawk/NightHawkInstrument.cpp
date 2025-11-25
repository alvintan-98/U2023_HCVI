/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "NightHawkInstrument.h" // 1st include to assure can compile standalone.
#include "config/icpi_nighthawk/NightHawkGlobals.h"
#include "config/infrastructures/PhxInfrastruc/independent/ICpiInstFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "testerbus/manager/InstrumentTable.h"

#include "config/infrastructures/DmdInfrastruc/globals/DmdResourceHelper.h"

// Include NightHawk register definitions.
#define INSTALL_REGTABLE 1
#include "registers/CPIN_ONLY.h"
//#include "registers/NIGHTHAWK.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using ICpiSupport::NightHawkInstrument;

namespace {

	void installNhkNRegs(LTXC::XDB::RegisterTable *tbl) {
		LTXC::XDB::RegisterTable &myRegs = tbl->addLevel("NHK");
		myRegs.add(new LTXC::XDB::RegisterInfo("FPGA_DMA_CTRL",  0x104, 0, 0xffffffffL));
		myRegs.add(new LTXC::XDB::RegisterInfo("FPGA_DMA_SADDR", 0x200, 0, 0xffffffffL));
		myRegs.add(new LTXC::XDB::RegisterInfo("FPGA_DMA_LEN",   0x204, 0, 0xffffffffL));
		myRegs.add(new LTXC::XDB::RegisterInfo("AWG_DATA_PORT",  0x208, 0, 0xffffffffL));
		myRegs.add(new LTXC::XDB::RegisterInfo("DIG_DATA_PORT",  0x20c, 0, 0xffffffffL));

		CPIN_ONLY::SEG1::installRegTable(tbl);
	}

	enum {
		NightHawk_ChanTypePerInstrument = 4 // * 3 for RF/AWG/DIG
	};
	const std::string NightHawk_RfGroup  = "NHK_RFPorts";
	const std::string NightHawk_AwgGroup = "NHK_AWGs"; 
	const std::string NightHawk_DigGroup = "NHK_DIGs";
	const std::string NightHawk_RfBase   = "RFNH";
	const std::string NightHawk_AwgBase  = "AWGNH";
	const std::string NightHawk_DigBase  = "DIGNH";
//	const std::string NightHawk_Base     = "NIGHTHAWK";

	Phoenix::ICpi::InstrumentFactory<NightHawkInstrument> NHawkIFac("LTXC_NIGHTHAWK");

    XDB::RegisterTable &nhawkReg1() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("NHK_Seg1", installNhkNRegs);
        return *instance;
    }
}

//--------------------------------------------------------------------------------------------------------
NightHawkInstrument::NightHawkCPIn::NightHawkCPIn(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pFab):
    CPInModule(iInfo, pFab)
{
}

//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------
NightHawkInstrument::NightHawkInstrument(Core::InstrumentId const &id, Phoenix::ClaimablePciDevice &pci,
										 const Phoenix::ClaimablePciDevice::PciMap &pMap):
	Instrument(id),
	_pciFrontEnd(_instrInfo, pci, pMap),
	_myBus(_instrInfo, _pciFrontEnd.getFabric()),
	_board   (_instrInfo, *_myBus.getRegBuses()[1], _pciFrontEnd.getLcrfLoadPort()),
	_srcMod  (_instrInfo, "SrcMod"   , 0x900, 0x02, 0x03, 0x03, 1),
	_rcvMod  (_instrInfo, "RcvMod"   , 0xA00, 0x02, 0x03, 0x03, 1),
	_synMod  (_instrInfo, "SynMod"   , 0xB00, 0x15, 0x16, 0x17, 2),
	_digMod  (_instrInfo, "DigMod"   , 0xC00, 0x02, 0x03, 0x04, 3),
	_awgMod  (_instrInfo, "AwgMod"   , Phoenix::CpiIdEep::AdapterId,    &_myBus),
	_clkMod  (_instrInfo, "ClkMod"   , Phoenix::CpiIdEep::InterposerId, &_myBus),
	_ledMod  (_instrInfo, "LedMod"   , Phoenix::CpiIdEep::FlyoverId,    &_myBus),
	_basMod  (_instrInfo, "BasMod"   , Phoenix::CpiIdEep::BaseId,       &_myBus)
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_pciFrontEnd);
	registerModule(_board); //This is the Nighthawk Box
    registerModule(_srcMod);
    registerModule(_rcvMod);
    registerModule(_digMod);
    registerModule(_synMod);
    registerModule(_awgMod);
    registerModule(_clkMod);
    registerModule(_ledMod);
    registerModule(_basMod); //This is the baseboard

	//Fill in the JTag device chain objects of the PCB.
	Core::JTagPort &jtag1(_myBus.getJTagPort("JTag2_0"));
	_board.setJTagDev(new Core::JTagDevice(jtag1, _board.getName(), 1, _board.getJTagDevControl()));

	Core::SPI_FlashX25 *dataFlash(static_cast<Core::SPI_FlashX25*>(_myBus.findEeprom("Data")));
	if (dataFlash) {
		dataFlash->expandSize(0x1000000, 256); // NightHawk uses 16Meg Flash.
		dataFlash->setSpeed(10); // However it has messed up the SPI so must limit to 10MBit/sec.
	}

    Phoenix::CpiRegBus &seg2(static_cast<Phoenix::CpiRegBus&>(_myBus.getRegBuses()[2]->wrappedBus()));
    seg2.setSegBusActive(false); // Nothing connected to Seg2 bus.

	// After all completion of all sections/segments finalize the Construction.
    _myBus.mergeSegRegTbl(1, nhawkReg1());

    _pciFrontEnd.finalizeConstruction(_myBus.allocateSpiPort(2));
    _myBus.finalizeConstruction(0);
}

NightHawkInstrument::~NightHawkInstrument()
{
}

//--------------------------------------------------------------------------------------------------------
const std::string &NightHawkInstrument::getInstallDir() const
{
	return NHawkIFac.findInstallDir();
}

std::string const &NightHawkInstrument::getFactoryName() const
{
	return NHawkIFac.name();
}

void NightHawkInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool NightHawkInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_pciFrontEnd.checkAndClearStatus(estat));
	err |= _myBus.checkAndClearStatus(estat);
	err |= _board.checkAndClearStatus(estat);
	return err;
}

//--------------------------------------------------------------------------------------------------------
void NightHawkInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// NightHawk must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void NightHawkInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// NightHawk must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void NightHawkInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void NightHawkInstrument::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void NightHawkInstrument::identifyUnisonIDrivers()
{
}

int NightHawkInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return 
		(NightHawk_ChanTypePerInstrument * 3)
		+ 1;  // include + CPIxSeg1 dummy resource.
}

//--------------------------------------------------------------------------------------------------------
void NightHawkInstrument::hwProbe(Core::HWContext &hwc)
{
    _myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

	Cosmos::BitMask brdMsk;  // The NightHawk FPGA is connected to Segment1 of CPIn space
	Cosmos::BitMask segDmy, segBase;

	// Allocate all defined resources's as they all exist when the NightHawk exists.
	int jdx(getBaseRsrc());
	segBase += getBaseRsrc();
	for (int idx(NightHawk_ChanTypePerInstrument*3); --idx >= 0; ++jdx) brdMsk += jdx; // n channels
	segDmy += jdx;			// Use 1 dummy Rsrc for Seg2 access.

	Cosmos::BitMask seg1Base; // Currently CPIn Seg1 strapped for Global Only resource.
	seg1Base += getBaseRsrc(); //  SW needs to handle channel access.  Please fix NGH FPGA to use Resources.
    _myBus.initBus(0, Cosmos::BitMask::emptyMask());
    _myBus.initBus(1, brdMsk, seg1Base);
    _myBus.initBus(2, segDmy);

	Core::TesterBus::InstrumentTable::getInstrumentTable().setLabel(BOARD_NAME_NIGHTHAWK, getInstrTypeInfo().getSlotList());
	registerRsrcList(brdMsk + segDmy);

	_state = Instanciated;
#if 0
	bool srcModExists(_srcMod.validId(hwc));
	printf("*** %d ***\n", srcModExists);
#endif
}

// Create the special Resource Groups for the instrument.
void NightHawkInstrument::createSpecialGroups()
{
	// Create Unison resource names which match the AdapterBoard naming convention.
         Cosmos::BitMask tMsk;

#if 1
	int slot = getSlotId();
	std::string chnName;

	for (int idx(0); idx < NightHawk_ChanTypePerInstrument; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		Diamond::DMDResourceHelper::createNumberedResourceGroup(idx + 1, slot, NightHawk_ChanTypePerInstrument, "RF", chnName, tMsk);
        //printf("NightHawkInstrument created numbered resource group with chan name %s\n", chnName.c_str());
	}

	tMsk = 0;
	for (int idx(0); idx < NightHawk_ChanTypePerInstrument; ++idx)
		tMsk += idx + getBaseRsrc();
	Diamond::DMDResourceHelper::growResourceGroup(slot, "RF", tMsk);
	Diamond::DMDResourceHelper::growResourceGroup("RFNH", tMsk);

	for (int idx(0); idx < NightHawk_ChanTypePerInstrument; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		Diamond::DMDResourceHelper::createNumberedResourceGroup(idx + 1, slot, NightHawk_ChanTypePerInstrument, "AWG", chnName, tMsk);
        //printf("NightHawkInstrument created numbered resource group with chan name %s\n", chnName.c_str());
	}

	tMsk = 0;
	for (int idx(0); idx < NightHawk_ChanTypePerInstrument; ++idx)
		tMsk += idx + getBaseRsrc();
	Diamond::DMDResourceHelper::growResourceGroup(slot, "AWG", tMsk);
	Diamond::DMDResourceHelper::growResourceGroup("AWGNH", tMsk);
    
	for (int idx(0); idx < NightHawk_ChanTypePerInstrument; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		Diamond::DMDResourceHelper::createNumberedResourceGroup(idx + 1, slot, NightHawk_ChanTypePerInstrument, "DIG", chnName, tMsk);
        //printf("NightHawkInstrument created numbered resource group with chan name %s\n", chnName.c_str());
	}

	tMsk = 0;
	for (int idx(0); idx < NightHawk_ChanTypePerInstrument; ++idx)
		tMsk += idx + getBaseRsrc();
	Diamond::DMDResourceHelper::growResourceGroup(slot, "DIG", tMsk);
	Diamond::DMDResourceHelper::growResourceGroup("DIGNH", tMsk);

	for (int idx(0); idx < 2; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		Diamond::DMDResourceHelper::createNumberedResourceGroup(idx + 1, slot, 2, "clock", chnName, tMsk);
        //printf("NightHawkInstrument created numbered resource group with chan name %s\n", chnName.c_str());
	}

	tMsk = 0;
	for (int idx(0); idx < 2; ++idx)
		tMsk += idx + getBaseRsrc();
	Diamond::DMDResourceHelper::growResourceGroup(slot, "clock", tMsk);
	Diamond::DMDResourceHelper::growResourceGroup("RFNHCLK", tMsk);

#else

	// First find our relative index incase multiple NightHawk options exist.
	const Cosmos::BitMask &slotList(getInstrTypeInfo().getSlotList());
	int relOffs(slotList.deltaBits(slotList.first(), getSlotId()));
	relOffs *= NightHawk_ChanTypePerInstrument;

	Core::ResourceManager &rmgr(Core::ResourceManager::Reference());

	Cosmos::BitMask rfGrp, awgGrp, digGrp, portMask;
	for (int idx(0), rsrcIdx(getBaseRsrc()); idx < NightHawk_ChanTypePerInstrument; ++idx, ++rsrcIdx) {
		portMask = 0; portMask += rsrcIdx;    rfGrp  += rsrcIdx; 
		rmgr.createResourceGroup(makeName(NightHawk_RfBase,idx+relOffs+1),  portMask);
		portMask = 0; portMask += rsrcIdx +4; awgGrp += rsrcIdx +4; 
		rmgr.createResourceGroup(makeName(NightHawk_AwgBase,idx+relOffs+1), portMask);
		portMask = 0; portMask += rsrcIdx +8; digGrp += rsrcIdx +8; 
		rmgr.createResourceGroup(makeName(NightHawk_DigBase,idx+relOffs+1), portMask);
	}
	// Establish our named module resource information.
	_board.setRsrcList(rfGrp + awgGrp + digGrp);

	// Build up mask of all NightHawk ports (across all instances).
	rfGrp  |= rmgr.getResourceId(NightHawk_RfGroup.c_str()).getMask();
	rmgr.createResourceGroup(NightHawk_RfGroup, rfGrp);
	awgGrp |= rmgr.getResourceId(NightHawk_AwgGroup.c_str()).getMask();
	rmgr.createResourceGroup(NightHawk_AwgGroup, awgGrp);
	digGrp |= rmgr.getResourceId(NightHawk_DigGroup.c_str()).getMask();
	rmgr.createResourceGroup(NightHawk_DigGroup, digGrp);
        tMsk = 0;
        tMsk += getBaseRsrc(); // dummy set
        rmgr.growResourceGroup(NightHawk_RfBase, tMsk);
#endif


}

void NightHawkInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;

	// All our FPGA's are setup, start the statusMirror/Poller.
	_myBus.initializeMirror(hwc, Cosmos::BitMask(_board.isConfigured()?"1":""));
}

void NightHawkInstrument::powerOnReset(Core::HWContext &hwc)
{
	_myBus.powerOnReset(hwc);
}

//----------------------------------------------------------------------------
