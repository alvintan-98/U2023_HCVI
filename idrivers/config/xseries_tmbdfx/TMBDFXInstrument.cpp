/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "TMBDFXInstrument.h" // 1st include to assure can compile standalone.
#include "TMBDFXGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include <algorithm>

#include <boost/lexical_cast.hpp>

// lc-comp/core/testerbus

using namespace LTXC;
using Xseries::TMBDFXInstrument;

using Xseries::TH_TMBDFXInstrument;
using Xseries::TH_TMBDFX_DIRInstrument;
using Xseries::TH_TMBDFX_DIR_REFCLKInstrument;
using Xseries::TH_TMBDFX_DIR_TMPInstrument;
using Xseries::TH_TMBDFX_DIR_TMP_REFCLKInstrument;
using Xseries::TH_TMBDFX_REFCLKInstrument;
using Xseries::TH_TMBDFX_TMUInstrument;
using Xseries::TH_TMBDFX_TMU_REFCLKInstrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<TH_TMBDFXInstrument>                 TH_TMBDFXInstrumentFac                  ("LTXC_TH_TMBDFX");
	Xseries::InstrumentFactory<TH_TMBDFX_DIRInstrument>             TH_TMBDFX_DIRInstrumentFac              ("LTXC_TH_TMBDFX_DIR");
	Xseries::InstrumentFactory<TH_TMBDFX_DIR_REFCLKInstrument>      TH_TMBDFX_DIR_REFCLKInstrumentFac       ("LTXC_TH_TMBDFX_DIR_REFCLK");
	Xseries::InstrumentFactory<TH_TMBDFX_DIR_TMPInstrument>         TH_TMBDFX_DIR_TMPInstrumentFac          ("LTXC_TH_TMBDFX_DIR_TMP");
	Xseries::InstrumentFactory<TH_TMBDFX_DIR_TMP_REFCLKInstrument>  TH_TMBDFX_DIR_TMP_REFCLKInstrumentFac   ("LTXC_TH_TMBDFX_DIR_TMP_REFCLK");
	Xseries::InstrumentFactory<TH_TMBDFX_REFCLKInstrument>          TH_TMBDFX_REFCLKInstrumentFac           ("LTXC_TH_TMBDFX_REFCLK");
	Xseries::InstrumentFactory<TH_TMBDFX_TMUInstrument>             TH_TMBDFX_TMUInstrumentFac              ("LTXC_TH_TMBDFX_TMU");
	Xseries::InstrumentFactory<TH_TMBDFX_TMU_REFCLKInstrument>      TH_TMBDFX_TMU_REFCLKInstrumentFac       ("LTXC_TH_TMBDFX_TMU_REFCLK");

  void growResourceGroup(std::string const &name, const Cosmos::BitMask &addBits) {
    Core::Resource prev(name);
    Cosmos::BitMask newBits(addBits);
    newBits |= prev.constructMask();
    Core::ResourceManager::Reference().createResourceGroup(name, newBits);
  }

  void createSlotChanResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask )
  {
		if(!chDesig)
		  COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createSlotChanResourceGroup ", "chDesig is NULL");

		std::string 	suffix;
		const char* suff[] = { "A" , "B", "TRIG" };
		suffix += suff[idx % 3];
    
		chnName = Xseries::XSResourceHelper::getSlotChannelSyntax( (idx / 3) + 1, slot, chDesig, suffix);
#if 0
		printf( "\t ###########  SlotChan :: idx %3d slot %3d maxChns %4d  :: chnName %-16s suffix %-3s\n", idx, slot, maxChns, chnName.c_str(), suffix.c_str() );
#endif
		Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
	}
}

//---------------------------------------------------------------------------------------------
TH_TMBDFXInstrument::TH_TMBDFXInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	TMBDFXInstrument(id,bigBus,hugeBus)
{
}

TH_TMBDFXInstrument::~TH_TMBDFXInstrument()
{
}

const std::string &TH_TMBDFXInstrument::getFactoryName() const
{
	return TH_TMBDFXInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
TH_TMBDFX_DIRInstrument::TH_TMBDFX_DIRInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus *hugeBus) :
	TMBDFXInstrument(id,bigBus,hugeBus)
{
}

TH_TMBDFX_DIRInstrument::~TH_TMBDFX_DIRInstrument()
{
}

const std::string &TH_TMBDFX_DIRInstrument::getFactoryName() const
{
	return TH_TMBDFX_DIRInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
TH_TMBDFX_DIR_REFCLKInstrument::TH_TMBDFX_DIR_REFCLKInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus *hugeBus) :
	TMBDFXInstrument(id,bigBus,hugeBus)
{
}

