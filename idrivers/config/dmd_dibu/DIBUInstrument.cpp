/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DIBUInstrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/DmdInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/DmdInfrastruc/globals/DmdResourceHelper.h"
#include "utl_support/UTLDMDGlobals.h"
#include "testerbus/manager/InstrumentTable.h"

#include <boost/lexical_cast.hpp>

using namespace LTXC;
using Diamond::DIBUInstrument;

namespace {
	Diamond::InstrumentFactory<DIBUInstrument> DIBUInstrumentFac("LTXC_DMD_DIBU");

	class DibuSimMapper : public Diamond::DmdSimRegMapper {
	public:
		DibuSimMapper() {}
		~DibuSimMapper() {}

		int getMemSize() const { 
			return 0x1000 * 4; } // 4 - 4k sections.

		unsigned int mapToMem(unsigned int raddr, Core::Register &reg) const {
			int addr(raddr & 0x000ffc);
			if (raddr < 0x001000) return addr;          // BI-lo   is 4k-0
			if (raddr < 0x1c0000) return addr + 0x1000; // BI-up   is 4k-1
			if (raddr < 0x1c1000) return addr + 0x2000; // IC main is 4k-2
			return addr + 0x3000; // Remainder is 4k-3
		}

		int getCopyRng(unsigned int baseAddr, int reqSize) const {
			// Force to fit in memory window.
			if (baseAddr >= getMemSize()) return 0;
			int secAddr(baseAddr & 0x0fff); // Section addr in blocks of 4k.
			if (secAddr + reqSize < 0x1000) return reqSize;
			return 0x1000 - secAddr;
		}

	private: // Disallow copies of any kind.
		DibuSimMapper(const DibuSimMapper&);
		DibuSimMapper &operator=(const DibuSimMapper&);
	};

	DibuSimMapper _myMapper;
}

DIBUInstrument::DIBUInstrument(const Core::InstrumentId &id, Core::PciDevice &pci) :
	Instrument(id),
	_regAccess(pci, _myMapper),
	_myBus(_instrInfo, pci, _regAccess.getBus()),
	_board(_instrInfo, _myBus.getInstrBus()),
	_lbrdHandler(0)
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
}

DIBUInstrument::~DIBUInstrument()
{
}

const std::string &DIBUInstrument::getInstallDir() const
{
	return DIBUInstrumentFac.findInstallDir();
}

std::string const &DIBUInstrument::getFactoryName() const
{
	return DIBUInstrumentFac.name();
}

void DIBUInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool DIBUInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void DIBUInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Diamond instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void DIBUInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Diamond instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void DIBUInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void DIBUInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void DIBUInstrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int DIBUInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	int numRsrcs(MAX_CHANNELS_PER_BOARD_DIBUCBIT +
				 MAX_CHANNELS_PER_BOARD_DIBUP5V +
				 MAX_CHANNELS_PER_BOARD_DIBUN5V +
				 MAX_CHANNELS_PER_BOARD_DIBUR5V +
				 MAX_CHANNELS_PER_BOARD_DIBUP12V +
				 MAX_CHANNELS_PER_BOARD_DIBUF24V +
				 MAX_CHANNELS_PER_BOARD_DIBUSPI +
				 MAX_CHANNELS_PER_BOARD_DIBUI2C +
				 MAX_CHANNELS_PER_BOARD_DIBUCAL +
				 MAX_CHANNELS_PER_BOARD_DIBUSYSTRIGIN +
				 MAX_CHANNELS_PER_BOARD_DIBUSYSTRIGOUT);
	return numRsrcs;
}

