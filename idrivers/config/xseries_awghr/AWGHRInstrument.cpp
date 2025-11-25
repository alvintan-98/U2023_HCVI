/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "AWGHRInstrument.h" // Assure can compile standalone.
#include "AWGHRGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include <algorithm>

#include <boost/lexical_cast.hpp>

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using Xseries::AWGHRInstrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<AWGHRInstrument> AWGHRInstrumentFac("LTXC_AWGHR");

  void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask, const char *systemTypeName) {
    if(!chDesig)
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup ", "chDesig is NULL");

    
    std::string suffix = "";

 // Get index of passed slot in the array of slots available for the instrument 
    const int boardSeqCX[]    = {  16, 8,  15, 7,  14, 6 };
    const int boardSeqMX20C[] = {  9,  6,  8,  5,  7,  4 };
    const int boardSeqDX[]    = {  8,  3,  4,  7,  5,  6 };
    const int boardSeqEX[]    = { 9, 10, 13, 21, 11,  12,    41, 42, 45, 53, 43, 44,    73, 74, 77, 85, 75, 76,    105, 106, 109, 117, 107, 108,   5, 6, 37, 38, 69, 70, 101, 102 };//Also works for MX,LX,RX
    const int* boardSeqStart(0);
    int boardSeqSize(0);
    if( ( strcmp(systemTypeName, "MX") == 0 ) ||
        ( strcmp(systemTypeName, "LX") == 0 ) ||
        ( strcmp(systemTypeName, "EX") == 0 ) ||
        ( strcmp(systemTypeName, "RX") == 0 ))
    {
        boardSeqStart = boardSeqEX;
        boardSeqSize = sizeof(boardSeqEX)/sizeof(int);
    }
    else if( strcmp(systemTypeName, "CX") == 0 )
    {
        boardSeqStart = boardSeqCX;
        boardSeqSize = sizeof(boardSeqCX)/sizeof(int);
    }
    else if( strcmp(systemTypeName, "MX20C") == 0 )
    {
        boardSeqStart = boardSeqMX20C;
        boardSeqSize = sizeof(boardSeqMX20C)/sizeof(int);
    }
    else if( strcmp(systemTypeName, "DX") == 0 )
    {
        boardSeqStart = boardSeqDX;
        boardSeqSize = sizeof(boardSeqDX)/sizeof(int);
    }
    else
    {
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup: system type is not supported: ", systemTypeName);
    }

    int boardSeqIndx = std::find(boardSeqStart, boardSeqStart+boardSeqSize, slot) - boardSeqStart;

    int instanceUTL(boardSeqIndx * maxChns + idx);
    suffix += (instanceUTL % 2) ? 'N' : 'P';
 
    chnName = Xseries::XSResourceHelper::getSlotChannelSyntax((idx / 2) + 1, slot, chDesig, suffix);
    
    Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
  }
}

AWGHRInstrument::AWGHRInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus *) :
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

AWGHRInstrument::~AWGHRInstrument()
{
}

const std::string &AWGHRInstrument::getInstallDir() const
{
	return AWGHRInstrumentFac.findInstallDir();
}

const std::string &AWGHRInstrument::getFactoryName() const
{
	return AWGHRInstrumentFac.name();
}

void AWGHRInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool AWGHRInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void AWGHRInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void AWGHRInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void AWGHRInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//-----------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void AWGHRInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void AWGHRInstrument::identifyUnisonIDrivers()
{
}

//-----------------------------------------------------------------------------
int AWGHRInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_AWGHR;
}

void AWGHRInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The AWGHR is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_AWGHR), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void AWGHRInstrument::createSpecialGroups()
{
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );

	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_AWGHR; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_AWGHR, UTL_XS_CHDESIG_AWG, chnName, tMsk, systemTypeName);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_AWGHR; ++idx)
		tMsk += idx + getBaseRsrc();
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_AWG, tMsk);
}

void AWGHRInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
