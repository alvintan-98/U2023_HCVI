/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
// runtimeManager.cpp
// This is HwRuntime manager for the PD3x instrument.
// *****************************************************************************
#include "runtimeManager.h" // First include to assure can compile standalone
#include "cosmlib/string_util/EnvAccess.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentModule.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "phx_pd3x/PD3xGlobals.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "support_lib/pd3x/cal_support/SPIutil.h"

// For PD3x_FPGA registers.
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"

using namespace LTXC::PHX_PD3x;
using namespace LTXC::PD3x;
using namespace LTXC;
using namespace UTL;
using PD3x::RuntimeManager;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

namespace {
    const unsigned seg1(1);
};

//--------------------------------------------------------------------------------
RuntimeManager::RuntimeManager()
{
    Core::Resource allPd3xRsrc(UTL_PHX_HWTYPE_PD3x);

    for (Core::SlotRsrcIter slotItr(allPd3xRsrc); !slotItr.atEnd(); ++slotItr) {
        PerInstrumentInfo *pInfo(new PerInstrumentInfo(slotItr.getInstrInfo()));
        _instrTable[slotItr.getSlotId()] = pInfo;

       pInfo->setBoardRevision(atoi(slotItr.getInstrInfo().getId().variationId().c_str()));
    }
}

//--------------------------------------------------------------------------------
RuntimeManager::~RuntimeManager() 
{
    for(PerInstrTable::iterator itr(_instrTable.begin()); itr != _instrTable.end(); ++itr)
        delete itr->second;
}

//--------------------------------------------------------------------------------
// Static method for access to manager.
RuntimeManager &RuntimeManager::Reference() 
{
    static RuntimeManager *self(new RuntimeManager); // Compiler assure thread-safe one-time creation.
    return *self;
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
// Compliance Mode

bool RuntimeManager::setComplianceMode(int slot, const ComplianceModeS &complianceMode)
{
    Cosmos::Mutex::Lock lock(_mutex);

    bool isComplianceModeChanged(false);
    PerInstrTable::const_iterator itr(_instrTable.find(slot));
    if (itr != _instrTable.end()) {
        if (itr->second->setComplianceMode(complianceMode))
            isComplianceModeChanged = true;
    }
    return isComplianceModeChanged;
}

bool RuntimeManager::getComplianceMode(int slot, ComplianceModeS &complianceMode) const
{
    Cosmos::Mutex::Lock lock(_mutex);

    bool status(false);
    PerInstrTable::const_iterator itr(_instrTable.find(slot));
    if (itr != _instrTable.end()) {
        complianceMode = itr->second->getComplianceMode();
        status = true;
    }
    return status;
}

bool RuntimeManager::setComplianceMode(const utl_IPinML &pins, const ComplianceModeS &complianceMode)
{
    Cosmos::Mutex::Lock lock(_mutex);

    bool isComplianceModeChanged(false);
    Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr; ++itr) {
        if (rsrc.hasIntersect(itr->second->getInstrInfo().getRsrcId()))
            if (itr->second->setComplianceMode(complianceMode))
                isComplianceModeChanged = true;
    }
    if (isComplianceModeChanged) {
        waitForComplianceModeSwitching(pins);
    }
    return isComplianceModeChanged;
}

bool RuntimeManager::reEnforceComplianceMode(const utl_IPinML &pins)
{
    Cosmos::Mutex::Lock lock(_mutex);

    bool isComplianceModeChanged(false);
    Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr; ++itr) {
        if (rsrc.hasIntersect(itr->second->getInstrInfo().getRsrcId()))
            if (itr->second->reEnforceComplianceMode())
                isComplianceModeChanged = true;
    }
    if (isComplianceModeChanged) {
        waitForComplianceModeSwitching(pins);
    }
    return isComplianceModeChanged;
}

