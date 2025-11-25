/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

//lint --e{1712} default constructor not defined for class X
#include "VIS72Instrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "VIS72CalData.h"
#include "testerbus/manager/InstanceTable.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include <iomanip>

#include "PHX_VIS72.h"
#include "VIS72Globals.h"

using namespace LTXC;
using namespace LTXC::PHX_VIS72; // For our code development.
using namespace LTXC::PHX_VIS72::SEG1;

namespace
{
    Phoenix::InstrumentFactory<PMVIxInstrument> PMVIxInstrument_Fac(UTL_PHX_INSTRUMENT_FAC_PMVIx); 

    // VIS72 only support action request based on events.
    Phoenix::CpiBasicUserEvent::BasicAcc _vis72Events(Phoenix::CpiBasicUserEvent::ActMask, 2);

    class CbitResourceItem : public Core::ResourceItem
    {
    public:
        CbitResourceItem(int rnum, Core::InstrumentInfo const &info, Core::RegisterBus &bus) :
            Core::ResourceItem(rnum, info, bus) {
        }

        ~CbitResourceItem() {}

        int getInstrRelativeId() const {
            int relId(Core::ResourceItem::getInstrRelativeId());
            if (relId != -1)
                relId -= MAX_CHANNELS_PER_BOARD_PMVI;
            return relId;
        }

    private: // Disallow copies of any kind.
        CbitResourceItem(CbitResourceItem const &) = delete;
        CbitResourceItem &operator=(CbitResourceItem const &) = delete;
    };

    enum{ // Instancing BusID's for InstancingBusMask.  Id matches PCIe barspace / Segment ID.
        VIS72_SEG0_BUSMASK = 0x1, // Seg0 = Bar0, No runtime functional registers here.
        VIS72_SEG1_BUSMASK = 0x2, // Seg1 = Bar1
        VIS72_SEG2_BUSMASK = 0x4, // Seg2 = Bar2
        VIS72_ALL_SEGS_BUSMASK = VIS72_SEG1_BUSMASK | VIS72_SEG2_BUSMASK 
    };
}


//----------------------------------------------------------------------------
PMVIInstrument::PMVIInstrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci):
    Instrument(id),
    _myBus(_instrInfo, pci),
    _vis72DpsLo(_instrInfo, _myBus.getRegisterBus("Seg1"), _myBus.getJTagPort("JTag2_0")),
    _vis72DpsHi(_instrInfo, _myBus.getRegisterBus("Seg2"), _myBus.getJTagPort("JTag2_1")),
    _PvmModule0(_instrInfo, _myBus.getI2cBus("CpiB1"), 0),
    _PvmModule1(_instrInfo, _myBus.getI2cBus("CpiB1"), 1),
    _PvmModule2(_instrInfo, _myBus.getI2cBus("CpiB1"), 2),
    _CalRelay(_instrInfo, VIS72::VI::VIRTUAL_CALRELAY_EEPROM_NAME, _myBus.allocateSpiPort(1), _myBus.getRegisterBus("Seg0"))
{
    registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
    //lint --e{1506} call to virtual from within constructor
    registerModule(_vis72DpsLo);
    registerModule(_vis72DpsHi);
    registerModule(_PvmModule0);
    registerModule(_PvmModule1);
    registerModule(_PvmModule2);

    // also register the virtual CalRelay eeprom
    registerEeprom(_CalRelay);

    // Setup our SegBus segments.
    //  The register table provide simulation support and named register debug / display support.
    //  Done in specialization class

    // *** Disabling bus when not used eliminates Status error due to no connection status.
//    static_cast<Phoenix::CpiRegBus&>(_myBus.getRegisterBus("Seg1").wrappedBus()).setSegBusActive(false);
//    static_cast<Phoenix::CpiRegBus&>(_myBus.getRegisterBus("Seg2").wrappedBus()).setSegBusActive(false);

    // Establish the Instrument Event capabilities.
    _vis72Events.registerToLink(_myBus.getEventLink());

    // After all completion of all sections/segments finalize the Construction.
    _myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
        (new Core::JTagDevice(_myBus.getJTagPort("JTag1_0"), "CPIn", 1, _myBus.getJTagDevControl()));
}

PMVIInstrument::~PMVIInstrument()
{
}

void PMVIInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    _myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool PMVIInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    int busMask(Core::TesterBus::InstanceTable::Reference().getBusMask(getSlotId()));
    bool err(((busMask & VIS72_ALL_SEGS_BUSMASK) == VIS72_ALL_SEGS_BUSMASK)
             ? _myBus.checkAndClearStatus(estat) // We own all bus segments, check everything
             : _myBus.checkAndClearStatus(estat, busMask)); // Only check what we own.
    if (busMask & VIS72_SEG1_BUSMASK) err |= _vis72DpsLo.checkAndClearStatus(estat);
    if (busMask & VIS72_SEG2_BUSMASK) err |= _vis72DpsHi.checkAndClearStatus(estat);

    return err;
}

void PMVIInstrument::initialize(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // PMVIInstrument must do serial initialization for each module / segBus section.
    Instrument::initSerial(hwc);
    // Calls selfInit in order of:
    //  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
    //   instr.bus.selfInit(), instr.mod[x].selfInit(), instr.selfInit();
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void PMVIInstrument::fullReset(Core::HWContext &hwc)
{
    // Serialized across instrument type locally since VIS72 supports instancing per segment.
	for(Core::InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
        PMVIInstrument *thisVi(dynamic_cast<PMVIInstrument*>(&itemIter.getInstrument()));
        if (!thisVi || !thisVi->isConfigured()) continue; // Should never happen but crash protect.
        Core::HWContext::ResourcePusher pusher(hwc, *itemIter);
        int busMask(Core::TesterBus::InstanceTable::Reference().getBusMask(thisVi->getSlotId()));
        if ((busMask & VIS72_ALL_SEGS_BUSMASK) == VIS72_ALL_SEGS_BUSMASK) {
            thisVi->selfReset(hwc); // Do Instrument self reset first.
            doSelfReset(thisVi->getBus(), hwc); // Then the Bus module
            auto const &mList = thisVi->getModules();
            for(auto mod(mList.begin()), modEnd(mList.end()); mod != modEnd; ++mod)
                doSelfReset(*(*mod), hwc); // Then each module
            thisVi->selfFinalReset(hwc); // Finally do whatever reset-cleanup is required of this instrument.
        }
        else { // Instancing active.  We can only reset the segments we own.

            // FIXME:: thixVi->selfReset(hwc); pull data from PMVIInstrument::selfReset(Core::HWContext &hwc)
            //   and operate on the per-segment pieces that we own.

            //thisVi->getBus().selfReset(hwc, busMask);  // This clears events / DataSequencer. We cannot touch this in instancing.
            //  DataSequencer is un-usable with instancing as Unison currently uses it in a whole-system mode.
            //  ** Local perSegment usage is possible, where the IDriver defines a per-segement image driven by start (done) triggers.
            //  ** This would operate independently from Unison high-level whole-system Data-Sequencer knowledge.
            
            if (busMask & VIS72_SEG1_BUSMASK) doSelfReset(thisVi->_vis72DpsLo, hwc);
            if (busMask & VIS72_SEG2_BUSMASK) doSelfReset(thisVi->_vis72DpsHi, hwc);
            
            // thisVi->selfFinalReset(hwc); // NotUsed, so nothing to change.
        }
    }
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void PMVIInstrument::instantiateDrivers()
{
    _myBus.instantiateDrivers(_instrInfo.accessTypeInfo());

    // If CPI DCSync output pin is used, activate ITA control.
    new Phoenix::CpiDcSync_Control(_instrInfo.accessTypeInfo());

    //*** TODO directly load associated PhysicalDrivers.
}

void PMVIInstrument::identifyUnisonIDrivers()
{
    //*** TODO register Physical Driver type names to Unison.
}

//------------------------------------------------------------------
int PMVIInstrument::getResourceSpaceSize() const
{
    // System determines alignment rules within and across types.
    //  Include max count possible for instrument including internal resources if any.
    // Each channel need one resource for the VIS72 pin and one for the CBIT pin,
    // so: MAX_CHANNELS_PER_BOARD_PMVI * 2
    return MAX_CHANNELS_PER_BOARD_PMVI * 2;
}

void PMVIInstrument::hwProbe(Core::HWContext &hwc)
{
    _myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.
    doHwProbe(_PvmModule0, hwc);
    doHwProbe(_PvmModule1, hwc);
    doHwProbe(_PvmModule2, hwc);

    Cosmos::BitMask seg1HwMsk;  // It only contains 72 base resource the others are SW handled.
    Cosmos::BitMask seg2HwMsk;
    Cosmos::BitMask seg1SwMsk;  // These are the SW resources
    Cosmos::BitMask seg2SwMsk;
    Cosmos::BitMask seg1SwCbitMsk;
    Cosmos::BitMask seg2SwCbitMsk;

    // Allocate all channel resources's as they all exist when the PMVIInstrument instrument exists.
    int jdx(getBaseRsrc());
    // Segment 1 -> 40 Channels Dps
    for (int idx(Num_Lo_Channels); --idx >= 0; ++jdx)
        seg1HwMsk += jdx;
    seg1SwCbitMsk = seg1HwMsk;
    seg1SwCbitMsk.shift(MAX_CHANNELS_PER_BOARD_PMVI);
    seg1SwMsk += seg1SwCbitMsk; // CBIT resource
    seg1SwMsk += seg1HwMsk; // VI resource
    // Segment 2 -> 32 Channels Dps
    for (int idx(Num_Hi_Channels); --idx >= 0; ++jdx)
        seg2HwMsk += jdx;
    seg2SwCbitMsk = seg2HwMsk;
    seg2SwCbitMsk.shift(MAX_CHANNELS_PER_BOARD_PMVI);
    seg2SwMsk += seg2SwCbitMsk; // CBIT resource
    seg2SwMsk += seg2HwMsk; // VI resource

    // Let the bus and base-class know the what resources we need.
    _myBus.initBus(0, Cosmos::BitMask::emptyMask());
    _myBus.initBus(1, seg1SwMsk, seg1HwMsk);
    _myBus.initBus(2, seg2SwMsk, seg2HwMsk);
    //  We have no specialized ResourceItems, so let the baseClass create them.
    //registerRsrcList(seg1HwMsk + seg2HwMsk + seg1SwMsk + seg2SwMsk);

    // We have specialized Cbit ResourceItems, we create them here and let the base Class create the VI ResourceItems.
    for (Cosmos::BitMask::iterator nItr(seg1SwCbitMsk.begin()); !nItr.atEnd(); ++nItr)
        _instrRsrcs.push_back(new CbitResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));
    for (Cosmos::BitMask::iterator nItr(seg2SwCbitMsk.begin()); !nItr.atEnd(); ++nItr)
        _instrRsrcs.push_back(new CbitResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));

    registerRsrcList(seg1SwMsk + seg2SwMsk);

    _state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void PMVIInstrument::createSpecialGroups()
{
    // Create Unison resource names which match the AdapterBoard naming convention.
    //  ** Do the individual Names first so the Resources pick up these names.
    //     Then do the groups.
    int instanceBusMask(Core::TesterBus::InstanceTable::Reference().getBusMask(getSlotId()));
    Cosmos::BitMask tMskDps, tMskCbit, bMskDps, bMskCbit, instanceMsk;
    int slot = getSlotId();
    std::string chnName;
    // Segment 1
    for (int idx(0); idx < Num_Lo_Channels; ++idx)
    {
        tMskDps = (unsigned long long)0;
        tMskDps += (idx + getBaseRsrc());
        bMskDps += tMskDps;
        if (instanceBusMask & VIS72_SEG1_BUSMASK) instanceMsk += tMskDps; // Grow CurrInstanceResources.
        Phoenix::PHXResourceHelper::createNumberedResourceGroup(idx + 1, slot, MAX_CHANNELS_PER_BOARD_PMVI, UTL_PHX_CHDESIG_VI, chnName, tMskDps);
        tMskCbit = (unsigned long long)0;
        tMskCbit += (idx + getBaseRsrc() + MAX_CHANNELS_PER_BOARD_PMVI);
        bMskCbit += tMskCbit;
        Phoenix::PHXResourceHelper::createNumberedResourceGroup(idx + 1, slot, MAX_CHANNELS_PER_BOARD_PMVI, UTL_PHX_CHDESIG_CBIT, chnName, tMskCbit);
    }
    // Segment 2
    for (int idx(0); idx < Num_Hi_Channels; ++idx)
    {
        tMskDps = (unsigned long long)0;
        tMskDps += (idx + getBaseRsrc() + (Num_Lo_Channels));
        bMskDps += tMskDps;
        if (instanceBusMask & VIS72_SEG2_BUSMASK) instanceMsk += tMskDps; // Grow CurrInstanceResources.
        Phoenix::PHXResourceHelper::createNumberedResourceGroup(Num_Lo_Channels + idx + 1, slot, MAX_CHANNELS_PER_BOARD_PMVI, UTL_PHX_CHDESIG_VI, chnName, tMskDps);
        tMskCbit = (unsigned long long)0;
        tMskCbit += (idx + getBaseRsrc() + (Num_Lo_Channels) + MAX_CHANNELS_PER_BOARD_PMVI);
        bMskCbit += tMskCbit;
        Phoenix::PHXResourceHelper::createNumberedResourceGroup(Num_Lo_Channels + idx + 1, slot, MAX_CHANNELS_PER_BOARD_PMVI, UTL_PHX_CHDESIG_CBIT, chnName, tMskCbit);
    }
    Core::ResourceManager::Reference().growResourceGroup(Core::TesterBus::CurrInstanceResources, instanceMsk);

    Phoenix::PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_VI, bMskDps);
    Phoenix::PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_CBIT, bMskCbit);
    Phoenix::PHXResourceHelper::growResourceGroup(UTL_PHX_HWTYPE_PMVIx, bMskDps);
    Phoenix::PHXResourceHelper::growResourceGroup(UTL_PHX_HWTYPE_PMVIxCBIT, bMskCbit);

    // Establish our named module resource information and assign the segBus's
    _myBus.assignBusToModule(1, _vis72DpsLo); // Lo/Hi channels have dedicated segBus.
    _myBus.assignBusToModule(2, _vis72DpsHi);
}

void PMVIInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (!_myBus.isAlive(hwc))
    {
        _state = ConfigError;
    }
    else
    {
        Instrument::configFinalize(hwc, cmode);
    }

    if(_vis72DpsLo.isConfigured() && _vis72DpsHi.isConfigured())
    {
        // CHeck if we have the same firmware in both FPGAs
        _PMVI_LO_rev = _vis72DpsLo.getFPGARev();
        _PMVI_HI_rev = _vis72DpsHi.getFPGARev();
        _PMVI_LO_dat = _vis72DpsLo.getFPGADate();
        _PMVI_HI_dat = _vis72DpsHi.getFPGADate();
        
        if(_PMVI_LO_rev != _PMVI_HI_rev)
        {
            // Firmware revision mismatch!
            _Err_FW_Mismatch = true;
            if(_PMVI_LO_rev < _PMVI_HI_rev)
            {
                _vis72DpsLo.setStateNeedsFPGA();
            }
            else
            {
                _vis72DpsHi.setStateNeedsFPGA();
            }        
        }
        else if (_PMVI_LO_dat != _PMVI_HI_dat)
        {
            // even worse then 2 different FW version is the same FW version with different build dates
            _Err_FW_Mismatch = true;
            if(_PMVI_LO_dat < _PMVI_HI_dat)
            {
                _vis72DpsLo.setStateNeedsFPGA();
            }
            else
            {
                _vis72DpsHi.setStateNeedsFPGA();
            }        
        }
        else
        {
            _Err_FW_Mismatch = false;
        }
    }
    else
    {
        _Err_FW_Mismatch = false;
    }

    if (!isConfigured())
    {
        return;
    }

    Cosmos::BitMask pollerSegments;
    if(_vis72DpsLo.isConfigured())
    {
        pollerSegments += 0x1;
    }
    if(_vis72DpsHi.isConfigured())
    {
        pollerSegments += 0x2;
    }
    
    // All our FPGA's are setup, start the statusMirror/Poller.
    _myBus.initializeMirror(hwc, pollerSegments);
}

