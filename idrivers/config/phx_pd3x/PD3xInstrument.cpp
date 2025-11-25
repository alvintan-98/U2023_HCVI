/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/

// VERSION HISTORY
// 02/10/2020, athongkh - initial version

#include "PD3xInstrument.h" // 1st include to assure can compile standalone.
#include "PD3xGlobals.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "PD3xEvents.h"                                          // for PD3xEvent
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/manager/InstanceTable.h"
#include "testerbus/resource/InstrItemRsrcIter.h"

// Top-level instrument for our type is only place 
// which should include with INSTALL_REGTABLE set.
#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#undef INSTALL_REGTABLE

#include <boost/lexical_cast.hpp>

using namespace LTXC;
using namespace Phoenix;
using namespace PHX_PD3x;                                        // for MAX_RESOURCES_PER_SEGMENT
using Phoenix::PD3xInstr::PD3xBase;
using Phoenix::PD3xInstr::PD3x;

namespace LTXC {
    namespace PHX_PD3x {
        Phoenix::InstrumentFactory<PD3x> PD3x_Fac(UTL_PHX_INSTRUMENT_FAC_PD3x);

        void waitForPeBusy(Core::HWContext &hwc,
            CPIqModule const & myBus,
            PD3xInstr::PD3xModuleSection const & section1,
            PD3xInstr::PD3xModuleSection const & section2,
            PD3xInstr::PD3xModuleSection const & section3,
            PD3xInstr::PD3xModuleSection const & section4,
            int timeout,
            int delay = 0)
        {
            Core::Register &reg(hwc.getRegister());
            Core::HwStatus::TagPtr tag = reg.getTag(delay).get();
            if (section1.isConfigured())
                tag->append(Core::HwStatus::Event(myBus.getRegisterBus("Seg1").getStatusItem("PE_BUSY").get(), Core::HwStatus::IsClear), timeout); 
            if (section2.isConfigured())
                tag->append(Core::HwStatus::Event(myBus.getRegisterBus("Seg2").getStatusItem("PE_BUSY").get(), Core::HwStatus::IsClear), timeout); 
            if (section3.isConfigured())
                tag->append(Core::HwStatus::Event(myBus.getRegisterBus("Seg3").getStatusItem("PE_BUSY").get(), Core::HwStatus::IsClear), timeout); 
            if (section4.isConfigured())
                tag->append(Core::HwStatus::Event(myBus.getRegisterBus("Seg4").getStatusItem("PE_BUSY").get(), Core::HwStatus::IsClear), timeout); 
            hwc.usDelay() |= tag.get();
            hwc.usDelay().wait();
       }

	enum{ // Instancing BusID's for InstancingBusMask.  Id matches PCIe barspace / Segment ID.
	    PD3x_SEG0_BUSMASK = 0x1, // Seg0 = Bar0, No runtime functional registers here.
	    PD3x_SEG1_BUSMASK = 0x2, // Seg1 = Bar1
	    PD3x_SEG2_BUSMASK = 0x4, // Seg2 = Bar2
	    PD3x_SEG3_BUSMASK = 0x8, // Seg3 = Bar3
	    PD3x_ALL_SEGS_BUSMASK = PD3x_SEG1_BUSMASK | PD3x_SEG2_BUSMASK | PD3x_SEG3_BUSMASK
    };
	
    }; // end namespace PHX_PD3x
}; // end namespace LTXC

namespace { // File private namespace.
    Phoenix::CpiDcSync_Control2 &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
        // Get / Register our PowerIta control unit for our instrument type.
        // We use a type 2 setup (1MHz to 1.5MHz program range with system default of 1.25MHz).
        double min= 1e6,  max = 1.5e6,  dflt= 1.25e+6, nmin = 500e3, nmax = 750e3, ndflt = 625e3;
        static Phoenix::CpiDcSync_Control2 *pwrIta = new Phoenix::CpiDcSync_Control2(tinfo, Phoenix::CpiDcSync_Control2::phase0, min,  max,  dflt, Phoenix::CpiDcSync_Control2::phase0, nmin, nmax, ndflt); // Compiler will make this thread safe 1-time execution.
        return *pwrIta;
    }
}

