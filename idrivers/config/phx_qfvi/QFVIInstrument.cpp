/*************************************************************************\
* (c) Copyright 2010-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "QFVIInstrument.h" // Assure can compile standalone.
#include "config/infrastructures/PhxAdaptXInfra/CPIxBasicUserEvAction.h"
#include "config/infrastructures/PhxAdaptXInfra/AdaptXPowerIta.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/xseries_qfvi/QFVIGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "QFVI_MatrixDefines.h"

#include <boost/lexical_cast.hpp>

#define INSTALL_REGTABLE 1
#include "registers/QFVI.h"

using namespace LTXC;
using Phoenix::QFVIInstrument;
namespace {
	Phoenix::InstrumentFactory<QFVIInstrument> QFVIInstrumentFac("LTXC_PHX_QFVI", Phoenix::InstrumentPciFabric::XAdapter);
	Core::InstrumentId _adaptedIdA("LTXC","QFVI_VI","A.1", "974-1073-00");

	// Resource layout:
	enum { MAX_NUM_RESOURCES = 96 };  // =8*2*6;  8 channels, HF/LF,  6-SmartMatrixPorts
	const Cosmos::BitMask _RsrcsQFVI_DUT_PORT("0-63");  // Mapped to BigBus, 8 channels, HF/LF, PortsA-D
	const Cosmos::BitMask _RsrcsQFVI_ALT_PATH("64-95"); // Mapped to MatrixBus.

	// Get X-Series instrument factory.  This will load the DLL, resolving all outstanding X-Series symbols.
	Xseries::InstrFactoryItf *_xFacA(Xseries::InstrFactoryItf::findFactory(_adaptedIdA,true));

	// enum { QFVI_RST = 0x22,  QFVI_RST_SET1 = 1, QFVI_RST_SET7 = 7 };
  	const XDB::RegisterTable QfviSeg0("", PHX_QFVI::SEG0::installRegTable);
	const XDB::RegisterTable QfviSeg1("", PHX_QFVI::SEG1::installRegTable);
	const XDB::RegisterTable QfviBig ("", PHX_QFVI::BIG::installRegTable, true);
	const XDB::RegisterTable QfviMtx ("", PHX_QFVI::SPIBUS::installRegTable, true);

	// Define the QFVI as an actor/generator of events.
	Phoenix::CPIxBasicUserEvent::ActionCtr _qfviEvents(Phoenix::CpiBasicUserEvent::ActMask |
													  Phoenix::CpiBasicUserEvent::GenMask);

    Phoenix::AdaptXPower &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
        // Get / Register our PowerIta control unit for our instrument type.
        // We use a type 2 setup (400kHz to 780kHz program range with system default of 625kHz).
        static Phoenix::AdaptXPower *pwrIta = new Phoenix::AdaptXPower(tinfo, 400e3); // Compiler will make this thread safe 1-time execution.
        return *pwrIta;
    }

		std::string const _marketingName = "LTXC_PHX_FPVI/QFVI";
}

QFVIInstrument::QFVIInstrument(const Core::InstrumentId &adapterId, Phoenix::InstrumentPciFabric &pci) :
	Instrument(adapterId),
	_myBus(_instrInfo, pci, CPIxRegisterMapper::CPIxp, &_bigBus),
	_jtag1_E2(_myBus.getJTagPort("JTag1"), CPIxJTag::Port1_E2, "JTag1_E2"),
	_jtag1_E3(_myBus.getJTagPort("JTag1"), CPIxJTag::Port1_E3, "JTag1_E3"),
	_xBus(_instrInfo, _myBus.getBigXBus()),
	_board(_instrInfo, _xBus.getBigBus()), // Ported QFVI board does not have separate ID eeprom.
	_matrix(_instrInfo, _myBus.allocateSpiPort(1), _jtag1_E2, _myBus.getRegisterBus("Seg1"), QfviMtx)
{
	_myBus.establishXBusSM(_xBus); // Link xBus to adapter before anything else.

	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);
    registerModule(_matrix);

    _myBus.registerJTagPort(_jtag1_E2);
    _myBus.registerJTagPort(_jtag1_E3);

	// Establish the Instrument Event capabilities.
	_qfviEvents.registerToLink(_myBus.getEventLink());

	// Update / Install XDB register table(s).
	_myBus.updateXRegTbl(QfviBig);

	_matrix.finalizeConstruction();

	Core::Fpga &bi(_board.getFpga("QFVI_BI"));
	bi.setJTagDevice(*new Core::JTagDevice(_jtag1_E2, bi.getName(), 1, Core::JTagDevice::getControl("XC6S")));
	_board.constructJtagChain(_jtag1_E3);

	_myBus.finalizeConstruction();
}

QFVIInstrument::~QFVIInstrument()
{
}

const std::string &QFVIInstrument::getInstallDir() const
{
	return QFVIInstrumentFac.findInstallDir();
}

std::string const &QFVIInstrument::getFactoryName() const
{
	return QFVIInstrumentFac.name();
}

std::string const &QFVIInstrument::getMarketingName() const
{
	return _marketingName;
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
    err |= _matrix.checkAndClearStatus(estat);
	return err;
}

void QFVIInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void QFVIInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void QFVIInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void QFVIInstrument::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo(), false);
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());

    getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.
}

void QFVIInstrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int QFVIInstrument::getResourceSpaceSize() const
{
	return MAX_NUM_RESOURCES;
}

void QFVIInstrument::hwProbe(Core::HWContext &hwc)
{
	_myBus.validateCPIx(hwc); // First validate JTag, this may determine Hw module existence.

	// Fill in our resourceMasks and then establish our bus/resource assignment.
    const Cosmos::BitMask &seg1Msk(Cosmos::BitMask::emptyMask()); // Seg1 internal only.
	const Cosmos::BitMask &big2Msk(Cosmos::BitMask::emptyMask()); // Big2Bus not enabled.
	const Cosmos::BitMask &hugeMsk(Cosmos::BitMask::emptyMask()); // HugeBus not enabled.

	Cosmos::BitMask big1Msk; // The QFVI is on the XSeries bigBus register bus.
	big1Msk += _RsrcsQFVI_DUT_PORT;
	big1Msk.shift(getBaseRsrc()); // Shift into proper position.

    Cosmos::BitMask mtxMsk; // The Matrix is mapped to the Alt path resources.
	mtxMsk = _RsrcsQFVI_ALT_PATH;
	mtxMsk.shift(getBaseRsrc()); // Shift into proper position.

    // Set the Xseries BusSM resource mask incase it is needed.
    _xBus.initBus(big1Msk);
    _myBus.initBus(seg1Msk, big1Msk, big2Msk, hugeMsk);
    _matrix.initBus(mtxMsk); // SPI RegBus needs to define its needed resourceMask.
    registerRsrcList(seg1Msk + big1Msk + big2Msk + hugeMsk + mtxMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void QFVIInstrument::createSpecialGroups()
{
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk;

	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	for (int idx(0); idx < MAX_NUM_RESOURCES; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();

        const char* suff[] = { "_HF", "_LF" };
        const char* port[] = { "_A", "_B", "_C", "_D", "_AltA", "_AltB"};

        int chanId(QFVI_MatrixDefines::calcChanId(idx));
		int portId(QFVI_MatrixDefines::calcPortId(idx));
		int modeId(QFVI_MatrixDefines::calcModeId(idx));

		std::string chnName = "Slot";
		chnName += boost::lexical_cast<std::string>(getSlotId());
		chnName += ".VI_";
		chnName += boost::lexical_cast<std::string>(chanId + 1);
		chnName += port[portId];
		chnName += suff[modeId];
		rMgr.createResourceGroup(chnName, tMsk); // First name is the User AdapterBoard channel ID.

		chnName =  "QFVI_Chan";
		chnName += boost::lexical_cast<std::string>(chanId + 1);
		rMgr.growResourceGroup(chnName, tMsk); // Grow system wide groups for QFVI_Chan#

		chnName = "QFVI_FORCE_";
		chnName += (modeId ? "LO" : "HI");
		rMgr.growResourceGroup(chnName, tMsk); // Grow system wide groups for QFVI_FORCE_HI/LO.

		chnName = "UTL_MATRIX_PORT";
		chnName += port[portId];
		rMgr.growResourceGroup(chnName, tMsk); // Grow system wide groups for UTL_MATRIX_PORT_xx
	}
    tMsk  = _RsrcsQFVI_DUT_PORT;
	tMsk.shift(getBaseRsrc()); // Shift into proper position.
    rMgr.growResourceGroup("QFVI_DUT_PORTS", tMsk);
	tMsk  = _RsrcsQFVI_ALT_PATH;
	tMsk.shift(getBaseRsrc()); // Shift into proper position.
    rMgr.growResourceGroup("QFVI_ALT_PATHS", tMsk);

	tMsk  = _RsrcsQFVI_DUT_PORT;
	tMsk += _RsrcsQFVI_ALT_PATH;
	tMsk.shift(getBaseRsrc());
	rMgr.growResourceGroup(UTL_HWTYPE_QFVI, tMsk);
	rMgr.growResourceGroup("UTL_VI", tMsk);
    // Add this line just to associate QFVI_BASELINE_3 resource with LTXC_PHX_QFVI instrument type
    //rMgr.growResourceGroup(UTL_HWTYPE_QFVI_BL3, tMsk);

	_myBus.assignBigXBus(_board); // Assign and setup the BigBus resource mapping to the board.
	_matrix.createMatrixHwResources();
        updateManagedRsrcs(_board.getRsrcId()); // assign BigBus rsrcs as managed rsrcs of instrument
}

void QFVIInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;

    getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc);

	_myBus.initializeMirror(hwc, _board.isConfigured()); // All our FPGA's are setup, start the statusMirror/Poller.
}

//---------------------------------------------------
