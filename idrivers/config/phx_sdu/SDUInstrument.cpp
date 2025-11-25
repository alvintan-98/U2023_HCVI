/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "SDUInstrument.h" // Assure can compile standalone.
#include "SDUGlobals.h"
#include "SduPowerIta.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoardHandler.h"
#include "SduLbrdEventBus.h"


// Include SDU register definitions.
#define INSTALL_REGTABLE 1
#include "registers/SDU.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using Phoenix::SDUInstrument;

namespace {
	Phoenix::InstrumentFactory<SDUInstrument> SDUInstrumentFac("LTXC_PHX_SDU");
	Phoenix::InstrumentFactory<SDUInstrument> SDUInstrumentFac2("LTXC_SDU");
	Phoenix::InstrumentFactory<SDUInstrument> SDU2InstrumentFac("LTXC_PHX_SDU2");
}


static XDB::RegisterTable &sduReg1()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("SDU_Seg1", SDU::SEG1::installRegTable);

	return *instance;
}


// Modeled after sapphire/hw/instrument/TestHeadIf/src/config/TestHeadIf.cpp
SDUInstrument::SDUInstrument(Core::InstrumentId const &id, Phoenix::InstrumentPciFabric &pci):
	Instrument(id),
	_myBus(_instrInfo, pci),
	_board(_instrInfo, *_myBus.getRegBuses()[1]),
	_lbrdHandler(0),
	_idFixer(_myBus.idEeprom())
{
	registerCore(_myBus, (atoi(id.variationId().c_str()) < 10) ? _idFixer : _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	//Fill in the JTag device chain objects of the PCB.
	Core::JTagPort &jtagA0(_myBus.getJTagPort("JTag1_0"));
	Core::JTagPort &jtagA1(_myBus.getJTagPort("JTag1_1"));
	_board.setJTagDev(new Core::JTagDevice(jtagA1, _board.getName(), 1, _board.getJTagDevControl()));

	CpiRegBus &seg2(static_cast<CpiRegBus&>(_myBus.getRegBuses()[2]->wrappedBus()));
	seg2.setSegBusActive(false); // Nothing connected to Seg2 bus.

	_myBus.mergeSegRegTbl(1, sduReg1());	// SDU registers only on Seg1, others are CPIn internals.

	// Register the LbrdEventBus capabilities.
	SduLbrdEventBus::registerToLink(_myBus.getEventLink());

	// After all completion of all sections/segments finalize the Construction.
	_myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
		(new Core::JTagDevice(jtagA0, "CPIn", 1, _myBus.getJTagDevControl()));

	_board.finalizeConstruction();
}

SDUInstrument::~SDUInstrument()
{
}

const std::string &SDUInstrument::getInstallDir() const
{
	// no need to distinguish both instr which have the same install dir.
	return SDUInstrumentFac.findInstallDir();
}

const std::string &SDUInstrument::getTypeName() const
{
    return SDUInstrumentFac.name();
}

std::string const &SDUInstrument::getFactoryName() const
{
	//return (atoi(getInstrInfo().getId().variationId().c_str()) < 10) ? SDUInstrumentFac.name() : SDU2InstrumentFac.name();
	return SDUInstrumentFac.name(); // SPR 160529
}

void SDUInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool SDUInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void SDUInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// SDU must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void SDUInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// SDU must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void SDUInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void SDUInstrument::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
	new SduPower(_instrInfo.accessTypeInfo());

	_lbrdHandler->instantiateDrivers();
}

void SDUInstrument::identifyUnisonIDrivers()
{

	LoadBoardHandler::identifyUnisonIDrivers();
}

