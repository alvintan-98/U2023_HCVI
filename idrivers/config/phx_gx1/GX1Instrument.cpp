/*************************************************************************\
* (c) Copyright 2012-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

// VERSION HISTORY
// 9/13/2013, sak - added timing cal Applicator

#include "GX1Instrument.h" // 1st include to assure can compile standalone.
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "support_lib/gx_config_support/config_support/GX1ConfigSupport.h"
#include "GX1Events.h"                                          // for GX1Event
#include "core/testerbus/manager/BusManager.h"
#include "testerbus/manager/InstanceTable.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "cosmlib/autolog/AutoLog.h"

// Top-level instrument for our type is only place 
//  which should include with INSTALL_REGTABLE set.
#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using namespace Phoenix;
using namespace PHX_GX1;                                        // for MAX_CHANNELS_PER_SECTION
using Phoenix::GX1Instr::GX1Base;
using Phoenix::GX1Instr::GX1_128;
using Phoenix::GX1Instr::GX1_256;

namespace LTXC {
    namespace PHX_GX1 {
        Phoenix::InstrumentFactory<GX1_128> GX1_128_Fac("LTXC_PHX_GX1");
        Phoenix::InstrumentFactory<GX1_256> GX1_256_Fac("LTXC_PHX_GX1_256");
    }; // end namespace PHX_GX1

    void waitLevelBusy(Core::HWContext &hwc,
        CPIqModule const & myBus,
        GX1Instr::GX1BrdHwSection const & section1,
        GX1Instr::GX1BrdHwSection const & section2,
        GX1Instr::GX1BrdHwSection const & section3,
        int timeout,
        int delay = 0)
    {
        Core::Register &reg(hwc.getRegister());
        Core::HwStatus::TagPtr tag = reg.getTag(delay).get();
        if (section1.isConfigured())
            tag->append(Core::HwStatus::Event(myBus.getRegisterBus("Seg1").getStatusItem("LEVEL_BUSY").get(), Core::HwStatus::IsClear), timeout); 
        if (section2.isConfigured())
            tag->append(Core::HwStatus::Event(myBus.getRegisterBus("Seg2").getStatusItem("LEVEL_BUSY").get(), Core::HwStatus::IsClear), timeout); 
        if (section3.isConfigured())
            tag->append(Core::HwStatus::Event(myBus.getRegisterBus("Seg3").getStatusItem("LEVEL_BUSY").get(), Core::HwStatus::IsClear), timeout); 
        hwc.usDelay() |= tag.get();
        hwc.usDelay().wait();
   }
}; // end namespace LTXC

namespace { // File private namespace.
    
    PHX_GX1::GX1ConfigSupport &getPllSyncIta(Core::InstrumentTypeInfo &tinfo) {
        // Get / Register our PllSyncIta control unit for our instrument type.
        // Need to support mixed system with 128/256 boards.  ITA drivers are by type
        if (tinfo.getFactoryName() == GX1_128_Fac.name()) { // Compiler will make this thread safe 1-time execution.
            static PHX_GX1::GX1ConfigSupport *pllIta128 = new PHX_GX1::GX1ConfigSupport(tinfo);
            return *pllIta128;
        }
        else { // Compiler will make this thread safe 1-time execution.
            static PHX_GX1::GX1ConfigSupport *pllIta256 = new PHX_GX1::GX1ConfigSupport(tinfo);
            return *pllIta256;
        }
    }
    Phoenix::CpiDcSync_Control &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
        // Get / Register our PowerIta control unit for our instrument type.
        // We use a type 2 setup (400kHz to 780kHz program range with system default of 500kHz).
        double min= 400e3,  max = 780e3,  dflt= 500e3;
        // Need to support mixed system with 128/256 boards.  ITA drivers are by type
        if (tinfo.getFactoryName() == GX1_128_Fac.name()) { // Compiler will make this thread safe 1-time execution.
            static Phoenix::CpiDcSync_Control *pwrIta128 = new Phoenix::CpiDcSync_Control(tinfo,min,max,dflt);
            return *pwrIta128;
        }
        else { // Compiler will make this thread safe 1-time execution.
            static Phoenix::CpiDcSync_Control *pwrIta256 = new Phoenix::CpiDcSync_Control(tinfo,min,max,dflt);
            return *pwrIta256;
        }
    }

    enum{ // Instancing BusID's for InstancingBusMask.  Id matches PCIe barspace / Segment ID.
        GX1_SEG0_BUSMASK = 0x1, // Seg0 = Bar0, No runtime functional registers here.
        GX1_SEG1_BUSMASK = 0x2, // Seg1 = Bar1
        GX1_SEG2_BUSMASK = 0x4, // Seg2 = Bar2
        GX1_SEG3_BUSMASK = 0x8, // Seg3 = Bar3
        GX1_ALL_SEGS_BUSMASK = GX1_SEG1_BUSMASK | GX1_SEG2_BUSMASK | GX1_SEG3_BUSMASK
    };
}

static XDB::RegisterTable &rTbl1()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("GX1Base_Seg1", PHX_GX1::SEG1::installRegTable);
    return *instance;
}

static XDB::RegisterTable &rTbl2()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("GX1Base_Seg2", PHX_GX1::SEG2::installRegTable);
    return *instance;
}

static XDB::RegisterTable &rTbl3()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("GX1Base_Seg3", PHX_GX1::SEG3::installRegTable);
    return *instance;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

GX1Base::GX1Base(Core::InstrumentId const &id, Phoenix::InstrumentPciFabric &pci) :
    Instrument(id),
    _myBus(_instrInfo, pci),
    _section1(_instrInfo, _myBus.getRegisterBus("Seg1"), _myBus.getJTagPort("JTag1_1")),
    _section2(_instrInfo, _myBus.getRegisterBus("Seg2"), _myBus.getJTagPort("JTag2_0")),
    _section3(_instrInfo, _myBus.getRegisterBus("Seg3"), _myBus.getJTagPort("JTag3_0"))
{
    registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
    registerModule(_section1);
    registerModule(_section2);
    registerModule(_section3);

    // Setup our SegBus segments.
    //  The register table provide simulation support and named register debug / display support.
    _myBus.mergeSegRegTbl(1, rTbl1());
    _myBus.mergeSegRegTbl(2, rTbl2());
    _myBus.mergeSegRegTbl(3, rTbl3());

    // *** Disabling bus when not used eliminates Status error due to no connection status.
    static_cast<CpiRegBus &>(_myBus.getRegisterBus("Seg4").wrappedBus()).setSegBusActive(false);

    // Register the GX1 Event capabilities.
    PHX_GX1::GX1Event::registerToLink(_myBus.getEventLink());

    // After all completion of all sections/segments finalize the Construction.
    // finalizeConstruction includes definition of the CPIn JTag device.
    _myBus.finalizeConstruction(new Core::JTagDevice(_myBus.getJTagPort("JTag1_0"), "CPIq", 1, _myBus.getJTagDevControl()));
}

GX1Base::~GX1Base()
{
    // Intentionally left blank
}

void GX1Base::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    _myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool GX1Base::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1Base::checkAndClearStatus begin"));    
    int busMask(Core::TesterBus::InstanceTable::Reference().getBusMask(getSlotId()));
    bool err(((busMask & GX1_ALL_SEGS_BUSMASK) == GX1_ALL_SEGS_BUSMASK)
             ? _myBus.checkAndClearStatus(estat) // We own all bus segments, check everything
             : _myBus.checkAndClearStatus(estat, busMask)); // Only check what we own.
    if (busMask & GX1_SEG1_BUSMASK) err |= _section1.checkAndClearStatus(estat);
    if (busMask & GX1_SEG2_BUSMASK) err |= _section2.checkAndClearStatus(estat);
    if (busMask & GX1_SEG3_BUSMASK) err |= _section3.checkAndClearStatus(estat);
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1Base::checkAndClearStatus end"));    

    return err;
}

void GX1Base::resetPatMem(Core::HWContext &hwc)
{
    using namespace PHX_GX1::SEG1::STG;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus.getRegisterBus("Seg1"));
    reg.write(PAT_RST, PAT_RST_MEMC_RST);
    reg.setRegisterBus(_myBus.getRegisterBus("Seg2"));
    reg.write(PAT_RST, PAT_RST_MEMC_RST);
    reg.setRegisterBus(_myBus.getRegisterBus("Seg3"));
    reg.write(PAT_RST, PAT_RST_MEMC_RST);
    Cosmos::MicroSecDelay::wait(reg.getTag(5000).get()); // TODO: Use the RDY bit from the status register
}

/* Override the instrument hwConfig so we can get the FPGA load status to determine if we need to re-sync the SODIMM */
Core::Instrument::IConfigState GX1Base::hwConfig(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    Core::Instrument::IConfigState cStat(Core::Instrument::hwConfig(hwc, cmode));
    if (cStat & Core::Instrument::HwLoaded) {
        resetPatMem(hwc);
    }
    return cStat;
}

