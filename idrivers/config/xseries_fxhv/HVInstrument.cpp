/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "HVInstrument.h" // 1st include to assure can compile standalone.
#include "HVGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include <algorithm>

#include <boost/lexical_cast.hpp>

#define INSTALL_REGTABLE 1
#include "FXHVRegs.h"

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "config/xseries_config/XseriesEventHandler.h"

using namespace LTXC;
using Xseries::HVInstrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<HVInstrument> HVInstrumentFac("LTXC_TH_PECHV");

#if 0
	const XDB::RegisterTable &DigBig(XSeries_FXHV::BIG::installRegTable(*new XDB::RegisterTable(true, "FXHV_Big")));
#else
	const XDB::RegisterTable DigBig("FXHV_Big", XSeries_FXHV::BIG::installRegTable, true);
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
    int boardSeqIndx = std::find(boardSeqStart, boardSeqStart+boardSeqSize, slot) - boardSeqStart;

    int instanceUTL(boardSeqIndx * maxChns + idx);
    */

    chnName = Xseries::XSResourceHelper::getSlotChannelSyntax(idx, slot, chDesig);

    Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
  }
}

HVInstrument::HVInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
	Instrument(id),
    // This is a big bus-only instrument.  Ignore the passed-in huge bus arg, if any.
	_myBus(_instrInfo, bigBus, 0),
	_board(_instrInfo, _myBus.getBigBus())
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(DigBig);
	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
        XseriesEvent::registerToLink (_myBus.getEventLink());
}

HVInstrument::~HVInstrument()
{
}

const std::string &HVInstrument::getInstallDir() const
{
	return HVInstrumentFac.findInstallDir();
}

const std::string &HVInstrument::getFactoryName() const
{
	return HVInstrumentFac.name();
}

void HVInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool HVInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void HVInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void HVInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void HVInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void HVInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void HVInstrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int HVInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_HV;
}

void HVInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The HV is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_HV), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);

        // Create specialized ResourceItems for digital pins
        int slot = getSlotId();
        for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_HV; ++idx) {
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
void HVInstrument::createSpecialGroups()
{
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_HV; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_HV, UTL_XS_CHDESIG_DP, chnName, tMsk, systemTypeName);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_HV; ++idx)
		tMsk += idx + getBaseRsrc();
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_DP, tMsk);
	// Add this line to associate FXHV resource with LTXC_TH_PECHV instrument type
	growResourceGroup("FXHV", tMsk);

}

void HVInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