//--------------------------------------------------------------------------------
bool RuntimeManager::getComplianceMode(const utl_IPinML &pins, ComplianceModeM1D & complianceMode) const
{
    Cosmos::Mutex::Lock lock(_mutex);

    bool status(true);
    complianceMode.Resize(pins.GetNumPins());
    std::map<int, ComplianceMode> slotToMode;
    ComplianceMode tmpMode(COMPLIANCE_MODE_12p5V);
    bool first(true);
    bool sameMode(true);
    for (Core::SlotRsrcIter sItr(pins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
        const int slot(sItr.getSlotId());
        PerInstrTable::const_iterator itr(_instrTable.find(slot));
        ComplianceMode mode(COMPLIANCE_MODE_12p5V);
        if (itr != _instrTable.end())
            mode = itr->second->getComplianceMode();
        else
            status = false; // this should not happen

        slotToMode[slot] = mode; // Save in slot table.
        if (first) {
            tmpMode = mode;
            first = false;
        }
        if (mode != tmpMode)
            sameMode = false;
    }
    if (sameMode) {
        complianceMode = tmpMode;
    } else {
        utl_IPinMLIter pItr;
        utl_IRWEnumM1DIter mItr(complianceMode, pItr);
        for (pItr = pins.Begin(); !pItr.End(); ++pItr)
            *mItr = slotToMode[pItr->GetBoardSlot()];
    }
    return status;
}

// this function inclues the 2 second wait, ADC reset, and MasterDac Cal reload
void RuntimeManager::waitForComplianceModeSwitching(const utl_IPinML &pins)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    // wait 2 second on hardware
    if (!hwc.isSimMode()) {
        Core::Register &reg(hwc.getRegister());
        hwc.usDelay().wait(reg.getTag(COMPLIANCE_MODE_SWITCHING_DELAY).get());
    }

    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        // reset ADC after setting compliance mode and a 2 second wait
        reg.write(MEASURE_CSR, MEASURE_CSR_ADC_RESET);

        // Reload MasterDac cal values when rail P/S is changed.
        int const slotId(segItr.getSlotId());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
        if (instr) {
            PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo(),
                Core::InstrCal::PREVIOUS_CALMODE, false /*isForceReload*/));
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            calData.dac.masterDacLUT.writeDataToHw(hwc);
            calData.dac.masterDac.writeDataToHw(hwc);

            // the Mt Evans PEIC is available.
            calData.dac.masterDacLSB.writeDataToHw(hwc);
            calData.dac.chanDacVol.writeDataToHw(hwc);
            calData.dac.chanDacVoh.writeDataToHw(hwc);

            calData.dac.chanDacFv0.writeDataToHw(hwc);
            //calData.dac.chanDacFv1.writeDataToHw(hwc);
            calData.dac.chanDacIol.writeDataToHw(hwc);
            calData.dac.chanDacIoh.writeDataToHw(hwc);
            // etc.
        }

    }
    Core::HwStatus::TagPtr AdcModeTag(reg.getTag(0));
    if (!hwc.isSimMode())
        AdcModeTag->append(Core::HwStatus::Event(reg.getStatusItem("ADC_PD_BUSY"), Core::HwStatus::IsClear), 100);
    reg.waitForTag(AdcModeTag);
}

//--------------------------------------------------------------------------------
RuntimeManager::PerInstrumentInfo::PerInstrumentInfo (const Core::InstrumentInfo &iInfo):
    _iInfo(iInfo), _complianceMode(COMPLIANCE_MODE_INVALID)
{
}

//--------------------------------------------------------------------------------
RuntimeManager::PerInstrumentInfo::~PerInstrumentInfo ()
{
}

//--------------------------------------------------------------------------------
// This function only sets the compliance mode if it is changed
bool RuntimeManager::PerInstrumentInfo::setComplianceMode (ComplianceMode complianceMode)
{
    if (_complianceMode == complianceMode || complianceMode == COMPLIANCE_MODE_INVALID)
        return false; // compliance mode is not changed or an invalid mode, do nothing here

    _complianceMode = complianceMode;

    reEnforceComplianceMode();

    return true; // compliance mode changes
}