/* Override the powerOnReset so we can manually sync the SODIMM */
void GX1Base::powerOnReset(Core::HWContext &hwc)
{
    Core::Instrument::powerOnReset(hwc);
    hwc.usDelay().wait();
    resetPatMem(hwc);
}

void GX1Base::initialize(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // GX1Base must do serial initialization for each module / segBus section.
    Instrument::initSerial(hwc);
    // Calls selfInit in order of:
    //  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
    //   instr.bus.selfInit(), instr.mod[x].selfInit(), instr.selfInit();


    bool allModConfigured = true;
    for(Core::InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
        GX1Base *thisGx(dynamic_cast<GX1Base*>(&itemIter.getInstrument()));
        if (!thisGx) continue; // Should never happen but crash protect.
        Core::HWContext::ResourcePusher pusher(hwc, *itemIter);
        auto const &mList = thisGx->getModules();
        for(auto mod(mList.begin()), modEnd(mList.end()); mod != modEnd; ++mod) {
            if ((*mod)->isConfigured() == false) {
                allModConfigured = false;
                break;
            }
        }
        if (allModConfigured == false)
            break;
    }

    if (allModConfigured == true)
        getPllSyncIta(_instrInfo.accessTypeInfo()).initPll(hwc); // Call reset-and-training on the FPGA <--> SPEAR link
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void GX1Base::fullReset(Core::HWContext &hwc)
{
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1Base::fullReset begin"));    
    // Serialized across instrument type locally since GX1 supports instancing per segment.
    for(Core::InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
        GX1Base *thisGx(dynamic_cast<GX1Base*>(&itemIter.getInstrument()));
        if (!thisGx || !thisGx->isConfigured()) continue; // Should never happen but crash protect.
        Core::HWContext::ResourcePusher pusher(hwc, *itemIter);
        int busMask(Core::TesterBus::InstanceTable::Reference().getBusMask(thisGx->getSlotId()));
        if ((busMask & GX1_ALL_SEGS_BUSMASK) == GX1_ALL_SEGS_BUSMASK) { // Whole instrument
            thisGx->selfReset(hwc); // Do Instrument self reset first.
            doSelfReset(thisGx->getBus(), hwc); // Then the Bus module
            auto const &mList = thisGx->getModules();
            for(auto mod(mList.begin()), modEnd(mList.end()); mod != modEnd; ++mod)
                doSelfReset(*(*mod), hwc); // Then each module
            thisGx->selfFinalReset(hwc); // Finally do whatever reset-cleanup is required of this instrument.
        }
        else { // Instancing active.  We can only reset the segments we own.

            //  DataSequencer is un-usable with instancing as Unison currently uses it in whole-system mode.
            //  ** Local perSegment usage is possible, where the IDriver defines a per-segement image driven by start (done) triggers.
            //  ** This would operate independently from Unison high-level whole-system Data-Sequencer knowledge.
            
            if (busMask & GX1_SEG1_BUSMASK) doSelfReset(thisGx->_section1, hwc);
            if (busMask & GX1_SEG2_BUSMASK) doSelfReset(thisGx->_section2, hwc);
            if (busMask & GX1_SEG3_BUSMASK) doSelfReset(thisGx->_section3, hwc);
            
            // thisGx->selfFinalReset(hwc); // NotUsed, so nothing to change.
        }
    }
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1Base::fullReset end"));
}

// TODO remove fastReset?
// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void GX1Base::fastReset(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // With serial Initialization required, leave fast Reset to the IDrivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
bool GX1Base::dutSafe (Core::HWContext &hwc)
{
    if (!isConfigured()) return false;

    // With serial Initialization required, leave fast Reset to the IDrivers.
    return true;
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void GX1Base::instantiateDrivers()
{
    _myBus.instantiateDrivers(_instrInfo.accessTypeInfo());

    getPowerIta(_instrInfo.accessTypeInfo());   // Register ITA power driver.
    getPllSyncIta(_instrInfo.accessTypeInfo()); // Register ITA pllSync driver.

    // directly load associated PhysicalDrivers.
    std::string const &testerType("PHX");
    std::string const &installDir(getInstallDir());
    CommonSys::PluginFinder::loadIDriver(testerType, "gx1", installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "gx1_tmu", installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "gx1_ppmu", installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "gx1_digital", installDir);
    //CommonSys::PluginFinder::loadIDriver(testerType, "type_gx_digital", installDir); //FIXME needs unit-test update to be ok.  See view wfritzsc_U2023_MIU_190747
}

void GX1Base::identifyUnisonIDrivers()
{
    // TODO register Physical Driver type names to Unison.
}

//------------------------------------------------------------------
int GX1Base::getResourceSpaceSize() const
{
    // System determines alignment rules within and across types.
    //  Include max count possible for instrument including internal resources if any.
    return MAX_RESOURCES_PER_BOARD;
    // TODO: Add +1 for the 4th (unused) segment  ** XXseg4Rsrc
    // return MAX_RESOURCES_PER_BOARD + 1;     Only needed if BusSmash to seg4 is important.
}

void GX1Base::hwProbe(Core::HWContext &hwc)
{
    _myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

    Cosmos::BitMask seg1Msk;  // It only contains 1 base resource the others are SW handled.
    Cosmos::BitMask seg2Msk;
    Cosmos::BitMask seg3Msk;

    // Allocate all channel resources's as they all exist when the instrument exists.
    int jdx(getBaseRsrc());
    for (int idx(MAX_CHANNELS_PER_SECTION); --idx >= 0; ++jdx) seg1Msk += jdx;
    for (int idx(MAX_CHANNELS_PER_SECTION); --idx >= 0; ++jdx) seg2Msk += jdx;
    for (int idx(MAX_CHANNELS_PER_SECTION); --idx >= 0; ++jdx) seg3Msk += jdx;

    // Let the bus and base-class know the what resources we need.
    _myBus.initBus(0, Cosmos::BitMask::emptyMask());
    _myBus.initBus(1, seg1Msk);
    _myBus.initBus(2, seg2Msk);
    _myBus.initBus(3, seg3Msk);
    _myBus.initBus(4, Cosmos::BitMask::emptyMask());

    // Create specialized ResourceItems for digital pins
    int slot = getSlotId();
    for (int idx(0); idx < MAX_CHANNELS_PER_BOARD; ++idx) {
        int rsrcIdx = idx + getBaseRsrc();
        LTXC::Core::AttributeMap atMap;
        atMap["pinIsPrimary"].insert((idx%2 == 0) ? "true" : "false"); 
        atMap["partnerPin"].insert(PHXResourceHelper::getSlotChannelSyntax(idx^0x1, slot, UTL_PHX_CHDESIG_DP));
        _instrRsrcs.push_back(new Core::ResourceItem(rsrcIdx, _instrInfo, _myBus.getAssignedRegBus(rsrcIdx), atMap));
    }
    registerRsrcList(seg1Msk + seg2Msk + seg3Msk);

    _state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void GX1Base::createSpecialGroups()
{
    // Create Unison resource names which match the AdapterBoard naming convention.
    //  ** Do the individual Names first so the Resources pick up these names.
    //     Then do the groups.
    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
    int instanceBusMask(Core::TesterBus::InstanceTable::Reference().getBusMask(getSlotId()));
    Cosmos::BitMask tMsk, bMsk, iMsk;
    int slot = getSlotId();
    std::string chnName;
    for (int idx(0); idx < MAX_CHANNELS_PER_BOARD; ++idx) {
        tMsk = 0; tMsk += idx + getBaseRsrc(); bMsk += tMsk;
        if (instanceBusMask & (GX1_SEG1_BUSMASK << (idx/MAX_CHANNELS_PER_SECTION))) iMsk += tMsk; // Grow CurrInstanceResources.
        Phoenix::PHXResourceHelper::createNumberedResourceGroup(idx, slot, MAX_CHANNELS_PER_BOARD, UTL_PHX_CHDESIG_DP, chnName, tMsk, 0);
    }
    rMgr.growResourceGroup(Core::TesterBus::CurrInstanceResources, iMsk);

    PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_DP, bMsk);
    if (getFactoryName().compare("LTXC_PHX_GX1") == 0)
        rMgr.growResourceGroup(UTL_PHX_HWTYPE_GX1, bMsk);
    else if (getFactoryName().compare("LTXC_PHX_GX1_256") == 0)
        rMgr.growResourceGroup(UTL_PHX_HWTYPE_GX1_256, bMsk);
    rMgr.growResourceGroup("GX1_ALL_HWTypes", bMsk);
    rMgr.growResourceGroup("UTL_MoonAlign_Needed", bMsk);
    rMgr.growResourceGroup("UTL_PATBURST_CAPABLE", bMsk);
    rMgr.growResourceGroup("UTL_SEQUENTIAL_FAIL_CAPABLE", bMsk);
    rMgr.growResourceGroup("UTL_FRAME_CAPABLE", bMsk);
    rMgr.growResourceGroup("UTL_USEQ_CAPABLE", bMsk);
    rMgr.growResourceGroup("UTL_REQ_CLKREF50_RST", bMsk);  // resources that require reset/training upon a change in the 50MHz RefClk
    rMgr.growResourceGroup("UTL_REQ_CLKREF50_CHK", bMsk);  // resources that require reset handling as a function of EOT

    // Establish our named module resource information and assign the segBus's
    _myBus.assignBusToModule(1, _section1); // channels have dedicated segBus.
    _myBus.assignBusToModule(2, _section2);
    _myBus.assignBusToModule(3, _section3);
}

void GX1Base::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1Base::configFinalize begin"));    
    if (!_myBus.isAlive(hwc)) _state = ConfigError;
    else Instrument::configFinalize(hwc, cmode);
    if (!isConfigured()) return;  

    Core::Resource managedRsrc(hwc.getResource());
    managedRsrc &= _instrInfo.getManagedResources();
    Core::HWContext::ResourcePusher push(hwc, managedRsrc); // Knock out our slot resources for HW init.  Gets rid of seg0 regBus reference and lookign for StatusItem on seg0.
    getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc); 
    
    // All our FPGA's are setup, start the statusMirror/Poller.
    Cosmos::BitMask pollerSegments;
    if (_section1.isConfigured()) pollerSegments += 1;
    if (_section2.isConfigured()) pollerSegments += 2;
    if (_section3.isConfigured()) pollerSegments += 3;
    _myBus.initializeMirror(hwc, pollerSegments);
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1Base::configFinalize end"));    
}