void PMVIInstrument::selfInit(Core::HWContext &hwc)
{
    // At instrument level runs last to perform any initialization needed.
    //  Initialization clears persistent information, requiring TestProgram reload.
    //  IE. Pattern memory initialized to default with valid parity condition.
    selfReset(hwc);
    if (_state >= Configured) {
        // Make sure the cal data object has been instantiated before cal expired
        // checking occurs.
        try { // catch the exception in case of bad calData reference and output the error message
            VIS72CalData &calData(VIS72CalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
        }
        catch (Cosmos::BaseException &exc) {
            std::cout<<std::endl
                <<"**** Warning: Failed to reference calData."<<std::endl
                <<" Instrument="<<getInstrInfo().getName()
                <<" Slot="<<getInstrInfo().getSlotId()
                <<", error:"<<exc.getErrorData().getDetail()
                <<std::endl;
        }
        Cosmos::BaseException::clearException();
    }
}

void PMVIInstrument::selfReset(Core::HWContext &hwc)
{
    // initialize the calibration relays
    _CalRelay.reset(hwc);
    hwc.usDelay().wait();
    VIS72CalData *calData(0);
    try { // catch the exception in case of bad calData reference and output the error message
        calData = &(VIS72CalData::reference(getInstrInfo()));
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
            calData->writeDataToHw(hwc); // Always reload HW cal info on reset.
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

void PMVIInstrument::displayExtra(Core::HWContext &hwc, std::ostream &str, 
                                  Core::ConfigDisplay::Flags flags, const std::string &offs) const
{
    Core::Instrument::displayExtra(hwc, str, flags, offs);
    
    if(Core::ConfigDisplay::Flags::Errors == (flags & Core::ConfigDisplay::Flags::Errors))
    {
        if(_Err_FW_Mismatch)
        {
            str << offs 
                    << "PMVI Mismatch between loaded firmware versions" 
                    << std::endl
                << offs 
                    << "- PMVI_LO Firmware version: " 
                    << std::hex 
                    << std::setfill('0')
                    << ((_PMVI_LO_rev & CPIN::FPGA_REV_MAJOR) >> CPIN::FPGA_REV_MAJOR_OFFSET)
                    << "."
                    << ((_PMVI_LO_rev & CPIN::FPGA_REV_MINOR) >> CPIN::FPGA_REV_MINOR_OFFSET)
                    << "."
                    << ((_PMVI_LO_rev & CPIN::FPGA_REV_REV) >> CPIN::FPGA_REV_REV_OFFSET)
                    << " Build date: " 
                    << ((_PMVI_LO_dat & 0xffff0000) >> HAWK::FPGA_BUILD_DATE_YEAR_OFFSET)
                    << "-"
                    << std::setw(2) << ((_PMVI_LO_dat & HAWK::FPGA_BUILD_DATE_MONTH) >> HAWK::FPGA_BUILD_DATE_MONTH_OFFSET)
                    << "-"
                    << std::setw(2) << ((_PMVI_LO_dat & HAWK::FPGA_BUILD_DATE_DAY) >> HAWK::FPGA_BUILD_DATE_DAY_OFFSET)
                    << std::dec 
                    << std::endl
                << offs 
                    << "- PMVI_HI Firmware version: " 
                    << std::hex 
                    << ((_PMVI_HI_rev & CPIN::FPGA_REV_MAJOR) >> CPIN::FPGA_REV_MAJOR_OFFSET)
                    << "."
                    << ((_PMVI_HI_rev & CPIN::FPGA_REV_MINOR) >> CPIN::FPGA_REV_MINOR_OFFSET)
                    << "."
                    << ((_PMVI_HI_rev & CPIN::FPGA_REV_REV) >> CPIN::FPGA_REV_REV_OFFSET)
                    << " Build date: " 
                    << ((_PMVI_HI_dat & 0xffff0000) >> HAWK::FPGA_BUILD_DATE_YEAR_OFFSET)
                    << "-"
                    << std::setw(2) << ((_PMVI_HI_dat & HAWK::FPGA_BUILD_DATE_MONTH) >> HAWK::FPGA_BUILD_DATE_MONTH_OFFSET)
                    << "-"
                    << std::setw(2) << ((_PMVI_HI_dat & HAWK::FPGA_BUILD_DATE_DAY) >> HAWK::FPGA_BUILD_DATE_DAY_OFFSET)
                    << std::dec 
                    << std::endl;
        }
    }
}

// ---------------------------------------------------------------------------
// PMVIxInstrument
// ---------------------------------------------------------------------------

PMVIxInstrument::PMVIxInstrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci) :
    PMVIInstrument(id, pci)
{
}

PMVIxInstrument::~PMVIxInstrument()
{
}

const std::string &PMVIxInstrument::getInstallDir() const
{
    return PMVIxInstrument_Fac.findInstallDir();
}

const std::string &PMVIxInstrument::getFactoryName() const
{
    return PMVIxInstrument_Fac.name();
}