//---------------------------------------------------------------------------------
int SDUInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	int numRsrcs(0); // Need to account for full space used in the hwProbe, otherwise strange errors can occur.
    numRsrcs = ((MAX_CHANNELS_PER_BOARD_SDUCBIT + 
                 MAX_CHANNELS_PER_BOARD_SDUPS + 7) & ~7);
	numRsrcs+= ((MAX_CHANNELS_PER_BOARD_SDUABUS + 7) & ~7);
	numRsrcs+= ((MAX_CHANNELS_PER_BOARD_SDUSYNC + 
                 MAX_CHANNELS_PER_BOARD_SDUSTP + 
                 MAX_CHANNELS_PER_BOARD_SDUTMU + 7) & ~7);
	numRsrcs+= ((MAX_CHANNELS_PER_BOARD_SDUI2CID +
                 MAX_CHANNELS_PER_BOARD_SDUI2C   +
                 MAX_CHANNELS_PER_BOARD_SDUSPI   +
                 MAX_CHANNELS_PER_BOARD_SDUIO    +
                 MAX_CHANNELS_PER_BOARD_SDUCAL   + 7) & ~7);
	return numRsrcs;
}

void SDUInstrument::hwProbe(Core::HWContext &hwc)
{
	_myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.
	Cosmos::BitMask seg1Msk;  // The SDU FPGA is connected to Segment1 of CPIn space
	Cosmos::BitMask seg1Base; // It only contains 1 base resource the others are SW handled.

	// Allocate all defined resources's as they all exist when the SDU exists.
	//  The loadboard will handle what is actually used.
                                                                    // Start groups on mod 8 boundaries
	int jdx(getBaseRsrc());
	for (int idx(MAX_CHANNELS_PER_BOARD_SDUCBIT);  --idx >= 0; ++jdx) seg1Msk += jdx; // 000 - 127 128 cbits
	for (int idx(MAX_CHANNELS_PER_BOARD_SDUPS);    --idx >= 0; ++jdx) seg1Msk += jdx; // 128 - 134 7 Power
	while (jdx % 8)
		++jdx;
	for (int idx(MAX_CHANNELS_PER_BOARD_SDUABUS);  --idx >= 0; ++jdx) seg1Msk += jdx; // 136 - 139 4 Analog Bus
	while (jdx % 8)
		++jdx;
	for (int idx(MAX_CHANNELS_PER_BOARD_SDUSYNC);  --idx >= 0; ++jdx) seg1Msk += jdx; // 144 - 145 2 EventBus
	for (int idx(MAX_CHANNELS_PER_BOARD_SDUSTP);   --idx >= 0; ++jdx) seg1Msk += jdx; // 146 - 147 2 ScopeSync
	for (int idx(MAX_CHANNELS_PER_BOARD_SDUTMU);   --idx >= 0; ++jdx) seg1Msk += jdx; // 148 - 150 3 TMU
	while (jdx % 8)
		++jdx;
	for (int idx(MAX_CHANNELS_PER_BOARD_SDUI2CID); --idx >= 0; ++jdx) seg1Msk += jdx; // 152 IDPROM I2C
	for (int idx(MAX_CHANNELS_PER_BOARD_SDUI2C);   --idx >= 0; ++jdx) seg1Msk += jdx; // 153 User I2C
	for (int idx(MAX_CHANNELS_PER_BOARD_SDUSPI);   --idx >= 0; ++jdx) seg1Msk += jdx; // 154 SPI
	for (int idx(MAX_CHANNELS_PER_BOARD_SDUIO);  --idx >= 0; ++jdx) seg1Msk += jdx; // 155 RegBus same as GPIO
	for (int idx(MAX_CHANNELS_PER_BOARD_SDUCAL);   --idx >= 0; ++jdx) seg1Msk += jdx; // 156 DCCAL
	// std::cout << "SDUInstrument::hwProbe seg1Msk " << seg1Msk << std::endl;

	seg1Base += getBaseRsrc();	// Seg1 has a global resource setup.
	_myBus.initBus(0, Cosmos::BitMask::emptyMask());
	_myBus.initBus(1, seg1Msk, seg1Base);
	_myBus.initBus(2, Cosmos::BitMask::emptyMask()); // Seg2 is disabled.

	registerRsrcList(seg1Msk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void SDUInstrument::createSpecialGroups()
{
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;

	int jdx(0);
	// 128 CBIT Outputs and Inputs
	for (; jdx < MAX_CHANNELS_PER_BOARD_SDUCBIT; ++jdx) {
		tMsk = 0; tMsk += jdx + getBaseRsrc();
		PHXResourceHelper::createNumberedResourceGroup(jdx + 1, slot, MAX_CHANNELS_PER_BOARD_SDUCBIT, UTL_PHX_CHDESIG_CBIT, chnName, tMsk);
	}
	while (jdx % 8)
		++jdx;

	// 1 each for the 7 power supplies
	tMsk = 0; tMsk +=   jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_SDUP5V,  UTL_PHX_CHDESIG_P5,  chnName, tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_SDUN5V,  UTL_PHX_CHDESIG_N5,  chnName, tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_SDUR5V,  UTL_PHX_CHDESIG_R5,  chnName, tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_SDUP12V, UTL_PHX_CHDESIG_P12, chnName, tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_SDUP15V, UTL_PHX_CHDESIG_P15, chnName, tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_SDUN15V, UTL_PHX_CHDESIG_N15, chnName, tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_SDUP48V, UTL_PHX_CHDESIG_P48, chnName, tMsk);
	while (jdx % 8)
		++jdx;

	// 4 Analog Bus
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_SDUABUS; ++idx, ++jdx) {
		tMsk = 0; tMsk += jdx + getBaseRsrc();
		PHXResourceHelper::createNumberedResourceGroup(idx + 1, slot, MAX_CHANNELS_PER_BOARD_SDUABUS, UTL_PHX_CHDESIG_ABUS, chnName, tMsk);
	}
	while (jdx % 8)
		++jdx;

	// 2 Event Bus
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_SDUSYNC; ++idx, ++jdx) {
		tMsk = 0; tMsk += jdx + getBaseRsrc();
		PHXResourceHelper::createNumberedResourceGroup(idx + 1, slot, MAX_CHANNELS_PER_BOARD_SDUSYNC, UTL_PHX_CHDESIG_SYNC, chnName, tMsk);
	}
	// 2 Scope Test Point
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_SDUSTP; ++idx, ++jdx) {
		tMsk = 0; tMsk += jdx + getBaseRsrc();
		PHXResourceHelper::createNumberedResourceGroup(idx + 1, slot, MAX_CHANNELS_PER_BOARD_SDUSTP, UTL_PHX_CHDESIG_STP, chnName, tMsk);
	}
	// 3 TMU
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_SDUTMU; ++idx, ++jdx) {
		tMsk = 0; tMsk += jdx + getBaseRsrc();
		PHXResourceHelper::createNumberedResourceGroup(idx + 1, slot, MAX_CHANNELS_PER_BOARD_SDUTMU, UTL_PHX_CHDESIG_TMU, chnName, tMsk);
	}
	while (jdx % 8)
		++jdx;

	// 1 each for IDPROM I2C, User I2C, SPI, RegBus, DC Calibration Bus
	tMsk = 0; tMsk +=   jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_SDUI2CID, UTL_PHX_CHDESIG_I2CID, chnName, tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_SDUI2C,   UTL_PHX_CHDESIG_I2C,   chnName, tMsk);
	PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_SDUI2C,    RSC_GRP_SDUI2C,  		 chnName, tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_SDUSPI,   UTL_PHX_CHDESIG_SPI,   chnName, tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_SDUIO,    UTL_PHX_CHDESIG_IO,    chnName, tMsk);
	PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_SDUIO,    RSC_GRP_SDUIO,  		 chnName, tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_SDUCAL,   UTL_PHX_CHDESIG_CAL,   chnName, tMsk);

	// Create un-numbered pre-defined names for resources's.
	// 128 CBIT Outputs and Inputs
	tMsk = 0;
	jdx = 0;
	for (; jdx < MAX_CHANNELS_PER_BOARD_SDUCBIT; ++jdx) tMsk += jdx + getBaseRsrc();
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_CBIT, tMsk);
	PHXResourceHelper::growResourceGroup( "SDUCBIT", tMsk);

	// 7 Power Supplies
	tMsk = 0;
	while (jdx % 8)
		++jdx;
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_SDUPS; ++idx, ++jdx) tMsk += jdx + getBaseRsrc();
	PHXResourceHelper::growResourceGroup(RSC_GRP_SDUPS, tMsk);
	PHXResourceHelper::growResourceGroup("LdBrdPower", tMsk);
	PHXResourceHelper::growResourceGroup( "SDUPS", tMsk);

	// 1 each for the 7 power supplies
	jdx = MAX_CHANNELS_PER_BOARD_SDUCBIT;
	tMsk = 0; tMsk +=   jdx + getBaseRsrc(); PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_P5,  tMsk); // Power Supply 5V
	PHXResourceHelper::growResourceGroup( "SDUP5V", tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_N5,  tMsk); // Power Supply -5V
	PHXResourceHelper::growResourceGroup( "SDUN5V", tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_R5,  tMsk); // Power Supply 5VR
	PHXResourceHelper::growResourceGroup( "SDUR5V", tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_P12, tMsk); // Power Supply 12V
	PHXResourceHelper::growResourceGroup( "SDUP12V", tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_P15, tMsk); // Power Supply 15V
	PHXResourceHelper::growResourceGroup( "SDUP15V", tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_N15, tMsk); // Power Supply -15V
	PHXResourceHelper::growResourceGroup( "SDUN15V", tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_P48, tMsk); // Power Supply 48V
	PHXResourceHelper::growResourceGroup( "SDUP48V", tMsk);

	// 4 Analog Bus
	tMsk = 0;
	while (jdx % 8)
		++jdx;
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_SDUABUS; ++idx, ++jdx) tMsk += jdx + getBaseRsrc();
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_ABUS, tMsk);
	PHXResourceHelper::growResourceGroup( "SDUABUS", tMsk);

	// 2 Event Bus
	tMsk = 0;
	while (jdx % 8)
		++jdx;
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_SDUSYNC; ++idx, ++jdx) tMsk += jdx + getBaseRsrc();
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_SYNC, tMsk);
	PHXResourceHelper::growResourceGroup( "SDUSYNC", tMsk);

	// 2 Scope Test Point
	tMsk = 0;
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_SDUSTP; ++idx, ++jdx) tMsk += jdx + getBaseRsrc();
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_STP, tMsk);
	PHXResourceHelper::growResourceGroup( "SDUSTP", tMsk);

	// 3 TMU
	tMsk = 0;
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_SDUTMU; ++idx, ++jdx) tMsk += jdx + getBaseRsrc();
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_TMU, tMsk);
	PHXResourceHelper::growResourceGroup( "SDUTMU", tMsk);

	while (jdx % 8)
		++jdx;
	// 1 each for IDPROM I2C, User I2C, SPI, RegBus, DC Calibration Bus
	tMsk = 0; tMsk +=   jdx + getBaseRsrc(); PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_I2CID, tMsk); // IDPROM I2C
	PHXResourceHelper::growResourceGroup( "SDUI2CID", tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_I2C,   tMsk); // User I2C
	PHXResourceHelper::growResourceGroup(slot, RSC_GRP_SDUI2C,  	 tMsk); // RegBus
	PHXResourceHelper::growResourceGroup( "SDUI2C", tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_SPI,   tMsk); // SPI
	PHXResourceHelper::growResourceGroup( "SDUSPI", tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_IO,  tMsk); // RegBus
	PHXResourceHelper::growResourceGroup(slot, RSC_GRP_SDUIO,  	 tMsk); // RegBus
	PHXResourceHelper::growResourceGroup( "SDUIO", tMsk);
	tMsk = 0; tMsk += ++jdx + getBaseRsrc(); PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_CAL,   tMsk); // DC Calibration Bus
	PHXResourceHelper::growResourceGroup( "SDUCAL", tMsk);

	// Lastly establish our named module resource information.
	_board.setRsrcList(_myBus.getSegBusMask(1));
	// And then assure the LbrdBus has it's resource assigned to the LbrdHandler.
	if (_lbrdHandler)
		_board.getLbrdIf().regBus().assignRsrcId(_lbrdHandler->getRsrcId());
}

void SDUInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;

	// All our FPGA's are setup, start the statusMirror/Poller.
	Cosmos::BitMask pollerSegments;
	if (_board.isConfigured()) pollerSegments += 1;
	_myBus.initializeMirror(hwc, pollerSegments);
}

void SDUInstrument::instantiateDependencies(Core::InstrumentConfig::ConfigMode mode, Core::InstrumentIDMap const &/*simInstrIDs*/)
{
	// Install our associate LoadBoardHandler in next available LoadBoard slot.
	Cosmos::BitMask lbrdSlots("240-255"); // LoadBoard Slot area.
	int base(lbrdSlots.first());
	lbrdSlots -= Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots();
	if (!lbrdSlots.any())
		COSMOS_THROW(Cosmos::RuntimeError, "SDUInstrument::instantiateDependencies ",
					 ("Cannot find a slot number for "+LoadBoardHandler::getDefaultId().getFullName()));

	// Create the loadboard handled and register to the the Instument table.
	_lbrdHandler = new LoadBoardHandler(_board.getLbrdIf());

	std::ostringstream indexName;
	indexName << "LBRD_ITEM" << (lbrdSlots.first() - base);
	_lbrdHandler->registerIndexName(indexName.str());

	Core::TesterBus::InstrumentTable::getInstrumentTable().add(lbrdSlots.first(), _lbrdHandler);
	_board.setLbrdHandler(*_lbrdHandler);
}

