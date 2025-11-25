/*************************************************************************\
* (c) Copyright 2016-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

#include "at1xInstrument.h" // 1st include to assure can compile standalone.
#include "config/phx_at1x/at1xAdcCal.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"  // for CommonSys::PluginFinder
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"        // for CpiDcSync_Control
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"       // for InstrumentFactory
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"   // for CpiBasicUserEvent
#include "support_lib/at1x_config_support/cal_applicator/AT1xCalApplicatorMrg.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"        // for SlotRsrcIter

// Moved to at1xCPIqModule.cpp to install both CPIq and AT1x register table definition
// // Top-level instrument for our type is only place 
// //  which should include with INSTALL_REGTABLE set.
// #define INSTALL_REGTABLE 1
// #include "XDB/Phoenix/derived/registers/PHX_AT1x.h"
// #undef INSTALL_REGTABLE

#include <boost/lexical_cast.hpp>

using namespace LTXC;
using namespace Phoenix;
using namespace PHX_AT1x_INSTRUMENT;

namespace LTXC {
    namespace PHX_AT1x {
        Phoenix::InstrumentFactory<AT1xInstrument> AT1x_Fac(UTL_PHX_INSTRUMENT_FAC_AT1x);

        // TODO:::: AT1x only support action request based on events.
        Phoenix::CpiBasicUserEvent::BasicAcc AT1xEvents(Phoenix::CpiBasicUserEvent::ActMask);
        enum {
            AT1xTYPE_64  = 2 
        };
    }
}; // end namespace LTXC

using namespace PHX_AT1x;

namespace { // File private namespace.
    Phoenix::CpiDcSync_Control &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
        // Get / Register our PowerIta control unit for our instrument type.
        // We use a type 3 setup (1000kHz to 1500kHz program range with system default of 1250kHz).
        double min = 1000e3, max = 1500e3, dflt = 1250e3;
        static Phoenix::CpiDcSync_Control *pwrIta = new Phoenix::CpiDcSync_Control(tinfo, min, max, dflt); // Compiler will make this thread safe 1-time execution.
        return *pwrIta;
    }

    class AT1xResourceItem : public Core::ResourceItem {
    public:
        AT1xResourceItem(int rnum, Core::InstrumentInfo const &info, Core::RegisterBus &bus) :
            Core::ResourceItem(rnum, info, bus)
        { /* Intentionally left blank */ }

        ~AT1xResourceItem() { /* Intentionally left blank */ }

        int getInstrRelativeId() const {
            int relId(Core::ResourceItem::getInstrRelativeId());
            if (relId != -1) {
                int segIdx = relId / (MAX_RESOURCES_PER_SEGMENT * 3); // *3 for AT_#, AT_#_DIGITAL, AT_#_DC
                relId %= MAX_RESOURCES_PER_SEGMENT;                   // modulo 16 to fold AT_#_DIGITAL and AT_#_DC to AT_# per segment
                relId += (segIdx * MAX_RESOURCES_PER_SEGMENT);        // Fix the relative id, based on segment split
            }
            // std::cout << "AT1x:getInstrRelativeId() - Old relId: " << Core::ResourceItem::getInstrRelativeId() << ", New relId: " << relId << std::endl;
            return relId;
        }

    private: // Disallow copies of any kind.
        AT1xResourceItem(AT1xResourceItem const &) = delete;
        AT1xResourceItem &operator=(AT1xResourceItem const &) = delete;
    };
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

