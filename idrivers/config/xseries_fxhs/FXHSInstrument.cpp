/*************************************************************************\
* (c) Copyright 2012-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "FXHSInstrument.h" // 1st include to assure can compile standalone.
#include "FXHSGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"


#include <boost/lexical_cast.hpp>
#include "config/xseries_config/XseriesEventHandler.h"

#define INSTALL_REGTABLE 1
#include "FXHSRegs.h"

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using Xseries::FXHSInstrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<FXHSInstrument> FXHSInstrumentFac("LTXC_TH_PECHS");

#if 0
	const XDB::RegisterTable &DigBig(XSeries_FXHS::BIG::installRegTable(*new XDB::RegisterTable(true, "FXHS_Big")));
#else
	const XDB::RegisterTable DigBig("FXHS_Big", XSeries_FXHS::BIG::installRegTable, true);
#endif
  void growResourceGroup(std::string const &name, Cosmos::BitMask &newBits) {
    Core::Resource prev(name);
    newBits |= prev.constructMask();
    Core::ResourceManager::Reference().createResourceGroup(name, newBits);
  }

  void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask, const char *systemTypeName) {
    if(!chDesig)
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup ", "chDesig is NULL");


/*
	// Get index of passed slot in the array of slots available for the instrument.
	// Use -1 for dummy slot
	const int boardSeqMX20C[] = { -1, -1, -1, -1, 20, 14, 21, 13  };
    const int boardSeqEX[]    = { -1, -1, -1, -1, 14, 20, 13, 21,    -1, -1, -1, -1, 46, 52, 45, 53,    -1, -1, -1, -1, 78, 84, 77, 85,    -1, -1, -1, -1, 110, 116, 109, 117 };//Also works for MX and LX
    const int* boardSeqStart(0);
    int boardSeqSize(0);
    if( strcmp(systemTypeName, "MX20C") == 0 )
    {
        boardSeqStart = boardSeqMX20C;
        boardSeqSize = sizeof(boardSeqMX20C)/sizeof(int);
    }
    else if(strcmp(systemTypeName, "EX") == 0 ||
			strcmp(systemTypeName, "MX") == 0 ||
			strcmp(systemTypeName, "LX") == 0)
	{
        boardSeqStart = boardSeqEX;
        boardSeqSize = sizeof(boardSeqEX)/sizeof(int);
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

FXHSInstrument::FXHSInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	Instrument(id),
	_myBus(_instrInfo, bigBus, hugeBus),
	_board(_instrInfo, _myBus.getBigBus(), _myBus.getHugeBus() )
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

    if ((! hugeBus) || (hugeBus == &Core::RegisterBus::getNullBus())) {
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::FXHSInstrument", "hugeBus is NULL");
    }



	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(DigBig);
	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
        XseriesEvent::registerToLink (_myBus.getEventLink());
}

FXHSInstrument::~FXHSInstrument()
{
}

const std::string &FXHSInstrument::getInstallDir() const
{
	return FXHSInstrumentFac.findInstallDir();
}

const std::string &FXHSInstrument::getFactoryName() const
{
	return FXHSInstrumentFac.name();
}

void FXHSInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool FXHSInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void FXHSInstrument::initialize(Core::HWContext &hwc)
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
void FXHSInstrument::fullReset(Core::HWContext &hwc)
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
void FXHSInstrument::fastReset(Core::HWContext &hwc)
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
void FXHSInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void FXHSInstrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int FXHSInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_FXHS;
}

void FXHSInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The FXHS is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_FXHS), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);

        // Create specialized ResourceItems for digital pins
        int slot = getSlotId();
        for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_FXHS; ++idx) {
            int rsrcIdx = idx + getBaseRsrc();
            LTXC::Core::AttributeMap atMap;
            atMap["pinIsPrimary"].insert((idx%2 == 0) ? "true" : "false"); 
            atMap["partnerPin"].insert(Xseries::XSResourceHelper::getSlotChannelSyntax(idx^0x1, slot, UTL_XS_CHDESIG_HS));
            _instrRsrcs.push_back(new Core::ResourceItem(rsrcIdx, _instrInfo, _myBus.getAssignedRegBus(rsrcIdx), atMap));
        }
      	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void FXHSInstrument::createSpecialGroups()
{
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_FXHS; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, MAX_CHANNELS_PER_BOARD_FXHS, UTL_XS_CHDESIG_HS, chnName, tMsk, systemTypeName);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_FXHS; ++idx)
		tMsk += idx + getBaseRsrc();
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_HS, tMsk);
	growResourceGroup(UTL_HWTYPE_HUGEBUS, tMsk);
	// Add this line to associate FXHS resource with LTXC_TH_PECHS instrument type
	growResourceGroup("FXHS", tMsk);


}

void FXHSInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
