/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "HVVIInstrument.h" // Assure can compile standalone.
#include "config/infrastructures/PhxAdaptXInfra/CPIxBasicUserEvAction.h"
#include "config/infrastructures/PhxAdaptXInfra/AdaptXPowerIta.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/xseries_hvvi/HVVIGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "HVVI_MatrixDefines.h"

#include <boost/lexical_cast.hpp>

#define INSTALL_REGTABLE 1
#include "registers/HVVI.h"

using namespace LTXC;
using Phoenix::HVVIInstrument;

namespace {
	Phoenix::InstrumentFactory<HVVIInstrument> HVVIInstrumentFac("LTXC_PHX_HVVI", Phoenix::InstrumentPciFabric::XAdapter);
	Core::InstrumentId _adaptedIdA("LTXC","HVVI","A.1", "974-0259-00");

	// Resource layout:
	enum { RESERVED_RESOURCE_SIZE = 64, MAX_USER_RESOURCES = 48 }; 
	const Cosmos::BitMask _RsrcsHVVI_DUT_PORT("0-31");  // Mapped to BigBus, 8 channels, PortsA-D
	const Cosmos::BitMask _RsrcsHVVI_ALT_PATH("32-47"); // Mapped to MatrixBus, 8 channels AltA&B
	const Cosmos::BitMask _RsrcsHVVI_MtxNeeds("32-55"); // MatrixBus ResourceMapping requirements (overlay altPath).

	// Get X-Series instrument factory.  This will load the DLL, resolving all outstanding X-Series symbols.
	Xseries::InstrFactoryItf *_xFacA(Xseries::InstrFactoryItf::findFactory(_adaptedIdA,true));

	// enum { HVVI_RST = 0x22,  HVVI_RST_SET1 = 1, HVVI_RST_SET7 = 7 };
  	const XDB::RegisterTable HvviSeg0("Hvvi_Seg0", PHX_HVVI::SEG0::installRegTable);
	const XDB::RegisterTable HvviSeg1("Hvvi_Seg1", PHX_HVVI::SEG1::installRegTable);
	const XDB::RegisterTable HvviBig ("HVVI_Big", PHX_HVVI::BIG::installRegTable);
	const XDB::RegisterTable HvviMtx ("SpiBus", PHX_HVVI::SPIBUS::installRegTable);

	// Define the HVVI as an actor/generator of events.
	Phoenix::CPIxBasicUserEvent::ActionCtr _hvviEvents(Phoenix::CpiBasicUserEvent::ActMask |
													  Phoenix::CpiBasicUserEvent::GenMask);

    Phoenix::AdaptXPower &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
        // Get / Register our PowerIta control unit for our instrument type.
        // We use a type 2 setup (400kHz to 780kHz program range with system default of 625kHz).
        static Phoenix::AdaptXPower *pwrIta = new Phoenix::AdaptXPower(tinfo, 400e3); // Compiler will make this thread safe 1-time execution.
        return *pwrIta;
    }

		std::string _marketingName = "LTXC_PHX_HPVI/HVVI";
}

HVVIInstrument::HVVIInstrument(const Core::InstrumentId &adapterId, Phoenix::InstrumentPciFabric &pci) :
	Instrument(adapterId),
	_myBus(_instrInfo, pci, CPIxRegisterMapper::CPIxp/*, &_bigBus*/),
	_jtag1_E0(_myBus.getJTagPort("JTag1"), CPIxJTag::Port1_E0, "JTag1_E0"),
	_xBus(_instrInfo, _myBus.getBigXBus()),
	_board(_instrInfo, _xBus.getBigBus()), // Ported HVVI board does not have separate ID eeprom.
	_matrix(_instrInfo, _myBus.allocateSpiPort(1), _jtag1_E0, _myBus.getRegisterBus("Seg1"), HvviMtx)
{
	_myBus.establishXBusSM(_xBus); // Link xBus to adapter before anything else.

	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);
    registerModule(_matrix);

    _myBus.registerJTagPort(_jtag1_E0);

	// Establish the Instrument Event capabilities.
	_hvviEvents.registerToLink(_myBus.getEventLink());

	// Update / Install XDB register table(s).
	_myBus.updateXRegTbl(HvviBig);
	_matrix.finalizeConstruction();

	_board.updateJtag(*new Core::JTagDevice(_jtag1_E0, "HVVI_BI", 1, Core::JTagDevice::getControl("XC6S")),
					  new Core::JTagDevice(_jtag1_E0, "ADC_CPLD", 2, Core::JTagDevice::getControl("XC2C")));
    // SmartMatrix is device 3 in chain.
    _jtag1_E0.master().setPortIndependentMaxSpeed(_jtag1_E0, 5); // Limit chain to 5MHz without impacting full instrument.

	_myBus.finalizeConstruction();
}

HVVIInstrument::~HVVIInstrument()
{
}