AT1xBase::AT1xBase(Core::InstrumentId const &id, Phoenix::InstrumentPciFabric &pci, const int& at1xType) :
    Instrument(id),
    _myBus(_instrInfo, pci),
    _at1xType(at1xType),
    _section1(_instrInfo, _myBus.getRegisterBus("Seg1"), _myBus.getJTagPort("JTag1_1")),
    _section2(_instrInfo, _myBus.getRegisterBus("Seg2"), _myBus.getJTagPort("JTag2_0")),
    _section3(_instrInfo, _myBus.getRegisterBus("Seg3"), _myBus.getJTagPort("JTag3_0")),
    _section4(_instrInfo, _myBus.getRegisterBus("Seg4"), _myBus.getJTagPort("JTag4_0"))
{
    registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
    registerModule(_section1);

    // Setup our SegBus segments.
    //  The register table provide simulation support and named register debug / display support.
    // _myBus.mergeSegRegTbl(1, regTbl1());  NOTE: Not requried as done by at1xCPIqModule.cpp
    if (at1xType == AT1xTYPE_64) {
        registerModule(_section2);
        registerModule(_section3);
        registerModule(_section4);

        // _myBus.mergeSegRegTbl(2, regTbl2()); NOTE: Not requried as done by at1xCPIqModule.cpp
        // _myBus.mergeSegRegTbl(3, regTbl3()); NOTE: Not requried as done by at1xCPIqModule.cpp
        // _myBus.mergeSegRegTbl(4, regTbl4()); NOTE: Not requried as done by at1xCPIqModule.cpp
    }

    // Establish the Instrument Event capabilities.
    AT1xEvents.registerToLink(_myBus.getEventLink());

    // After all completion of all sections/segments finalize the Construction.
    // finalizeConstruction includes definition of the AT1x JTag device.
    _myBus.finalizeConstruction(new Core::JTagDevice(_myBus.getJTagPort("JTag1_0"), "CPIq", 1, _myBus.getJTagDevControl()));
    _section1.finalizeConstruction();
    _section2.finalizeConstruction();
    _section3.finalizeConstruction();
    _section4.finalizeConstruction();
}

AT1xBase::~AT1xBase()
{
    // Intentionally left blank
}

void AT1xBase::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    _myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool AT1xBase::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    bool err(_myBus.checkAndClearStatus(estat));
    err |= _section1.checkAndClearStatus(estat);
    err |= _section2.checkAndClearStatus(estat);
    err |= _section3.checkAndClearStatus(estat);
    err |= _section4.checkAndClearStatus(estat);
    return err;
}

