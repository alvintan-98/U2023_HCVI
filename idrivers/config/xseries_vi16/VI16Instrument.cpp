/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "VI16Instrument.h" // 1st include to assure can compile standalone.
#include "VI16Globals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include <algorithm>

#include <boost/lexical_cast.hpp>

#define INSTALL_REGTABLE 1
#include "VI16Regs.h"

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using Xseries::VI16BaseInstrument;
using Xseries::VI16Instrument;
using Xseries::VI16BInstrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<VI16Instrument> VI16InstrumentFac("LTXC_HEX_VI");
	Xseries::InstrumentFactory<VI16BInstrument> VI16BInstrumentFac("LTXC_HEX_VIB");

#if 0
	const XDB::RegisterTable &DigBig(XSeries_VI16::BIG::installRegTable(*new XDB::RegisterTable(true, "VI16_Big")));
#else
	const XDB::RegisterTable DigBig("VI16_Big", XSeries_VI16::BIG::installRegTable, true);
#endif

  void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask, const char *systemTypeName) {
    if(!chDesig)
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup ", "chDesig is NULL");

/*
    // Get index of passed slot in the array of slots available for the instrument 
    const int boardSeqCX[]    = {  3, 19, 20, 21,  4, 18,  5, 17 };//Also works for RX
    const int boardSeqMX20C[] = {  3, 10, 11, 12, 13, 21, 14, 20 };
    const int boardSeqDX[]    = {  3,  8,  4,  7,  5,  6 };
    const int boardSeqEX[]    = {  8,  7,  6,  5, 13, 21, 14, 20,    40, 39, 38, 37, 45, 53, 46, 52,    72, 71, 70, 69, 77, 85, 78, 84,    104, 103, 102, 101, 109, 117, 110, 116,    4, 3, 9, 10, 11, 12, 15, 16, 17, 18, 19,    36, 35, 41, 42, 43, 44, 47, 48, 49, 50, 51,    68, 67, 73, 74, 75, 76, 79, 80, 81, 82, 83,    100, 99, 105, 106, 107, 108, 111, 112, 113, 114, 115 };//Also works for MX and LX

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
    chnName += boost::lexical_cast<std::string>(instanceUTL + 1);*/
    
    chnName = Xseries::XSResourceHelper::getSlotChannelSyntax(idx + 1, slot, chDesig);
    
    Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
  }
}

//---------------------------------------------------------------------------------------------
VI16Instrument::VI16Instrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	VI16BaseInstrument(id,bigBus,0)
{
}

VI16Instrument::~VI16Instrument()
{
}

const std::string &VI16Instrument::getFactoryName() const
{
	return VI16InstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
VI16BInstrument::VI16BInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	VI16BaseInstrument(id,bigBus,hugeBus)
{
}

VI16BInstrument::~VI16BInstrument()
{
}

const std::string &VI16BInstrument::getFactoryName() const
{
	return VI16BInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
VI16BaseInstrument::VI16BaseInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
	Instrument(id),
	_myBus(_instrInfo, bigBus),
	_board(_instrInfo, _myBus.getBigBus())
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(DigBig);
	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
}

VI16BaseInstrument::~VI16BaseInstrument()
{
}

const std::string &VI16BaseInstrument::getInstallDir() const
{
	return VI16InstrumentFac.findInstallDir();
}

void VI16BaseInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool VI16BaseInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void VI16BaseInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void VI16BaseInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void VI16BaseInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void VI16BaseInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void VI16BaseInstrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int VI16BaseInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_VI16;
}

void VI16BaseInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The VI16 is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_VI16), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void VI16BaseInstrument::createSpecialGroups()
{
	const char *baseName(_board.isVi16b() ? UTL_HWTYPE_VI16B : UTL_HWTYPE_VI16);
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_VI16; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_VI16, UTL_XS_CHDESIG_VI, chnName, tMsk, systemTypeName);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_VI16; ++idx)
		tMsk += idx + getBaseRsrc();
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_VI, tMsk);

	if ( _board.isVi16b() )
	{
		Xseries::XSResourceHelper::growResourceGroup(UTL_HWTYPE_VI16B, tMsk);
	}
	else
	{
		Xseries::XSResourceHelper::growResourceGroup(UTL_HWTYPE_VI16, tMsk);
	}
}

void VI16BaseInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
