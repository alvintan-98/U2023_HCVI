/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "OVIInstrument.h" // 1st include to assure can compile standalone.
#include "OVIGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include <boost/lexical_cast.hpp>
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using Xseries::OVIInstrument;
using Xseries::XSResourceHelper;

#define INSTALL_REGTABLE 1
#include "OVIRegs.h"

namespace {
	Xseries::InstrumentFactory<OVIInstrument> OVIInstrumentFac("LTXC_OCTAL_VI");

#if 0
	const XDB::RegisterTable &DigBig(XSeries_OVI::BIG::installRegTable(*new XDB::RegisterTable(true, "OVI_Big")));
#else
	const XDB::RegisterTable DigBig("OVI_Big", XSeries_OVI::BIG::installRegTable, true);
#endif
  void growResourceGroup(std::string const &name, Cosmos::BitMask &newBits) {
    Core::Resource prev(name);
    newBits |= prev.constructMask();
    Core::ResourceManager::Reference().createResourceGroup(name, newBits);
  }

  void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask, const char *systemTypeName)
  {
    if(!chDesig)
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup ", "chDesig is NULL");

	/*      kept this block in case it's needed for slot/channel syntax
		// Get index of passed slot in the array of slots available for the instrument 
		// Use -1 for dummy slot
		const int boardSeqCX[]    = { -1, 20,  3, 19,  4, 18,  5, 17 };//Also works for RX
		const int boardSeqMX20C[] = { -1, 11,  3, 10, 13, 21, 14, 20 };
		const int boardSeqDX[]    = { -1,  3,  8,  4,  7,  5,  6 };
		const int boardSeqEX[]    = { -1,  3,  4,  5,  6,  7,  8, 14,    34, 35, 36, 37, 38, 39, 40, 46,    66, 67, 68, 69, 70, 71, 72, 78,    98, 99, 100, 101, 102, 103, 104, 110,    9, 10, 11, 12, 13, 15, 16, 17, 18, 19, 20, 21,    41, 42, 43, 44, 45, 47, 48, 49, 50, 51, 52, 53,    73, 74, 75, 76, 77, 79, 80, 81, 82, 83, 84, 85,    105, 106, 107, 108, 109, 11, 112, 113, 114, 115, 116, 117 };//Also works for MX and LX
		const int* boardSeqStart(0);
		int boardSeqSize(0);
		if( strcmp(systemTypeName, "EX") == 0 ||
			strcmp(systemTypeName, "MX") == 0 ||
			strcmp(systemTypeName, "LX") == 0 )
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

OVIInstrument::OVIInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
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
}

OVIInstrument::~OVIInstrument()
{
}

const std::string &OVIInstrument::getInstallDir() const
{
	return OVIInstrumentFac.findInstallDir();
}

const std::string &OVIInstrument::getFactoryName() const
{
	return OVIInstrumentFac.name();
}

void OVIInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool OVIInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void OVIInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void OVIInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void OVIInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void OVIInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void OVIInstrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int OVIInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return NUM_OVI_RESOURCES;
}

void OVIInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The OVI is on the Xseries register bus.
	for (int idx(NUM_OVI_RESOURCES), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void OVIInstrument::createSpecialGroups()
{
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );
	const char *baseName("OCTAL_VI");
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < NUM_OVI_RESOURCES; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, NUM_OVI_RESOURCES, UTL_XS_CHDESIG_VI, chnName, tMsk, systemTypeName);
	}

	tMsk = 0;
	for (int idx(0); idx < NUM_OVI_RESOURCES; ++idx)
		tMsk += idx + getBaseRsrc();
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_VI, tMsk);
	// Add this line to associate OVI resource with LTXC_OCTAL_VI instrument type
	growResourceGroup("OVI", tMsk);

}

void OVIInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
