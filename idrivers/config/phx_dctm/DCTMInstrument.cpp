/*************************************************************************\
 * (c) Copyright 2013 Ltx-Credence Inc, unpublished work.                  *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
 \*************************************************************************/
#include "DCTMInstrument.h" // Assure can compile standalone.
#include "config/infrastructures/PhxAdaptXInfra/CPIxBasicUserEvAction.h"
#include "config/infrastructures/PhxAdaptXInfra/AdaptXPowerIta.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/xseries_dctm/DCTMGlobals.h"
#include "DCTM_MatrixDefines.h"

#include <boost/lexical_cast.hpp>

#define INSTALL_REGTABLE 1
#include "registers/DCTM.h"
#undef  INSTALL_REGTABLE

using namespace LTXC;
using Phoenix::DCTMInstrument;

namespace {
    Phoenix::InstrumentFactory<DCTMInstrument> DCTMInstrumentFac("LTXC_PHX_DCTM", Phoenix::InstrumentPciFabric::XAdapter);
    Core::InstrumentId _adaptedIdA("LTXC",UTL_HWTYPE_DCTM,"A.1", "974-1123-00");

	// Resource layout:
	enum { RESERVED_RESOURCE_SIZE = 192, MAX_USER_RESOURCES = 168 }; 
	const Cosmos::BitMask _RsrcsDCTM_AC_PORT ( "0-15,32-47,64-79,96-111");  // Mapped to BigBus if AudioRider is present.
	const Cosmos::BitMask _RsrcsDCTM_DC_PORT ("16-31,48-63,80-95,112-127"); // Mapped to BigBus
	const Cosmos::BitMask _RsrcsDCTM_ALT_PATH("128-167"); // Mapped to MatrixBus always present.
	const Cosmos::BitMask _RsrcsDCTM_MtxNeeds("128-171"); // MatrixBus ResourceMapping requirements (overlay altPath).

    // Get X-Series instrument factory.  This will load the DLL, resolving all outstanding X-Series symbols.
    Xseries::InstrFactoryItf *_xFacA(Xseries::InstrFactoryItf::findFactory(_adaptedIdA,true));

    /* TODO VSV OSPREY Iter3
    enum { HSB_RST = 0x22,  HSB_RST_SET1 = 1, HSB_RST_SET7 = 7 };
    */
    const XDB::RegisterTable DigSeg0("Dctm_Seg0", PHX_DCTM::SEG0::installRegTable);
    const XDB::RegisterTable DigSeg1("Dctm_Seg1", PHX_DCTM::SEG1::installRegTable);
    const XDB::RegisterTable DigBig ("DCTM_Big", PHX_DCTM::BIG::installRegTable);
	const XDB::RegisterTable DigMtx ("SpiBus", PHX_DCTM::SPIBUS::installRegTable);

    // Define the DCTM as an actor/generator of events.
    Phoenix::CPIxBasicUserEvent::ActionCtr _digEvents(Phoenix::CpiBasicUserEvent::ActMask |
													  Phoenix::CpiBasicUserEvent::GenMask);

    Phoenix::AdaptXPower &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
        // Get / Register our PowerIta control unit for our instrument type.
        // We use a type 2 setup (400kHz to 780kHz program range with system default of 625kHz).
        static Phoenix::AdaptXPower *pwrIta = new Phoenix::AdaptXPower(tinfo, 400e3); // Compiler will make this thread safe 1-time execution.
        return *pwrIta;
    }
}

DCTMInstrument::DCTMInstrument(const Core::InstrumentId &adapterId, Phoenix::InstrumentPciFabric &pci) :
    Instrument(adapterId),
    _myBus(_instrInfo, pci, CPIxRegisterMapper::CPIxp, &_bigBus),
	_jtag1_E2(_myBus.getJTagPort("JTag1"), CPIxJTag::Port1_E2, "JTag1_E2"),
	_jtag1_E3(_myBus.getJTagPort("JTag1"), CPIxJTag::Port1_E3, "JTag1_E3"),
    _xBus(_instrInfo, _myBus.getBigXBus()),
	_board(_instrInfo, _xBus.getBigBus()), // Ported DCTM board does not have separate ID eeprom.
	_audio(_instrInfo, _xBus.getBigBus()), 
	_matrix(_instrInfo, _myBus.allocateSpiPort(1), _jtag1_E2, _myBus.getRegisterBus("Seg1"), DigMtx)
{
    _myBus.establishXBusSM(_xBus); // Link xBus to adapter before anything else.

    registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
    registerModule(_board);
	registerModule(_audio);
    registerModule(_matrix);
 
    _myBus.registerJTagPort(_jtag1_E2);
    _myBus.registerJTagPort(_jtag1_E3);

    // Establish the Instrument Event capabilities.
    _digEvents.registerToLink(_myBus.getEventLink());

    // Update / Install XDB register table(s).
    _myBus.updateXRegTbl(DigBig);

	_matrix.finalizeConstruction();
    _myBus.finalizeConstruction();
}