void DIBUInstrument::hwProbe(Core::HWContext &hwc)
{
        int numRsrcs(getResourceSpaceSize());
	Cosmos::BitMask dmdMsk;  // The DIBU is on the Dmd register bus.
	for (int idx(numRsrcs), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		dmdMsk += jdx;
	_myBus.initBus(dmdMsk);
	registerRsrcList(dmdMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void DIBUInstrument::createSpecialGroups()
{
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	int idx(0);
	//int dibuSlot = slot / 10; // DIBU slots are 9, 19, 29. Dividing by 10 is a convenient way to map them to 0, 1, 2
	// cbits
	for (idx = 0; idx < MAX_CHANNELS_PER_BOARD_DIBUCBIT; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		DMDResourceHelper::createNumberedResourceGroup(idx + 1, slot, MAX_CHANNELS_PER_BOARD_DIBUCBIT, UTL_DMD_CHDESIG_CBIT, chnName, tMsk);
	}

	// power supplies
	tMsk = 0; tMsk += idx++ + getBaseRsrc();
	DMDResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_DIBUP5V, UTL_DMD_CHDESIG_P5, chnName, tMsk);
	tMsk = 0; tMsk += idx++ + getBaseRsrc();
	DMDResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_DIBUN5V, UTL_DMD_CHDESIG_N5, chnName, tMsk);
	tMsk = 0; tMsk += idx++ + getBaseRsrc();
	DMDResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_DIBUR5V, UTL_DMD_CHDESIG_R5, chnName, tMsk);
	tMsk = 0; tMsk += idx++ + getBaseRsrc();
	DMDResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_DIBUP12V, UTL_DMD_CHDESIG_P12, chnName, tMsk);
	tMsk = 0; tMsk += idx++ + getBaseRsrc();
	DMDResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_DIBUF24V, UTL_DMD_CHDESIG_F24, chnName, tMsk);
	// buses
	tMsk = 0; tMsk += idx++ + getBaseRsrc();
	DMDResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_DIBUSPI, UTL_DMD_CHDESIG_SPI, chnName, tMsk);
	tMsk = 0; tMsk += idx++ + getBaseRsrc();
	DMDResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_DIBUI2C, UTL_DMD_CHDESIG_I2C, chnName, tMsk);
	tMsk = 0; tMsk += idx++ + getBaseRsrc();
	DMDResourceHelper::createNumberedResourceGroup(1, slot, MAX_CHANNELS_PER_BOARD_DIBUCAL, UTL_DMD_CHDESIG_CAL, chnName, tMsk);

	for (int idx2 = 0; idx2 < MAX_CHANNELS_PER_BOARD_DIBUSYSTRIGIN; ++idx2) {
	    tMsk = 0; tMsk += idx++ + getBaseRsrc();
	    DMDResourceHelper::createNumberedResourceGroup(idx2 + 1, slot, MAX_CHANNELS_PER_BOARD_DIBUSYSTRIGIN, UTL_DMD_CHDESIG_IN, chnName, tMsk);
	}
	for (int idx2 = 0; idx2 < MAX_CHANNELS_PER_BOARD_DIBUSYSTRIGOUT; ++idx2) {
	    tMsk = 0; tMsk += idx++ + getBaseRsrc();
	    DMDResourceHelper::createNumberedResourceGroup(idx2 + 1, slot, MAX_CHANNELS_PER_BOARD_DIBUSYSTRIGOUT, UTL_DMD_CHDESIG_OUT, chnName, tMsk);
	}

	// Create un-numbered pre-defined names for resources's.
	// cbits
	tMsk = 0; idx = 0;
	for (; idx < MAX_CHANNELS_PER_BOARD_DIBUCBIT; ++idx) tMsk += idx + getBaseRsrc();
	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_CBIT, tMsk);
	DMDResourceHelper::growResourceGroup(UTL_DMD_HWTYPE_DIBUCBIT, tMsk);
	// power supplies
	tMsk = 0; tMsk +=   idx + getBaseRsrc();
	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_P5, tMsk);
	DMDResourceHelper::growResourceGroup(UTL_DMD_HWTYPE_DIBUP5V, tMsk);
	tMsk = 0; tMsk += ++idx + getBaseRsrc();
	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_N5, tMsk);
	DMDResourceHelper::growResourceGroup(UTL_DMD_HWTYPE_DIBUN5V, tMsk);
	tMsk = 0; tMsk += ++idx + getBaseRsrc();
	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_R5, tMsk);
	DMDResourceHelper::growResourceGroup(UTL_DMD_HWTYPE_DIBUR5V, tMsk);
	tMsk = 0; tMsk += ++idx + getBaseRsrc();
	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_P12, tMsk);
	DMDResourceHelper::growResourceGroup(UTL_DMD_HWTYPE_DIBUP12V, tMsk);
	tMsk = 0; tMsk += ++idx + getBaseRsrc();
	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_F24, tMsk);
	DMDResourceHelper::growResourceGroup(UTL_DMD_HWTYPE_DIBUF24V, tMsk);
	tMsk = 0; tMsk += ++idx + getBaseRsrc();
	// buses
	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_SPI, tMsk);
	DMDResourceHelper::growResourceGroup(UTL_DMD_HWTYPE_DIBUSPI, tMsk);
	tMsk = 0; tMsk += ++idx + getBaseRsrc();
	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_I2C, tMsk);
	DMDResourceHelper::growResourceGroup(UTL_DMD_HWTYPE_DIBUI2C, tMsk);
	tMsk = 0; tMsk += ++idx + getBaseRsrc();
	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_CAL, tMsk);
	DMDResourceHelper::growResourceGroup(UTL_DMD_HWTYPE_DIBUCAL, tMsk);
	// And then assure the LbrdBus has it's resource assigned to the LbrdHandler.
	if (_lbrdHandler)
		_board.getLbrdIf().regBus().assignRsrcId(_lbrdHandler->getRsrcId());
}

void DIBUInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}

void DIBUInstrument::instantiateDependencies(Core::InstrumentConfig::ConfigMode mode, Core::InstrumentIDMap const &/*simInstrIDs*/)
{
	// Install our associate LoadBoardHandler in next available LoadBoard slot.
	Cosmos::BitMask lbrdSlots("240-255"); // LoadBoard Slot area.
	int base(lbrdSlots.first());
	lbrdSlots -= Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots();
	if (!lbrdSlots.any())
		COSMOS_THROW(Cosmos::RuntimeError, "DIBUInstrument::instantiateDependencies ",
					 ("Cannot find a slot number for "+LoadBoardHandler::getDefaultId().getFullName()));

	// Create the loadboard handled and register to the the Instument table.
	_lbrdHandler = new LoadBoardHandler(_board.getLbrdIf());

	std::ostringstream indexName;
	indexName << "LBRD_ITEM" << (lbrdSlots.first() - base);
	_lbrdHandler->registerIndexName(indexName.str());

	Core::TesterBus::InstrumentTable::getInstrumentTable().add(lbrdSlots.first(), _lbrdHandler);
	_board.setLbrdHandler(*_lbrdHandler);
}
