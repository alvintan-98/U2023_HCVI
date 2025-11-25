/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "DVM_CHCDInstrument.h" // 1st include to assure can compile standalone.
#include "DVM_CHCDGlobals.h"
#include "infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"


#include <boost/lexical_cast.hpp>

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using Xseries::DVM_CHCDInstrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<DVM_CHCDInstrument> DVM_CHCDInstrumentFac("LTXC_DVM_CHCD");

  void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask, const char *systemTypeName) {
    if(!chDesig)
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup ", "chDesig is NULL");
	/*
    //std::string suffix = "";

    // Get index of passed slot in the array of slots available for the instrument 
    const int boardSeqCX[]    = {  3,  4,  5,  6,  7,  8,     9, 13, 14, 15, 16, 17,    18, 19, 20, 21 };
    const int boardSeqMX20C[] = {  3, 13, 14,  4,  5,  6,    15, 19,  7,  8,  9, 20,    21, 10, 11, 12 };
    const int boardSeqEX[]    = {  6, 10,  4, 12,  5, 21,     3, 20,  8, 19, 7,  11,     9, 14, 15, 13,  38,  42,     36,  44,  37,  53, 35,  52,     40,  51,  39,  43,     41,  46,  47,  45,
								  70, 74, 68, 76, 69, 85,    67, 84, 72, 83, 71, 75,    73, 78, 79, 77, 102, 106,    100, 108, 101, 117, 99, 116,    104, 115, 103, 107,    105, 110, 111, 109 };//Also works for MX and LX
	const int* boardSeqStart(0);
    int boardSeqSize(0);
    if( strcmp(systemTypeName, "EX") == 0 ||
		strcmp(systemTypeName, "MX") == 0 ||
		strcmp(systemTypeName, "LX") == 0)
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
    else
    {
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup: system type is not supported: ", systemTypeName);
    }
    int boardSeqIndx = std::find(boardSeqStart, boardSeqStart+boardSeqSize, slot) - boardSeqStart;

    int instanceUTL(boardSeqIndx * maxChns + idx);
#if 0
    chnName += boost::lexical_cast<std::string>((instanceUTL >> 2) + 1);
    const char* suff[] = { "HF" , "LF", "MH", "ML"};
    chnName += '_';
    chnName += suff[instanceUTL % 4];
#endif*/
    chnName = Xseries::XSResourceHelper::getSlotChannelSyntax(idx, slot, chDesig);
    Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
  }
}

DVM_CHCDInstrument::DVM_CHCDInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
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

DVM_CHCDInstrument::~DVM_CHCDInstrument()
{
}

const std::string &DVM_CHCDInstrument::getInstallDir() const
{
    return DVM_CHCDInstrumentFac.findInstallDir();
}

const std::string &DVM_CHCDInstrument::getFactoryName() const
{
	return DVM_CHCDInstrumentFac.name();
}

void DVM_CHCDInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool DVM_CHCDInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void DVM_CHCDInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

    // Must do serial initialization for each module / segBus section.
    Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void DVM_CHCDInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

    // Must do serial reset for each module / segBus section.
    Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void DVM_CHCDInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

void DVM_CHCDInstrument::identifyUnisonIDrivers()
{
}

// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void DVM_CHCDInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

int DVM_CHCDInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_DVM_CHCD;
}

void DVM_CHCDInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The DVM_CHCD is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_DVM_CHCD), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void DVM_CHCDInstrument::createSpecialGroups()
{
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_DVM_CHCD; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_DVM_CHCD, UTL_XS_CHDESIG_DVM, chnName, tMsk, systemTypeName);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_DVM_CHCD; ++idx)
		tMsk += idx + getBaseRsrc();
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_DVM, tMsk);
}

void DVM_CHCDInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