void AT1xBase::initialize(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // AT1xBase must do serial initialization for each module / segBus section.
    Instrument::initSerial(hwc);
    // Calls selfInit in order of:
    //  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
    //   instr.bus.selfInit(), instr.mod[x].selfInit(), instr.selfInit();

    // Load CalData to hardware for all AT1x slots
    // Note: this code must be after ADC training called in initSerial(); otherwise, the WFMS HwOffset is reset
    Core::Resource const & rsrc(hwc.getResource());
    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
      int const slot(slotItr.getSlotId());
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      AT1x::AT1xCalData *calData(0);
      try { // catch the exception in case of bad calData reference and output the error message
        calData = &(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL));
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
      Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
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

    try { // catch the exception in case of any issue in dmaRead or dmaWrite
    // need calibrate ADC after ADC reset
    AT1xAdcCal * adcCal(AT1xAdcCal::getInstance());
    if (adcCal->getIsAdcTraining()) {
      Core::Resource rsrc(hwc.getResource());
      // filter out Seg0 resource
      rsrc &= Core::Resource("AT1x");
      Core::HWContext::ResourcePusher rsrcPush(hwc, rsrc); 
      adcCal->calibrate(hwc);
      adcCal->setIsAdcTraining(false);
    }
    }
    catch (Cosmos::BaseException &exc) {
      std::cout<<std::endl
        <<"**** Warning: Failed in calibrating ADC in config."<<std::endl
        <<" Instrument="<<getInstrInfo().getName()
        <<" Slot="<<getInstrInfo().getSlotId()
        <<", error:"<<exc.getErrorData().getDetail()
        <<std::endl;
    }
    Cosmos::BaseException::clearException();

    // Initialize AT1xCalApplicator once for all at1x instruments
    // Need to support the cal applicator dumper after the command "cmiService -server &"
    // Don't need to start OpTool to execute the dumper
    AT1xCalApplicatorMrg::getInstance();
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void AT1xBase::fullReset(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // Instrument::resetSerial(hwc) calls selfReset in order of:
    // instr.bus.selfReset(), instr.mod[x].selfReset(), instr.selfReset();
    Instrument::resetSerial(hwc);
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void AT1xBase::instantiateDrivers()
{
    _myBus.instantiateDrivers(_instrInfo.accessTypeInfo());

    getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.
}

void AT1xBase::identifyUnisonIDrivers()
{
    // TODO register Physical Driver type names to Unison.
}


//------------------------------------------------------------------
int AT1xBase::getResourceSpaceSize() const
{
    // System determines alignment rules within and across types.
    // Include max count possible for instrument including internal resources if any. (AT_#, AT_#_DIGITAL, AT_#_DC)
    return ((_at1xType == AT1xTYPE_64) ? MAX_RESOURCES_PER_BOARD : 0) * 3;
}

// This is required to probe the hw configuration, determining any plugon modules and to identify 
// the active resources, registering them with the method: registerRsrcList(const Cosmos::BitMask&). 
// The instrument needs to create any specialized ResourceItems needed, and stuff them into the _instrRsrcs table.  
// The base-class will handle creation of generic ResourceItem's for all the active resources, not existing in 
// the _instrRsrc table when this method returns.  This method is called as part of step4 in the bootTP startup 
// sequence.
void AT1xBase::hwProbe(Core::HWContext &hwc)
{
    int maxResourcesPerSegment = (_at1xType == AT1xTYPE_64) ? MAX_RESOURCES_PER_SEGMENT : 0;
    _myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

    Cosmos::BitMask seg1Msk, seg1MskDc, seg1MskDig, seg1MskSw;
    Cosmos::BitMask seg2Msk, seg2MskDc, seg2MskDig, seg2MskSw;
    Cosmos::BitMask seg3Msk, seg3MskDc, seg3MskDig, seg3MskSw;
    Cosmos::BitMask seg4Msk, seg4MskDc, seg4MskDig, seg4MskSw;
    //Cosmos::BitMask xMsk;
    // Allocate all channel resources's as they all exist when the instrument exists.
    int jdx(getBaseRsrc());
    // std::cout << "AT1xBase::hwProbe() - jdx(getBaseRsrc()) = " << jdx << std::endl;
    for (int idx(maxResourcesPerSegment); --idx >= 0; ++jdx) seg1Msk += jdx;
    seg1MskDig = seg1Msk;
    seg1MskDig.shift(maxResourcesPerSegment); jdx += maxResourcesPerSegment;
    seg1MskDc = seg1MskDig;
    seg1MskDc.shift(maxResourcesPerSegment); jdx += maxResourcesPerSegment;
    seg1MskSw = seg1MskDc + seg1MskDig + seg1Msk;
    // std::cout << "AT1xBase::hwProbe() - " << std::endl << "    seg1Msk    = " << seg1Msk << std::endl << "    seg1MskDig = " << seg1MskDig << std::endl << "    seg1MskDc  = " << seg1MskDc << std::endl << "    seg1MskSw  = " << seg1MskSw << std::endl;
    // Let the bus and base-class the what resources we need.
    _myBus.initBus(0, Cosmos::BitMask::emptyMask());
    _myBus.initBus(1, seg1MskSw /*, seg1Msk */);

    if (_at1xType == AT1xTYPE_64) {

        for (int idx(maxResourcesPerSegment); --idx >= 0; ++jdx) seg2Msk += jdx;
        seg2MskDig = seg2Msk;
        seg2MskDig.shift(maxResourcesPerSegment); jdx += maxResourcesPerSegment;
        seg2MskDc = seg2MskDig;
        seg2MskDc.shift(maxResourcesPerSegment); jdx += maxResourcesPerSegment;
        seg2MskSw = seg2MskDc + seg2MskDig + seg2Msk;
        // std::cout << "AT1xBase::hwProbe() - " << std::endl << "    seg2Msk    = " << seg2Msk << std::endl << "    seg2MskDig = " << seg2MskDig << std::endl << "    seg2MskDc  = " << seg2MskDc << std::endl << "    seg2MskSw  = " << seg2MskSw << std::endl;
        _myBus.initBus(2, seg2MskSw /* , seg2Msk */);

        for (int idx(maxResourcesPerSegment); --idx >= 0; ++jdx) seg3Msk += jdx;
        seg3MskDig = seg3Msk;
        seg3MskDig.shift(maxResourcesPerSegment); jdx += maxResourcesPerSegment;
        seg3MskDc = seg3MskDig;
        seg3MskDc.shift(maxResourcesPerSegment); jdx += maxResourcesPerSegment;
        seg3MskSw = seg3MskDc + seg3MskDig + seg3Msk;
        // std::cout << "AT1xBase::hwProbe() - " << std::endl << "    seg3Msk    = " << seg3Msk << std::endl << "    seg3MskDig = " << seg3MskDig << std::endl << "    seg3MskDc  = " << seg3MskDc << std::endl << "    seg3MskSw  = " << seg3MskSw << std::endl;
        _myBus.initBus(3, seg3MskSw /* , seg3Msk */);

        for (int idx(maxResourcesPerSegment); --idx >= 0; ++jdx) seg4Msk += jdx;
        seg4MskDig = seg4Msk;
        seg4MskDig.shift(maxResourcesPerSegment); jdx += maxResourcesPerSegment;
        seg4MskDc = seg4MskDig;
        seg4MskDc.shift(maxResourcesPerSegment); jdx += maxResourcesPerSegment;
        seg4MskSw = seg4MskDc + seg4MskDig + seg4Msk;
        // std::cout << "AT1xBase::hwProbe() - " << std::endl << "    seg4Msk    = " << seg4Msk << std::endl << "    seg4MskDig = " << seg4MskDig << std::endl << "    seg4MskDc  = " << seg4MskDc << std::endl << "    seg4MskSw  = " << seg4MskSw << std::endl;
        _myBus.initBus(4, seg4MskSw /*, seg4Msk */);

    }

    if (_at1xType == AT1xTYPE_64) {
        // We have specialized AT_#, AT_#_DIGITAL and AT_#_DIGITAL ResourceItems, we create them here and let the base Class create the AT1x ResourceItems.
        for (Cosmos::BitMask::iterator nItr(seg1Msk.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new AT1xResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg1MskDig.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new AT1xResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg1MskDc.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new AT1xResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));

        for (Cosmos::BitMask::iterator nItr(seg2Msk.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new AT1xResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg2MskDig.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new AT1xResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg2MskDc.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new AT1xResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));

        for (Cosmos::BitMask::iterator nItr(seg3Msk.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new AT1xResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg3MskDig.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new AT1xResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg3MskDc.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new AT1xResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));

        for (Cosmos::BitMask::iterator nItr(seg4Msk.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new AT1xResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg4MskDig.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new AT1xResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));
        for (Cosmos::BitMask::iterator nItr(seg4MskDc.begin()); !nItr.atEnd(); ++nItr)
            _instrRsrcs.push_back(new AT1xResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));
    }

    registerRsrcList(seg1MskSw + seg2MskSw + seg3MskSw + seg4MskSw);
    _state = Instanciated;
}

// This is optional. At the instrument level this is called as first step in the instrument configuration 
// sequence prior to configuration of any sub-module.  This method is called as part of step6 in the
// bootTP startup sequence.
// Create the special Resource Groups for the instrument.
void AT1xBase::createSpecialGroups()
{
    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
    Cosmos::BitMask tMsk, atMsk, atDigMsk, atDcMsk;

    // Create uniquely numbered pre-defined names for resources's.
    //  ** Do the individual Names first so the Resources pick up these names.
    std::string slotName = "Slot";
    slotName += boost::lexical_cast<std::string>(getSlotId());
    std::string at1xBase = slotName + "." + UTL_PHX_AT1x_NAME_PREFIX + "_";
    // Create the at1x pin
    // int maxRsrcPerBoard = (_at1xType == AT1xTYPE_64) ? MAX_RESOURCES_PER_BOARD : 0;
    int maxResourcesPerSegment = (_at1xType == AT1xTYPE_64) ? MAX_RESOURCES_PER_SEGMENT : 0;

    tMsk = atMsk = atDigMsk = atDcMsk = 0;
    int numSegments = (_at1xType == AT1xTYPE_64) ? NUM_SEGMENTS : 0;
    for (int segIdx(0); segIdx < numSegments; ++segIdx) {
        int segRscOffset = segIdx * maxResourcesPerSegment;
        int baseSegIdx = getBaseRsrc() + (segRscOffset * 3);  // *3 for AT_#, AT_#_DIGITAL, AT_#_DC
        // std::cout << "AT1xBase::createSpecialGroups() - baseSegIdx = " << baseSegIdx << ", getBaseRsrc() = " << getBaseRsrc() << ", segIdx = " << segIdx << ", maxResourcesPerSegment * segIdx = " << (maxResourcesPerSegment * segIdx) << std::endl;
        // Create user resources for the Segment
        for (int idx(0); idx <  maxResourcesPerSegment; ++idx) { // Process user resources.
            tMsk = 0;
            tMsk += (baseSegIdx + idx);         // Name: AT_#
            atMsk += tMsk;
            rMgr.createResourceGroup(at1xBase + boost::lexical_cast<std::string>(idx + 1 + segRscOffset), tMsk);

            tMsk.shift(maxResourcesPerSegment); // Name: AT_#_DIGITAL
            atDigMsk += tMsk;
            rMgr.createResourceGroup(at1xBase + boost::lexical_cast<std::string>(idx + 1 + segRscOffset) + "_DIGITAL", tMsk);

            tMsk.shift(maxResourcesPerSegment); // Name: AT_#_DC
            atDcMsk += tMsk;
            rMgr.createResourceGroup(at1xBase + boost::lexical_cast<std::string>(idx + 1 + segRscOffset) + "_DC", tMsk);

            // std::cout << "AT1xBase::createSpecialGroups() - Name: " << (at1xBase + boost::lexical_cast<std::string>(idx + 1 + segRscOffset)) << ", atMsk: " << atMsk << ", atDigMsk: " << atDigMsk << ", atDcMsk: " << atDcMsk << std::endl;
        }
    }

    tMsk = atMsk;
    tMsk |= atDigMsk;
    tMsk |= atDcMsk;
    // std::cout << "AT1xBase::createSpecialGroups() - " << std::endl << "    atMsk    = " << atMsk << std::endl << "    atDigMsk = " << atDigMsk << std::endl << "    atDcMsk  = " << atDcMsk << std::endl << "    tMsk     = " << tMsk << std::endl;

    if (getFactoryName().compare(UTL_PHX_INSTRUMENT_FAC_AT1x) == 0) {
        // rMgr.growResourceGroup("AT1xPins", tMsk);
        rMgr.growResourceGroup(UTL_PHX_HWTYPE_AT1x, atMsk);
        rMgr.growResourceGroup(UTL_PHX_HWTYPE_AT1x_DIGITAL, atDigMsk);
        rMgr.growResourceGroup(UTL_PHX_HWTYPE_AT1x_DC, atDcMsk);
    }

    // Establish our named module resource information and assign the segBus's
    _myBus.assignBusToModule(1, _section1); // channels have dedicated segBus.
    if (_at1xType == AT1xTYPE_64) {
        _myBus.assignBusToModule(2, _section2);
        _myBus.assignBusToModule(3, _section3);
        _myBus.assignBusToModule(4, _section4);
    }
}


// For a CPI-BusSM based instrument this is a required specialization. It is optional from an object standpoint.  
// At the instrument level this is called as the last step in the instrument configuration process after all 
// sub-modules have completed configuration.  For a CPI based instrument this is required to initiate the 
// CPI-StatusPoller state-machine.  This method is called as part of step6 in the bootTP startup sequence.
void AT1xBase::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (!_myBus.isAlive(hwc)) _state = ConfigError;
    else Instrument::configFinalize(hwc, cmode);
    if (!isConfigured()) return;  

    getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc); 

    // All our FPGA's are setup, start the statusMirror/Poller.
    Cosmos::BitMask pollerSegments;
    if (_section1.isConfigured()) pollerSegments += 1;
    if (_at1xType == AT1xTYPE_64) {
        if (_section2.isConfigured()) pollerSegments += 2;
        if (_section3.isConfigured()) pollerSegments += 3;
        if (_section4.isConfigured()) pollerSegments += 4;
    }
    _myBus.initializeMirror(hwc, pollerSegments);
}

