/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "QFVIInstrument.h" // Assure can compile standalone.
#include "QFVIGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include <boost/lexical_cast.hpp>

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"

#define INSTALL_REGTABLE 1
#include "registers/QFVI.h"

using namespace LTXC;
using Xseries::QFVIInstrument;
using Xseries::QFVIInstrument2;

namespace {
	Xseries::InstrumentFactory<QFVIInstrument> 	QFVIInstrumentFac ("LTXC_QFVI_VI");
	Xseries::InstrumentFactory<QFVIInstrument2> QFVIInstrumentFac2("LTXC_QFVI_VI_2");

 void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask, const char *systemTypeName) {
	if(!chDesig)
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup ", "chDesig is NULL");

    /*  // Get index of passed slot in the array of slots available for the instrument 
    const int boardSeqCX[]    = {  7, 15, 17, 5, 18, 4, 14, 8, 6, 16, 19 };
    const int boardSeqMX20C[] = {  5, 8, 20, 14, 21, 13, 7, 6, 4, 9, 10 };
    const int boardSeqEX[]    = {  8, 7, 6, 5, 4, 3, 10, 11, 9, 12, 40, 39, 38, 37, 36, 35, 42, 43, 41, 44,    72, 71, 70, 69, 68, 67, 74, 75, 73, 76, 104, 103, 102, 101, 100, 99, 106, 107, 105, 108 };//Also works for MX, LX and DX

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
    chnName += boost::lexical_cast<std::string>(instanceUTL + 1);
	*/
    chnName = Xseries::XSResourceHelper::getSlotChannelSyntax(idx + 1, slot, chDesig);

    Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
  }

#if 0
  const XDB::RegisterTable &DigBig(XSeries_QFVI::BIG::installRegTable(*new XDB::RegisterTable(true, "QFVI_Big")));
#else
  const XDB::RegisterTable DigBig("QFVI_Big", XSeries_QFVI::BIG::installRegTable, true);
#endif
  //const XDB::RegisterTable &DigBig(XDB::RegisterTable::nullTable());
}

const std::string &QFVIInstrument::getInstallDir() const
{
	return QFVIInstrumentFac.findInstallDir();
}

const std::string &QFVIInstrument::getFactoryName() const
{
	return QFVIInstrumentFac.name();
}

QFVIInstrument::QFVIInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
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

QFVIInstrument::~QFVIInstrument()
{
}

QFVIInstrument2::QFVIInstrument2(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
	QFVIInstrument( id, bigBus, (Core::RegisterBus *)0 )
{
}

QFVIInstrument2::~QFVIInstrument2()
{
}

const std::string &QFVIInstrument2::getFactoryName() const
{
	return QFVIInstrumentFac2.name();
}

void QFVIInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool QFVIInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void QFVIInstrument::initialize(Core::HWContext &hwc)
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
void QFVIInstrument::fullReset(Core::HWContext &hwc)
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
void QFVIInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Do parallel fast reset across all boards / modules.
	paraFastReset(hwc); // First instr top level, then
	doParaFastReset(_board, hwc);
	doParaFastReset(_myBus, hwc);
}

void QFVIInstrument::identifyUnisonIDrivers() 
{
}

// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void QFVIInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

int QFVIInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_QFVI_XS;
}

void QFVIInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The QFVI is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_QFVI_XS), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void QFVIInstrument::createSpecialGroups()
{
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_QFVI_XS; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_QFVI_XS, UTL_XS_CHDESIG_VI, chnName, tMsk, systemTypeName);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_QFVI_XS; ++idx)
		tMsk += idx + getBaseRsrc();
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_VI, tMsk);
	Xseries::XSResourceHelper::growResourceGroup( "QFVI", tMsk);
}

void QFVIInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