TH_TMBDFX_DIR_REFCLKInstrument::~TH_TMBDFX_DIR_REFCLKInstrument()
{
}

const std::string &TH_TMBDFX_DIR_REFCLKInstrument::getFactoryName() const
{
	return TH_TMBDFX_DIR_REFCLKInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
TH_TMBDFX_DIR_TMPInstrument::TH_TMBDFX_DIR_TMPInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus *hugeBus) :
	TMBDFXInstrument(id,bigBus,hugeBus)
{
}

TH_TMBDFX_DIR_TMPInstrument::~TH_TMBDFX_DIR_TMPInstrument()
{
}

const std::string &TH_TMBDFX_DIR_TMPInstrument::getFactoryName() const
{
	return TH_TMBDFX_DIR_TMPInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
TH_TMBDFX_DIR_TMP_REFCLKInstrument::TH_TMBDFX_DIR_TMP_REFCLKInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus *hugeBus) :
	TMBDFXInstrument(id,bigBus,hugeBus)
{
}

TH_TMBDFX_DIR_TMP_REFCLKInstrument::~TH_TMBDFX_DIR_TMP_REFCLKInstrument()
{
}

const std::string &TH_TMBDFX_DIR_TMP_REFCLKInstrument::getFactoryName() const
{
	return TH_TMBDFX_DIR_TMP_REFCLKInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
TH_TMBDFX_REFCLKInstrument::TH_TMBDFX_REFCLKInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus *hugeBus) :
	TMBDFXInstrument(id,bigBus,hugeBus)
{
}

TH_TMBDFX_REFCLKInstrument::~TH_TMBDFX_REFCLKInstrument()
{
}

const std::string &TH_TMBDFX_REFCLKInstrument::getFactoryName() const
{
	return TH_TMBDFX_REFCLKInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
TH_TMBDFX_TMUInstrument::TH_TMBDFX_TMUInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus *hugeBus) :
	TMBDFXInstrument(id,bigBus,hugeBus)
{
}

TH_TMBDFX_TMUInstrument::~TH_TMBDFX_TMUInstrument()
{
}

const std::string &TH_TMBDFX_TMUInstrument::getFactoryName() const
{
	return TH_TMBDFX_TMUInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
TH_TMBDFX_TMU_REFCLKInstrument::TH_TMBDFX_TMU_REFCLKInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus *hugeBus) :
	TMBDFXInstrument(id,bigBus,hugeBus)
{
}

TH_TMBDFX_TMU_REFCLKInstrument::~TH_TMBDFX_TMU_REFCLKInstrument()
{
}

const std::string &TH_TMBDFX_TMU_REFCLKInstrument::getFactoryName() const
{
	return TH_TMBDFX_TMU_REFCLKInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
TMBDFXInstrument::TMBDFXInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus * hugeBus) :
	Instrument(id),
	_myBus(_instrInfo, bigBus, hugeBus),
	_board(_instrInfo, _myBus.getBigBus())
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);
	if ((! hugeBus) || (hugeBus == &Core::RegisterBus::getNullBus())) {
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::TMBDFXInstrument", "hugeBus is NULL");
    }
	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
}

TMBDFXInstrument::~TMBDFXInstrument()
{
}

const std::string &TMBDFXInstrument::getInstallDir() const
{
	return TH_TMBDFXInstrumentFac.findInstallDir();
}

void TMBDFXInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool TMBDFXInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void TMBDFXInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void TMBDFXInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void TMBDFXInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void TMBDFXInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void TMBDFXInstrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int TMBDFXInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_TMBDFX;
}

void TMBDFXInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The TMBDFX is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_TMBDFX), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void TMBDFXInstrument::createSpecialGroups()
{
							    
#if 0
    const char *baseName(
        _board.isDir() 
			? ( _board.isTmu() ? ( _board.isRefclk() ? UTL_XS_CHDESIG_CLK : UTL_XS_CHDESIG_TMP ) 
							   : ( _board.isRefclk() ? UTL_XS_CHDESIG_CLK : UTL_XS_CHDESIG_DIR ) )
			: ( _board.isTmu() ? ( _board.isRefclk() ? UTL_XS_CHDESIG_CLK : UTL_XS_CHDESIG_TMU ) 
			    			   : ( _board.isRefclk() ? UTL_XS_CHDESIG_CLK : UTL_XS_CHDESIG_DP ) ) );
#endif
    const char *resourceGroup(
        _board.isDir() ? _board.isTmu() ? _board.isRefclk() ? UTL_HWTYPE_TH_TMBDFX_DIR_TMP_REFCLK
                                                            : UTL_HWTYPE_TH_TMBDFX_DIR_TMP
        /*  isDir() */   /* !isTMU() */ : _board.isRefclk() ? UTL_HWTYPE_TH_TMBDFX_DIR_REFCLK
                                                            : UTL_HWTYPE_TH_TMBDFX_DIR
        /* !isDir() */ : _board.isTmu() ? _board.isRefclk() ? UTL_HWTYPE_TH_TMBDFX_TMU_REFCLK
                                                            : UTL_HWTYPE_TH_TMBDFX_TMU
        /* !isDir() */   /* !isTMU() */ : _board.isRefclk() ? UTL_HWTYPE_TH_TMBDFX_REFCLK
                                                            : UTL_HWTYPE_TH_TMBDFX);

#if 0
	printf ( "\t ######################   isDir %d  isTmu %d isRefClk %d : '%-4s' Resource group '%-12s'\n", _board.isDir(), _board.isTmu(), _board.isRefclk(), baseName, resourceGroup );
#endif

	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
#if 0
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_TMBDFX; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_TMBDFX, resourceGroup, chnName, tMsk );
	}
