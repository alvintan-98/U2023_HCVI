/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "VS1KInstrument.h" // 1st include to assure can compile standalone.
#include "VS1KGlobals.h"
#include "infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include <boost/lexical_cast.hpp>

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using Xseries::VS1KInstrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<VS1KInstrument> VS1KInstrumentFac("LTXC_VS1K");

  void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask, const char *systemTypeName) {
    if(!chDesig)
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup ", "chDesig is NULL");

	/*
    // Get index of passed slot in the array of slots available for the instrument 
    const int boardSeqEX[]    = {  8,  7,  6,  5, 4, 3, 9, 10, 11, 12, 13, 14, 15, 19, 20, 21,     40, 39, 38, 37, 36, 35, 41, 42, 43, 44, 45, 46, 47, 51, 52, 53,     72, 71, 70, 69, 68, 67, 73, 74, 75, 76, 77, 78, 79, 83, 84, 85,      104, 103, 102, 101, 100, 99, 105, 106, 107, 108, 109, 110, 111, 115, 116, 117 };;//Also works for MX, LX and DX
    
	const int* boardSeqStart(0);
    int boardSeqSize(0);
    if( strcmp(systemTypeName, "EX") == 0 ||
		strcmp(systemTypeName, "MX") == 0 ||
		strcmp(systemTypeName, "LX") == 0 ||
		strcmp(systemTypeName, "DX") == 0)
    {
        boardSeqStart = boardSeqEX;
        boardSeqSize = sizeof(boardSeqEX)/sizeof(int);
    }
    else
    {
		COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup: system type is not supported: ", systemTypeName);
    }
    
    int boardSeqIndx = std::find(boardSeqStart, boardSeqStart+boardSeqSize, slot) - boardSeqStart;

    int instanceUTL(boardSeqIndx * maxChns + idx);
    chnName += boost::lexical_cast<std::string>(instanceUTL + 1);*/
    
    chnName = Xseries::XSResourceHelper::getSlotChannelSyntax(idx + 1, slot, chDesig);
    Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
  }
}

//---------------------------------------------------------------------------------------------
VS1KInstrument::VS1KInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
    Instrument(id),
    // This is a big bus-only instrument.  Ignore the passed-in huge bus arg, if any.
    _myBus(_instrInfo, bigBus, 0),
    _board(_instrInfo, _myBus.getBigBus())
{
    registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
    registerModule(_board);

    // After all registration finalize the Construction.
    _myBus.finalizeConstruction();
}

VS1KInstrument::~VS1KInstrument()
{
}

const std::string &VS1KInstrument::getInstallDir() const     
{
   return VS1KInstrumentFac.findInstallDir();
}

const std::string &VS1KInstrument::getFactoryName() const
{
	return VS1KInstrumentFac.name();
}

void VS1KInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool VS1KInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void VS1KInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void VS1KInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void VS1KInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void VS1KInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void VS1KInstrument::identifyUnisonIDrivers() 
{
}


int VS1KInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_VS1K;
}

void VS1KInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The VS1K is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_VS1K), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void VS1KInstrument::createSpecialGroups()
{
	const char *baseName(UTL_HWTYPE_VS1K);
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_VS1K; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_VS1K, UTL_XS_CHDESIG_VI, chnName, tMsk, systemTypeName);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_VS1K; ++idx)
		tMsk += idx + getBaseRsrc();
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_VI, tMsk);
}

void VS1KInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