SDUInstrument::IdFixer::IdFixer(Core::IdEeprom &id):
	IdEeprom(new Core::EepromSection(Core::Eeprom::getNullEeprom())),
	_parent(id) // We exist as an IdEeprom to shadow and access our parent, not to sub-class it.
{
}

SDUInstrument::IdFixer::~IdFixer()
{
}

void SDUInstrument::IdFixer::registerId(Core::InstrumentId &id)
{
	_parent.registerId(id);
	IdEeprom::registerId(id);
	Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
	_fixId(hwc);					// Parent must always be PHX_SDU
}

void SDUInstrument::IdFixer::updateEepromInfo(Core::HWContext &hwc, const Core::InstrumentId &id)
{
	// Step1:: When determined there a legacy releases (SDU)  we will
	//  update Eeprom to "PHX_SDU".
	Core::InstrumentId localId(id); // Make copy of given ID.
	if (id.partName() == "SDU") {
	Core::InstrumentId::Updater updater(localId);
		updater.setPartName("PHX_SDU");
	}
	_parent.updateEepromInfo(hwc, localId); // Have the parent update the eeprom and parentId.
	_fixId(hwc);					// Parent must always be PHX_SDU
}

bool SDUInstrument::IdFixer::updateInstrId(Core::HWContext &hwc)
{
bool readOk(_parent.updateInstrId(hwc)); // Have the parent read the eeprom and update the ID.
	if (readOk) _fixId(hwc);		// Parent must always be PHX_SDU
	return readOk;
}

// Step2:: When determined all the hardware instrument ID"s are updated to PHX_SDU
//   the following code can be removed.  This is atleast 1 year after step1 is removed.
void SDUInstrument::IdFixer::_fixId(Core::HWContext &hwc)
{
	if (_parent.getId().partName() == "SDU") { // Parent must always be PHX_SDU
		Core::InstrumentId::Updater updater(getParentId());
		updater.setPartName("PHX_SDU");
		_parent.updateEepromInfo(hwc, getParentId());  // write to Eeprom PHX_SDU instead of SDU
	}
}



//------------------------------------------------------------------
