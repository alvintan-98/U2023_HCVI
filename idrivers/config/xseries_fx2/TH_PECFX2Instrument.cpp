/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "TH_PECFX2Instrument.h" // 1st include to assure can compile standalone.
#include "TH_PECFX2Globals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"


#include <algorithm>

#include <boost/lexical_cast.hpp>

#define INSTALL_REGTABLE 1
#include "FX2Regs.h"

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "config/xseries_config/XseriesEventHandler.h"

using namespace LTXC;
using Xseries::TH_PECFX2Instrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<TH_PECFX2Instrument> TH_PECFX2InstrumentFac("LTXC_TH_PECFX2");

#if 0
	const XDB::RegisterTable &DigBig(XSeries_PECFX2::BIG::installRegTable(*new XDB::RegisterTable(true, "PECFX2_Big")));
#else
	const XDB::RegisterTable DigBig("PECFX2_Big", XSeries_PECFX2::BIG::installRegTable, true);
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
    // Get index of passed slot in the array of slots available for the instrument 
    const int boardSeqMX20C[] = { 16, 18, 15, 19, 20, 14, 21, 13  };
    const int boardSeqEX[]    = { 16, 18, 15, 19, 14, 20, 13, 21,    48, 50, 47, 51, 46, 52, 45, 53,    80, 82, 79, 83, 78, 84, 77, 85,    112, 114, 111, 115, 110, 116, 109, 117 };//Also works for MX and LX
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
    else
    {
		COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup: system type is not supported: ", systemTypeName);
    }
    int boardSeqIndx = std::find(boardSeqStart, boardSeqStart+boardSeqSize, slot) - boardSeqStart;*/

#if 0
    if(idx >= maxChns)
        idx += 512 - maxChns;// second part
    //int instanceUTL(boardSeqIndx * maxChns + idx);
#endif
    
    chnName = Xseries::XSResourceHelper::getSlotChannelSyntax(idx, slot, UTL_XS_CHDESIG_DP);

    Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
  }
}

TH_PECFX2Instrument::TH_PECFX2Instrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	Instrument(id),
	_myBus(_instrInfo, bigBus, hugeBus),
	_board(_instrInfo, _myBus.getBigBus())
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

    if ((! hugeBus) || (hugeBus == &Core::RegisterBus::getNullBus())) {
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::TH_PECFX2Instrument", "hugeBus is NULL");
    }

	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(DigBig);
	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
        XseriesEvent::registerToLink (_myBus.getEventLink());
}

TH_PECFX2Instrument::~TH_PECFX2Instrument()
{
}

const std::string &TH_PECFX2Instrument::getInstallDir() const
{
	return TH_PECFX2InstrumentFac.findInstallDir();
}

const std::string &TH_PECFX2Instrument::getFactoryName() const
{
	return TH_PECFX2InstrumentFac.name();
}

void TH_PECFX2Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool TH_PECFX2Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void TH_PECFX2Instrument::initialize(Core::HWContext &hwc)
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
void TH_PECFX2Instrument::fullReset(Core::HWContext &hwc)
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
void TH_PECFX2Instrument::fastReset(Core::HWContext &hwc)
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
void TH_PECFX2Instrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void TH_PECFX2Instrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int TH_PECFX2Instrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_TH_PECFX2;
}

void TH_PECFX2Instrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The TH_PECFX2 is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_TH_PECFX2), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);

        // Create specialized ResourceItems for digital pins
        int slot = getSlotId();
        for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_TH_PECFX2; ++idx) {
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
void TH_PECFX2Instrument::createSpecialGroups()
{
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_TH_PECFX2; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, MAX_CHANNELS_PER_BOARD_TH_PECFX2, UTL_XS_CHDESIG_DP, chnName, tMsk, systemTypeName);
		// PAR UDIG - also add this name to the namespace, since it matches what the tester bus translator is looking up.
		//createNumberedResourceGroup(idx, slot, MAX_CHANNELS_PER_BOARD_TH_PECFX2, "FX2", chnName, tMsk, systemTypeName);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_TH_PECFX2; ++idx)
		tMsk += idx + getBaseRsrc();
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_DP, tMsk);
	// Add this line to associate FX1 resource with LTXC_TH_PECFX instrument type
	growResourceGroup("FX2", tMsk);
}

void TH_PECFX2Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
