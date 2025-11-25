/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "DCTMInstrument.h" // 1st include to assure can compile standalone.
#include "DCTMGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include <boost/lexical_cast.hpp>

#define INSTALL_REGTABLE 1
#include "registers/DCTM.h"

using namespace LTXC;
using Xseries::DCTMInstrument;

namespace {
	Xseries::InstrumentFactory<DCTMInstrument> DCTMInstrumentFac("LTXC_DCTM");

#if 0
	const XDB::RegisterTable &DigBig(XSeries_DCTM::BIG::installRegTable(*new XDB::RegisterTable(true, "DCTM_Big")));
#else
	const XDB::RegisterTable DigBig("DCTM_Big", XSeries_DCTM::BIG::installRegTable, true);
#endif
}

DCTMInstrument::DCTMInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
	Instrument(id),
    // This is a big bus-only instrument.  Ignore the passed-in huge bus arg, if any.
	_myBus(_instrInfo, bigBus, 0),
	_board(_instrInfo, _myBus.getBigBus()),
	_audio(_instrInfo, _myBus.getBigBus())
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);
	registerModule(_audio);

	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(DigBig);

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
}

DCTMInstrument::~DCTMInstrument()
{
}

const std::string &DCTMInstrument::getInstallDir() const
{
	return DCTMInstrumentFac.findInstallDir();
}

const std::string &DCTMInstrument::getFactoryName() const
{
	return DCTMInstrumentFac.name();
}

void DCTMInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool DCTMInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	err |= _audio.checkAndClearStatus(estat);
	return err;
}

void DCTMInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

    // Must do serial initialization for each module / segBus section.
    Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void DCTMInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

    // Must do serial reset for each module / segBus section.
    Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void DCTMInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void DCTMInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
	_audio.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void DCTMInstrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int DCTMInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_DCTM;
}

void DCTMInstrument::hwProbe(Core::HWContext &hwc)
{
	bool hasAudio(true);
	if (!hwc.isSimMode()) {
		Core::Register &reg(hwc.getRegister());
		using namespace XSeries_DCTM::BIG::DCTM; // Set to Hydra register namespace.
		reg.setRegisterBus(_myBus.getBigBus());
		unsigned int stat(reg.read(DCTM_TEST_REG)); // TODO determine register this bit is in.
		hasAudio = ((stat & /* RIDERBIT */ 1) != 0); 
	}
	else {
		const std::string &pnum(getInstrInfo().getId().partNum());
		hasAudio = (pnum.empty() ||
					(pnum[pnum.size()-1] & 1)); // If an odd partNum audio exists (in SIM mode).
	}
	{
		Core::HWContext::ResourcePusher push(hwc, Core::ResourceManager::Reference().getNullResource(),
											 hasAudio); // Use nullResource if does not contain rider.
		doHwProbe(_audio, hwc); // First determine if rider exists.	
	}

	Cosmos::BitMask xMsk; // The DCTM is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_DCTM), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void DCTMInstrument::createSpecialGroups()
{
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk, fullMsk;

	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_DCTM; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();

		const char* suff[] = { "_HF" , "_LF", "_MH", "_ML"};
		int chanId = (idx / 4);
		int suffId = (idx % 4);
	   
        std::string chnName = "Slot";
        chnName += boost::lexical_cast<std::string>(getSlotId());
        chnName += ".DCTM_";
        chnName += boost::lexical_cast<std::string>(chanId +1);
        chnName += suff[suffId];
        rMgr.createResourceGroup(chnName, tMsk); // First name is the User AdapterBoard channel ID.

		// Build up full mask.
		fullMsk += tMsk.first();
	}

	Xseries::XSResourceHelper::growResourceGroup(getSlotId(), UTL_XS_CHDESIG_DCTM, fullMsk);

	if (_audio.doesExist()) _audio.setRsrcList(fullMsk);
}

void DCTMInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