// Reset from any condition.
void GX1Base::selfInit(Core::HWContext &hwc)
{
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1Base::selfInit begin"));
    if (!isConfigured())
        return;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( _myBus.getRegisterBus("Seg0"));

    // The Power supply switching frequency is set by CpiDcSync_Control (see above codes).
    // reg.write(PHX_GX1::SEG0::CPIN::DCSYNC_CLK, 0xA0); //625KHz
 
    // Sets the loop back fail pipeline
    reg.write(PHX_GX1::SEG0::CPIN4::EFAILRTD, 0x9);     // value = 1

    // Resets the STGPAT fpga's
    _myBus.issueLocalReset(hwc);
    // wait for write, plus 100us
    Core::HwStatus::TagPtr resetTag = reg.getTag(100).get();
    hwc.usDelay() |= resetTag.get();
    hwc.usDelay().wait();

    // ... then wait for all LEVEL_BUSY from all segments.
    // this prevents DEADBAD1 when writing cal data
    if (_section1.isConfigured())
        resetTag->append(Core::HwStatus::Event(_myBus.getRegisterBus("Seg1").getStatusItem("LEVEL_BUSY").get(), Core::HwStatus::IsClear), 10000); 
    if (_section2.isConfigured())
        resetTag->append(Core::HwStatus::Event(_myBus.getRegisterBus("Seg2").getStatusItem("LEVEL_BUSY").get(), Core::HwStatus::IsClear), 10000); 
    if (_section3.isConfigured())
        resetTag->append(Core::HwStatus::Event(_myBus.getRegisterBus("Seg3").getStatusItem("LEVEL_BUSY").get(), Core::HwStatus::IsClear), 10000); 

    hwc.usDelay().wait();
    // TODO: What else do we need to do here?
    if (_state >= Configured) {// Don't want to do it unless the instrument is configured and Fpga is loaded.
        PHX_GX1::GX1BoardCalData *calData(0);
        try { // catch the exception in case of bad calData reference and output the error message
            calData = &(PHX_GX1::GX1BoardCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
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
    // Init Moon
    using namespace LTXC::PHX_GX1::SEG1::STG;
    reg.setRegisterBus(_myBus.getRegisterBus("Seg1"));
    unsigned const GX1_PRE_MOON_LATENCY = 11;
    reg.write(PAT_START_PM, GX1_PRE_MOON_LATENCY);
    reg.write(PAT_START_INST_T0, 0);                                                                     // HELP: Calibration needs to define this value
    reg.write(MOON_REF50_CNT, MOON_REF50_CNT_CVAL_WE | ((1000 / 2) - 1) << MOON_REF50_CNT_CVAL_OFFSET);  // default Moon period to 1us
    reg.write(PAT_START_CSR, PAT_START_CSR_MOON_WE | PAT_START_CSR_MOON);                                // enable moon alignment
    reg.setRegisterBus(_myBus.getRegisterBus("Seg2"));
    reg.write(PAT_START_PM, GX1_PRE_MOON_LATENCY);
    reg.write(PAT_START_INST_T0, 0);                                                                     // HELP: Calibration needs to define this value
    reg.write(MOON_REF50_CNT, MOON_REF50_CNT_CVAL_WE | ((1000 / 2) - 1) << MOON_REF50_CNT_CVAL_OFFSET);  // default Moon period to 1us
    reg.write(PAT_START_CSR, PAT_START_CSR_MOON_WE | PAT_START_CSR_MOON);                                // enable moon alignment
    reg.setRegisterBus(_myBus.getRegisterBus("Seg3"));
    reg.write(PAT_START_PM, GX1_PRE_MOON_LATENCY);                                         
    reg.write(PAT_START_INST_T0, 0);                                                                     // HELP: Calibration needs to define this value
    reg.write(MOON_REF50_CNT, MOON_REF50_CNT_CVAL_WE | ((1000 / 2) - 1) << MOON_REF50_CNT_CVAL_OFFSET);  // default Moon period to 1us
    reg.write(PAT_START_CSR, PAT_START_CSR_MOON_WE | PAT_START_CSR_MOON);                                // enable moon alignment

    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1Base::selfInit end"));
}

// Reset from any condition.
void GX1Base::selfReset(Core::HWContext &hwc)
{
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1Base::selfReset begin"));    
    using namespace PHX_GX1::SEG1;

    // This code is a temporary code to workaround the firmware issue (SPR 181749).
    // Need to remove this code when the firmware is fixed.

    // need to reset the STGPAT fpga's during the test program unload; otherwise, FI mode cannot go to dut safe mode
    if (Core::TesterBus::BusManager::getInstance().getTBusState() & Core::TesterBus::TestProgUnload) {
        Core::Register &reg(hwc.getRegister());

        // wait for LEVEL_BUSY before disable DutSafe and disconnect PMU and DCL
        waitLevelBusy(hwc, _myBus, _section1, _section2, _section3, 10000);
        // To avoid glitches, need to disable DutSafe and disconnect PMU and DCL before resetting the STGPAT fpga's
        Core::Resource rsrc(_myBus.getRsrcId());
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(STG::DUT_CONNECT, STG::DUT_CONNECT_SAFE_EN_WE); // temporary disable DutSafe
            reg.write(STG::DUT_CONNECT, STG::DUT_CONNECT_PMU_CON_WE | STG::DUT_CONNECT_DCL_CON_WE); // disconnect PMU and DCL
        }
        // wait for LEVEL_BUSY after disable DutSafe and disconnect PMU and DCL
        waitLevelBusy(hwc, _myBus, _section1, _section2, _section3, 10000);

        reg.setRegisterBus( _myBus.getRegisterBus("Seg0"));
        // Resets the STGPAT fpga's
        _myBus.issueLocalReset(hwc);
        // wait for write, plus 100us
        Core::HwStatus::TagPtr tag(reg.getTag(100).get());
        hwc.usDelay() |= tag.get();
        hwc.usDelay().wait();
        // wait for LEVEL_BUSY after reset STGPAT fpga's
        waitLevelBusy(hwc, _myBus, _section1, _section2, _section3, 10000);
    }
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1Base::selfReset end"));    
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

GX1_128::GX1_128(const Core::InstrumentId &id, InstrumentPciFabric &pci) :
    GX1Base(id, pci)
{
    // Set the intrument memory size (in Mega vectors) attribute
    std::set<std::string> mSizeVal({"128"}); // 128M user vectors
    addAttributes(Core::AttributeMap({{"MemSize", mSizeVal}}));
}

GX1_128::~GX1_128()
{
    // Intentionally left blank
}

std::string const &GX1_128::getInstallDir() const
{
    return GX1_128_Fac.findInstallDir();
}

std::string const &GX1_128::getFactoryName() const
{
    return GX1_128_Fac.name();
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

GX1_256::GX1_256(const Core::InstrumentId &id, InstrumentPciFabric &pci) :
    GX1Base(id, pci)
{
    // Set the intrument memory size (in Mega vectors) attribute
    std::set<std::string> mSizeVal({"256"}); // 256M user vectors
    addAttributes(Core::AttributeMap({{"MemSize", mSizeVal}}));
}

GX1_256::~GX1_256()
{
    // Intentionally left blank
}

std::string const &GX1_256::getInstallDir() const
{
    return GX1_256_Fac.findInstallDir();
}

std::string const &GX1_256::getFactoryName() const
{
    return GX1_256_Fac.name();
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