static XDB::RegisterTable &rTbl1()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("PD3_Seg1", PHX_PD3x::SEG1::PD3::installRegTable);
    return *instance;
}

static XDB::RegisterTable &rTbl2()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("PD3_Seg2", PHX_PD3x::SEG2::PD3::installRegTable);
    return *instance;
}

static XDB::RegisterTable &rTbl3()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("PD3_Seg3", PHX_PD3x::SEG3::PD3::installRegTable);
    return *instance;
}

static XDB::RegisterTable &rTbl4()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("PD3_Seg4", PHX_PD3x::SEG4::PD3::installRegTable);
    return *instance;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

PD3xBase::PD3xBase(Core::InstrumentId const &id, Phoenix::InstrumentPciFabric &pci) :
    Instrument(id),
    _myBus(_instrInfo, pci),
    _section1(_instrInfo, _myBus.getRegisterBus("Seg1"), _myBus.getJTagPort("JTag1_1")),
    _section2(_instrInfo, _myBus.getRegisterBus("Seg2"), _myBus.getJTagPort("JTag2_0")),
    _section3(_instrInfo, _myBus.getRegisterBus("Seg3"), _myBus.getJTagPort("JTag3_0")),
    _section4(_instrInfo, _myBus.getRegisterBus("Seg4"), _myBus.getJTagPort("JTag4_0"))
{
    registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());

    registerModule(_section1);
    registerModule(_section2);
    registerModule(_section3);
    registerModule(_section4);

    // Setup our SegBus segments.
    // The register table provide simulation support and named register debug / display support.
    _myBus.mergeSegRegTbl(1, rTbl1());
    _myBus.mergeSegRegTbl(2, rTbl2());
    _myBus.mergeSegRegTbl(3, rTbl3());
    _myBus.mergeSegRegTbl(4, rTbl4());

    // Register the PD3x Event capabilities.
    PHX_PD3x::PD3xEvent::registerToLink(_myBus.getEventLink());

    // After all completion of all sections/segments finalize the Construction.
    // finalizeConstruction includes definition of the CPIn JTag device.
    _myBus.finalizeConstruction(new Core::JTagDevice(_myBus.getJTagPort("JTag1_0"), "CPIq", 1, _myBus.getJTagDevControl()));
}

PD3xBase::~PD3xBase()
{
    // Intentionally left blank
}

void PD3xBase::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    _myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool PD3xBase::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    int busMask(Core::TesterBus::InstanceTable::Reference().getBusMask(getSlotId()));
    bool err(((busMask & PD3x_ALL_SEGS_BUSMASK) == PD3x_ALL_SEGS_BUSMASK)
             ? _myBus.checkAndClearStatus(estat) // We own all bus segments, check everything
             : _myBus.checkAndClearStatus(estat, busMask)); // Only check what we own.
    if (busMask & PD3x_SEG1_BUSMASK) err |= _section1.checkAndClearStatus(estat);
    if (busMask & PD3x_SEG2_BUSMASK) err |= _section2.checkAndClearStatus(estat);
    if (busMask & PD3x_SEG3_BUSMASK) err |= _section3.checkAndClearStatus(estat);

    return err;
}

void PD3xBase::resetPatMem(Core::HWContext &hwc)
{
    // nothing to do here
}

/* Override the instrument hwConfig so we can get the FPGA load status to determine if we need to re-sync the SODIMM */
Core::Instrument::IConfigState PD3xBase::hwConfig(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    Core::Instrument::IConfigState cStat(Core::Instrument::hwConfig(hwc, cmode));
    if (cStat & Core::Instrument::HwLoaded) {
        resetPatMem(hwc);
    }
    return cStat;
}

