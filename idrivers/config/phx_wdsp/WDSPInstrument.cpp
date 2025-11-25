/*************************************************************************\
* (c) Copyright 2021,      Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSP_DIG
#include "WDSPInstrument.h"
#include "config/icpi_wdsp/WDSPGlobals.h"

// config
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h" //CpiDcSync_Control2
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "support_lib/rf_config/RFConfigManager.h" // RFSystem

// ICPI Instr Factory to dll icpi_wdsp config driver
#include "config/infrastructures/PhxInfrastruc/independent/ICpiInstFactory.h"

// registers
#define INSTALL_REGTABLE
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#undef INSTALL_REGTABLE

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using namespace LTXC::Phoenix;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
    namespace Phoenix
    {
        Phoenix::InstrumentFactory<WDSPInstrument> WDSPFac("LTXC_PHX_WDSP", Phoenix::InstrumentPciFabric::SharedPCI);
        Phoenix::CpiBasicUserEvent::BasicAcc WdspEvents(Phoenix::CpiBasicUserEvent::ActMask);
    }
}

namespace {
    Core::InstrumentId _icpiInstrId("LTXC","WDSP","40.AA","979-1817");

    // Get ICPI instrument factory.  This will load the DLL, resolving all outstanding icpi_wdsp symbols.
    Phoenix::ICpi::InstrFactoryItf *_icpiFacWdsp(Phoenix::ICpi::InstrFactoryItf::findFactory(_icpiInstrId,true));

    Phoenix::CpiDcSync_Control2 &getPowerIta(Core::InstrumentTypeInfo &tinfo, const std::string &clkModRev)
    {
        // Get / Register our PowerIta control unit for our instrument type.
        // We use a type 2 setup (400kHz to 780kHz program range with system default of 500kHz).
        double min= 2000e3,  max = 3000e3,  dflt= 2500e3, nmin = 1000e3, nmax = 1500e3, ndflt = 1250e3;
        if (clkModRev.compare(0, 2, "00", 2) > 0) { // -01 and later clock module use higher frequency
            nmin = 2000e3;
            nmax = 3000e3;
            ndflt = 2500e3;
        }
        static Phoenix::CpiDcSync_Control2 *pwrIta = new Phoenix::CpiDcSync_Control2(tinfo,  Phoenix::CpiDcSync_Control2::phase0, min,  max,  dflt, Phoenix::CpiDcSync_Control2::phase0, nmin, nmax, ndflt); // Compiler will make this thread safe 1-time execution.
        return *pwrIta;
    }

    static XDB::RegisterTable &WDSP_DIGSeg1()
    {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("WDSPSeg1", WDSP_DIG::SEG1::SAIL::installRegTable);
        return *instance;
    }

    static XDB::RegisterTable &WDSP_DIGSeg2()
    {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("WDSPSeg2", WDSP_DIG::SEG2::SAIL::installRegTable);
        return *instance;
    }

    static XDB::RegisterTable &kayakRegs()
    {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("Kayak", WDSP_DIG::SPIBUS::KAYAK::installRegTable);
        return *instance;
    }
} // namespace

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument methods
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::WDSPInstrument()
// Note:
// The theory here is that the third argument to the Sailboat module construction
//  is the register bus to use solely for FLASH loading. This is part of a mechanism
//  we have called LoadAssist. This is an object that is attached to an FPGA loader
//  object, if necessary, to perform a specific action once the load is complete.
//  Most FPGA?s don't need this, so none is attached. When loading FPGAs from
//  FLASH, such as CPIn or Sailboat, after the FLASH is loaded, we need to cause
//  a HW trigger to force the FPGA to reload from its FLASH, usually by toggling
//  a HW pin. For instrument CPI, this is done via a specific sequence of states
//  on the FLASH MUX lines sent to each slot. For the THCTL CPIn, it is done by
//  toggling a GPIO pin on the Plx8112 that drives it. For Sailboat, this is done
//  by toggling a GPIO pin on the CPIn, however, this control only exists on SEG1
//  of the CPIn, so we need a reference to the seg1 register bus. Furthermore,
//  since this toggle drives BOTH sailboats, we ONLY want to do it after the seg2
//  FLASH is loaded, if we do it after seg1, the seg2 gets reloaded and since
//  itself drives the FLASH write, is not ready to go when we try to program
//  seg2, and that fails. To prevent seg1 from triggering the load, the global
//  NullBus is passed, and the specialized LoadAssist object for Sailboat
//  (see  SailboatModule::SBLoadAssist::triggerLoad in SailboatModule.cpp) tests
//  for this and does not trigger the load in this case. For seg2, we need to
//  reference to seg1 since the CPIn GPIO control registers are in seg1 space
//  only. Bottom line, these should not have been changed from the ICPI version.
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
WDSPInstrument::WDSPInstrument(Core::InstrumentId const& instrument_id, Phoenix::InstrumentPciFabric& pci) :
    Instrument(instrument_id),
    _pci(_instrInfo, 0, 0, &pci),
    _cpin(_instrInfo, pci),
    _clkMod(_instrInfo, _cpin.getI2cBus("CpiB1")),
    _seg1(_instrInfo, _cpin.getRegisterBus("Seg1"), Core::RegisterBus::getNullBus()),//see Note above
    _seg2(_instrInfo, _cpin.getRegisterBus("Seg2"), _cpin.getRegisterBus("Seg1")),//see Note above
    _spiBus(_cpin.allocateSpiPort(1), _cpin.getRegisterBus("Seg1"), "Kayak", 10, true, kayakRegs()),
    _kayakBus(_spiBus.registerToBusManager()),
    _kayak(_instrInfo, _cpin.allocateSpiPort(2), _cpin.getRegisterBus("Seg1"), _kayakBus, true)
{
    registerCore(_cpin, _cpin.idEeprom(), _cpin.instrHistory(), _cpin.calDataStore());
    registerModule(_pci);
    registerModule(_clkMod);
    registerModule(_kayak);
    registerModule(_seg1);
    registerModule(_seg2);
    _cpin.mergeSegRegTbl(1, WDSP_DIGSeg1());
    _cpin.mergeSegRegTbl(2, WDSP_DIGSeg2());

    WdspEvents.registerToLink(_cpin.getEventLink());

    Core::JTagDevice *jtagSec1Ptr(new Core::JTagDevice(_cpin.getJTagPort("JTag2_0"), _seg1.getName(), 1, _seg1.getJTagDevControl()));
    Core::JTagDevice *jtagSec2Ptr(new Core::JTagDevice(_cpin.getJTagPort("JTag2_1"), _seg2.getName(), 1, _seg2.getJTagDevControl()));

    _pci.finalizeConstruction();
    _seg1.finalizeConstruction(jtagSec1Ptr);
    _seg2.finalizeConstruction(jtagSec2Ptr);
    _cpin.registerRegBus(_kayakBus);
    _kayak.finalizeConstruction(_cpin.getJTagPort("JTag1_1"));
    _cpin.finalizeConstruction(new Core::JTagDevice(_cpin.getJTagPort("JTag1_0"), "CPIn", 1, _cpin.getJTagDevControl()));
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::getFactoryName()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::string const& WDSPInstrument::getFactoryName() const
{
    return (getId().getFullName());
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::getInstallDir()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const std::string& WDSPInstrument::getInstallDir() const
{
    return WDSPFac.findInstallDir();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::getResourceSpaceSize()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int WDSPInstrument::getResourceSpaceSize() const
{
    int actRsrcs(WDSP_DIG::MAX_RESOURCES_PER_BOARD);
    int adcRsrcs(4);
    int dfaRsrcs(4);
    return actRsrcs+adcRsrcs+dfaRsrcs;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::initialize()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::initialize(Core::HWContext& hwc)
{
    if (isConfigured())
        Instrument::initSerial(hwc);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::checkAndClearStatus()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool WDSPInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus& estat)
{
    return  _pci.checkAndClearStatus(estat) | _cpin.checkAndClearStatus(estat) | _seg1.checkAndClearStatus(estat) | _seg2.checkAndClearStatus(estat) | _kayak.checkAndClearStatus(estat);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::fullReset()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::fullReset(Core::HWContext& hwc)
{
    if (isConfigured())
        Instrument::resetSerial(hwc);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::fastReset()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::fastReset(Core::HWContext& hwc)
{
    // Intentionally left blank
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::instantiateDrivers()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::instantiateDrivers()
{
    _cpin.instantiateDrivers(_instrInfo.accessTypeInfo());

    // directly load associated PhysicalDrivers.
    std::string const testerType("PHX");
    std::string const &installDir(getInstallDir());
    CommonSys::PluginFinder::loadIDriver(testerType, WDSP_DIG::UTL_DRIVER_NAME_WDSP_DIG, installDir);
    getPowerIta(_instrInfo.accessTypeInfo(), _clkMod.getVRev()); // Register ITA power driver.
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::identifyUnisonIDrivers()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::identifyUnisonIDrivers()
{
    // Intentionally left blank
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::getThreadableRsrcTable()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable& tTbl)
{
    _cpin.getThreadableRsrcTable(tTbl);
}

namespace
{
    // this specialization is needed so we can check for an incompatible configuration
    // with WDSP we cannot share a channel between multiple pins/sites
    class WDSPConfigHelper : public RFSystem::HwConfigTable::InstrHelper {
	~WDSPConfigHelper() {} // Helpers are never deleted.
	public:
		WDSPConfigHelper(const Core::InstrumentInfo &iInfo, Cosmos::PooledString instrArea): InstrHelper(iInfo, instrArea) {}

        // will return the first resource for a given WDSP channel resource
        // for example, DIG_1_A and DIG_1_B will both return DIG_1_A
		const Core::ResourceItem &getPrimaryRsrcItem(const Core::ResourceItem &rhs) const { 
            if (!getInstrInfo().getManagedResources().getMask()[rhs.getRsrcNum()]) return rhs; // Not a WDSP resource
			
            int rId(rhs.getInstrRelativeId());
			rId &= 0xfe; // mask to common shared channel 
			rId += getInstrInfo().getBaseRsrc();
			return Core::ResourceManager::Reference().getResourceItem(rId);
		}

		WDSPConfigHelper(const WDSPConfigHelper&) = delete;
		WDSPConfigHelper &operator=(const WDSPConfigHelper&) = delete;
	};
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::createSpecialGroups()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::createSpecialGroups()
{
    int const slot(getSlotId());
    int const base(getBaseRsrc());
    int index(0);
    std::string slotStr(std::to_string(slot));
    Cosmos::BitMask mask, bMskDig;
    Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());

    // WDSP_DIG (2 segments), 'nn' is slot number
    // TB FW   pin Rsrc  RF JConnector
    //  0  0   DIG_1_A   WDSPDIGnn_J_DIG_1_A
    //  1  1   DIG_1_B   WDSPDIGnn_J_DIG_1_B
    //  2  2   DIG_2_A   WDSPDIGnn_J_DIG_2_A
    //  3  3   DIG_2_B   WDSPDIGnn_J_DIG_2_B    <-- one segment  = 4 resources

    //  4  0   DIG_3_A   WDSPDIGnn_J_DIG_3_A
    //  5  1   DIG_3_B   WDSPDIGnn_J_DIG_3_B
    //  6  2   DIG_4_A   WDSPDIGnn_J_DIG_4_A
    //  7  3   DIG_4_B   WDSPDIGnn_J_DIG_4_B

    // WDSP (2 segments), 'nn' is slot number
    // TB FW   pin Rsrc  RF JConnector
    //  0  0   DIG_1_A   WDSPnn_J_DIG_1_A
    //  1  1   DIG_1_B   WDSPnn_J_DIG_1_B
    //  2  2   DIG_2_A   WDSPnn_J_DIG_2_A
    //  3  3   DIG_2_B   WDSPnn_J_DIG_2_B    <-- one segment  = 4 resources

    //  4  0   DIG_3_A   WDSPnn_J_DIG_3_A
    //  5  1   DIG_3_B   WDSPnn_J_DIG_3_B
    //  6  2   DIG_4_A   WDSPnn_J_DIG_4_A
    //  7  3   DIG_4_B   WDSPnn_J_DIG_4_B

    unsigned short const numChanRsrc(WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
    unsigned short const numSegRsrc(WDSP_DIG::MAX_RESOURCES_PER_SEGMENT);
    unsigned short const numSeg(WDSP_DIG::MAX_SEGMENTS_PER_BOARD);

    for (int segIdx(0); segIdx < numSeg; ++segIdx) {
        for (int rdx(0); rdx < numSegRsrc; ++rdx, ++index) {
            mask = 0;
            mask += index + base;
            bMskDig += mask;
            std::string name(PHXResourceHelper::getSlotChannelSyntax(1 + index / numChanRsrc, slot, "DIG", (rdx % 2) ? "B" : "A"));
            rsrcMgr.createResourceGroup(name, mask);
            // for usage in RFConnectionMap
            std::string nameJ(WDSP_DIG::UTL_BOARD_NAME_WDSP);
            nameJ += slotStr + "_J_" + name.substr(name.find("DIG"));
            rsrcMgr.createResourceGroup(nameJ, mask);
        }
    }
    PHXResourceHelper::growResourceGroup(WDSP_DIG::UTL_BOARD_NAME_WDSP, bMskDig);
    PHXResourceHelper::growResourceGroup(WDSP_DIG::UTL_HWTYPE_WDSP_DIG, bMskDig);// Need both if we want to support original WDSP inhouse

    _cpin.assignBusToModule(1, _seg1);
    _cpin.assignBusToModule(2, _seg2);

    // for usage in RFConnectionMap
    rsrcMgr.growResourceGroup("RF_CONTROL_DIG", bMskDig);
    rsrcMgr.growResourceGroup("RF_CONTROLABLE", bMskDig);
    rsrcMgr.growResourceGroup("RF_CONNMAP_DRAGON", bMskDig);

    // Create our rfConfigHelper. It self registers upon instantiation.
    new WDSPConfigHelper(getInstrInfo(), Cosmos::PooledString("DIG"));

    int count(0);
    for (int segIdx(0); segIdx < numSeg; ++segIdx) {
        for (int rdx(0); rdx < WDSP_DIG::MAX_CHANNELS_PER_SEGMENT; ++rdx, ++index, ++count) {
            mask = 0;
            mask += index + base;
            bMskDig += mask;
            std::string name(PHXResourceHelper::getSlotChannelSyntax(1 + count, slot, "DIGADC"));
            rsrcMgr.createResourceGroup(name, mask);
        }
    }
    count = 0;
    for (int segIdx(0); segIdx < numSeg; ++segIdx) {
        for (int rdx(0); rdx < WDSP_DIG::MAX_CHANNELS_PER_SEGMENT; ++rdx, ++index, ++count) {
            mask = 0;
            mask += index + base;
            bMskDig += mask;
            std::string name(PHXResourceHelper::getSlotChannelSyntax(1 + count, slot, "DIGDFA"));
            rsrcMgr.createResourceGroup(name, mask);
        }
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::hwProbe()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::hwProbe(Core::HWContext& hwc)
{
    _cpin.validateJTag(hwc);
    Cosmos::BitMask seg1, seg2, adc1, adc2, dfa1, dfa2;
    int index(getBaseRsrc());

    // Segment resources
    for (int idx(0); idx < WDSP_DIG::MAX_RESOURCES_PER_SEGMENT; ++idx)
        seg1 += index++; // Resource (Channel DIG 1A,1B,2A,2B) on Seg1
    for (int idx(0); idx < WDSP_DIG::MAX_RESOURCES_PER_SEGMENT; ++idx)
        seg2 += index++; // Resource (Channel DIG 3A,3B,4A,4B) on Seg2
    _cpin.initBus(0, Cosmos::BitMask::emptyMask());
    _cpin.initBus(1, seg1);
    _cpin.initBus(2, seg2);

    // ADC resources
    for (int idx(0); idx < 2; ++idx)
        adc1 += index++; // Resource (Channel DIG 1,2) on Seg1
    for (int idx(0); idx < 2; ++idx)
        adc2 += index++; // Resource (Channel DIG 1,2) on Seg2
    _seg1.getRawADCBus().setupBusInfo(adc1);
    _seg2.getRawADCBus().setupBusInfo(adc2);

    // DFA resources
    for (int idx(0); idx < 2; ++idx)
        dfa1 += index++; // Resource (Channel DIG 1,2) on Seg1
    for (int idx(0); idx < 2; ++idx)
        dfa2 += index++; // Resource (Channel DIG 1,2) on Seg2
    _seg1.getDFABus().setupBusInfo(dfa1);
    _seg2.getDFABus().setupBusInfo(dfa2);

    registerRsrcList(seg1 + seg2 + adc1 + adc2 + dfa1 + dfa2);
    _state = Instanciated;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::configFinalize()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::configFinalize(Core::HWContext& hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (!_cpin.isAlive(hwc))
        _state = ConfigError;
    else
        Instrument::configFinalize(hwc, cmode);
    if (isConfigured()) {
        Cosmos::BitMask pollerSegments;
        if (_seg1.isConfigured()) pollerSegments += 1;
        if (_seg2.isConfigured()) pollerSegments += 2;
        _cpin.initializeMirror(hwc, pollerSegments);

        getPowerIta(_instrInfo.accessTypeInfo(), _clkMod.getVRev()).initSwitcherFreq(hwc);
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::powerOnReset()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::powerOnReset(Core::HWContext& hwc)
{
    _cpin.powerOnReset(hwc);
}
