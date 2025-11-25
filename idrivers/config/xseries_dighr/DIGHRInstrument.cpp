/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "DIGHRInstrument.h" // Assure can compile standalone.
#include "DIGHRGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"


#include <algorithm>

#include <boost/lexical_cast.hpp>

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using Xseries::DIGHRInstrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<DIGHRInstrument> DIGHRInstrumentFac("LTXC_DIGHR");

  void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask, const char *systemTypeName) {
    if(!chDesig)
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup ", "chDesig is NULL");

    std::string suffix = "";

 // Get index of passed slot in the array of slots available for the instrument 
    const int boardSeqCX[]    = {  6, 14,  7, 15,  8, 16 };//Also works for RX
    const int boardSeqMX20C[] = {  4,  7,  5,  8,  6,  9 };
    const int boardSeqDX[]    = {  3,  8,  4,  7,  5,  6 };
    const int boardSeqEX[]    = { 12, 11, 21, 13, 10,  9,    44, 43, 53, 45, 42, 41,    76, 75, 85, 77, 74, 73,    108, 107, 117, 109, 106, 105,   6, 5, 38, 37, 70, 69, 102, 101 };//Also works for MX and LX
   
    const int* boardSeqStart(0);
    int boardSeqSize(0);
    if( strcmp(systemTypeName, "EX") == 0 ||
        strcmp(systemTypeName, "MX") == 0 ||
        strcmp(systemTypeName, "LX") == 0)
    {
        boardSeqStart = boardSeqEX;
        boardSeqSize = sizeof(boardSeqEX)/sizeof(int);
    }
    else if( strcmp(systemTypeName, "CX") == 0 ||
             strcmp(systemTypeName, "RX") == 0)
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

DIGHRInstrument::DIGHRInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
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

DIGHRInstrument::~DIGHRInstrument()
{
}

const std::string &DIGHRInstrument::getInstallDir() const
{
	return DIGHRInstrumentFac.findInstallDir();
}

const std::string &DIGHRInstrument::getFactoryName() const
{
	return DIGHRInstrumentFac.name();
}

void DIGHRInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool DIGHRInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void DIGHRInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void DIGHRInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void DIGHRInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void DIGHRInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void DIGHRInstrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int DIGHRInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_DIGHR;
}

void DIGHRInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The DIGHR is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_DIGHR), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void DIGHRInstrument::createSpecialGroups()
{
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );

	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_DIGHR; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_DIGHR,
		UTL_XS_CHDESIG_DIG, chnName, tMsk, systemTypeName);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_DIGHR; ++idx)
		tMsk += idx + getBaseRsrc();
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_DIG, tMsk);
}

void DIGHRInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