/* Override the powerOnReset so we can manually sync the SODIMM */
void PD3xBase::powerOnReset(Core::HWContext &hwc)
{
    Core::Instrument::powerOnReset(hwc);
    hwc.usDelay().wait();
    resetPatMem(hwc);
}

void PD3xBase::initialize(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // PD3xBase must do serial initialization for each module / segBus section.
    Instrument::initSerial(hwc);
    // Calls selfInit in order of:
    //  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
    //   instr.bus.selfInit(), instr.mod[x].selfInit(), instr.selfInit();
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void PD3xBase::fullReset(Core::HWContext &hwc)
{
    // Serialized across instrument type locally since PD3x supports instancing per segment.
    for(Core::InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
        PD3xBase *thisPd3x(dynamic_cast<PD3xBase*>(&itemIter.getInstrument()));
        if (!thisPd3x || !thisPd3x->isConfigured()) continue; // Should never happen but crash protect.
        Core::HWContext::ResourcePusher pusher(hwc, *itemIter);
        int busMask(Core::TesterBus::InstanceTable::Reference().getBusMask(thisPd3x->getSlotId()));
        if ((busMask & PD3x_ALL_SEGS_BUSMASK) == PD3x_ALL_SEGS_BUSMASK) { // Whole instrument
            thisPd3x->selfReset(hwc); // Do Instrument self reset first.
            doSelfReset(thisPd3x->getBus(), hwc); // Then the Bus module
            auto const &mList = thisPd3x->getModules();
            for(auto mod(mList.begin()), modEnd(mList.end()); mod != modEnd; ++mod)
                doSelfReset(*(*mod), hwc); // Then each module
            thisPd3x->selfFinalReset(hwc); // Finally do whatever reset-cleanup is required of this instrument.
        }
        else { // Instancing active.  We can only reset the segments we own.
	    
            // FIXME:: thixPd3x->selfReset(hwc); pull data from PD3xBase::selfReset(Core::HWContext &hwc)
            //   and operate on the per-segment pieces that we own.
	    
            //thisPd3x->getBus().selfReset(hwc, busMask);  // This clears events / DataSequencer. We cannot touch this in instancing.
            //  DataSequencer is un-usable with instancing as Unison currently uses it in whole-system mode.
            //  ** Local perSegment usage is possible, where the IDriver defines a per-segement image driven by start (done) triggers.
            //  ** This would operate independently from Unison high-level whole-system Data-Sequencer knowledge.
            
            if (busMask & PD3x_SEG1_BUSMASK) doSelfReset(thisPd3x->_section1, hwc);
            if (busMask & PD3x_SEG2_BUSMASK) doSelfReset(thisPd3x->_section2, hwc);
            if (busMask & PD3x_SEG3_BUSMASK) doSelfReset(thisPd3x->_section3, hwc);
            
            // thisPd3x->selfFinalReset(hwc); // NotUsed, so nothing to change.
        }
    }
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void PD3xBase::fastReset(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // With serial Initialization required, leave fast Reset to the IDrivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
bool PD3xBase::dutSafe (Core::HWContext &hwc)
{
    if (!isConfigured()) return false;

    // With serial Initialization required, leave fast Reset to the IDrivers.
    return true;
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void PD3xBase::instantiateDrivers()
{
    _myBus.instantiateDrivers(_instrInfo.accessTypeInfo());

    getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.

    // directly load associated PhysicalDrivers.
    std::string const &testerType("PHX");
    std::string const &installDir(getInstallDir());
    CommonSys::PluginFinder::loadIDriver(testerType, "pd3x", installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "pd3x_tmu", installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "pd3x_digital", installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "type_pd_digital", installDir); //FIXME needs unit-test update to be ok.  See view wfritzsc_U2023_MIU_190747
    
}

void PD3xBase::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int PD3xBase::getResourceSpaceSize() const
{
    // System determines alignment rules within and across types.
    //  Include max count possible for instrument including internal resources if any.
    return (MAX_RESOURCES_PER_BOARD);
}

void PD3xBase::hwProbe(Core::HWContext &hwc)
{
    int const maxResourcesPerSegment(MAX_RESOURCES_PER_SEGMENT);
    int const maxResourcesPerBoard(MAX_RESOURCES_PER_BOARD);

    _myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

    Cosmos::BitMask seg1Msk;  // It only contains 1 base resource the others are SW handled.
    Cosmos::BitMask seg2Msk;
    Cosmos::BitMask seg3Msk;
    Cosmos::BitMask seg4Msk;

    // Allocate all channel resources's as they all exist when the instrument exists.
    int jdx(getBaseRsrc());
    for (int idx(maxResourcesPerSegment); --idx >= 0; ++jdx) seg1Msk += jdx;
    for (int idx(maxResourcesPerSegment); --idx >= 0; ++jdx) seg2Msk += jdx;
    for (int idx(maxResourcesPerSegment); --idx >= 0; ++jdx) seg3Msk += jdx;
    for (int idx(maxResourcesPerSegment); --idx >= 0; ++jdx) seg4Msk += jdx;

    // Let the bus and base-class know the what resources we need.
    _myBus.initBus(0, Cosmos::BitMask::emptyMask());
    _myBus.initBus(1, seg1Msk);
    _myBus.initBus(2, seg2Msk);
    _myBus.initBus(3, seg3Msk);
    _myBus.initBus(4, seg4Msk);

    // Create specialized ResourceItems for digital pins
    int slot = getSlotId();
    for (int idx(0); idx < maxResourcesPerBoard; ++idx) {
        int rsrcIdx = idx + getBaseRsrc();
        LTXC::Core::AttributeMap atMap;
        atMap["pinIsPrimary"].insert((idx%2 == 0) ? "true" : "false"); 
        atMap["partnerPin"].insert(PHXResourceHelper::getSlotChannelSyntax(idx^0x1, slot, UTL_PHX_CHDESIG_VI));
        _instrRsrcs.push_back(new Core::ResourceItem(rsrcIdx, _instrInfo, _myBus.getAssignedRegBus(rsrcIdx), atMap));
    }

    registerRsrcList(seg1Msk + seg2Msk + seg3Msk + seg4Msk);
    _state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void PD3xBase::createSpecialGroups()
{
    int const maxResourcesPerBoard(MAX_RESOURCES_PER_BOARD);
    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
    int instanceBusMask(Core::TesterBus::InstanceTable::Reference().getBusMask(getSlotId()));
    Cosmos::BitMask tMsk, bMsk, iMsk;

    // Create Unison resource names which match the AdapterBoard naming convention.
    //  ** Do the individual Names first so the Resources pick up these names.
    //     Then do the groups.
    std::string slotName = "Slot";
    slotName += boost::lexical_cast<std::string>(getSlotId());
    const std::string viBase(slotName + "." + UTL_PHX_PD3x_NAME_PREFIX + "_");
    for (int idx(0); idx < maxResourcesPerBoard; ++idx) { // Process user resources.
        tMsk = 0; tMsk += idx + getBaseRsrc(); // First name is the User AdapterBoard channel ID.
        bMsk += tMsk;
        if (instanceBusMask & (PD3x_SEG1_BUSMASK << (idx/MAX_RESOURCES_PER_SEGMENT))) iMsk += tMsk; // Grow CurrInstanceResources.
        rMgr.createResourceGroup(viBase+boost::lexical_cast<std::string>(idx+1), tMsk);
    }

    if (getFactoryName().compare(UTL_PHX_INSTRUMENT_FAC_PD3x) == 0) {
        PHXResourceHelper::growResourceGroup(UTL_PHX_HWTYPE_PD3x, bMsk);
    }

    PHXResourceHelper::growResourceGroup("UTL_MoonAlign_Needed", bMsk);
    PHXResourceHelper::growResourceGroup("UTL_PATBURST_CAPABLE", bMsk);
    PHXResourceHelper::growResourceGroup("UTL_SEQUENTIAL_FAIL_CAPABLE", bMsk);

    tMsk = "0-3,8-11,16-19,24-27,32-35,40-43,48-51,56-59,64-67,72-75,80-83,88-91,96-99,104-107,112-115,120-123,128-131,136-139,144-147,152-155,160-163,168-171,176-179,184-187,192-195,200-203,208-211,216-219,224-227,232-235,240-243,248-251,256-259,264-267,272-275,280-283,288-291,296-299,304-307,312-315";
    tMsk.shift(getBaseRsrc()); // Shift into proper position.
    rMgr.growResourceGroup("PD3x_PIN_MODE_40", tMsk);

    // segment 1 ADCs
    tMsk = Cosmos::BitMask("0-7"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc0", tMsk);
    tMsk = Cosmos::BitMask("8-15"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc1", tMsk);
    tMsk = Cosmos::BitMask("16-23"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc2", tMsk);
    tMsk = Cosmos::BitMask("24-31"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc3", tMsk);
    tMsk = Cosmos::BitMask("32-39"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc4", tMsk);
    tMsk = Cosmos::BitMask("40-47"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc5", tMsk);
    tMsk = Cosmos::BitMask("48-55"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc6", tMsk);
    tMsk = Cosmos::BitMask("56-63"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc7", tMsk);
    tMsk = Cosmos::BitMask("64-71"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc8", tMsk);
    tMsk = Cosmos::BitMask("72-79"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc9", tMsk);
    // segment 2 ADCs
    tMsk = Cosmos::BitMask("80-87"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc10", tMsk);
    tMsk = Cosmos::BitMask("88-95"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc11", tMsk);
    tMsk = Cosmos::BitMask("96-103"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc12", tMsk);
    tMsk = Cosmos::BitMask("104-111"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc13", tMsk);
    tMsk = Cosmos::BitMask("112-119"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc14", tMsk);
    tMsk = Cosmos::BitMask("120-127"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc15", tMsk);
    tMsk = Cosmos::BitMask("128-135"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc16", tMsk);
    tMsk = Cosmos::BitMask("136-143"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc17", tMsk);
    tMsk = Cosmos::BitMask("144-151"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc18", tMsk);
    tMsk = Cosmos::BitMask("152-159"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc19", tMsk);
    // segment 3 ADCs
    tMsk = Cosmos::BitMask("160-167"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc20", tMsk);
    tMsk = Cosmos::BitMask("168-175"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc21", tMsk);
    tMsk = Cosmos::BitMask("176-183"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc22", tMsk);
    tMsk = Cosmos::BitMask("184-191"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc23", tMsk);
    tMsk = Cosmos::BitMask("192-199"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc24", tMsk);
    tMsk = Cosmos::BitMask("200-207"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc25", tMsk);
    tMsk = Cosmos::BitMask("208-215"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc26", tMsk);
    tMsk = Cosmos::BitMask("216-223"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc27", tMsk);
    tMsk = Cosmos::BitMask("224-231"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc28", tMsk);
    tMsk = Cosmos::BitMask("232-239"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc29", tMsk);
    // segment 4 ADCs
    tMsk = Cosmos::BitMask("240-247"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc30", tMsk);
    tMsk = Cosmos::BitMask("248-255"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc31", tMsk);
    tMsk = Cosmos::BitMask("256-263"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc32", tMsk);
    tMsk = Cosmos::BitMask("264-271"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc33", tMsk);
    tMsk = Cosmos::BitMask("272-279"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc34", tMsk);
    tMsk = Cosmos::BitMask("280-287"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc35", tMsk);
    tMsk = Cosmos::BitMask("288-295"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc36", tMsk);
    tMsk = Cosmos::BitMask("296-303"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc37", tMsk);
    tMsk = Cosmos::BitMask("304-311"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc38", tMsk);
    tMsk = Cosmos::BitMask("312-319"); tMsk.shift(getBaseRsrc());
    rMgr.growResourceGroup("PD3x_Adc39", tMsk);

    // Establish our named module resource information and assign the segBus's
    _myBus.assignBusToModule(1, _section1); // channels have dedicated segBus.
    _myBus.assignBusToModule(2, _section2);
    _myBus.assignBusToModule(3, _section3);
    _myBus.assignBusToModule(4, _section4);
}

void PD3xBase::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (!_myBus.isAlive(hwc)) _state = ConfigError;
    else Instrument::configFinalize(hwc, cmode);
    if (!isConfigured()) return;  

    getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc); 

    // All our FPGA's are setup, start the statusMirror/Poller.
    Cosmos::BitMask pollerSegments;
    if (_section1.isConfigured()) pollerSegments += 1;
    if (_section2.isConfigured()) pollerSegments += 2;
    if (_section3.isConfigured()) pollerSegments += 3;
    if (_section4.isConfigured()) pollerSegments += 4;
    _myBus.initializeMirror(hwc, pollerSegments);

    Core::Register &reg(hwc.getRegister());

    // program the compliance mode for this slot
    {
        using namespace LTXC::PHX_PD3x::SEG1::PD3;
        // write the CONTROL register for all pins per segment
        Core::Resource const &rsrc(_myBus.getRsrcId());
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            // 0 for the default (12.5V) mode
            reg.write(CONTROL, CONTROL_MODE_WE | ((0 << CONTROL_MODE_OFFSET) & CONTROL_MODE));
        }
        // write GLBPWSEG1 in segment 1 only
        reg.setRegisterBus(_myBus.getRegisterBus("Seg1"));
        reg.write(GLBPWRSEG1, GLBPWRSEG1_25V_RANGE_ENA_WE | (GLBPWRSEG1_MODE_CHANGE_WE | GLBPWRSEG1_MODE_CHANGE));

        if (!hwc.isSimMode()) {
            // workaround a power glitch issue seen on DxV when running DCV on 3 or more PD3x boards
            hwc.usDelay().wait(reg.getTag(4000).get()); // wait 4mS

            // Need to wait 2 sec after all slots are done with switching compliance mode. Since configFinalize()
            // is called per slot, we cannot tell what is the last PD3x slot. We need to start the timer here.
            // When seftReset() of the first slot is called, we need to calculate the elapse time by using the 
            // calling PD3xTimer::elapseTime(). If the elapseTime is bigger than 2 sec, we don't need to wait;
            // otherwise, wait for the amount (2 sec - elapseTime).
            PD3xTimer::Reference().startTimer();
        }
    }
  
    // Set Pwr Sequencer IC RTC
    {
        const double ADM1266_RTC_LSB = 1.0/(32768*2);
        const unsigned char ADM1266_RTC_REG = 0xDF;
        const int NUM_PWR_SEQ_IC = 2;
        const unsigned char addrPwrSeq[2] = {0x80, 0x81};

        reg.setRegisterBus(_myBus.getRegisterBus("Seg0"));

        for (int icIdx = 0; icIdx < NUM_PWR_SEQ_IC; icIdx++) {
            unsigned char wcmd[2] = {addrPwrSeq[icIdx], ADM1266_RTC_REG};
            unsigned char time2Byte[7] = {0x6, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}; //data to write
    
            Core::I2C_Bus &i2c = getInstrInfo().getInstr().getBus().getI2cBus("CpiB2");
            
            Cosmos::Mutex::Lock portLock(i2c.getMutex()); // Get access to port.
            i2c.init(hwc,Core::I2C_Bus::S400k);  // Select port and set scan speed.
    
            time_t t = std::time(0); // get unix time
            unsigned long long int unixTime = t; //save unix time as int
            unsigned long long int unixTimeRTC = unixTime/ADM1266_RTC_LSB; //convert to RTC lsb

            for (int _i = 1; _i < 7; _i++) {
                time2Byte[_i] = (unixTimeRTC >> 8*(_i-1)) & 0xFF;
            }

            //write unix time
            i2c.blockWrite(hwc, wcmd, 2, &time2Byte[0], 7);

            hwc.usDelay().wait(reg.getTag(500).get());

            i2c.disable(hwc);   // Done, disable access.
        }
    }
}

// Reset from any condition.
void PD3xBase::selfInit(Core::HWContext &hwc)
{
    if (!isConfigured())
        return;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( _myBus.getRegisterBus("Seg0"));

    // The Power supply switching frequency is set by CpiDcSync_Control, not here.
 
    // Reset the PDIG fpga's
    _myBus.issueLocalReset(hwc);
    // wait for write, plus 100us
    Core::HwStatus::TagPtr resetTag = reg.getTag(100).get();
    hwc.usDelay() |= resetTag.get();
    hwc.usDelay().wait();

    // ... then wait for all PE_BUSY from all segments.
    // this prevents DEADBAD1 when writing cal data
    waitForPeBusy(hwc, _myBus, _section1, _section2, _section3, _section4, 10000);

    // write DAC0_LVL in segment 1 only
    reg.setRegisterBus(_myBus.getRegisterBus("Seg1"));
    reg.write(LTXC::PHX_PD3x::SEG1::PD3::DAC0_LVL, 0x20000); // initialize to 2V

    // Don't want to do it unless the instrument is configured and Fpga is loaded.
    PD3xCalData *calData(0);
    try { // catch the exception in case of bad calData reference and output the error message
        calData = &(PD3xCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
    }
    catch (Cosmos::BaseException &exc) {
        calData = 0;
        std::cout<<std::endl
            <<"**** Warning: Failed to reference calData."<<std::endl
            <<" Instrument="<<getInstrInfo().getName()
            <<" Slot="<<getInstrInfo().getSlotId()
            <<", error:"<<exc.getErrorData().getDetail()
            <<std::endl;
    }
    Cosmos::BaseException::clearException();

    if (calData) {
        try { // catch the exception in case of bad calData from file and output the error message
            calData->writeDataToHw(hwc);
        }
        catch (Cosmos::BaseException &exc) {
            std::cout<<std::endl
                <<"**** Warning: Failed writing calData to hardware."<<std::endl
                <<" Instrument="<<getInstrInfo().getName()
                <<" Slot="<<getInstrInfo().getSlotId()
                <<", error:"<<exc.getErrorData().getDetail()
                <<std::endl;
        }
        Cosmos::BaseException::clearException();
    }
}

// Reset from any condition.
void PD3xBase::selfReset(Core::HWContext &hwc)
{
    // Intentionally left blank. Nothing at present to reset in the instrument
    return;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

PD3x::PD3x(const Core::InstrumentId &id, InstrumentPciFabric &pci) :
    PD3xBase(id, pci)
{
}

PD3x::~PD3x()
{
    // Intentionally left blank
}

std::string const &PD3x::getInstallDir() const
{
    return PD3x_Fac.findInstallDir();
}

std::string const &PD3x::getFactoryName() const
{
    return PD3x_Fac.name();
}

void PD3x::instantiateDrivers()
{
    PD3xBase::instantiateDrivers(); // Instantiate common drivers
    // directly load associated PhysicalDrivers.
    std::string const &testerType("PHX");
    std::string const &installDir(getInstallDir());
    CommonSys::PluginFinder::loadIDriver(testerType, "pd3x", installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "pd3x_tmu", installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "pd3x_digital", installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "type_pd_digital", installDir);
}

