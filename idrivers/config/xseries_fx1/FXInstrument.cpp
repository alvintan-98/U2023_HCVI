/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "FXInstrument.h" // 1st include to assure can compile standalone.
#include "FXGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include <algorithm>

#include <boost/lexical_cast.hpp>

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "config/xseries_config/XseriesEventHandler.h"

#define INSTALL_REGTABLE 1
#include "FX1Regs.h"

using namespace LTXC;
using Xseries::FXInstrument;
using Xseries::TH_PECFXInstrument;
using Xseries::TH_FACFXInstrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<TH_PECFXInstrument> TH_PECFXInstrumentFac("LTXC_TH_PECFX");
	Xseries::InstrumentFactory<TH_FACFXInstrument> TH_FACFXInstrumentFac("LTXC_TH_FACFX");

#if 0
	const XDB::RegisterTable &DigBig(XSeries_FX1::BIG::installRegTable(*new XDB::RegisterTable(true, "FX1_Big")));
#else
	const XDB::RegisterTable DigBig("FX1_Big", XSeries_FX1::BIG::installRegTable, true);
#endif
  void growResourceGroup(std::string const &name, Cosmos::BitMask &newBits) {
    Core::Resource prev(name);
    newBits |= prev.constructMask();
    Core::ResourceManager::Reference().createResourceGroup(name, newBits);
  }

  void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask, const char *systemTypeName) {
    if(!chDesig)
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup ", "chDesig is NULL");

    /*// Get index of passed slot in the array of slots available for the instrument 
    const int boardSeqMX20C[] = { 16, 18, 15, 19, 20, 14, 21, 13 };
    const int boardSeqRX[]    = { 16, 18, 15, 19, 14, 20, 13, 21,    48, 50, 47, 51, 46, 52, 45, 53 };
    const int boardSeqEX[]    = { 16, 18, 15, 19, 14, 20, 13, 21,    48, 50, 47, 51, 46, 52, 45, 53,   80, 82, 79, 83, 78, 84, 77, 85,   112, 114, 111, 115, 110, 116, 109, 117 };//Also works for MX and LX

    const int* boardSeqStart(0);
    int boardSeqSize(0);
    if( strcmp(systemTypeName, "EX") == 0 ||
		strcmp(systemTypeName, "MX") == 0 ||
		strcmp(systemTypeName, "LX") == 0)
    {
        boardSeqStart = boardSeqEX;
        boardSeqSize = sizeof(boardSeqEX)/sizeof(int);
    }
    else if( strcmp(systemTypeName, "MX20C") == 0 )
    {
        boardSeqStart = boardSeqMX20C;
        boardSeqSize = sizeof(boardSeqMX20C)/sizeof(int);
    }
    else if( strcmp(systemTypeName, "RX") == 0 )
    {
        boardSeqStart = boardSeqRX;
        boardSeqSize = sizeof(boardSeqRX)/sizeof(int);
    }
    else
    {
		COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup: system type is not supported: ", systemTypeName);
    }
    int boardSeqIndx = std::find(boardSeqStart, boardSeqStart+boardSeqSize, slot) - boardSeqStart;

    int instanceUTL(boardSeqIndx * maxChns + idx);*/
   
    chnName = Xseries::XSResourceHelper::getSlotChannelSyntax(idx, slot, chDesig);

    Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
  }
}

//---------------------------------------------------------------------------------------------
TH_PECFXInstrument::TH_PECFXInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	FXInstrument(id,bigBus,hugeBus)
{
}

TH_PECFXInstrument::~TH_PECFXInstrument()
{
}

const std::string &TH_PECFXInstrument::getFactoryName() const
{
	return TH_PECFXInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
TH_FACFXInstrument::TH_FACFXInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	FXInstrument(id,bigBus,hugeBus)
{
}

TH_FACFXInstrument::~TH_FACFXInstrument()
{
}

const std::string &TH_FACFXInstrument::getFactoryName() const
{
	return TH_FACFXInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
FXInstrument::FXInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	Instrument(id),
	_myBus(_instrInfo, bigBus, hugeBus),
	_board(_instrInfo, _myBus.getBigBus())
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

    if ((! hugeBus) || (hugeBus == &Core::RegisterBus::getNullBus())) {
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::FXInstrument", "hugeBus is NULL");
    }

	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(DigBig);
	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
        XseriesEvent::registerToLink (_myBus.getEventLink());
	_board.finalizeConstruction();
}

FXInstrument::~FXInstrument()
{
}

const std::string &FXInstrument::getInstallDir() const
{
	return TH_FACFXInstrumentFac.findInstallDir();
}

void FXInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool FXInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void FXInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// For now do serial initialization for each module / segBus section.
    Instrument::initSerial(hwc);

	// *** FX Huge space may be able to do parallel init.
	// Do parallel initialization across all boards / modules.
	//paraInit(hwc); // First instr top level, then
	//doParaInit(_board, hwc);
	//doParaInit(_myBus, hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void FXInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// For now do serial reset for each module / segBus section.
    Instrument::resetSerial(hwc);

	// *** FX Huge space may be able to do parallel reset.
	// Do parallel full reset across all boards / modules.
	//paraFullReset(hwc); // First instr top level, then
	//doParaFullReset(_board, hwc);
	//doParaFullReset(_myBus, hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void FXInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// *** FX Huge space may be able to do parallel reset.
	// Do parallel fast reset across all boards / modules.
	//paraFastReset(hwc); // First instr top level, then
	//doParaFastReset(_board, hwc);
	//doParaFastReset(_myBus, hwc);
}

//---------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void FXInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void FXInstrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int FXInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_FX;
}

void FXInstrument::hwProbe(Core::HWContext &hwc)
{
	_board.validateJTag(hwc);
	Cosmos::BitMask xMsk; // The FX is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_FX), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);

        // Create specialized ResourceItems for digital pins
        int slot = getSlotId();
        for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_FX; ++idx) {
            int rsrcIdx = idx + getBaseRsrc();
            LTXC::Core::AttributeMap atMap;
            atMap["pinIsPrimary"].insert((idx%2 == 0) ? "true" : "false"); 
            atMap["partnerPin"].insert(Xseries::XSResourceHelper::getSlotChannelSyntax(idx^0x1, slot, UTL_XS_CHDESIG_DP));
            _instrRsrcs.push_back(new Core::ResourceItem(rsrcIdx, _instrInfo, _myBus.getAssignedRegBus(rsrcIdx), atMap));
        }
      	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void FXInstrument::createSpecialGroups()
{
	const char *baseName(_board.isFac() ? UTL_HWTYPE_TH_FACFX : UTL_HWTYPE_TH_PECFX);
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_FX; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		// Create elemental resources, i.e. individual pins.
		createNumberedResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_FX, UTL_XS_CHDESIG_DP, chnName, tMsk, systemTypeName);
		// PAR UDIG - also add this name to the namespace, since it matches what the tester bus translator is looking up.
		//createNumberedResourceGroup(idx, slot, MAX_CHANNELS_PER_BOARD_FX, "FX1", chnName, tMsk, systemTypeName);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_FX; ++idx)
		tMsk += idx + getBaseRsrc();

	// Create the "Slotxx.DP_yy" group, and the "all FX1 pins" group.
	std::stringstream fullName;
	fullName << "Slot" << slot << "." << UTL_XS_CHDESIG_DP;
	growResourceGroup(fullName.str(), tMsk);
	growResourceGroup("FX1", tMsk);
}

void FXInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
