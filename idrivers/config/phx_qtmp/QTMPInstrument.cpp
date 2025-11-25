/*************************************************************************\
 * (c) Copyright 2013-2016 Ltx-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
 \*************************************************************************/
#include "QTMPInstrument.h" // Assure can compile standalone.
#include "config/infrastructures/PhxAdaptXInfra/CPIxBasicUserEvAction.h"
#include "config/infrastructures/PhxAdaptXInfra/AdaptXPowerIta.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/xseries_qtmp/QTMPGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "QTMP_MatrixDefines.h"

#include <boost/lexical_cast.hpp>

#define INSTALL_REGTABLE 1
#include "registers/QTMP.h"

using namespace LTXC;
using Phoenix::QTMPInstrument;

namespace {
    Phoenix::InstrumentFactory<QTMPInstrument> QTMPInstrumentFac("LTXC_PHX_QTMP", Phoenix::InstrumentPciFabric::XAdapter);
    Core::InstrumentId _adaptedIdA("LTXC",UTL_HWTYPE_QTMP,"A.1", "974-1111-00");

	// Resource layout:
	enum { MAX_NUM_RESOURCES = 72 };  // =4*3*6;  4 channels, A/B/TRIG, 6-SmartMatrixPorts
	const Cosmos::BitMask _RsrcsQTMP_DUT_PORT("0-47");  // Mapped to BigBus, 4 channels, ABTrig, PortsA-D
	const Cosmos::BitMask _RsrcsQTMP_ALT_PATH("48-71"); // Mapped to MatrixBus.

    // Get X-Series instrument factory.  This will load the DLL, resolving all outstanding X-Series symbols.
    Xseries::InstrFactoryItf *_xFacA(Xseries::InstrFactoryItf::findFactory(_adaptedIdA,true));
	
    /* TODO VSV OSPREY Iter3
    enum { HSB_RST = 0x22,  HSB_RST_SET1 = 1, HSB_RST_SET7 = 7 };
    */
    const XDB::RegisterTable DigSeg0("Qtmp_Seg0", PHX_QTMP::SEG0::installRegTable);
    const XDB::RegisterTable DigSeg1("Qtmp_Seg1", PHX_QTMP::SEG1::installRegTable);
#if 0
	const XDB::RegisterTable &DigBig ("", PHX_QTMP::BIG::installRegTable (*new XDB::RegisterTable(true, "QTMP_Big")));
	const XDB::RegisterTable &DigMtx ("", PHX_QTMP::SPIBUS::installRegTable (*new XDB::RegisterTable(true, "SpiBus")));
#else
	const XDB::RegisterTable DigBig ("QTMP_Big", PHX_QTMP::BIG::installRegTable, true);
	const XDB::RegisterTable DigMtx ("SpiBus", PHX_QTMP::SPIBUS::installRegTable, true);
#endif

    // Define the QTMP as an actor/generator of events.
    Phoenix::CPIxBasicUserEvent::ActionCtr _digEvents(Phoenix::CpiBasicUserEvent::ActMask |
													  Phoenix::CpiBasicUserEvent::GenMask);

	// Define our local control device to slow the interface down.
	//  We have several mux's in the path which limit the speed.
	Core::JTagDevice::DevControl _xc6x10M("XC6S", 10, 6, 0x09, 0x08, 0x23, 0x21);

    Phoenix::AdaptXPower &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
        // Get / Register our PowerIta control unit for our instrument type.
        // We use a type 2 setup (400kHz to 780kHz program range with system default of 625kHz).
        static Phoenix::AdaptXPower *pwrIta = new Phoenix::AdaptXPower(tinfo, 400e3); // Compiler will make this thread safe 1-time execution.
        return *pwrIta;
    }

    std::string _marketingName = "LTXC_PHX_ATMP/QTMP";
}