//--------------------------------------------------------------------------------
// This function sets the current compliance mode reguardless it is changed or not.
bool RuntimeManager::PerInstrumentInfo::reEnforceComplianceMode()
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());

    // write the CONTROL, ADCRF_SW, and PMU vmid (SPI) registers for all pins per segment
    const unsigned int controlRegHw(
        (_complianceMode == COMPLIANCE_MODE_12p5V) ?
            (CONTROL_MODE_WE | ((0 << CONTROL_MODE_OFFSET) & CONTROL_MODE))
        :
            (CONTROL_MODE_WE | ((1 << CONTROL_MODE_OFFSET) & CONTROL_MODE)));
    const unsigned int adcrefSwRegHw(
        (_complianceMode == COMPLIANCE_MODE_12p5V) ?
            (ADCREF_SW_HRNG_WE | ((0 << ADCREF_SW_HRNG_OFFSET) & ADCREF_SW_HRNG))
        :
            (ADCREF_SW_HRNG_WE | ((1 << ADCREF_SW_HRNG_OFFSET) & ADCREF_SW_HRNG)));
    const unsigned int cmdVmid(SPIutil::buildPmuCmd(PMU_WRITE, PMU_PARALLEL, PMU_REGISTER, PMU_CENTRAL, 0, 0, 0x2));

    const unsigned int datVmid((_complianceMode == COMPLIANCE_MODE_12p5V) ? 0x11 : 0x1D); //1V for 12.5V and 13V for 25V

    Core::Resource rsrc(_iInfo.getRsrcId());
    Core::Resource pd3xRsrc(UTL_PHX_HWTYPE_PD3x);
    rsrc &= pd3xRsrc;

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        // make sure the previous PE and SPI registers are flushed
        waitStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
        waitStatus(reg, "PMU_SPI_BUSY", Core::HwStatus::IsClear, 10000);

        reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT_WE);
        waitStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);

        reg.write(CONTROL, controlRegHw);
        waitStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);

        reg.write(ADCREF_SW, adcrefSwRegHw);

        //Set PMU vmid on all ICs
        reg.write(PE_SPI_WDAT, datVmid);
        reg.write(PE_SPI_CMD, cmdVmid);
        waitStatus(reg, "PMU_SPI_BUSY", Core::HwStatus::IsClear, 10000);
    }

    // write GLBPWSEG1 in segment 1 only
    const unsigned int glbPwrSe1RegHw(
        (_complianceMode == COMPLIANCE_MODE_12p5V) ?
            (GLBPWRSEG1_25V_RANGE_ENA_WE | (GLBPWRSEG1_MODE_CHANGE_WE | GLBPWRSEG1_MODE_CHANGE))
        :
            ((GLBPWRSEG1_25V_RANGE_ENA_WE | GLBPWRSEG1_25V_RANGE_ENA) |
             (GLBPWRSEG1_MODE_CHANGE_WE | GLBPWRSEG1_MODE_CHANGE)));
    Core::RegisterBus &regBus(_iInfo.getInstr().getRegisterBusByIndex(seg1));
    reg.setRegisterBus(regBus);
    reg.write(GLBPWRSEG1, glbPwrSe1RegHw);

    if (!Core::TesterBusIf().isSimMode()) {
        // workaround a power glitch issue seen on DxV when running DCV on 3 or more PD3x boards
        hwc.usDelay().wait(reg.getTag(4000).get()); // wait 4mS
    }

    return true; // compliance mode changes
}

ComplianceMode RuntimeManager::PerInstrumentInfo::getComplianceMode() const
{
    return _complianceMode;
}

int RuntimeManager::getBoardRevision(int slot) const
{
    Cosmos::Mutex::Lock lock(_mutex);

    int boardRevision(-1);
    PerInstrTable::const_iterator itr(_instrTable.find(slot));
    if (itr != _instrTable.end()) {
        boardRevision = itr->second->getBoardRevision();
    }
    return boardRevision;
}

bool RuntimeManager::getBoardRevision(const utl_IPinML &pins, IntM1D & boardRevision) const
{
    Cosmos::Mutex::Lock lock(_mutex);

    bool status(true);
    boardRevision.Resize(pins.GetNumPins());
    std::map<int, int> slotToBoardRevision;
    int tmpBoardRevision(-1);
    bool first(true);
    bool sameBoardRevision(true);
    for (Core::SlotRsrcIter sItr(pins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
        const int slot(sItr.getSlotId());
        PerInstrTable::const_iterator itr(_instrTable.find(slot));
        int boardRevision(-1);
        if (itr != _instrTable.end())
            boardRevision = itr->second->getBoardRevision();
        else
            status = false; // this should not happen

        slotToBoardRevision[slot] = boardRevision; // Save in slot table.
        if (first) {
            tmpBoardRevision = boardRevision;
            first = false;
        }
        if (boardRevision != tmpBoardRevision)
            sameBoardRevision = false;
    }
    if (sameBoardRevision) {
        boardRevision = tmpBoardRevision;
    } else {
        utl_IPinMLIter pinItr;
        utl_IRWIntM1DIter boardRevisionItr(boardRevision, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
            *boardRevisionItr = slotToBoardRevision[pinItr->GetBoardSlot()];
    }
    return status;
}

void RuntimeManager::PerInstrumentInfo::waitStatus(
    Core::Register &reg,
    const std::string &statItem,
    Core::HwStatus::Condition status,
    int timeout,
    int delay) // additional delay if needed, default to 0us
{
    Core::HwStatus::TagPtr resetTag(reg.getTag(delay));
    if (!Core::TesterBusIf().isSimMode())
        resetTag->append(Core::HwStatus::Event(reg.getStatusItem(statItem), status), timeout);
    reg.waitForTag(resetTag);
}