const std::string &HVVIInstrument::getInstallDir() const
{
	return HVVIInstrumentFac.findInstallDir();
}

std::string const &HVVIInstrument::getFactoryName() const
{
	return HVVIInstrumentFac.name();
}

std::string const &HVVIInstrument::getMarketingName() const
{
	return _marketingName;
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
    err |= _matrix.checkAndClearStatus(estat);
	return err;
}

void HVVIInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void HVVIInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void HVVIInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void HVVIInstrument::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo(), false);
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());

    getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.
}

void HVVIInstrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int HVVIInstrument::getResourceSpaceSize() const
{
    return RESERVED_RESOURCE_SIZE;
}

void HVVIInstrument::hwProbe(Core::HWContext &hwc)
{
	_myBus.validateCPIx(hwc); // First validate JTag, this may determine Hw module existence.

	// Fill in our resourceMasks and then establish our bus/resource assignment.
    const Cosmos::BitMask &seg1Msk(Cosmos::BitMask::emptyMask()); // Seg1 internal only.
	const Cosmos::BitMask &big2Msk(Cosmos::BitMask::emptyMask()); // Big2Bus not enabled.
	const Cosmos::BitMask &hugeMsk(Cosmos::BitMask::emptyMask()); // HugeBus not enabled.

	Cosmos::BitMask big1Msk; // The HVVI is on the XSeries bigBus register bus.
	big1Msk += _RsrcsHVVI_DUT_PORT;
	big1Msk.shift(getBaseRsrc()); // Shift into proper position.

    Cosmos::BitMask mtxMsk; // The Matrix is mapped to the Alt path resources.
	mtxMsk  = _RsrcsHVVI_ALT_PATH;
	mtxMsk += _RsrcsHVVI_MtxNeeds; // Overlay with matrix needs.
	mtxMsk.shift(getBaseRsrc()); // Shift into proper position.

    // Set the Xseries BusSM resource mask incase it is needed.
    _xBus.initBus(big1Msk);
    _myBus.initBus(seg1Msk, big1Msk, big2Msk, hugeMsk);
    _matrix.initBus(mtxMsk); // SPI RegBus needs to define its needed resourceMask.
    registerRsrcList(seg1Msk + big1Msk + big2Msk + hugeMsk + mtxMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void HVVIInstrument::createSpecialGroups()
{
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk;

	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
    for (int idx(0); idx < MAX_USER_RESOURCES; ++idx) { // Process 48 user resources.

		tMsk = 0; tMsk += idx + getBaseRsrc();

        const char* port[] = { "_A", "_B", "_C", "_D", "_AltA", "_AltB"};

        int chanId(HVVI_MatrixDefines::calcChanId(idx));
		int portId(HVVI_MatrixDefines::calcPortId(idx));

		std::string chnName = "Slot";
		chnName += boost::lexical_cast<std::string>(getSlotId());
		chnName += ".VI_";
		chnName += boost::lexical_cast<std::string>(chanId + 1);
		chnName += port[portId];
		chnName += "_HF";
		rMgr.createResourceGroup(chnName, tMsk); // First name is the User AdapterBoard channel ID.

		chnName =  "HVVI_Chan";
		chnName += boost::lexical_cast<std::string>(chanId + 1);
		rMgr.growResourceGroup(chnName, tMsk); // Grow system wide groups for QFVI_Chan#

		chnName = "UTL_MATRIX_PORT";
		chnName += port[portId];
		rMgr.growResourceGroup(chnName, tMsk);
	}
    tMsk  = _RsrcsHVVI_DUT_PORT;
	tMsk.shift(getBaseRsrc()); // Shift into proper position.
    rMgr.growResourceGroup("HVVI_DUT_PORTS", tMsk);
	tMsk  = _RsrcsHVVI_ALT_PATH;
	tMsk.shift(getBaseRsrc()); // Shift into proper position.
    rMgr.growResourceGroup("HVVI_ALT_PATHS", tMsk);

	tMsk  = _RsrcsHVVI_DUT_PORT;
	tMsk += _RsrcsHVVI_ALT_PATH;
	tMsk.shift(getBaseRsrc());
	rMgr.growResourceGroup(UTL_HWTYPE_HVVI, tMsk);
	rMgr.growResourceGroup("UTL_VI", tMsk);
    // Add this line just to associate HVVI_BASELINE_3 resource with LTXC_PHX_HVVI instrument type
    //rMgr.growResourceGroup(UTL_HWTYPE_HVVI_BL3, tMsk);

	_myBus.assignBigXBus(_board); // Assign and setup the BigBus resource mapping to the board.
	_matrix.createMatrixHwResources();
}

void HVVIInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;

    getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc);

	_myBus.initializeMirror(hwc, _board.isConfigured()); // All our FPGA's are setup, start the statusMirror/Poller.
}

//---------------------------------------------------