QTMPInstrument::QTMPInstrument(const Core::InstrumentId &adapterId, Phoenix::InstrumentPciFabric &pci) :
    Instrument(adapterId),
    _myBus(_instrInfo, pci, CPIxRegisterMapper::CPIxp, &_bigBus),
	_jtag1_E0(_myBus.getJTagPort("JTag1"), CPIxJTag::Port1_E0, "JTag1_E0"),
    _xBus(_instrInfo, _myBus.getBigXBus()),
    _board(_instrInfo, _xBus.getBigBus()), // Ported QTMP board does not have separate ID eeprom.
    _tmuA(_instrInfo, 0, _xBus.getBigBus()),
    _tmuB(_instrInfo, 1, _xBus.getBigBus()),
    _matrix(_instrInfo, _myBus.allocateSpiPort(1), _jtag1_E0, _myBus.getRegisterBus("Seg1"), DigMtx)
{
    _myBus.establishXBusSM(_xBus); // Link xBus to adapter before anything else.

    registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
    registerModule(_board);
    registerModule(_tmuA);
    registerModule(_tmuB);
    registerModule(_matrix);

    _myBus.registerJTagPort(_jtag1_E0);

    // Establish the Instrument Event capabilities.
    _digEvents.registerToLink(_myBus.getEventLink());

    // Update / Install XDB register table(s).
    _myBus.updateXRegTbl(DigBig);

	_matrix.finalizeConstruction();

	Core::Fpga &bi(_board.getFpga("QTMP_BI")); // Force to slower 10MHz interface.
	bi.setJTagDevice(*new Core::JTagDevice(_jtag1_E0, bi.getName(), 1, _xc6x10M));

    _myBus.finalizeConstruction();
}

QTMPInstrument::~QTMPInstrument()
{
}

const std::string &QTMPInstrument::getInstallDir() const
{
    return QTMPInstrumentFac.findInstallDir();
}

std::string const &QTMPInstrument::getFactoryName() const
{
    return QTMPInstrumentFac.name();
}

std::string const &QTMPInstrument::getMarketingName() const
{
    return _marketingName;
};

void QTMPInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    _myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool QTMPInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    bool err(_myBus.checkAndClearStatus(estat));
    err |= _board.checkAndClearStatus(estat);
    err |= _tmuA.checkAndClearStatus(estat);
    err |= _tmuB.checkAndClearStatus(estat);
    err |= _matrix.checkAndClearStatus(estat);
    return err;
}