#endif

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_TMBDFX; ++idx)
		tMsk += idx + getBaseRsrc();

	// Create this resource group unconditionally.  If we are executing this
	// driver, then the TMBDFX board is present in the tester.
	growResourceGroup("FXCBIT", tMsk);
	if (_board.isRefclk())
		growResourceGroup(UTL_XS_CHDESIG_CLK, tMsk);

    // Contribute to the supersets

	//SPR 164676 - Add for DCV
	Xseries::XSResourceHelper::growResourceGroup(UTL_HWTYPE_TH_TMBDFX, tMsk);
	growResourceGroup("TMBDFX", tMsk);

#if 0
    // All 8 types are supersets of TMBDF
    if ( _board.isDir() ) {
        Xseries::XSResourceHelper::growResourceGroup(UTL_HWTYPE_TH_TMBDFX_DIR, tMsk);
    }

    if ( _board.isTmp() ) {
        // TMP = TMP + REFCLK_TMP
        Xseries::XSResourceHelper::growResourceGroup(UTL_HWTYPE_TH_TMBDFX_DIR_TMP, tMsk);
    }

    if ( _board.isTmu() ) {
        // TMU = TMU + REFCLK_TMU + TMP + REFCLK_TMP
        Xseries::XSResourceHelper::growResourceGroup(UTL_HWTYPE_TH_TMBDFX_TMU, tMsk);
    }

    if ( _board.isRefclk() ) {
        // REFCLK = REFCLK + TMU_REFCLK + DIR_REFCLK + DIR_TMP_REFCLK
        Xseries::XSResourceHelper::growResourceGroup(UTL_HWTYPE_TH_TMBDFX_REFCLK, tMsk);
    }

    if ( _board.isDir() && _board.isRefclk() ) {
        Xseries::XSResourceHelper::growResourceGroup(UTL_HWTYPE_TH_TMBDFX_DIR_REFCLK, tMsk);
    }
#endif

	if ( _board.isTmp())
	{
		for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_TMBDFX; ++idx) {
			tMsk = 0; tMsk += idx + getBaseRsrc();
			// Create elemental resources.
#if 1
			createSlotChanResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_TMBDFX, UTL_XS_CHDESIG_TMU, chnName, tMsk );
#else
			// TODO:  enable this code (and disable FXTMU) when the physical driver
			// supports both FXTMP and FXTMU hardware types.
			createSlotChanResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_TMBDFX, UTL_XS_CHDESIG_TMU, chnName, tMsk );
#endif
		}

		tMsk = 0;
		for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_TMBDFX; ++idx)
			tMsk += idx + getBaseRsrc();
		Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_TMP, tMsk);
#if 1
		growResourceGroup("FXTMU", tMsk);
#else
		// TODO:  enable this code (and disable FXTMU) when the physical driver
		// supports both FXTMP and FXTMU hardware types.
		growResourceGroup("FXTMP", tMsk);
#endif
	}
	else if ( _board.isTmu())
	{
		for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_TMBDFX; ++idx) {
			tMsk = 0; tMsk += idx + getBaseRsrc();
			// Create elemental resources.
			createSlotChanResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_TMBDFX, UTL_XS_CHDESIG_TMU, chnName, tMsk );
		}

		tMsk = 0;
		for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_TMBDFX; ++idx)
			tMsk += idx + getBaseRsrc();
		Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_TMU, tMsk);
		growResourceGroup("FXTMU", tMsk);
		// FXTMP has unique features that TMU does not.  If the board is a TMP,
		// create an additional resource group for that.
		if (_board.isTmp()) {
			Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_TMP, tMsk);
			growResourceGroup("FXTMP", tMsk);
		}
	}

}

void TMBDFXInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
