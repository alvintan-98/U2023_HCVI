/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "HVVIInstrument.h" // Assure can compile standalone.
#include "HVVIGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include <boost/lexical_cast.hpp>

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"

#define INSTALL_REGTABLE 1
#include "registers/HVVI.h"

using namespace LTXC;
using Xseries::HVVIInstrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<HVVIInstrument> HVVIInstrumentFac("LTXC_HVVI");

  void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask, const char *systemTypeName) {
    if(!chDesig)
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup ", "baseName is NULL");

	/*
    // Get index of passed slot in the array of slots available for the instrument 
    // Use -1 for dummy slot
    const int boardSeqCX[]    = { 21, 20, 19,  3, 8, 17, 4, 18, 5,    14 };
    const int boardSeqMX20C[] = { 12, 11, 10, 3, 6, 20, 13, 21, 14,    7};
    const int boardSeqDX[]    = { 3,  8,  4,  7,  5,  6 };
    const int boardSeqRX[]    = { 21, 20, 19,  3, 8, 14, 4, 18};
    const int boardSeqEX[]    = { 6, 5, 4, 3, 9, 10, 11, 12,    38, 37, 36, 35, 41, 42, 43, 44,    70, 69, 68, 67, 73, 74, 75, 76,    102, 101, 100, 99, 105, 106, 107, 108};//Also works for MX and LX
   
    const int* boardSeqStart(0);
    int boardSeqSize(0);
    if( strcmp(systemTypeName, "EX") == 0 ||
		strcmp(systemTypeName, "MX") == 0 ||
		strcmp(systemTypeName, "LX") == 0)
    {
        boardSeqStart = boardSeqEX;
        boardSeqSize = sizeof(boardSeqEX)/sizeof(int);
    }
    else if( strcmp(systemTypeName, "CX") == 0)
    {
        boardSeqStart = boardSeqCX;
        boardSeqSize = sizeof(boardSeqCX)/sizeof(int);
    }
	else if( strcmp(systemTypeName, "RX") == 0 )
    {
        boardSeqStart = boardSeqRX;
        boardSeqSize = sizeof(boardSeqRX)/sizeof(int);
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

    int instanceUTL(boardSeqIndx * maxChns + idx);*/
    
    chnName = Xseries::XSResourceHelper::getSlotChannelSyntax(idx + 1, slot, chDesig);
    
    Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
  }

#if 0
	const XDB::RegisterTable &DigBig(XSeries_HVVI::BIG::installRegTable(*new XDB::RegisterTable(true, "HVVI_Big")));
#else
	const XDB::RegisterTable DigBig("HVVI_Big", XSeries_HVVI::BIG::installRegTable, true);
#endif
	//const XDB::RegisterTable &DigBig(XDB::RegisterTable::nullTable());
}

HVVIInstrument::HVVIInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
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

HVVIInstrument::~HVVIInstrument()
{
}

const std::string &HVVIInstrument::getInstallDir() const     
{
   return HVVIInstrumentFac.findInstallDir();
}

const std::string &HVVIInstrument::getFactoryName() const
{
	return HVVIInstrumentFac.name();
}

void HVVIInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool HVVIInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void HVVIInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Do parallel initialization across all boards / modules.
	paraInit(hwc); // First instr top level, then
	doParaInit(_board, hwc);
	doParaInit(_myBus, hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void HVVIInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Do parallel full reset across all boards / modules.
	paraFullReset(hwc); // First instr top level, then
	doParaFullReset(_board, hwc);
	doParaFullReset(_myBus, hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void HVVIInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Do parallel fast reset across all boards / modules.
	paraFastReset(hwc); // First instr top level, then
	doParaFastReset(_board, hwc);
	doParaFastReset(_myBus, hwc);
}

void HVVIInstrument::identifyUnisonIDrivers()
{
}

// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void HVVIInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

int HVVIInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_HVVI;
}

void HVVIInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The HVVI is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_HVVI), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void HVVIInstrument::createSpecialGroups()
{
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_HVVI; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_HVVI, UTL_XS_CHDESIG_VI, chnName, tMsk, systemTypeName);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_HVVI; ++idx)
		tMsk += idx + getBaseRsrc();
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_VI, tMsk);
}

void HVVIInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