// Reset from any condition.
void AT1xBase::selfInit(Core::HWContext &hwc)
{
    if (!isConfigured())
        return;

    Core::Register &reg(hwc.getRegister());

    if (!hwc.isSimMode())
    {
        using namespace PHX_AT1x::SEG0::CPIN;
        if (_at1xType == AT1xTYPE_64)
        {
            // disable status poller within this context
            CpiRegBus::PollerPriorityPusher pollerPriPusher1(reg, static_cast<CpiRegBus&>(_myBus.getRegisterBus("Seg1").wrappedBus()), (unsigned int) 0);
            CpiRegBus::PollerPriorityPusher pollerPriPusher2(reg, static_cast<CpiRegBus&>(_myBus.getRegisterBus("Seg2").wrappedBus()), (unsigned int) 0);
            CpiRegBus::PollerPriorityPusher pollerPriPusher3(reg, static_cast<CpiRegBus&>(_myBus.getRegisterBus("Seg3").wrappedBus()), (unsigned int) 0);
            CpiRegBus::PollerPriorityPusher pollerPriPusher4(reg, static_cast<CpiRegBus&>(_myBus.getRegisterBus("Seg4").wrappedBus()), (unsigned int) 0);

            // Set to Segment0 access.
            reg.setRegisterBus(_myBus.getRegisterBus("Seg0"));
            reg.read(CKR_RST);  // Read before to assure reset is processed next. ** Cannot read after until delay is pro
            reg.write(CKR_RST, CKR_RST_LCL_RST);  // Hard reset internal Fpga.
            Cosmos::MicroSecDelay::wait(50);  // Wait 50us before any read/writes to CPI
        }
        // Set the Hi Voltage authorized to 0, since for AT1x has connected the CPI BP_HVAUTHZD pin to the backplane HVAUTHZD pin.

        reg.setRegisterBus(_myBus.getRegisterBus("Seg0"));
        reg.write(SEG0_CTL, SEG0_CTL_BP_HVAUTHZD_NC_WE | (0 << SEG0_CTL_BP_HVAUTHZD_NC_OFFSET));
    }
}

// Reset from any condition.
void AT1xBase::selfReset(Core::HWContext &hwc)
{
    // Intentionally left blank. Nothing at present to reset in the instrument
    return;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

AT1xInstrument::AT1xInstrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci) :
    AT1xBase(id, pci, AT1xTYPE_64)
{
    // Intentionally left blank
}

AT1xInstrument::~AT1xInstrument()
{
    // Intentionally left blank
}

std::string const &AT1xInstrument::getInstallDir() const
{
    return AT1x_Fac.findInstallDir();
}

std::string const &AT1xInstrument::getFactoryName() const
{
    return AT1x_Fac.name();
}

void AT1xInstrument::instantiateDrivers()
{
    AT1xBase::instantiateDrivers(); // Instantiate common drivers

    // directly load associated PhysicalDrivers.
    std::string const &testerType("PHX");
    std::string const &installDir(getInstallDir());
    CommonSys::PluginFinder::loadIDriver(testerType, "at1x", installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "at1x_tmu", installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "at1x_digital", installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "at1x_mtx", installDir);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
