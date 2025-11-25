/*************************************************************************\
* (c) Copyright 2011 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "HSIOInstrument.h" // 1st include to assure can compile standalone.
#include "HSIOGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include <boost/lexical_cast.hpp>

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"

#define INSTALL_REGTABLE 1
#include "registers/HSIO.h"

using namespace LTXC;
using Xseries::HSIOInstrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<HSIOInstrument> HSIOInstrumentFac("LTXC_HSIO");

  void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *baseName, std::string &chnName, Cosmos::BitMask const &mask, const char * /* systemTypeName */) {
    if(!baseName)
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup ", "baseName is NULL");

    //Create names HSIOTX1P, HSIOTX1N, HSIORX1P, HSIORX1N, etc........
    int instanceUTL(0);
    switch (slot) {
      case 13:  instanceUTL =   0 + idx; break;
      case 21:  instanceUTL =  32 + idx; break;
      case 45:  instanceUTL =  64 + idx; break;
      case 53:  instanceUTL =  96 + idx; break;
      case 77:  instanceUTL = 128 + idx; break;
      case 85:  instanceUTL = 160 + idx; break;
      case 109: instanceUTL = 192 + idx; break;
      case 117: instanceUTL = 224 + idx; break;
    }
	std::string suffix = "";
	suffix += ((idx % 2) == 1) ? 'N' : 'P';

    chnName = Xseries::XSResourceHelper::getSlotChannelSyntax( (idx / 4) + 1, slot, baseName, suffix);
    
#if 0
		printf( "\t ###########  idx %3d slot %3d maxChns %4d  instanceUTL %4d :: chnName %-16s suffix %-3s\n", 
				idx, slot, maxChns, instanceUTL, chnName.c_str(), suffix.c_str() );
#endif
		
    Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
  }
}


static XDB::RegisterTable &HsioHuge()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("Hsio_Huge", XSeries_HSIO::HSIO_HUGE::installRegTable);

	return *instance;
}


HSIOInstrument::HSIOInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* huge) :
	Instrument(id)
	, _myBus(_instrInfo, bigBus, huge)
	, _board(_instrInfo, _myBus.getBigBus(), _myBus.getHugeBus() )
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

    if ((! huge) || (huge == &Core::RegisterBus::getNullBus())) {
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::HSIOInstrument", "hugeBus is NULL");
    }

	// Update / Install XDB register table(s).  The second argument (bool) is
    // true for a Huge bus, false for a big bus.
	_myBus.updateRegTbl(XDB::RegisterTable::nullTable(), false);
	_myBus.updateRegTbl(HsioHuge(), true);

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
}

HSIOInstrument::~HSIOInstrument()
{
}

const std::string &HSIOInstrument::getInstallDir() const
{
	return HSIOInstrumentFac.findInstallDir();
}

const std::string &HSIOInstrument::getFactoryName() const
{
	return HSIOInstrumentFac.name();
}

void HSIOInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool HSIOInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void HSIOInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// For now do serial initialization for each module / segBus section.
    Instrument::initSerial(hwc);

	// *** HSIO Huge space may be able to do parallel init.
	// Do parallel initialization across all boards / modules.
	//paraInit(hwc); // First instr top level, then
	//doParaInit(_board, hwc);
	//doParaInit(_myBus, hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void HSIOInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// For now do serial reset for each module / segBus section.
    Instrument::resetSerial(hwc);

	// *** HSIO Huge space may be able to do parallel reset.
	// Do parallel full reset across all boards / modules.
	//paraFullReset(hwc); // First instr top level, then
	//doParaFullReset(_board, hwc);
	//doParaFullReset(_myBus, hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void HSIOInstrument::fastReset(Core::HWContext &hwc)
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
void HSIOInstrument::instantiateDrivers()
{
	_board.instantiateDrivers();
}

void HSIOInstrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int HSIOInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_HSIO;
}

void HSIOInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The HSIO is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_HSIO), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void HSIOInstrument::createSpecialGroups()
{
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	Cosmos::BitMask txMsk;
	Cosmos::BitMask rxMsk;
	int slot = getSlotId();
	std::string chnName;
#if 0
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_HSIO; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_HSIO, UTL_HWTYPE_HSIO, chnName, tMsk, systemTypeName);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_HSIO; ++idx)
		tMsk += idx + getBaseRsrc();
	//XSeries::XSResourceHelper::growResourceGroup(slot, UTL_HWTYPE_HSIO, tMsk);
	growResourceGroup(UTL_HWTYPE_HUGEBUS, tMsk);

    // Add this line just to associate HSIO_RX and HSIO_TX resources with LTXC_HSIO instrument type
    tMsk = 0;
    tMsk += getBaseRsrc();  // dummy set
    Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_TX, tMsk);
    Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_RX, tMsk);
#else
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_HSIO; ) {		//	each channel is 4 resources
		tMsk = 0; tMsk += idx + getBaseRsrc(); txMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx++, slot, MAX_RESOURCES_PER_BOARD_HSIO, UTL_XS_CHDESIG_TX, chnName, tMsk, systemTypeName);
		tMsk = 0; tMsk += idx + getBaseRsrc(); txMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx++, slot, MAX_RESOURCES_PER_BOARD_HSIO, UTL_XS_CHDESIG_TX, chnName, tMsk, systemTypeName);
		tMsk = 0; tMsk += idx + getBaseRsrc(); rxMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx++, slot, MAX_RESOURCES_PER_BOARD_HSIO, UTL_XS_CHDESIG_RX, chnName, tMsk, systemTypeName);
		tMsk = 0; tMsk += idx + getBaseRsrc(); rxMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx++, slot, MAX_RESOURCES_PER_BOARD_HSIO, UTL_XS_CHDESIG_RX, chnName, tMsk, systemTypeName);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_HSIO; ++idx)		//	each channel is 4 resources
		tMsk += idx + getBaseRsrc();
	Xseries::XSResourceHelper::growResourceGroup(UTL_HWTYPE_HSIO,    tMsk);
	Xseries::XSResourceHelper::growResourceGroup(UTL_HWTYPE_HSIO_TX, txMsk);
	Xseries::XSResourceHelper::growResourceGroup(UTL_HWTYPE_HSIO_RX, rxMsk);

#if 0
	Xseries::XSResourceHelper::growResourceGroup(UTL_HWTYPE_HUGEBUS, tMsk);

    // Add this just to associate HSIO_TX and HSIO_RX resources with LTXC_PHX_HSIO instrument type
    tMsk = 0;
    tMsk += getBaseRsrc();  // dummy set
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_TX, tMsk);
    Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_RX, tMsk);
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_TX, tMsk);
    Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_RX, tMsk);
#endif
#endif
}

void HSIOInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