DCTMInstrument::~DCTMInstrument()
{
}

const std::string &DCTMInstrument::getInstallDir() const
{
    return DCTMInstrumentFac.findInstallDir();
}

std::string const &DCTMInstrument::getFactoryName() const
{
    return DCTMInstrumentFac.name();
}

void DCTMInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    _myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool DCTMInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    bool err(_myBus.checkAndClearStatus(estat));
    err |= _board.checkAndClearStatus(estat);
    err |= _audio.checkAndClearStatus(estat);
    err |= _matrix.checkAndClearStatus(estat);
    return err;
}

void DCTMInstrument::initialize(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // Must do serial initialization for each module / segBus section.
    Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void DCTMInstrument::fullReset(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // Must do serial reset for each module / segBus section.
    Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void DCTMInstrument::fastReset(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // With serial Initialization required, leave fast Reset to the registered drivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void DCTMInstrument::instantiateDrivers()
{
    _myBus.instantiateDrivers(_instrInfo.accessTypeInfo(), false);
    _board.instantiateDrivers(_instrInfo.accessTypeInfo());
    _audio.instantiateDrivers(_instrInfo.accessTypeInfo());

    getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.
}

void DCTMInstrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int DCTMInstrument::getResourceSpaceSize() const
{
    return RESERVED_RESOURCE_SIZE;
}

void DCTMInstrument::hwProbe(Core::HWContext &hwc)
{
	Core::JTagMaster::ChainSize cSize(2);
	if (hwc.isSimMode()) {
		const std::string &pnum(getInstrInfo().getId().partNum());
		if (!pnum.empty() && ((pnum[pnum.size()-1] & 1) == 0)) // In SimMode, even partNum = No Audio
			cSize.numDevs = 1;
	}
	else  // ScanJTag Chain on real HW
		cSize = _jtag1_E3.master().scanVisible(hwc, _jtag1_E3);

	{
		Core::HWContext::ResourcePusher push(hwc, Core::ResourceManager::Reference().getNullResource(),
											 (cSize.numDevs > 1)); // Use nullResource if JTag does not contain rider.
		doHwProbe(_audio, hwc); // First determine if rider exists.	
	}

    // Fill in the JTag umbillical chain and then finalize the Construction.
	Core::Fpga &hydra(_board.getFpga("Hydra")); // Use 10MHz load speed for this chain.
	hydra.setJTagDevice(*new Core::JTagDevice(_jtag1_E3, hydra.getName(), 1, Core::JTagDevice::getControl("EP3C")));
	if (_audio.doesExist()) {
		Core::Fpga &audio(_audio.getFpga("Audio"));
		audio.setJTagDevice(*new Core::JTagDevice(_jtag1_E3, audio.getName(), 2, Core::JTagDevice::getControl("EP3C")));
	}
    _jtag1_E3.master().setPortIndependentMaxSpeed(_jtag1_E3, 5); // Limit chain to 5MHz without impacting full instrument.

    _myBus.validateCPIx(hwc); // First validate JTag, this may determine Hw module existence.

    // Fill in our resourceMasks and then establish our bus/resource assignment.
    const Cosmos::BitMask &seg1Msk(Cosmos::BitMask::emptyMask()); // Seg1 internal only.
    const Cosmos::BitMask &big2Msk(Cosmos::BitMask::emptyMask()); // Big2Bus not enabled.
    const Cosmos::BitMask &hugeMsk(Cosmos::BitMask::emptyMask()); // HugeBus not enabled.

    Cosmos::BitMask big1Msk; // The DCTM is on the XSeries bigBus register bus.
	big1Msk += _RsrcsDCTM_DC_PORT;
	if (_audio.doesExist())  // Only add audio resources if rider card exists.
		big1Msk += _RsrcsDCTM_AC_PORT;
	big1Msk.shift(getBaseRsrc()); // Shift into proper position.

    Cosmos::BitMask mtxMsk; // The Matrix is mapped to the Alt path resources.
	mtxMsk  = _RsrcsDCTM_ALT_PATH;
	mtxMsk |= _RsrcsDCTM_MtxNeeds;
	mtxMsk.shift(getBaseRsrc()); // Shift into proper position.

    // Set the Xseries BusSM resource mask incase it is needed.
    _xBus.initBus(big1Msk);
    _myBus.initBus(seg1Msk, big1Msk, big2Msk, hugeMsk);
    _matrix.initBus(mtxMsk); // SPI RegBus needs to define its needed resourceMask.
    registerRsrcList(seg1Msk + big1Msk + big2Msk + hugeMsk + mtxMsk);

    _state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void DCTMInstrument::createSpecialGroups()
{
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
    Cosmos::BitMask tMsk;

    // Create uniquely numbered pre-defined names for resources's.
    //  ** Do the individual Names first so the Resources pick up these names.
    for (int idx(0); idx < MAX_USER_RESOURCES; ++idx) {
		if (!_audio.doesExist() && _RsrcsDCTM_AC_PORT[idx])
			continue; // No audio rider.

        tMsk = 0; tMsk += idx + getBaseRsrc();

        const char* suff[] = { "_MH", "_ML", "_HF", "_LF" };
        const char* port[] = { "_A", "_B", "_C", "_D", "_AltA", "_AltB"};

        int chanId(DCTM_MatrixDefines::calcChanId(idx));
		int portId(DCTM_MatrixDefines::calcPortId(idx));
		int modeId(DCTM_MatrixDefines::calcModeId(idx));
		int suffId(((modeId % 2) * 2) + DCTM_MatrixDefines::calcDiffId(idx));

        const char* pref((modeId/2) ? "DC" : "AC");

		std::string chnName = "Slot"; 
		chnName += boost::lexical_cast<std::string>(getSlotId());
		chnName += ".DCTM";
		chnName += pref;
		chnName += "_";
		chnName += boost::lexical_cast<std::string>(chanId + 1);
		chnName += port[portId];
		chnName += suff[suffId];
		rMgr.createResourceGroup(chnName, tMsk); // First name is the User AdapterBoard channel ID.

		chnName =  "DCTM_";
		chnName += ((idx & 8) ? "MEASURE" : "FORCE");
		rMgr.growResourceGroup(chnName, tMsk); // Grow system wide groups for DCTM_MEASURE/FORCE.

		chnName =  "DCTM_Chan";
		chnName += boost::lexical_cast<std::string>(chanId + 1);
		rMgr.growResourceGroup(chnName, tMsk); // Grow system wide groups for DCTM_Chan#

		chnName =  "DCTM_";
		chnName += pref;
		rMgr.growResourceGroup(chnName, tMsk); // Grow system wide groups for DCTM_DC/AC.

		chnName =  "DCTM_DIFF_";
		chnName += ((idx & 1) ? "LO" : "HI");
		rMgr.growResourceGroup(chnName, tMsk); // Grow system wide groups for DCTM_DIFF_HI/LO.

		chnName = "UTL_MATRIX_PORT";
		chnName += port[portId];
		rMgr.growResourceGroup(chnName, tMsk); // Grow system wide groups for UTL_MATRIX_PORT_xx
    }

    tMsk  = _RsrcsDCTM_DC_PORT;
	if (_audio.doesExist())  // Only add audio resources if rider card exists.
		tMsk += _RsrcsDCTM_AC_PORT;
	tMsk.shift(getBaseRsrc()); // Shift into proper position.
    rMgr.growResourceGroup("DCTM_DUT_PORTS", tMsk);
	tMsk  = _RsrcsDCTM_ALT_PATH;
	tMsk.shift(getBaseRsrc()); // Shift into proper position.
    rMgr.growResourceGroup("DCTM_ALT_PATHS", tMsk);

    tMsk  = _RsrcsDCTM_DC_PORT;
	tMsk += _RsrcsDCTM_ALT_PATH;
	if (_audio.doesExist())  // Only add audio resources if rider card exists.
		tMsk += _RsrcsDCTM_AC_PORT;
	tMsk.shift(getBaseRsrc()); // Shift into proper position.
    rMgr.growResourceGroup(UTL_HWTYPE_DCTM, tMsk);

    tMsk  = _RsrcsDCTM_DC_PORT;
	tMsk += _RsrcsDCTM_ALT_PATH;
	if (_audio.doesExist())  // Only add audio resources if rider card exists.
		tMsk += _RsrcsDCTM_AC_PORT;
	tMsk.shift(getBaseRsrc()); // Shift into proper position.
    rMgr.growResourceGroup(UTL_HWTYPE_DCTM, tMsk);
    // Add this line just to associate DCTM_BASELINE_2 resource with LTXC_PHX_DCTM instrument type
    rMgr.growResourceGroup(UTL_HWTYPE_DCTM_BL2, tMsk);

    _myBus.assignBigXBus(_board); // Assign and setup the BigBus resource mapping to the board.
	if (_audio.doesExist()) {
		tMsk = _RsrcsDCTM_AC_PORT;
		tMsk.shift(getBaseRsrc()); // Shift into proper position.
		_audio.setRsrcList(tMsk);// Have module build a RsrcId for the audio Rsrcs.
	}
	_matrix.createMatrixHwResources(); // Then create the specialized HW mapping RsrcId's
}

void DCTMInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (!_myBus.isAlive(hwc)) _state = ConfigError;
    else Instrument::configFinalize(hwc, cmode);
    if (!isConfigured()) return;

    getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc); 

    _myBus.initializeMirror(hwc, _board.isConfigured()); // All our FPGA's are setup, start the statusMirror/Poller.
}

//---------------------------------------------------
