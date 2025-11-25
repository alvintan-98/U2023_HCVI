/****************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
#include "PRISMInstrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "support_lib/prism/config/prismChannelIter.h"
#include "support_lib/prism/config/prismBoardCalData.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"

using namespace LTXC;
using namespace LTXC::PHX_PRISM;

// ---------------------------------------------------------------------------

namespace { // File private namespace
    Phoenix::InstrumentFactory<PRISMInstrument> PRISM_Fac(UTL_PHX_INSTRUMENT_FAC_PRISM);
    Phoenix::CpiBasicUserEvent::BasicAcc PrismEvents(Phoenix::CpiBasicUserEvent::ActMask);

    Phoenix::CpiDcSync_Control &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
        // Get / Register our PowerIta control unit for our instrument type.
        // We use a type 3 setup (1000kHz to 1500kHz program range with system default of 1250kHz).
        double min = 1000e3, max = 1500e3, dflt = 1250e3;
        static Phoenix::CpiDcSync_Control *pwrIta = new Phoenix::CpiDcSync_Control(tinfo, min, max, dflt); // Compiler will make this thread safe 1-time execution.
        return *pwrIta;
    }

    class PRISMResourceItem : public Core::ResourceItem {
    public:
        PRISMResourceItem(int rnum, Core::InstrumentInfo const &info, Core::RegisterBus &bus) :
            Core::ResourceItem(rnum, info, bus) {
        }

        ~PRISMResourceItem() {}

        int getInstrRelativeId() const {
            int relId(Core::ResourceItem::getInstrRelativeId());
            if (relId != -1) {
                int segIdx = relId / MAX_RESOURCES_PER_SEGMENT;
                relId %= (MAX_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_RESOURCES_PER_SEGMENT_DIGPRISM);
                relId += (segIdx * (MAX_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_RESOURCES_PER_SEGMENT_DIGPRISM));
            }
            return relId;
        }

    private:
        // Disallow copies of any kind.
        PRISMResourceItem(PRISMResourceItem const &) = delete;
        PRISMResourceItem &operator=(PRISMResourceItem const &) = delete;
    };

    void createNumberedResourceGroup(int idx, int slot, int chanNum, char const *chDesignation, std::string &chnName, Cosmos::BitMask const &mask) {
        if(!chDesignation)
            COSMOS_THROW(Cosmos::RuntimeError, "PRISMInstrument::createNumberedResourceGroup ", "chDesignation is NULL");

        std::string suffix("");
        suffix += ((idx % 4 == 0) || (idx % 4 == 1)) ? 'A' : 'B';
        suffix += ((idx % 4 == 0) || (idx % 4 == 2)) ? 'P' : 'N';
        chnName = Phoenix::PHXResourceHelper::getSlotChannelSyntax(chanNum, slot, chDesignation, suffix);
        Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
    }

    void createVcmResourceGroup(int idx, int slot, int chanNum, char const *chDesignation, std::string &chnName, Cosmos::BitMask const &mask) {
        std::string suffix ("VCM");
        suffix += ((idx % 2) == 0) ? '1' : '2';
        chnName = Phoenix::PHXResourceHelper::getSlotChannelSyntax(chanNum, slot, chDesignation, suffix);
        Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
    }

    void createAltResourceGroup(int idx, int slot, int chanNum, char const *chDesignation, std::string &chnName, Cosmos::BitMask const &mask) {
        std::string suffix ("ALT");
        suffix += ((idx % 2) == 0) ? 'P' : 'N';
        chnName = Phoenix::PHXResourceHelper::getSlotChannelSyntax(chanNum, slot, chDesignation, suffix);
        Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
    }
    void createVcmAltResourceGroup(int idx, int slot, int chanNum, char const *chDesignation, std::string &chnName, Cosmos::BitMask const &mask) {
        chnName = Phoenix::PHXResourceHelper::getSlotChannelSyntax(chanNum, slot, chDesignation, "VCM_ALT");
        Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
    }
}

// ---------------------------------------------------------------------------

PRISMInstrument::PRISMInstrument(const Core::InstrumentId &instId, Phoenix::InstrumentPciFabric &pci) :
    Instrument(instId),
    _myBus(_instrInfo, pci),
    _section1(_instrInfo, _myBus.getRegisterBus("Seg1")),
    _section2(_instrInfo, _myBus.getRegisterBus("Seg2")),
    _section3(_instrInfo, _myBus.getRegisterBus("Seg3")),
    _section4(_instrInfo, _myBus.getRegisterBus("Seg4")),
    isRev00("00" == instId.variationId()),
    _cpld(_instrInfo, _myBus.allocateSpiPort(1), _myBus.getRegisterBus("Seg1"), PRISMCPIqModule::cpldRegs())
{
    registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
    registerModule(_section1);
    Core::JTagDevice *ptrJTagCPIq = new Core::JTagDevice(_myBus.getJTagPort("JTag1_0"),              "CPIq", 1,           _myBus.getJTagDevControl());
    Core::JTagDevice *jtagSec1Ptr = new Core::JTagDevice(_myBus.getJTagPort("JTag1_1"), _section1.getName(), 1, Core::JTagDevice::getControl("XC7K"));
    Core::JTagDevice *jtagSec2Ptr(NULL);
    Core::JTagDevice *jtagSec3Ptr(NULL);
    Core::JTagDevice *jtagSec4Ptr(NULL);
    if (isRev00) {
        // *** Disabling bus when not used eliminates Status error due to no connection status.
        static_cast<Phoenix::CpiRegBus &>(_myBus.getRegisterBus("Seg2").wrappedBus()).setSegBusActive(false);
        static_cast<Phoenix::CpiRegBus &>(_myBus.getRegisterBus("Seg3").wrappedBus()).setSegBusActive(false);
        static_cast<Phoenix::CpiRegBus &>(_myBus.getRegisterBus("Seg4").wrappedBus()).setSegBusActive(false);
    }
    else {
        registerModule(_section2);
        registerModule(_section3);
        registerModule(_section4);
        jtagSec2Ptr = new Core::JTagDevice(_myBus.getJTagPort("JTag1_1"), _section2.getName(), 2, Core::JTagDevice::getControl("XC7K"));
        jtagSec3Ptr = new Core::JTagDevice(_myBus.getJTagPort("JTag2_0"), _section3.getName(), 1, Core::JTagDevice::getControl("XC7K"));
        jtagSec4Ptr = new Core::JTagDevice(_myBus.getJTagPort("JTag2_0"), _section4.getName(), 2, Core::JTagDevice::getControl("XC7K"));
    }
    registerModule(_cpld);

    PrismEvents.registerToLink(_myBus.getEventLink());

    _myBus.finalizeConstruction(ptrJTagCPIq);
    _section1.finalizeConstruction(jtagSec1Ptr);
    _section2.finalizeConstruction(jtagSec2Ptr);
    _section3.finalizeConstruction(jtagSec3Ptr);
    _section4.finalizeConstruction(jtagSec4Ptr);
    _cpld.finalizeConstruction(new Core::JTagDevice(_myBus.getJTagPort("JTag3_0"), _cpld.getName(), 1, Core::JTagDevice::getControl("MAX2")));
}

PRISMInstrument::~PRISMInstrument()
{
    // Intentionally left blank
}

void PRISMInstrument::identifyUnisonIDrivers()
{
    // Intentionally left blank
}

std::string const &PRISMInstrument::getInstallDir() const
{
    return PRISM_Fac.findInstallDir();
}

std::string const &PRISMInstrument::getFactoryName() const
{
    return PRISM_Fac.name();
}

int PRISMInstrument::getResourceSpaceSize() const
{
    // isRev00: do not modify so that non dsp rsrc offsets are unchanged
    return MAX_RESOURCES_PER_BOARD;
}

void PRISMInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    _myBus.getThreadableRsrcTable(tTbl);
}

bool PRISMInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    bool err(_myBus.checkAndClearStatus(estat));
    err |= _section1.checkAndClearStatus(estat);
    err |= _section2.checkAndClearStatus(estat);
    err |= _section3.checkAndClearStatus(estat);
    err |= _section4.checkAndClearStatus(estat);
    err |= _cpld.checkAndClearStatus(estat);
    return err;
}

void PRISMInstrument::initialize(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // Must do serial initialization for each module / segBus section.
    // Calls selfInit in order of:
    //  For all selected instruments (SlotRsrcIter sitr(hwc.getResource())
    //   instr.bus.selfInit(), instr.mod[x].selfInit(), instr.selfInit();
    Instrument::initSerial(hwc);
}

void PRISMInstrument::selfInit(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // Reset the HH IC fpga
    _myBus.issueLocalReset(hwc);
    // wait for FPGA DLL's to relock
    // - note, when SPR 165865 is fixed, this wait can be removed
    // do not use status poller it may not yet be available after fpga local reset
    Cosmos::MicroSecDelay::wait(5000);

    if (_state >= Configured) {// Don't want to do it unless the instrument is configured and Fpga is loaded.
        PHX_PRISM::PRISMBoardCalData *calData(0);
        try { // catch the exception in case of bad calData from file and output the error message
            calData = &PHX_PRISM::PRISMBoardCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL);
        }
        catch (Cosmos::BaseException &exc) {
            calData = 0;
            std::cout<<std::endl
                <<"**** Warning: Failed referencing Cal Data."<<std::endl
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
                    <<"**** Warning: Failed writing Cal Data to hardware."<<std::endl
                    <<" Instrument="<<getInstrInfo().getName()
                    <<" Slot="<<getInstrInfo().getSlotId()
                    <<", error:"<<exc.getErrorData().getDetail()
                    <<std::endl;
            }
            Cosmos::BaseException::clearException();
        }
    }
}

void PRISMInstrument::fullReset(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // must do serial reset for each module / segBus section
    // Instrument::resetSerial(hwc) calls selfReset in order of:
    // instr.bus.selfReset(), instr.mod[x].selfReset(), instr.selfReset();
    Instrument::resetSerial(hwc);
}

// This is required to probe the hw configuration, determining any plugin modules and to identify
// the active resources, registering them with the method registerRsrcList(const Cosmos::BitMask&).
// The instrument needs to create any specialized ResourceItems needed, and stuff them into the _instrRsrcs table.
// The instrument will handle creation of generic ResourceItem's for all the active resources, not existing in
// the _instrRsrc table when this method returns. This method is called as part of step4 in the bootTP startup
// sequence.
void PRISMInstrument::hwProbe(Core::HWContext &hwc)
{
    _myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

    int maxDspResourcesPerSegment (MAX_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_RESOURCES_PER_SEGMENT_DIGPRISM);
    int maxAltResourcesPerSegment (MAX_ALT_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_ALT_RESOURCES_PER_SEGMENT_DIGPRISM+8); // 8 unused
    int maxVcmResourcesPerSegment (MAX_VCOM_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_VCOM_RESOURCES_PER_SEGMENT_DIGPRISM+8); // 8 unused
    int maxVcmAltResourcesPerSegment (MAX_VCOM_ALT_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_VCOM_ALT_RESOURCES_PER_SEGMENT_DIGPRISM+12); // 12 unused resources

    // Allocate all channel resources's as they all exist when the instrument exists.
    int jdx(getBaseRsrc());
    _myBus.initBus(0, Cosmos::BitMask::emptyMask());

    // Segment 1
    Cosmos::BitMask seg1MskDsp, seg1MskAlt, seg1MskVcm, seg1MskVcmAlt;
    for (int idx(maxDspResourcesPerSegment); --idx >= 0; ++jdx) seg1MskDsp += jdx;
    for (int idx(maxAltResourcesPerSegment); --idx >= 0; ++jdx)
        if (((jdx % 4) == 0) || ((jdx % 4) == 1)) seg1MskAlt += jdx;
    for (int idx(maxVcmResourcesPerSegment); --idx >= 0; ++jdx)
        if (((jdx % 4) == 0) || ((jdx % 4) == 1)) seg1MskVcm += jdx;
    for (int idx(maxVcmAltResourcesPerSegment); --idx >= 0; ++jdx)
        if ((jdx % 4) == 0) seg1MskVcmAlt += jdx;

    // Let the bus and base-class know the what resources we need.
    Cosmos::BitMask seg1MskSw(seg1MskDsp + seg1MskAlt + seg1MskVcm + seg1MskVcmAlt);
    _myBus.initBus(1, seg1MskSw);

    // Create specialized ResourceItems for matrix _ALT, _VCM, _VCM_ALT pins
    for (Cosmos::BitMask::iterator nItr(seg1MskDsp.begin()); !nItr.atEnd(); ++nItr)
        _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));
    for (Cosmos::BitMask::iterator nItr(seg1MskAlt.begin()); !nItr.atEnd(); ++nItr)
        _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));
    for (Cosmos::BitMask::iterator nItr(seg1MskVcm.begin()); !nItr.atEnd(); ++nItr)
        _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));
    for (Cosmos::BitMask::iterator nItr(seg1MskVcmAlt.begin()); !nItr.atEnd(); ++nItr)
        _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));

    if (!isRev00) {
        // Segment 2
        Cosmos::BitMask seg2MskDsp, seg2MskAlt, seg2MskVcm, seg2MskVcmAlt;
        for (int idx(maxDspResourcesPerSegment); --idx >= 0; ++jdx) seg2MskDsp += jdx;
        for (int idx(maxAltResourcesPerSegment); --idx >= 0; ++jdx)
            if (((jdx % 4) == 0) || ((jdx % 4) == 1)) seg2MskAlt += jdx;
        for (int idx(maxVcmResourcesPerSegment); --idx >= 0; ++jdx)
            if (((jdx % 4) == 0) || ((jdx % 4) == 1)) seg2MskVcm += jdx;
        for (int idx(maxVcmAltResourcesPerSegment); --idx >= 0; ++jdx)
            if ((jdx % 4) == 0) seg2MskVcmAlt += jdx;

        // Let the bus and base-class know the what resources we need.
        Cosmos::BitMask seg2MskSw(seg2MskDsp + seg2MskAlt + seg2MskVcm + seg2MskVcmAlt);
        _myBus.initBus(2, seg2MskSw);

        // Create specialized ResourceItems for matrix _ALT, _VCM, _VCM_ALT pins
        for (Cosmos::BitMask::iterator nItr(seg2MskDsp.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg2MskAlt.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg2MskVcm.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg2MskVcmAlt.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));

        // Segment 3
        Cosmos::BitMask seg3MskDsp, seg3MskAlt, seg3MskVcm, seg3MskVcmAlt;
        for (int idx(maxDspResourcesPerSegment); --idx >= 0; ++jdx) seg3MskDsp += jdx;
        for (int idx(maxAltResourcesPerSegment); --idx >= 0; ++jdx)
            if (((jdx % 4) == 0) || ((jdx % 4) == 1)) seg3MskAlt += jdx;
        for (int idx(maxVcmResourcesPerSegment); --idx >= 0; ++jdx)
            if (((jdx % 4) == 0) || ((jdx % 4) == 1)) seg3MskVcm += jdx;
        for (int idx(maxVcmAltResourcesPerSegment); --idx >= 0; ++jdx)
            if ((jdx % 4) == 0) seg3MskVcmAlt += jdx;

        // Let the bus and base-class know the what resources we need.
        Cosmos::BitMask seg3MskSw(seg3MskDsp + seg3MskAlt + seg3MskVcm + seg3MskVcmAlt);
        _myBus.initBus(3, seg3MskSw);

        // Create specialized ResourceItems for matrix _ALT, _VCM, _VCM_ALT pins
        for (Cosmos::BitMask::iterator nItr(seg3MskDsp.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg3MskAlt.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg3MskVcm.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg3MskVcmAlt.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));

        // Segment 4
        Cosmos::BitMask seg4MskDsp, seg4MskAlt, seg4MskVcm, seg4MskVcmAlt;
        for (int idx(maxDspResourcesPerSegment); --idx >= 0; ++jdx) seg4MskDsp += jdx;
        for (int idx(maxAltResourcesPerSegment); --idx >= 0; ++jdx)
            if (((jdx % 4) == 0) || ((jdx % 4) == 1)) seg4MskAlt += jdx;
        for (int idx(maxVcmResourcesPerSegment); --idx >= 0; ++jdx)
            if (((jdx % 4) == 0) || ((jdx % 4) == 1)) seg4MskVcm += jdx;
        for (int idx(maxVcmAltResourcesPerSegment); --idx >= 0; ++jdx)
            if ((jdx % 4) == 0) seg4MskVcmAlt += jdx;

        // Let the bus and base-class know the what resources we need.
        Cosmos::BitMask seg4MskSw(seg4MskDsp + seg4MskAlt + seg4MskVcm + seg4MskVcmAlt);
        _myBus.initBus(4, seg4MskSw);

        // Create specialized ResourceItems for matrix _ALT, _VCM, _VCM_ALT pins
        for (Cosmos::BitMask::iterator nItr(seg4MskDsp.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg4MskAlt.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg4MskVcm.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg4MskVcmAlt.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new PRISMResourceItem(*nItr, _instrInfo, _myBus.getAssignedRegBus(*nItr)));

        registerRsrcList(seg1MskSw + seg2MskSw + seg3MskSw + seg4MskSw);
    }
    else {
        _myBus.initBus(2, Cosmos::BitMask::emptyMask());
        _myBus.initBus(3, Cosmos::BitMask::emptyMask());
        _myBus.initBus(4, Cosmos::BitMask::emptyMask());

        registerRsrcList(seg1MskSw);
    }

    _state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void PRISMInstrument::createSpecialGroups()
{
    // Create Unison resource names which match the AdapterBoard naming convention.
    //  ** Do the individual Names first so the Resources pick up these names.
    //     Then do the groups.
    Cosmos::BitMask tMsk, awgMsk, digMsk, awgAltMsk, digAltMsk, awgVcmMsk, digVcmMsk, awgAltVcmMsk, digAltVcmMsk;
    Cosmos::BitMask vcm1Msk, vcm2Msk, awg1Msk, awg2Msk, dig1Msk, dig2Msk, awgAlt1Msk, awgAlt2Msk, digAlt1Msk, digAlt2Msk;
    Cosmos::BitMask awgAMsk, awgBMsk, awgPMsk, awgNMsk, digAMsk, digBMsk, digPMsk, digNMsk;
    Cosmos::BitMask awgVcmAlt1Msk, awgVcmAlt2Msk, digVcmAlt1Msk, digVcmAlt2Msk;
    Cosmos::BitMask altPMsk, altNMsk;
    int slot = getSlotId();
    std::string chnName;

    // 0   AWG_1_AP
    // 1   AWG_1_AN
    // 2   AWG_1_BP
    // 3   AWG_1_BN
    // 4   AWG_2_AP
    // 5   AWG_2_AN
    // 6   AWG_2_BP
    // 7   AWG_2_BN       <-- one segment = 64 resources: 36 used, 28 unused
    // 8   DIG_1_AP           - 8 AWG DSP and 8 DIG DSP
    // 9   DIG_1_AN           - 4 AWG ALT and 4 DIG ALT
    // 10  DIG_1_BP           - 4 AWG VCM and 4 DIG VCM
    // 11  DIG_1_BN           - 2 AWG VCM_ALT and 2 DIG VCM_ALT
    // 12  DIG_2_AP
    // 13  DIG_2_AN
    // 14  DIG_2_BP
    // 15  DIG_2_BN
    //
    // 16  AWG_1_ALTP
    // 17  AWG_1_ALTN
    // 20  AWG_2_ALTP
    // 21  AWG_2_ALTN
    // 24  DIG_1_ALTP
    // 25  DIG_1_ALTN           Unused resource numbers:
    // 28  DIG_2_ALTP             18,19,22,23,26,27,30,31,34,35,38,39,42,43,
    // 29  DIG_2_ALTN             46,47,49,50,51,53,54,55,57,58,59,61,62,63
    //
    // 32  AWG_1_VCM1
    // 33  AWG_1_VCM2
    // 36  AWG_2_VCM1
    // 37  AWG_2_VCM2
    // 40  DIG_1_VCM1
    // 41  DIG_1_VCM2
    // 44  DIG_2_VCM1
    // 45  DIG_2_VCM2
    //
    // 48  AWG_1_VCM_ALT
    // 52  AWG_2_VCM_ALT
    // 56  DIG_1_VCM_ALT
    // 60  DIG_2_VCM_ALT

    Cosmos::BitMask const unusedRsrcMsk("18,19,22,23,26,27,30,31,34,35,38,39,42,43,46,47,49-51,53-55,57-59,61-63");
    int altDigOffset(24), vcmAwgOffset(32), vcmDigOffset(40), vcmAltAwgOffset(48), vcmAltDigOffset(56);

    int idx(0), chanNum(0), vcmChanAwg(0), vcmChanDig(0), altChanAwg(0), altChanDig(0), vcmAltChanAwg(0), vcmAltChanDig(0);
    for (int segIdx=0; segIdx < ((isRev00) ? 1 : MAX_SEGMENTS_AWGPRISM); ++segIdx) {
        for (int rsrcIdx(0); rsrcIdx < MAX_RESOURCES_PER_SEGMENT; ++rsrcIdx, ++idx) {
            // skip unused resource numbers
            if (unusedRsrcMsk[rsrcIdx])
                continue;
            tMsk = 0; tMsk += idx + getBaseRsrc();
            if (rsrcIdx < MAX_RESOURCES_PER_SEGMENT_AWGPRISM) { // dsp awg
                // seg1: ch1/2    seg2: ch3/4    seg3: ch5/6    seg4: ch7/8
                chanNum = ((rsrcIdx < 4) ? 1 : 2) + (segIdx * 2);
                createNumberedResourceGroup(idx, slot, chanNum, UTL_PHX_CHDESIG_AWG, chnName, tMsk);
                awgMsk += tMsk;

                // Create channel 1/2 special groups
                if ((chanNum % 2) == 1)
                    awg1Msk += tMsk;
                else
                    awg2Msk += tMsk;

                // Create P/N special groups
                if ((rsrcIdx % 2) == 0)
                    awgPMsk += tMsk;
                else
                    awgNMsk += tMsk;

                // Create A/B special groups
                if (((rsrcIdx % 4) == 0) || ((rsrcIdx % 4) == 1))
                    awgAMsk += tMsk;
                else
                    awgBMsk += tMsk;
            }
            else if (rsrcIdx < (MAX_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_RESOURCES_PER_SEGMENT_DIGPRISM)){ // dsp dig
                // seg1: ch1/2    seg2: ch3/4    seg3: ch5/6    seg4: ch7/8
                chanNum = ((rsrcIdx < 12) ? 1 : 2) + (segIdx * 2);
                createNumberedResourceGroup(idx, slot, chanNum, UTL_PHX_CHDESIG_DIG, chnName, tMsk);
                digMsk += tMsk;

                // Create channel 1/2 special groups
                if ((chanNum % 2) == 1)
                    dig1Msk += tMsk;
                else
                    dig2Msk += tMsk;

                // Create P/N special groups
                if ((rsrcIdx % 2) == 0)
                    digPMsk += tMsk;
                else
                    digNMsk += tMsk;

                // Create A/B special groups
                if (((rsrcIdx % 4) == 0) || ((rsrcIdx % 4) == 1))
                    digAMsk += tMsk;
                else
                    digBMsk += tMsk;
            }
            else if (rsrcIdx < altDigOffset){ // alt awg
                if ((rsrcIdx % 2) == 0) {
                    ++altChanAwg;
                    altPMsk += tMsk;
                }
                else
                    altNMsk += tMsk;
                createAltResourceGroup(idx, slot, altChanAwg, UTL_PHX_CHDESIG_AWG, chnName, tMsk);
                awgAltMsk += tMsk;
                if (((rsrcIdx % 8) == 0) || ((rsrcIdx % 8) == 1)) // ch1
                    awgAlt1Msk += tMsk;
                else // ch2
                    awgAlt2Msk += tMsk;
            }
            else if (rsrcIdx < vcmAwgOffset){ // alt dig
                if ((rsrcIdx % 2) == 0) {
                    ++altChanDig;
                    altPMsk += tMsk;
                }
                else
                    altNMsk += tMsk;
                createAltResourceGroup(idx, slot, altChanDig, UTL_PHX_CHDESIG_DIG, chnName, tMsk);
                digAltMsk += tMsk;
                if (((rsrcIdx % 8) == 0) || ((rsrcIdx % 8) == 1)) // ch1
                    digAlt1Msk += tMsk;
                else // ch2
                    digAlt2Msk += tMsk;
            }
            else if (rsrcIdx < vcmDigOffset){ // vcm awg
                if ((rsrcIdx % 2) == 0)
                    ++vcmChanAwg;
                createVcmResourceGroup(idx, slot, vcmChanAwg, UTL_PHX_CHDESIG_AWG, chnName, tMsk);
                awgVcmMsk += tMsk;
                if ((rsrcIdx % 4) == 0) vcm1Msk += tMsk;
                else                    vcm2Msk += tMsk;
                if (((rsrcIdx % 8) == 0) || ((rsrcIdx % 8) == 1)) // ch1
                    awgVcmAlt1Msk += tMsk;
                else // ch2
                    awgVcmAlt2Msk += tMsk;
            }
            else if (rsrcIdx < vcmAltAwgOffset) { // vcm dig
                if ((rsrcIdx % 2) == 0)
                    ++vcmChanDig;
                createVcmResourceGroup(idx, slot, vcmChanDig, UTL_PHX_CHDESIG_DIG, chnName, tMsk);
                digVcmMsk += tMsk;
                if ((rsrcIdx % 4) == 0) vcm1Msk += tMsk;
                else                    vcm2Msk += tMsk;
                if (((rsrcIdx % 8) == 0) || ((rsrcIdx % 8) == 1)) // ch1
                    digVcmAlt1Msk += tMsk;
                else // ch2
                    digVcmAlt2Msk += tMsk;
            }
            else if (rsrcIdx < vcmAltDigOffset) { // vcm Alt Awg
                ++vcmAltChanAwg;
                createVcmAltResourceGroup(idx, slot, vcmAltChanAwg, UTL_PHX_CHDESIG_AWG, chnName, tMsk);
                awgAltVcmMsk += tMsk;
                if ((rsrcIdx % 8) == 0) // ch1
                    awgVcmAlt1Msk += tMsk;
                else // ch2
                    awgVcmAlt2Msk += tMsk;
            }
            else { // vcm Alt Dig
                ++vcmAltChanDig;
                createVcmAltResourceGroup(idx, slot, vcmAltChanDig, UTL_PHX_CHDESIG_DIG, chnName, tMsk);
                digAltVcmMsk += tMsk;
                if ((rsrcIdx % 8) == 0) // ch1
                    digVcmAlt1Msk += tMsk;
                else // ch2
                    digVcmAlt2Msk += tMsk;
            }
        }
    }

    PrismResourceGroupManager *prismResMgr = PrismResourceGroupManager::instance();
    // Create additional channel resource groups (with all 9 resources per channel) per slot:
    //     "Slot##.AWG_#" = "AWG_#_AP+AWG_#_AN+AWG_#_BP+AWG_#_BN+AWG_#_ALTP+AWG_#_ALTN+AWG_#_VCM1+AWG_#_VCM2+AWG_#_VCM_ALT"
    //     "Slot##.DIG_#" = "DIG_#_AP+DIG_#_AN+DIG_#_BP+DIG_#_BN+DIG_#_ALTP+DIG_#_ALTN+DIG_#_VCM1+DIG_#_VCM2+DIG_#_VCM_ALT"
    for (int segIdx = 0; segIdx < ((isRev00) ? 1 : MAX_SEGMENTS_PRISM); ++segIdx) {
        for (int segChIndex = 0; segChIndex < MAX_CHANNELS_PER_SEGMENT_PRISM; ++segChIndex) {
            Cosmos::BitMask awgChMsk("0-3,16,17,32,33,48"), digChMsk("8-11,24,25,40,41,56"); // AP-BN,ALTP,ALTN,VCM1,VCM2,VCM_ALT
            awgChMsk.shift(getBaseRsrc() + (segIdx*MAX_RESOURCES_PER_SEGMENT) + (segChIndex*MAX_RESOURCES_PER_CHANNEL_AWGPRISM));
            digChMsk.shift(getBaseRsrc() + (segIdx*MAX_RESOURCES_PER_SEGMENT) + (segChIndex*MAX_RESOURCES_PER_CHANNEL_DIGPRISM));

            int userChIndex = (segIdx*MAX_CHANNELS_PER_SEGMENT_PRISM) + segChIndex + 1;
            std::string awgChResGroupName(Phoenix::PHXResourceHelper::getSlotChannelSyntax(userChIndex, slot, UTL_PHX_CHDESIG_AWG, "")); // e.g., "Slot#.AWG_#"
            Core::ResourceId const &awgChGroup(Core::ResourceManager::Reference().createResourceGroup(awgChResGroupName, awgChMsk));
            prismResMgr->addAwgChanRsrcGroup(awgChMsk.first(), awgChGroup); // = the first resource of the AwgCh group
            std::string digChResGroupName(Phoenix::PHXResourceHelper::getSlotChannelSyntax(userChIndex, slot, UTL_PHX_CHDESIG_DIG, "")); // e.g., "Slot#.DIG_#"
            Core::ResourceId const &digChGroup(Core::ResourceManager::Reference().createResourceGroup(digChResGroupName, digChMsk));
            prismResMgr->addDigChanRsrcGroup(digChMsk.first(), digChGroup); // = the first resource of the DigCh group
        } // for (int segChIndex ...)
    } // for (int segIdx ...)

    Cosmos::BitMask dspMsk (awgMsk | digMsk);
    awgAlt1Msk |= awg1Msk;
    awgAlt2Msk |= awg2Msk;
    digAlt1Msk |= dig1Msk;
    digAlt2Msk |= dig2Msk;

    Phoenix::PHXResourceHelper::growResourceGroup(UTL_PHX_HWTYPE_AWGPRISM, awgMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(UTL_PHX_HWTYPE_DIGPRISM, digMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(UTL_PHX_HWTYPE_AWGPRISM_ALT, awgAltMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(UTL_PHX_HWTYPE_DIGPRISM_ALT, digAltMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(UTL_PHX_HWTYPE_AWGPRISM_VCOM, awgVcmMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(UTL_PHX_HWTYPE_DIGPRISM_VCOM, digVcmMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(UTL_PHX_HWTYPE_AWGPRISM_VCOM_ALT, awgAltVcmMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(UTL_PHX_HWTYPE_DIGPRISM_VCOM_ALT, digAltVcmMsk);

    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_DSP_RESOURCE_GROUP, dspMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_VCM1_RESOURCE_GROUP, vcm1Msk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_VCM2_RESOURCE_GROUP, vcm2Msk);

    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_AWG_CHAN1_RESOURCE_GROUP, awg1Msk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_AWG_CHAN2_RESOURCE_GROUP, awg2Msk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_DIG_CHAN1_RESOURCE_GROUP, dig1Msk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_DIG_CHAN2_RESOURCE_GROUP, dig2Msk);

    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_AWG_ALT_CHAN1_RESOURCE_GROUP, awgAlt1Msk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_AWG_ALT_CHAN2_RESOURCE_GROUP, awgAlt2Msk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_DIG_ALT_CHAN1_RESOURCE_GROUP, digAlt1Msk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_DIG_ALT_CHAN2_RESOURCE_GROUP, digAlt2Msk);

    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_AWG_VCM_ALT_CHAN1_RESOURCE_GROUP, awgVcmAlt1Msk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_AWG_VCM_ALT_CHAN2_RESOURCE_GROUP, awgVcmAlt2Msk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_DIG_VCM_ALT_CHAN1_RESOURCE_GROUP, digVcmAlt1Msk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_DIG_VCM_ALT_CHAN2_RESOURCE_GROUP, digVcmAlt2Msk);

    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_AWG_A_RESOURCE_GROUP, awgAMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_AWG_B_RESOURCE_GROUP, awgBMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_AWG_P_RESOURCE_GROUP, awgPMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_AWG_N_RESOURCE_GROUP, awgNMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_DIG_A_RESOURCE_GROUP, digAMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_DIG_B_RESOURCE_GROUP, digBMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_DIG_P_RESOURCE_GROUP, digPMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_DIG_N_RESOURCE_GROUP, digNMsk);

    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_ALTP_RESOURCE_GROUP, altPMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_ALTN_RESOURCE_GROUP, altNMsk);
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_AWGPRISM_WITH_ALT_RESOURCE_GROUP, awgMsk);    // PRISM_AWG_WITH_ALT
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_AWGPRISM_WITH_ALT_RESOURCE_GROUP, awgAltMsk); // PRISM_AWG_WITH_ALT
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_DIGPRISM_WITH_ALT_RESOURCE_GROUP, digMsk);    // PRISM_DIG_WITH_ALT
    Phoenix::PHXResourceHelper::growResourceGroup(PRISM_DIGPRISM_WITH_ALT_RESOURCE_GROUP, digAltMsk); // PRISM_DIG_WITH_ALT

    // Establish our named module resource information and assign the segBus's
    _myBus.assignBusToModule(1, _section1); // channels have dedicated segBus.
    if (!isRev00) {
        _myBus.assignBusToModule(2, _section2);
        _myBus.assignBusToModule(3, _section3);
        _myBus.assignBusToModule(4, _section4);
    }
}

// For a CPI-BusSM based instrument this is a required specialization. It's optional from an object standpoint.
// At the instrument level this is called as the last step in the instrument configuration process after all
// sub-modules have completed configuration. For a CPI based instrument this is required to initiate the
// CPI-StatusPoller state-machine. This method is called as part of step6 in the bootTP startup sequence.
void PRISMInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (!_myBus.isAlive(hwc)) _state = ConfigError;
    else Instrument::configFinalize(hwc, cmode);
    if (!isConfigured()) return;

    getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc);

    // All our FPGA's are setup, start the statusMirror/Poller.
    Cosmos::BitMask pollerSegments;
    if (_section1.isConfigured()) pollerSegments += 1;
    if (!isRev00) {
        if (_section2.isConfigured()) pollerSegments += 2;
        if (_section3.isConfigured()) pollerSegments += 3;
        if (_section4.isConfigured()) pollerSegments += 4;
    }
    _myBus.initializeMirror(hwc, pollerSegments);
}

void PRISMInstrument::instantiateDrivers()
{
    _myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
    getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.

    // directly load associated PhysicalDrivers.
    std::string const testerType("PHX");
    std::string const &installDir(getInstallDir());
    CommonSys::PluginFinder::loadIDriver(testerType, UTL_DRIVER_NAME_AWGPRISM, installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, UTL_DRIVER_NAME_DIGPRISM, installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, UTL_DRIVER_NAME_MTXPRISM, installDir);
}

bool PRISMInstrument::isTwoChannels() const
{
    return isRev00;
}

// ---------------------------------------------------------------------------