void QTMPInstrument::initialize(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // Must do serial initialization for each module / segBus section.
    Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void QTMPInstrument::fullReset(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // Must do serial reset for each module / segBus section.
    Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void QTMPInstrument::fastReset(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // With serial Initialization required, leave fast Reset to the registered drivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void QTMPInstrument::instantiateDrivers()
{
    _myBus.instantiateDrivers(_instrInfo.accessTypeInfo(), false);
    _board.instantiateDrivers(_instrInfo.accessTypeInfo());

    getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.
}

void QTMPInstrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int QTMPInstrument::getResourceSpaceSize() const
{
    return MAX_NUM_RESOURCES;
}

void QTMPInstrument::hwProbe(Core::HWContext &hwc)
{
	Core::JTagMaster::ChainSize cSize(6);
	if (hwc.isSimMode() && (getInstrInfo().getId().partNum().size()==8)) {
		int id = getInstrInfo().getId().partNum()[7] - '0';
		if (id == 7) cSize.numDevs=2;
		if (id == 9) cSize.numDevs=4;
	}
	else
		cSize = _jtag1_E0.master().scanVisible(hwc, _jtag1_E0);
	{
		Core::HWContext::ResourcePusher push(hwc, Core::ResourceManager::Reference().getNullResource(),
											 (cSize.numDevs > 2)); // Use nullResource if JTag does not contain rider.
		doHwProbe(_tmuA, hwc);
	}
	{
		Core::HWContext::ResourcePusher push(hwc, Core::ResourceManager::Reference().getNullResource(),
											 (cSize.numDevs > 4)); // Use nullResource if JTag does not contain rider.
		doHwProbe(_tmuB, hwc);
	}

    // Fill in the JTag umbillical chain and then finalize the Construction.
	if (_tmuA.doesExist()) {
		Core::Fpga &fpga(_tmuA.getFpga("Tmu"));
		new Core::JTagDevice(_jtag1_E0, "ProgA", 3, Core::JTagDevice::getControl("XCF"));
		fpga.setJTagDevice(*new Core::JTagDevice(_jtag1_E0, _tmuA.getName(), 4, Core::JTagDevice::getControl("XC4V")));
	}
	if (_tmuB.doesExist()) {
		Core::Fpga &fpga(_tmuB.getFpga("Tmu"));
		new Core::JTagDevice(_jtag1_E0, "ProgB", 5, Core::JTagDevice::getControl("XCF"));
		fpga.setJTagDevice(*new Core::JTagDevice(_jtag1_E0, _tmuB.getName(), 6, Core::JTagDevice::getControl("XC4V")));
	}

    _myBus.validateCPIx(hwc); // First validate JTag, this may determine Hw module existence.

    // Fill in our resourceMasks and then establish our bus/resource assignment.
    const Cosmos::BitMask &seg1Msk(Cosmos::BitMask::emptyMask()); // Seg1 internal only.
    const Cosmos::BitMask &big2Msk(Cosmos::BitMask::emptyMask()); // Big2Bus not enabled.
    const Cosmos::BitMask &hugeMsk(Cosmos::BitMask::emptyMask()); // HugeBus not enabled.

	Cosmos::BitMask big1Msk; // The QFVI is on the XSeries bigBus register bus.
	big1Msk += _RsrcsQTMP_DUT_PORT;
	big1Msk.shift(getBaseRsrc()); // Shift into proper position.

    Cosmos::BitMask mtxMsk; // The Matrix is mapped to the Alt path resources.
	mtxMsk = _RsrcsQTMP_ALT_PATH;
	mtxMsk.shift(getBaseRsrc()); // Shift into proper position.

    // Set the Xseries BusSM resource mask incase it is needed.
    _xBus.initBus(big1Msk);
    _myBus.initBus(seg1Msk, big1Msk, big2Msk, hugeMsk);
    _matrix.initBus(mtxMsk); // SPI RegBus needs to define its needed resourceMask.
    registerRsrcList(seg1Msk + big1Msk + big2Msk + hugeMsk + mtxMsk);

    _state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void QTMPInstrument::createSpecialGroups()
{
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk, tmuAMsk, tmuBMsk;

    // Create uniquely numbered pre-defined names for resources's.
    //  ** Do the individual Names first so the Resources pick up these names.
    for (int idx(0); idx < MAX_NUM_RESOURCES; ++idx) {
        tMsk = 0; tMsk += idx + getBaseRsrc();

        const char* suff[] = { "_A", "_B", "_TRIG"};
        const char* port[] = { "_A", "_B", "_C", "_D", "_AltA", "_AltB"};

        int chanId(QTMP_MatrixDefines::calcChanId(idx));
		int portId(QTMP_MatrixDefines::calcPortId(idx));
		int suffId(QTMP_MatrixDefines::calcModeId(idx));
	   
        std::string chnName = "Slot";
        chnName += boost::lexical_cast<std::string>(getSlotId());
        chnName += ".TMU_";
        chnName += boost::lexical_cast<std::string>(chanId +1);
        chnName += port[portId];
        chnName += suff[suffId];
        rMgr.createResourceGroup(chnName, tMsk); // First name is the User AdapterBoard channel ID.

		chnName = "QTMP"; // Grow system wide groups.
		if (suffId < 2) chnName += "_PATH";
		chnName += suff[suffId];
		rMgr.growResourceGroup(chnName, tMsk); // Grow system wide groups for QTMP_PATH_A/B, _TRIG.

		chnName = "QTMP_Chan";
        chnName += boost::lexical_cast<std::string>(chanId +1);
		rMgr.growResourceGroup(chnName, tMsk); // Grow system wide groups for QTMP_Chan#

		chnName = "UTL_MATRIX_PORT";
		chnName += port[portId];
		rMgr.growResourceGroup(chnName, tMsk); // Grow system wide groups for UTL_MATRIX_PORT_xx

		// Build up the TMUA/B masks.
		if (chanId < 2) tmuAMsk += tMsk.first();
		else            tmuBMsk += tMsk.first();
    }
    tMsk  = _RsrcsQTMP_DUT_PORT;
	tMsk.shift(getBaseRsrc()); // Shift into proper position.
    tmuAMsk &= tMsk;
    tmuBMsk &= tMsk;
    rMgr.growResourceGroup("QTMP_DUT_PORTS", tMsk);
	tMsk  = _RsrcsQTMP_ALT_PATH;
	tMsk.shift(getBaseRsrc()); // Shift into proper position.
    rMgr.growResourceGroup("QTMP_ALT_PATHS", tMsk);

	tMsk  = _RsrcsQTMP_DUT_PORT;
	tMsk += _RsrcsQTMP_ALT_PATH;
	tMsk.shift(getBaseRsrc());
	rMgr.growResourceGroup(UTL_HWTYPE_QTMP, tMsk);
	rMgr.growResourceGroup("UTL_TMU", tMsk);

    _myBus.assignBigXBus(_board); // Assign and setup the BigBus resource mapping to the board.
	_matrix.createMatrixHwResources();
	if (_tmuA.doesExist()) _tmuA.setRsrcList(tmuAMsk);
	if (_tmuB.doesExist()) _tmuB.setRsrcList(tmuBMsk);
}

void QTMPInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (!_myBus.isAlive(hwc)) _state = ConfigError;
    else Instrument::configFinalize(hwc, cmode);
    if (!isConfigured()) return;

    getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc);

    _myBus.initializeMirror(hwc, _board.isConfigured()); // All our FPGA's are setup, start the statusMirror/Poller.
}

//---------------------------------------------------

