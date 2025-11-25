/**************************************************************************
 * (c) Copyright 2021-2024, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: vi100CommonUtil.cpp
//
// Purpose: Utility functions for use by VI100 diags and VI100 UT.
//
// For the Visio Diagrams (with the algorithm)
// See the "FI/MI New" Tab
// https://teams.microsoft.com/l/file/802FE5D2-ED23-441F-9340-DF1685617917?tenantId=eacc2a35-1498-4748-8d1f-03fb953672f8&fileType=vsd&objectUrl=https%3A%2F%2Fcohuinc.sharepoint.com%2Fsites%2FProjNG-VI%2FShared%20Documents%2FGeneral%2FPhase%204%20-%20Design-Verify%2FHW%2FBlock%20Diagrams%2FDCV%20Block%20Diagrams%20Old%20Format%20Rich.vsd&baseUrl=https%3A%2F%2Fcohuinc.sharepoint.com%2Fsites%2FProjNG-VI&serviceName=teams&threadId=19:a0c871f5a68a4978b9eea0776fb5a145@thread.tacv2&groupId=b9b0c9cb-7b43-49bf-a911-e766843e968c
//
//////////////////////////////////////////////////////////////////////////

#include "vi100CommonUtil.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"        // for SlotRsrcIter
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "UTL_OA_Profiler.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "config/phx_vi100/VI100Globals.h"
#include <float.h>
#include <sys/stat.h>
#include <limits>
#include <cmath>
#include <tuple>
#include <iomanip>  // for setfill, setw

//#define SELF_TESTING 1 // should always be commented out in the baseline
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
// #define ENABLE_ACTIVE_SETTLE_CONTROL_STATE_REPORTING
#endif

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace LTXC::VI100_SUP_LIB;

extern "C" {
    void VI100RaiseFakeAlarm(const Core::ResourceItem& rsrcItem, int alarmType, unsigned alarmConditions);
}

namespace
{
    // ---------------------------------------------------------------------------
    // Globally visible string names for various enums in the header file.

    int const MEM_SWITCH_OPEN_DELAY(500);  // uS
    int const MEM_SWITCH_CLOSE_DELAY(500); // uS
    constexpr double DOUBLE_MAX = std::numeric_limits<double>::max();

    const std::map<double /*resistor*/, double /*voltage*/> tableCalResistor2MaxVoltage =   // From SVM, may need to change resistor to resVal(int) if cannot find value in map.
        { {0.5, 0.56}, {1.0, 0.7}, {10.0, 1.1}, {100.0, 1.75}, {1.0e3, 5.5}, {10.0e3, 18.0}, {100.0e3, 55.0}, {1.0e6, 100.0} };

    std::map<Core::Resource, std::tuple<double /* resistor val */, double /*maxResistorVoltage*/, double /*maxResistorCurrent*/>> mapRsrc2MaxVoltageCurrent;

    void UpdateRsrc2VoltageMap(const Core::Resource groupRsrc, double resistorVal, bool clearRsrcVoltageElement, bool setRsrcVoltageElement)
    {
        if (clearRsrcVoltageElement || setRsrcVoltageElement) {
            auto itrF = tableCalResistor2MaxVoltage.find(resistorVal);
#ifdef SELF_TESTING
            static const auto itrEnd = tableCalResistor2MaxVoltage.end();
            if (itrF != itrEnd) {
                assert(itrF != itrEnd); //it's required to be found.
            }
#endif
            for (LTXC::Core::RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr) {
                if (setRsrcVoltageElement) {
                    mapRsrc2MaxVoltageCurrent[*rItr] = std::make_tuple(itrF->first, itrF->second, itrF->second / itrF->first);
                }
                if (clearRsrcVoltageElement) {
                    mapRsrc2MaxVoltageCurrent.erase(*rItr);
                }
            }
        }
    }

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    LTXC::Core::Resource GetAllVi100Rsrc()
    {
        LTXC::Core::Resource vi100Rsrc(UTL_PHX_BOARD_NAME_VI100_16);
        vi100Rsrc |= LTXC::Core::Resource(UTL_PHX_BOARD_NAME_VI100_32);
        return vi100Rsrc;
    }
#endif

} // namespace

// ---------------------------------------------------------------------------
void VI100_CommonUtil::ConnectKelvinSwitches(utl_IPinML const &iPins, int kelvinSwitch, VI100SwitchState state)
{
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    ConnectKelvinSwitches(groupRsrc, kelvinSwitch, state);
}

// ---------------------------------------------------------------------------
void VI100_CommonUtil::ConnectKelvinSwitches(const Core::Resource &groupRsrc, int kelvinSwitch, VI100SwitchState state)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    DO_PROFILE(UTL::Profiler p ("VI100_CommonUtil::ConnectKelvinSwitches"));

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    // const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

    // do a polling before connect in case the runtime is in the middle of the sequence
    hwc.usDelay().wait();

    int chSwState(0);
    int delayTime(0);

    // Write the register
    bool retry(true);
    unsigned int readData = 0;
    unsigned int checkBusy = DBG_CHAN_SE_BUSY;
    bool LS_GND_Sel(kelvinSwitch & LS_GND);
    bool HS_LCL_Sel(kelvinSwitch & HS_LCL);
    bool HS_LS_Sel(kelvinSwitch & HS_LS);

    for (Core::RsrcItemIter rsrcItr(groupRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
        reg.setResource(*rsrcItr);
        // Since LS_GND, HS_LCL and HS_LS all share the same write-enable in the
        // firmware, need to do a read and modified write
        readData = reg.read(DBG_CHAN_SE);
        unsigned LS_GND_val = (readData >> DBG_CHAN_SE_LS_GND_L_OFFSET) & 1;
        unsigned HS_LCL_val = (readData >> DBG_CHAN_SE_HS_LCL_OFFSET) & 1;
        unsigned HS_LS_val  = (readData >> DBG_CHAN_SE_HS_LS_L_OFFSET) & 1;

        if (state == CONNECT){
          if (LS_GND_Sel)
            LS_GND_val = 0;
          if (HS_LCL_Sel)
            HS_LCL_val = 1;
          if (HS_LS_Sel)
            HS_LS_val = 0;

          delayTime = MEM_SWITCH_CLOSE_DELAY;
        }
        else if (state == DISCONNECT) {
          if (LS_GND_Sel)
            LS_GND_val = 1;
          if (HS_LCL_Sel)
            HS_LCL_val = 0;
          if (HS_LS_Sel)
            HS_LS_val = 1;

          delayTime = MEM_SWITCH_OPEN_DELAY;
        }

        chSwState = DBG_CHAN_SE_KELVIN_WE |
          (LS_GND_val << DBG_CHAN_SE_LS_GND_L_OFFSET) |
          (HS_LCL_val << DBG_CHAN_SE_HS_LCL_OFFSET) |
          (HS_LS_val << DBG_CHAN_SE_HS_LS_L_OFFSET);

        reg.write(DBG_CHAN_SE, chSwState);
    }

    // Check busy
    readData = 0;
    for (Core::RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr) {
        int retryCount = 10;
        for (int count = 0; count < retryCount; ++count) {
            readData = reg.read(DBG_CHAN_SE);
            if ((readData & checkBusy) != 0) {
                Cosmos::MicroSecDelay::wait(100);
            }
            else {
                retry = false;
                break;
            }
        }
    }

    if (retry) {
        std::cout << "VI100/DBG_CHAN_SE Busy error in : ConnectKelvinSwitches(), DBG_CHAN_SE = 0x" << std::hex << readData << " BUSY" << std::endl;
    }

    hwc.usDelay().wait(reg.getTag(delayTime).get());
}

// ---------------------------------------------------------------------------
void VI100_CommonUtil::ConnectChannelSwitches(utl_IPinML const &iPins, int chSwitch, VI100SwitchState state)
{
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    ConnectChannelSwitches(groupRsrc, chSwitch, state);
}

// ---------------------------------------------------------------------------
void VI100_CommonUtil::ConnectChannelSwitches(const Core::Resource &groupRsrc, int chSwitch, VI100SwitchState state)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    DO_PROFILE(UTL::Profiler p ("VI100_CommonUtil::ConnectChannelSwitches"));

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    // const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

    // do a polling before connect in case the runtime is in the middle of the sequence
    hwc.usDelay().wait();

    int chSwState(0);
    int delayTime(0);

    //Check which relay should change
    if (state == CONNECT){
        chSwState =
            ((chSwitch & HS_CLS)  ? IORLY_SE_HS_CLS_L_WE                     : 0 ) |
            ((chSwitch & HF_CAL)  ? IORLY_SE_HF_CAL   | IORLY_SE_HF_CAL_WE   : 0 ) |
            ((chSwitch & HS_CAL)  ? IORLY_SE_HS_CAL_L_WE                     : 0 ) |
            ((chSwitch & LS_CAL)  ? IORLY_SE_LS_CAL_L_WE                     : 0 ) |
            ((chSwitch & B_HF)    ? IORLY_SE_B_HF     | IORLY_SE_B_HF_WE     : 0 ) |
            ((chSwitch & A_HF)    ? IORLY_SE_A_HF     | IORLY_SE_A_HF_WE     : 0 ) |
            ((chSwitch & B_HS)    ? IORLY_SE_B_HS_L_WE                       : 0 ) |
            ((chSwitch & A_HS)    ? IORLY_SE_A_HS_L_WE                       : 0 ) |
            ((chSwitch & A_LS)    ? IORLY_SE_A_LS_L_WE                       : 0 ) ;

        delayTime = MEM_SWITCH_CLOSE_DELAY;
    } else if (state == DISCONNECT) {
        chSwState =
            ((chSwitch & HS_CLS)  ? IORLY_SE_HS_CLS_L | IORLY_SE_HS_CLS_L_WE : 0 ) |
            ((chSwitch & HF_CAL)  ? IORLY_SE_HF_CAL_WE                       : 0 ) |
            ((chSwitch & HS_CAL)  ? IORLY_SE_HS_CAL_L | IORLY_SE_HS_CAL_L_WE : 0 ) |
            ((chSwitch & LS_CAL)  ? IORLY_SE_LS_CAL_L | IORLY_SE_LS_CAL_L_WE : 0 ) |
            ((chSwitch & B_HF)    ? IORLY_SE_B_HF_WE                         : 0 ) |
            ((chSwitch & A_HF)    ? IORLY_SE_A_HF_WE                         : 0 ) |
            ((chSwitch & B_HS)    ? IORLY_SE_B_HS_L   | IORLY_SE_B_HS_L_WE   : 0 ) |
            ((chSwitch & A_HS)    ? IORLY_SE_A_HS_L   | IORLY_SE_A_HS_L_WE   : 0 ) |
            ((chSwitch & A_LS)    ? IORLY_SE_A_LS_L   | IORLY_SE_A_LS_L_WE   : 0 ) ;


        delayTime = MEM_SWITCH_OPEN_DELAY;
    }

    bool retry(true);
    unsigned int readData = 0;
    unsigned int checkBusy = IORLY_SE_BUSY;
    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(IORLY_SE, chSwState);
    }
    // Check busy
    for (Core::RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr) {
        int retryCount = 10;
        for (int count = 0; count < retryCount; ++count) {
            readData = reg.read(IORLY_SE);
            if ((readData & checkBusy) != 0) {
                Cosmos::MicroSecDelay::wait(100);
            }
            else {
                retry = false;
                break;
            }
        }
    }

    if (retry) {
        std::cout << "VI100/IORLY_SE Busy error in : ConnectChannelSwitches(), IORLY_SE = 0x" << std::hex << readData << " BUSY" << std::endl;
    }

    hwc.usDelay().wait(reg.getTag(delayTime).get());
}

// ---------------------------------------------------------------------------
void VI100_CommonUtil::ConnectSegmentCalSwitches(utl_IPinML const &iPins, int segSwitch, VI100SwitchState state)
{
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rPusher(hwc, groupRsrc);
    ConnectSegmentCalSwitches(hwc, segSwitch, state);
}
// ---------------------------------------------------------------------------
void VI100_CommonUtil::ConnectSegmentCalSwitches(Core::HWContext &hwc, int segSwitch, VI100SwitchState state)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    DO_PROFILE(UTL::Profiler p ("VI100_CommonUtil::ConnectSegmentCalSwitches"));

    const Core::Resource &groupRsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());

    // do a polling before connect in case the runtime is in the middle of the sequence
    hwc.usDelay().wait();

    int chSwState(0);
    int delayTime(0);

    //Check which relay should change
    if (state == CONNECT){
        chSwState =
            ((segSwitch & SW_HS_LS) ? SW_CAL_HS_LS_CAL_L_WE : 0 ) |
            ((segSwitch & SW_HF_LF) ? SW_CAL_HF_LF_CAL   | SW_CAL_HF_LF_CAL_WE   : 0 ) ;

        delayTime = MEM_SWITCH_CLOSE_DELAY; // TODO
    } else if (state == DISCONNECT) {
        chSwState =
            ((segSwitch & SW_HS_LS) ? SW_CAL_HS_LS_CAL_L | SW_CAL_HS_LS_CAL_L_WE : 0 ) |
            ((segSwitch & SW_HF_LF) ? SW_CAL_HF_LF_CAL_WE   : 0 ) ;

        delayTime = MEM_SWITCH_OPEN_DELAY; // TODO
    }

    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(SW_CAL, chSwState);

    } //for (SegmentRsrcIter)

    hwc.usDelay().wait(reg.getTag(delayTime).get());
}

// ---------------------------------------------------------------------------
void VI100_CommonUtil::ConnectCalBusToBackplane(utl_IPinML const &iPins, int calbusRly, VI100SwitchState state)
{
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rPusher(hwc, groupRsrc);
    ConnectCalBusToBackplane(hwc, calbusRly, state);
}
// ---------------------------------------------------------------------------
void VI100_CommonUtil::ConnectCalBusToBackplane(Core::HWContext &hwc, int calbusRly, VI100SwitchState state)
{
    using namespace LTXC::PHX_VI100::SEG0::CPIN;
    DO_PROFILE(UTL::Profiler p ("VI100_CommonUtil::ConnectCalBusToBackplane"));

    const Core::Resource &groupRsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());

    // do a polling before connect in case the runtime is in the middle of the sequence
    hwc.usDelay().wait();

    const unsigned seg0 = 0;
    int chSwState(0);
    int delayTime(0);

    //Check which relay should change
    if (state == CONNECT){

        chSwState =
            ((calbusRly & HF)    ? CALBUS_HF | CALBUS_HF_WE : 0 ) |
            ((calbusRly & LF)    ? CALBUS_LF | CALBUS_LF_WE : 0 ) |
            ((calbusRly & HS)    ? CALBUS_HS | CALBUS_HS_WE : 0 ) |
            ((calbusRly & LS)    ? CALBUS_LS | CALBUS_LS_WE : 0 ) |
            ((calbusRly & GUARD) ? CALBUS_G  | CALBUS_G_WE  : 0 ) ;

        delayTime = MEM_SWITCH_CLOSE_DELAY; // TODO
    } else if (state == DISCONNECT) {
        chSwState =
            ((calbusRly & HF)    ? CALBUS_HF_WE : 0 ) |
            ((calbusRly & LF)    ? CALBUS_LF_WE : 0 ) |
            ((calbusRly & HS)    ? CALBUS_HS_WE : 0 ) |
            ((calbusRly & LS)    ? CALBUS_LS_WE : 0 ) |
            ((calbusRly & GUARD) ? CALBUS_G_WE  : 0 ) ;

        delayTime = MEM_SWITCH_OPEN_DELAY; // TODO
    }

    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the cal bus relays, are per-board resources.
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);
        int slot = (*sItr).getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

        if (! instr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(Cosmos::RuntimeError,
                    "Core::Instrument object not found", detail.str());
        }  // if instr

        Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
        reg.setRegisterBus(regBus);
        reg.write(CALBUS, chSwState);

    }  // for sItr

    hwc.usDelay().wait(reg.getTag(delayTime).get());
}

// ---------------------------------------------------------------------------
void VI100_CommonUtil::ConnectVI100CalResistor(utl_IPinML const &iPins, double resistor, VI100SwitchState state)
{
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    ConnectVI100CalResistor(groupRsrc, resistor, state);
}

// ---------------------------------------------------------------------------
void VI100_CommonUtil::ConnectVI100CalResistor(const Core::Resource &groupRsrc, double resistor, VI100SwitchState state)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    DO_PROFILE(UTL::Profiler p ("VI100_CommonUtil::ConnectVI100CalResistor(const Core::Resource &, double, VI100SwitchState)"));

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    // const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

    // do a polling before connect in case the runtime is in the middle of the sequence
    hwc.usDelay().wait();

    int switchStateST1(0);
    //switchStateST2 has been removed, and it supports old board. (VI100_16 variation < 04 and VI100_32 variation < 01)
    int switchStateST3(0); //It supports new board. (VI100_16 variation >= 04 and VI100_32 variation >= 01)
    int delayTime(0);
    int resValue = resistor * 2;
    int muxWE = SW_CAL_HS_LS_MUX_0_WE | SW_CAL_HS_LS_MUX_1_WE | SW_CAL_HS_LS_MUX_2_WE;

    bool clearRsrcVoltageElement(false);
    bool setRsrcVoltageElement(false);

    // If resistor value is negative, open all resistor switches
    if ( resistor <= 0 ) {
        switchStateST1 =
            0x0 | RLY_CAL_HS_CAL_GANGING_WE | RLY_CAL_HF_CAL_GANGING_WE
                | RLY_CAL_HS_CAL_500MA_WE   | RLY_CAL_HF_CAL_500MA_WE
                | RLY_CAL_HS_CAL_50MA_WE    | RLY_CAL_HF_CAL_50MA_WE
                | RLY_CAL_HS_CAL_5MA_WE     | RLY_CAL_HF_CAL_5MA_WE
                | RLY_CAL_HS_CAL_500UA_WE   | RLY_CAL_HF_CAL_500UA_WE
                | RLY_CAL_HS_CAL_50UA_WE    | RLY_CAL_HF_CAL_50UA_WE
                | RLY_CAL_HS_CAL_5UA_WE     | RLY_CAL_HF_CAL_5UA_WE
                | RLY_CAL_HS_CAL_500NA_WE   | RLY_CAL_HF_CAL_500NA_WE;

        switchStateST3 = SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_2 | muxWE;
        clearRsrcVoltageElement = true;
    }
    //Check which relay should change
    else if (state == CONNECT && resistor > 0){

        switch (resValue) {
            case 1: // 0.5ohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_GANGING   | RLY_CAL_HS_CAL_GANGING_WE |
                                 RLY_CAL_HF_CAL_GANGING   | RLY_CAL_HF_CAL_GANGING_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_0_WE | SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE
                                                       | SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;

            case 2: // 1ohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_500MA | RLY_CAL_HS_CAL_500MA_WE |
                                 RLY_CAL_HF_CAL_500MA | RLY_CAL_HF_CAL_500MA_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_1_WE | SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE
                                                       | SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;

            case 20: // 10ohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_50MA | RLY_CAL_HS_CAL_50MA_WE |
                                 RLY_CAL_HF_CAL_50MA | RLY_CAL_HF_CAL_50MA_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_2_WE | SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE
                                                       | SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE;
                break;

            case 200: // 100ohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_5MA | RLY_CAL_HS_CAL_5MA_WE |
                                 RLY_CAL_HF_CAL_5MA | RLY_CAL_HF_CAL_5MA_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_2_WE | SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE
                                                       | SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE;
                break;

            case 2000: // 1Kohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_500UA | RLY_CAL_HS_CAL_500UA_WE |
                                 RLY_CAL_HF_CAL_500UA | RLY_CAL_HF_CAL_500UA_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_2_WE | SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE
                                                       | SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE;
                break;

            case 20000: // 10Kohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_50UA | RLY_CAL_HS_CAL_50UA_WE |
                                 RLY_CAL_HF_CAL_50UA | RLY_CAL_HF_CAL_50UA_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_2_WE | SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE
                                                       | SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE;
                break;
            case 200000: // 100Kohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_5UA | RLY_CAL_HS_CAL_5UA_WE |
                                 RLY_CAL_HF_CAL_5UA | RLY_CAL_HF_CAL_5UA_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_2_WE | SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE
                                                       | SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE;
                break;

            case 2000000: // 1Mohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_500NA | RLY_CAL_HS_CAL_500NA_WE |
                                 RLY_CAL_HF_CAL_500NA | RLY_CAL_HF_CAL_500NA_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_2_WE | SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE
                                                       | SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE;
                break;

            default:
                std::cout <<"The resistor determined from resValue " << resValue << " was not found." << std::endl;
                return;
        }

        delayTime = MEM_SWITCH_CLOSE_DELAY; // TODO
        setRsrcVoltageElement = true;

    } else if (state == DISCONNECT && resistor > 0) {

        switch (resValue) {
            case 1: // 0.5ohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_GANGING_WE |
                                 RLY_CAL_HF_CAL_GANGING_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE;
                break;

            case 2: // 1ohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_500MA_WE |
                                 RLY_CAL_HF_CAL_500MA_WE ;;
                switchStateST3 = SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE;
                break;

            case 20: // 10ohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_50MA_WE |
                                 RLY_CAL_HF_CAL_50MA_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;

            case 200: // 100ohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_5MA_WE |
                                 RLY_CAL_HF_CAL_5MA_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;

            case 2000: // 1Kohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_500UA_WE |
                                 RLY_CAL_HF_CAL_500UA_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;

            case 20000: // 10Kohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_50UA_WE |
                                 RLY_CAL_HF_CAL_50UA_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;
            case 200000: // 100Kohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_5UA_WE |
                                 RLY_CAL_HF_CAL_5UA_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;

            case 2000000: // 1Mohm resistor
                switchStateST1 = RLY_CAL_HS_CAL_500NA_WE |
                                 RLY_CAL_HF_CAL_500NA_WE ;
                switchStateST3 = SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;

            default:
                std::cout <<"The resistor determined from resValue " << resValue << " was not found." << std::endl;
                return;
        }

        delayTime = MEM_SWITCH_OPEN_DELAY; // TODO
        clearRsrcVoltageElement = true;
    }

    int hsLsSelect = switchStateST3;
    // Loop through all selected boards.
    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
        // Push resource into the hardware context for access.
        reg.setResource(*segItr);
        reg.write(RLY_CAL, switchStateST1);
        reg.write(SW_CAL, hsLsSelect);

    }  // for segment

    UpdateRsrc2VoltageMap(groupRsrc, resistor, clearRsrcVoltageElement, setRsrcVoltageElement);

    hwc.usDelay().wait(reg.getTag(delayTime).get());
}

// ---------------------------------------------------------------------------
// Argument 'VI100CalRloadSet rlySet': for single relay control
void VI100_CommonUtil::ConnectVI100CalResistor(utl_IPinML const &iPins, double resistor, VI100SwitchState state, VI100CalRloadSet rlySet)
{
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rPusher(hwc, groupRsrc);
    ConnectVI100CalResistor(hwc, resistor, state, rlySet);
}
// ---------------------------------------------------------------------------
// Argument 'VI100CalRloadSet rlySet': for single relay control
void VI100_CommonUtil::ConnectVI100CalResistor(Core::HWContext &hwc, double resistor, VI100SwitchState state, VI100CalRloadSet rlySet)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    DO_PROFILE(UTL::Profiler p ("VI100_CommonUtil::ConnectVI100CalResistor(utl_IPinML const &, double, VI100SwitchState, VI100CalRloadSet)"));

    const Core::Resource &groupRsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());

    // do a polling before connect in case the runtime is in the middle of the sequence
    hwc.usDelay().wait();

    int switchStateHf(0);
    int switchStateHs(0);
    //switchStateLsMux has been removed, and it supports old board. (VI100_16 variation < 04 and VI100_32 variation < 01)
    int switchStateLsMuxNew(0); //It supports new board. (VI100_16 variation >= 04 and VI100_32 variation >= 01)
    int delayTime(0);
    int resValue = resistor * 2;
    int muxWE = SW_CAL_HS_LS_MUX_0_WE | SW_CAL_HS_LS_MUX_1_WE | SW_CAL_HS_LS_MUX_2_WE;

    bool clearRsrcVoltageElement(false);
    bool setRsrcVoltageElement(false);

    // If resistor value is negative, open all resistor switches
    if ( resistor <= 0 ) {
        switchStateHf =
                  RLY_CAL_HF_CAL_GANGING_WE
                | RLY_CAL_HF_CAL_500MA_WE
                | RLY_CAL_HF_CAL_50MA_WE
                | RLY_CAL_HF_CAL_5MA_WE
                | RLY_CAL_HF_CAL_500UA_WE
                | RLY_CAL_HF_CAL_50UA_WE
                | RLY_CAL_HF_CAL_5UA_WE
                | RLY_CAL_HF_CAL_500NA_WE;

         switchStateHs =
                  RLY_CAL_HS_CAL_GANGING_WE
                | RLY_CAL_HS_CAL_500MA_WE
                | RLY_CAL_HS_CAL_50MA_WE
                | RLY_CAL_HS_CAL_5MA_WE
                | RLY_CAL_HS_CAL_500UA_WE
                | RLY_CAL_HS_CAL_50UA_WE
                | RLY_CAL_HS_CAL_5UA_WE
                | RLY_CAL_HS_CAL_500NA_WE;

        switchStateLsMuxNew = SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_2 | muxWE;; // Close 0.5ohm switch as default
        return;
    }

    //Check which relay should change
    if (state == CONNECT){

        switch (resValue) {
            case 1: // 0.5ohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_GANGING | RLY_CAL_HS_CAL_GANGING_WE;
                switchStateHf    = RLY_CAL_HF_CAL_GANGING | RLY_CAL_HF_CAL_GANGING_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_0_WE | SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE
                                                            | SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;
            case 2: // 1ohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_500MA | RLY_CAL_HS_CAL_500MA_WE;
                switchStateHf    = RLY_CAL_HF_CAL_500MA | RLY_CAL_HF_CAL_500MA_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_1_WE | SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE
                                                            | SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;
            case 20: // 10ohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_50MA | RLY_CAL_HS_CAL_50MA_WE;
                switchStateHf    = RLY_CAL_HF_CAL_50MA | RLY_CAL_HF_CAL_50MA_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_2_WE | SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE
                                                            | SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE;
                break;
            case 200: // 100ohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_5MA | RLY_CAL_HS_CAL_5MA_WE;
                switchStateHf    = RLY_CAL_HF_CAL_5MA | RLY_CAL_HF_CAL_5MA_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_2_WE | SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE
                                                            | SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE;
                break;
            case 2000: // 1Kohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_500UA | RLY_CAL_HS_CAL_500UA_WE;
                switchStateHf    = RLY_CAL_HF_CAL_500UA | RLY_CAL_HF_CAL_500UA_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_2_WE | SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE
                                                            | SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE;
                break;
            case 20000: // 10Kohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_50UA | RLY_CAL_HS_CAL_50UA_WE;
                switchStateHf    = RLY_CAL_HF_CAL_50UA | RLY_CAL_HF_CAL_50UA_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_2_WE | SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE
                                                            | SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE;
                break;
            case 200000: // 100Kohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_5UA | RLY_CAL_HS_CAL_5UA_WE;
                switchStateHf    = RLY_CAL_HF_CAL_5UA | RLY_CAL_HF_CAL_5UA_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_2_WE | SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE
                                                            | SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE;
                break;
            case 2000000: // 1Mohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_500NA | RLY_CAL_HS_CAL_500NA_WE;
                switchStateHf    = RLY_CAL_HF_CAL_500NA | RLY_CAL_HF_CAL_500NA_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_2_WE | SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE
                                                            | SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE;
                break;
            default:
                std::cout <<"The resistor determined from resValue " << resValue << " was not found." << std::endl;
                return;
        }

        delayTime = MEM_SWITCH_CLOSE_DELAY; // TODO
        setRsrcVoltageElement = true;

    } else if (state == DISCONNECT) {

        switch (resValue) {
            case 1: // 0.5ohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_GANGING_WE;
                switchStateHf    = RLY_CAL_HF_CAL_GANGING_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_0 | SW_CAL_HS_LS_MUX_0_WE;;
                break;
            case 2: // 1ohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_500MA_WE;
                switchStateHf    = RLY_CAL_HF_CAL_500MA_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE;
                break;
            case 20: // 10ohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_50MA_WE;
                switchStateHf    = RLY_CAL_HF_CAL_50MA_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;
            case 200: // 100ohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_5MA_WE;
                switchStateHf    = RLY_CAL_HF_CAL_5MA_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;
            case 2000: // 1Kohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_500UA_WE;
                switchStateHf    = RLY_CAL_HF_CAL_500UA_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;
            case 20000: // 10Kohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_50UA_WE;
                switchStateHf    = RLY_CAL_HF_CAL_50UA_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;
            case 200000: // 100Kohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_5UA_WE;
                switchStateHf    = RLY_CAL_HF_CAL_5UA_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;
            case 2000000: // 1Mohm resistor
                switchStateHs    = RLY_CAL_HS_CAL_500NA_WE;
                switchStateHf    = RLY_CAL_HF_CAL_500NA_WE;
                switchStateLsMuxNew = SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE;
                break;
            default:
                std::cout <<"The resistor determined from resValue " << resValue << " was not found." << std::endl;
                return;
        }

        delayTime = MEM_SWITCH_OPEN_DELAY; // TODO
        clearRsrcVoltageElement = true;
    }

    int hsLsSelect = switchStateLsMuxNew;
    // Loop through all selected boards.
    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        switch (rlySet) {
            case HS_CAL_RLOAD:
                reg.write(RLY_CAL, switchStateHs);
                break;
            case HF_CAL_RLOAD:
                reg.write(RLY_CAL, switchStateHf);
                break;
            case HS_LS_MUX:
                reg.write(SW_CAL, hsLsSelect);
                break;
            case CAL_RLOAD_ALL_SET:
                reg.write(RLY_CAL, switchStateHs);
                reg.write(RLY_CAL, switchStateHf);
                reg.write(SW_CAL, hsLsSelect);
                break;
            default:
                std::cout <<"The Relay Setting is not found." << std::endl;
                return;
        } // switch rlySet
    } // for segment

    if (rlySet != HS_LS_MUX)
        UpdateRsrc2VoltageMap(groupRsrc, resistor, clearRsrcVoltageElement, setRsrcVoltageElement);

    hwc.usDelay().wait(reg.getTag(delayTime).get());
}

// ---------------------------------------------------------------------------
// If return value is true then overvoltage will occur and maxVoltage will have the maxVoltage for the resistor that is connected.
bool VI100_CommonUtil::CheckOverVoltageForCalResistor(const Core::ResourceItem &rsrcItem, double voltage, double &maxVoltage, double &resistorValue)
{
    bool result(false);
    maxVoltage = voltage; // set maxVoltage to something.

    if (mapRsrc2MaxVoltageCurrent.size()) {
        const auto itrEnd = mapRsrc2MaxVoltageCurrent.end();
        auto itrF = mapRsrc2MaxVoltageCurrent.find(rsrcItem);
        if (itrF != itrEnd) {  // cal resistor enabled for this resource
            resistorValue   = std::get<0>(itrF->second);
            maxVoltage      = std::get<1>(itrF->second);
            if (voltage > maxVoltage) {
                result = true;
            }
        }
    }
    return result;
 }

// ---------------------------------------------------------------------------
// If return value is true then overcurrent will occur and maxCurrent will have the max for the resistor that is connected.
bool VI100_CommonUtil::CheckOverCurrentForCalResistor(const LTXC::Core::ResourceItem &rsrcItem, double gangedCurrent, double &maxCurrent, double &resistorValue)
{
    bool result(false);
    maxCurrent = gangedCurrent; // set maxCurrent to something.

    if (mapRsrc2MaxVoltageCurrent.size()) {
        const auto itrEnd = mapRsrc2MaxVoltageCurrent.end();
        auto itrF = mapRsrc2MaxVoltageCurrent.find(rsrcItem);
        if (itrF != itrEnd) {  // cal resistor enabled for this resource
            resistorValue   = std::get<0>(itrF->second);
            maxCurrent      = std::get<2>(itrF->second);
            if (gangedCurrent > maxCurrent) {
                result = true;
            }
        }
    }
    return result;
 }


// ---------------------------------------------------------------------------
// Clear the TIMEOUT Bit in ACT_SETTLE
void VI100_CommonUtil::ClearActSettleTimeout(utl_IPinML const &iPins)
{
    const LTXC::Core::Resource rsrcs(iPins.GetFilteredTesterBusResource());
    ClearActSettleTimeout(rsrcs);
}

void VI100_CommonUtil::ClearActSettleTimeout(const LTXC::Core::Resource &rsrcs)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(rsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(ACT_SETTLE, ACT_SETTLE_TIMEOUT); // write ACT_SETTLE_TIMEOUT to clear.
    }
    struct stat buffer;
    if (stat ("/tmp/vi100_check_act_settle_timeout", &buffer) == 0) {
        // wait .5 sec then read VIC_STAT
        hwc.usDelay().wait(reg.getTag(500000).get());

        std::cout << "Checking VIC_STAT for TIMEOUT" << std::endl;
        for (Core::SegmentRsrcIter segItr(rsrcs); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            unsigned val = reg.read(VIC_STAT);
            if (val & VIC_STAT_TIMEOUT) {
                std::cout << "VIC_STAT TIMEOUT Not Cleared, VIC_STAT: 0x" << std::hex << val << std::dec << " rsrcs: " <<  (*segItr) << std::endl;
                for (Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr) {
                    const Core::ResourceItem& rsrcItem(rsrcItr.getResourceItem());
                    reg.setResource(rsrcItem);
                    unsigned actSettle = reg.read(ACT_SETTLE);
                    std::cout << "ACT_SETTLE: 0x" << std::hex << actSettle << std::dec << " " << rsrcItem.getName();
                    if (actSettle & ACT_SETTLE_TIMEOUT) {
                        std::cout << " => TIMEOUT";
                    }
                    std::cout << std::endl;
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------
void VI100_CommonUtil::LbPresentBypass(utl_IPinML const &iPins)
{
    const LTXC::Core::Resource rsrcs(iPins.GetFilteredTesterBusResource());
    LbPresentBypass(rsrcs);
}

void VI100_CommonUtil::LbPresentBypass(const LTXC::Core::Resource &rsrcs)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(rsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        reg.write(VIC_GCSR, VIC_GCSR_LB_PRESENT_OVR_WE | VIC_GCSR_LB_PRESENT_OVR | VIC_GCSR_LB_PRESENT_OVR_VAL_WE | VIC_GCSR_LB_PRESENT_OVR_VAL);// write LB_PRESENT_OVR to 1 and LB_PRESENT_OVR_VAL to 1.
    }
}

void VI100_CommonUtil::LbPresentReset(utl_IPinML const &iPins)
{
    const LTXC::Core::Resource rsrcs(iPins.GetFilteredTesterBusResource());
    LbPresentReset(rsrcs);
}
void VI100_CommonUtil::LbPresentReset(const LTXC::Core::Resource &rsrcs)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(rsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        reg.write(VIC_GCSR, VIC_GCSR_LB_PRESENT_OVR_WE | VIC_GCSR_LB_PRESENT_OVR_VAL_WE);// write LB_PRESENT_OVR to 0 and LB_PRESENT_OVR_VAL to 0.
    }
}

// ---------------------------------------------------------------------------
// This function is copied from VI100_ProgrammableRailLinearity.cpp, the formula is provided from HW eng.
void VI100_CommonUtil::GetRailSpec(double vOutSet, double &vsRailMin, double &vsRailMax, bool isPos)
{
    //spec
    int min = 0;
    int typ = 1;
    int max = 2;
    double vREF_0V15[3] = {0.152415646, 0.152838428, 0.153262372};
    double DAC_Gain[3] = {-0.105, 0, 0.105};
    double DAC_Offset[3] = {-0.0015, 0, 0.0015};
    double DAC_OPA_U68_0p5x[3] = {-0.125, 0, 0.125};
    double DAC_OPA_U68_2x[3] = {-0.125, 0, 0.125};

    double vfbPos[3] = {0.788, 0.8, 0.812};
    double r6[3] = {52234.625, 52300.0, 52365.375};
    double r7[3] = {1737.825, 1740, 1742.175};
    double r8[3] = {1957.55, 1960, 1962.45};
    double railDivider[3] = {0.99875, 0, 1.00125};
    double dacTyp(0.0);
    double dacMin(0.0);
    double dacMax(0.0);

    double vfbNeg[3] = {0.788, 0.8, 0.812};
    double r21[3] = {8439.4375, 8450, 8460.5625};
    double r22[3] = {522346.25, 523000, 523653.75};
    double r652[3] = {9987.5, 10000, 10012.5};
    double r505[3] = {30062.375, 30100, 30137.625};
    double r518[3] = {4992.75125, 4999, 5005.24875};

    if (isPos) {
        dacTyp = -(vOutSet-((1+r6[typ]/r7[typ]+r6[typ]/r8[typ])*vfbPos[typ]+r6[typ]/r8[typ]*vREF_0V15[typ]))/(r6[typ]/r8[typ]);
        dacMin = (dacTyp*(1+DAC_Gain[min]/100)+DAC_Offset[min])*(1+DAC_OPA_U68_0p5x[min]/100)/((1+DAC_OPA_U68_0p5x[min]/100)+(1-DAC_OPA_U68_0p5x[min]/100))*2*(1+DAC_OPA_U68_2x[min]/100)/(1+DAC_OPA_U68_2x[max]/100);
        dacMax = (dacTyp*(1+DAC_Gain[max]/100)+DAC_Offset[max])*(1+DAC_OPA_U68_0p5x[max]/100)/((1+DAC_OPA_U68_0p5x[max]/100)+(1-DAC_OPA_U68_0p5x[max]/100))*2*(1+DAC_OPA_U68_2x[max]/100)/(1+DAC_OPA_U68_2x[min]/100);
        vsRailMin = (r6[min]/r7[max]+r6[min]/r8[max]+1)*vfbPos[min]-r6[max]/r8[min]*dacMin+r6[min]/r8[max]*vREF_0V15[min];
        vsRailMax = (r6[max]/r7[min]+r6[max]/r8[min]+1)*vfbPos[max]-r6[min]/r8[max]*dacMax+r6[max]/r8[min]*vREF_0V15[max];
        vsRailMin = vsRailMin * railDivider[min] / railDivider[max];
        vsRailMax = vsRailMax * railDivider[max] / railDivider[min];
    }
    else {
        dacTyp = (vOutSet+((r22[typ]/r21[typ]+1)*vfbNeg[typ]))/((r22[typ]*r518[typ])/(r652[typ]*r505[typ])+r22[typ]/r505[typ]);
        dacMin = dacTyp*(1+DAC_Gain[min]/100)+DAC_Offset[min];
        dacMax = dacTyp*(1+DAC_Gain[max]/100)+DAC_Offset[max];
        vsRailMin = (-r22[max]/r21[min]-1)*vfbNeg[max]+(((r22[min]*r518[min])/(r652[max]*r505[max]))+(r22[min]/r505[max]))*dacMin;
        vsRailMax = (-r22[min]/r21[max]-1)*vfbNeg[min]+(((r22[max]*r518[max])/(r652[min]*r505[min]))+(r22[max]/r505[min]))*dacMax;
        vsRailMin = vsRailMin * railDivider[max] / railDivider[min];
        vsRailMax = vsRailMax * railDivider[min] / railDivider[max];
    }
}

// ---------------------------------------------------------------------------
void VI100_CommonUtil::LbPresentOverride(utl_IPinML const &iPins, bool overrideValue)
{
    const LTXC::Core::Resource rsrcs(iPins.GetFilteredTesterBusResource());
    LbPresentOverride(rsrcs, overrideValue);
}
void VI100_CommonUtil::LbPresentOverride(const LTXC::Core::Resource &rsrcs, bool overrideValue)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(rsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        reg.write(VIC_GCSR, VIC_GCSR_LB_PRESENT_OVR_WE | VIC_GCSR_LB_PRESENT_OVR | VIC_GCSR_LB_PRESENT_OVR_VAL_WE | (overrideValue ? VIC_GCSR_LB_PRESENT_OVR_VAL : VIC_GCSR_LB_PRESENT_OVR_VAL_RESET)); // write LB_PRESENT_OVR to 1 and LB_PRESENT_OVR_VAL to the override value
    }
}

namespace LTXC {
    namespace VI100_SUP_LIB {
        using namespace LTXC::PHX_VI100::SEG1::VIC;

        static struct {
            unsigned const fvRng;          // FCM_CSR:FV_RNG
            double const   vPromotedRange; // hw promoted measure voltage
            double const   lsb;            // FV_REF:SET_VAL:LSB
            double const   fullScale;      // Full scale value range
        } const rangeValuesFV[] = {
            { 1,  2.5  , FV_REF_SET_VAL_LSB_arr[0], FV_REF_SET_VAL_LSB_arr[0] * (((FV_REF_SET_VAL >> FV_REF_SET_VAL_OFFSET) - 1) >> 1) },
            { 2,  5.0  , FV_REF_SET_VAL_LSB_arr[1], FV_REF_SET_VAL_LSB_arr[1] * (((FV_REF_SET_VAL >> FV_REF_SET_VAL_OFFSET) - 1) >> 1) },
            { 3,  10.0 , FV_REF_SET_VAL_LSB_arr[2], FV_REF_SET_VAL_LSB_arr[2] * (((FV_REF_SET_VAL >> FV_REF_SET_VAL_OFFSET) - 1) >> 1) },
            { 4,  25.0 , FV_REF_SET_VAL_LSB_arr[3], FV_REF_SET_VAL_LSB_arr[3] * (((FV_REF_SET_VAL >> FV_REF_SET_VAL_OFFSET) - 1) >> 1) },
            { 5,  50.0 , FV_REF_SET_VAL_LSB_arr[4], FV_REF_SET_VAL_LSB_arr[4] * (((FV_REF_SET_VAL >> FV_REF_SET_VAL_OFFSET) - 1) >> 1) },
            { 6,  100.0, FV_REF_SET_VAL_LSB_arr[5], FV_REF_SET_VAL_LSB_arr[5] * (((FV_REF_SET_VAL >> FV_REF_SET_VAL_OFFSET) - 1) >> 1) }
        };

        static struct {
            unsigned const mvRng;          // FCM_CSR:MV_RNG
            double const   vPromotedRange; // hw promoted measure voltage range
            double const   lsb;            // DIG_MV_DATA:LSB
            double const   fullScale;      // Full scale value range
        } const rangeValuesMV[] = {
            { 0,  1.25,   DIG_MV_DATA_DATA_LSB_arr[0], DIG_MV_DATA_DATA_LSB_arr[0] * (((VI_ADC_DATA_VDATA >> VI_ADC_DATA_VDATA_OFFSET) - 1) >> 1) },
            { 1,  2.5,    DIG_MV_DATA_DATA_LSB_arr[1], DIG_MV_DATA_DATA_LSB_arr[1] * (((VI_ADC_DATA_VDATA >> VI_ADC_DATA_VDATA_OFFSET) - 1) >> 1) },
            { 2,  5.0,    DIG_MV_DATA_DATA_LSB_arr[2], DIG_MV_DATA_DATA_LSB_arr[2] * (((VI_ADC_DATA_VDATA >> VI_ADC_DATA_VDATA_OFFSET) - 1) >> 1) },
            { 3,  10.0,   DIG_MV_DATA_DATA_LSB_arr[3], DIG_MV_DATA_DATA_LSB_arr[3] * (((VI_ADC_DATA_VDATA >> VI_ADC_DATA_VDATA_OFFSET) - 1) >> 1) },
            { 4,  25.0,   DIG_MV_DATA_DATA_LSB_arr[4], DIG_MV_DATA_DATA_LSB_arr[4] * (((VI_ADC_DATA_VDATA >> VI_ADC_DATA_VDATA_OFFSET) - 1) >> 1) },
            { 5,  50.0,   DIG_MV_DATA_DATA_LSB_arr[5], DIG_MV_DATA_DATA_LSB_arr[5] * (((VI_ADC_DATA_VDATA >> VI_ADC_DATA_VDATA_OFFSET) - 1) >> 1) },
            { 6,  100.0,  DIG_MV_DATA_DATA_LSB_arr[6], DIG_MV_DATA_DATA_LSB_arr[6] * (((VI_ADC_DATA_VDATA >> VI_ADC_DATA_VDATA_OFFSET) - 1) >> 1) }
        };

        static struct {
            unsigned const mvdRng;         // FCM_CSR:MVD_RNG
            unsigned const uniPolar: 1;    // unipolar range
            double const   vPromotedRange; // hw promoted measure voltage range
            double const   lsb;            // DIG_MVD_DATA:LSB
            double const   fullScale;      // Full scale value range
        } const rangeValuesMVD[] = {
            { 0, true,   3.0, DIG_MV_DATA_DATA_LSB_arr[7], DIG_MV_DATA_DATA_LSB_arr[7] * (((DBG_MVD_DATA_DATA >> DBG_MVD_DATA_DATA_OFFSET) - 1))      },
            { 1, false,  3.0, DIG_MV_DATA_DATA_LSB_arr[8], DIG_MV_DATA_DATA_LSB_arr[8] * (((DBG_MVD_DATA_DATA >> DBG_MVD_DATA_DATA_OFFSET) - 1) >> 1) },
            { 2, false,  6.0, DIG_MV_DATA_DATA_LSB_arr[9], DIG_MV_DATA_DATA_LSB_arr[9] * (((DBG_MVD_DATA_DATA >> DBG_MVD_DATA_DATA_OFFSET) - 1) >> 1) },
        };

        static struct {
            unsigned const iRng;           // FCM_CSR:IRNG
            double const   iPromotedRange; // hw promoted measure current range
            double const   lsb;            // DIG_MI_DATA:LSB
        } rangeValuesMI[] = {
            { 0,  500.0e-9,   DIG_MI_DATA_DATA_LSB_arr[0]  },
            { 1,  5.0e-6,     DIG_MI_DATA_DATA_LSB_arr[1]  },
            { 2,  50.0e-6,    DIG_MI_DATA_DATA_LSB_arr[2]  },
            { 3,  500.0e-6,   DIG_MI_DATA_DATA_LSB_arr[3]  },
            { 4,  5.0e-3,     DIG_MI_DATA_DATA_LSB_arr[4]  },
            { 5,  50.0e-3,    DIG_MI_DATA_DATA_LSB_arr[5]  },
            { 6,  500.0e-3,   DIG_MI_DATA_DATA_LSB_arr[6]  }
        };

        HwFVRangeInfo::HwFVRangeInfo(double userValue)
            : arrayIndex(Number) {
            if (userValue < 0) { userValue = -userValue; }

            for (unsigned i = 0; i < Number; ++i) {
                if (userValue <= std::nextafter(rangeValuesFV[i].vPromotedRange, DOUBLE_MAX)) {
                    arrayIndex = i;
                    return;
                }
            }
        }

        double const HwFVRangeInfo::MaxFullScaleValue = rangeValuesFV[HwFVRangeInfo::Number  -1].fullScale;

        double HwFVRangeInfo::GetLSB() const {
            return IsValid() ? rangeValuesFV[arrayIndex].lsb : 0.0;
        }

        double HwFVRangeInfo::GetRange() const {
            unsigned idx = IsValid()? arrayIndex : (Number - 1);
            return rangeValuesFV[idx].vPromotedRange;
        }

        double HwFVRangeInfo::GetFullScaleValue() const {
            unsigned idx = IsValid()? arrayIndex : (Number - 1);
            return rangeValuesFV[idx].fullScale;
        }

        HwMVRangeInfo::HwMVRangeInfo(double userValue)
            : range(Number) {
            if (userValue < 0) { userValue = -userValue; }

            for (unsigned i = 0; i < Number; ++i) {
                if (userValue <= std::nextafter(rangeValuesMV[i].vPromotedRange, DOUBLE_MAX)) {
                    range = i;
                    return;
                }
            }
        }

        double const HwMVRangeInfo::MaxFullScaleValue = rangeValuesMV[HwMVRangeInfo::Number  -1].fullScale;

        double HwMVRangeInfo::GetLSB() const {
            return IsValid() ? rangeValuesMV[range].lsb : 0.0;
        }

        double HwMVRangeInfo::GetRange() const {
            unsigned idx = IsValid() ? range : (Number - 1);
            return rangeValuesMV[idx].vPromotedRange;
        }

        double HwMVRangeInfo::GetFullScaleValue() const {
            unsigned idx = IsValid() ? range : (Number - 1);
            return rangeValuesMV[idx].fullScale;
        }

        int HwMVRangeInfo::ConvertDouble2Int(double val, unsigned mask) const {
            double encoded = IsValid() ? (val / GetLSB()) : 0.0;
            return ((int)encoded) & mask;
        }

        double HwMVRangeInfo::ConvertInt2Double(int val, unsigned mask) const {
            int32_t act = val & mask;
            if (act & 0x40000000UL) {
                act |= 0x80000000UL; // sign-extended to 32-bits value
            }
            return act * GetLSB();
        }

        HwMVDRangeInfo::HwMVDRangeInfo(double measVRng, UTL::VI_ACCURACY_MODE accuracy)
            : range(Number) {

            unsigned beginIdx = ((accuracy == UTL::VI_ACCURACY_HIGH) && (measVRng >= 0)) ? 0 : 1;
            if (measVRng < 0) { measVRng = -measVRng; }

            for (unsigned i = beginIdx; i < Number; ++i) {
                if (measVRng <= std::nextafter(rangeValuesMVD[i].vPromotedRange, DOUBLE_MAX)) {
                    range = i;
                    return;
                }
            }
        }

        double const HwMVDRangeInfo::MaxFullScaleValue = rangeValuesMVD[HwMVDRangeInfo::Number  -1].fullScale;

        double HwMVDRangeInfo::GetLSB() const {
            return IsValid() ? rangeValuesMVD[range].lsb : 0.0;
        }

        double HwMVDRangeInfo::GetRange() const {
            unsigned idx = IsValid() ? range : (Number - 1);
            return rangeValuesMVD[idx].vPromotedRange;
        }

        double HwMVDRangeInfo::GetFullScaleValue() const {
            unsigned idx = IsValid() ? range : (Number - 1);
            return rangeValuesMVD[idx].fullScale;
        }

        int HwMVDRangeInfo::ConvertDouble2Int(double val, unsigned mask) const {
            double encoded = IsValid() ? (val / GetLSB()) : 0.0;
            return ((int)encoded) & mask;
        }

        double HwMVDRangeInfo::ConvertInt2Double(int val, unsigned mask) const {
            int32_t act = val & mask;
            if (act & 0x40000000UL) {
                act |= 0x80000000UL; // sign-extended to 32-bits value
            }
            return act * GetLSB();
        }

        HwIRangeInfo::HwIRangeInfo(double userValue, unsigned gangFactor, bool isFIrng)
            : range(Number), factor(gangFactor), isFIrng(isFIrng) {
            if (factor >= 4) { factor = 4; }
            if (userValue < 0) { userValue = -userValue; }

            for (unsigned i = 0; i < Number; ++i) {
                double coefficient = !isFIrng && i == Expanded_10_percent_irngIdx ? 1.1 : 1.0; // for spr 192277
                if (userValue <= std::nextafter(rangeValuesMI[i].iPromotedRange * factor * coefficient, DOUBLE_MAX)) {
                    range = i;
                    return;
                }
            }
        }

        double HwIRangeInfo::GetRange() const {
            unsigned idx = IsValid() ? range : (Number - 1);
            return rangeValuesMI[idx].iPromotedRange;
        }

        double HwMIRangeInfo::GetLSB() const {
            unsigned idx = IsValid() ? range : (Number - 1);
            return rangeValuesMI[idx].lsb;
        }

        int HwMIRangeInfo::ConvertDouble2Int(double val, unsigned mask) const {
            double encoded = IsValid() ? (val / GetLSB()) : 0.0;
            return ((int)encoded) & mask;
        }

        double HwMIRangeInfo::ConvertInt2Double(int val, unsigned mask) const {
            int32_t act  = val & mask;
            if (act & (0x40000000UL)) {
                act |= 0x80000000UL;
            }
            return act * GetLSB();
        }

        uint32_t GetIrngIndex(const double userRange, const double gangFactor, bool isFIrng)
        {
            double const val = fabs(userRange / gangFactor);
            for (size_t i = 0; i < HW_IRANGE_ARRAY_SIZE; ++i) {
                double coefficient = !isFIrng && i == Expanded_10_percent_irngIdx ? 1.1 : 1.0; // for spr 192277
                if (val <= std::nextafter(HW_IRANGE[i] * coefficient, DOUBLE_MAX)) {
                    return (uint32_t)i;
                }
            }
            return HW_IRANGE_ARRAY_SIZE - 1;
        }

        //----------------------------------------------------------------------------
        // Calculate the time to wait for a measurement (capture acquisition) to complete.
        // shouldConsiderOptimization: If true, it will use WillMeasureAcquisitionBeOptimized() function to check if sampleCount and avgCount need to be optimized or not.
        //----------------------------------------------------------------------------
        double GetAcqTime(const double sampleCount, const double avgCount, const double delay, const bool shouldConsiderOptimization, bool printMsg)
        {
            double sampleCount_act = sampleCount;
            double avgCount_act    = avgCount;

            if (shouldConsiderOptimization && WillMeasureAcquisitionBeOptimized(sampleCount, avgCount, delay)) {
                sampleCount_act = 1;
                avgCount_act    = sampleCount * avgCount;
            }

            const double T_additional = 50e-6; // FW take up to an additional 50uS from the time of the last sample
            const double T_acq_ss = avgCount_act * 500e-9; // acquisition time for single samples
            const double T_s_period = std::max(T_acq_ss, delay); // delay between the start of samples
            double       calculated_time = 0.0;

            if (sampleCount_act == 1) {
                calculated_time = T_acq_ss + T_additional;
            } else {
                calculated_time = ((sampleCount_act - 1) * T_s_period + T_acq_ss) + T_additional;
            }

            if (printMsg && calculated_time > 3.0) {
                std::cout << "The capture is expected to take " << calculated_time << " seconds" << std::endl;
            }

            return calculated_time;
        }

        //----------------------------------------------------------------------------
        // Calculate the time to wait for a measurement (capture acquisition) to complete.
        // shouldConsiderOptimization: If true, it will use WillMeasureAcquisitionBeOptimized() function to check if sampleCount and avgCount need to be optimized or not.
        //----------------------------------------------------------------------------
        double GetAcqTime(const double sampleCount, const double avgCount, const double delay, const int mvdSampleInt, const bool shouldConsiderOptimization, bool printMsg)
        {
            double sampleCount_act = sampleCount;
            double avgCount_act    = avgCount;

            if (shouldConsiderOptimization && WillMeasureAcquisitionBeOptimized(sampleCount, avgCount, delay)) {
                sampleCount_act = 1;
                avgCount_act    = sampleCount * avgCount;
            }

            const double T_additional = 50e-6; // FW take up to an additional 50uS from the time of the last sample
            const double T_acq_ss = avgCount_act * mvdSampleInt * 1e-8; // acquisition time for single samples
            const double T_s_period = std::max(T_acq_ss, delay); // delay between the start of samples
            double       calculated_time = 0.0;

            if (sampleCount_act == 1) {
                calculated_time = T_acq_ss + T_additional;
            } else {
                calculated_time = ((sampleCount_act - 1) * T_s_period + T_acq_ss) + T_additional;
            }

            if (printMsg && calculated_time > 3.0) {
                std::cout << "The capture is expected to take " << calculated_time << " seconds" << std::endl;
            }

            return calculated_time;
        }

        //----------------------------------------------------------------------------
        // Check if measure need to be optimized.
        // Will return true if (SamplesAvgCount * 500ns) <= MeasureDelay <= ((SamplesAvgCount+1) * 500ns) and (SamplesCount * SamplesAverageCount) <= 4096
        //----------------------------------------------------------------------------
        bool WillMeasureAcquisitionBeOptimized(const double sampleCount, const double avgCount, const double delay)
        {
            if (avgCount * sampleCount <= 2048 && (delay - (avgCount + 1) * 500e-9) <= EPSILON && (delay - avgCount * 500e-9) >= 0) {
                return true;
            }
            return false;
        }

        //----------------------------------------------------------------------------
        // Check if measure need to be optimized.
        // Will return true if (SamplesAvgCount * MVD_SAMPLE_INT rate) <= MeasureDelay <= ((SamplesAvgCount+1) * MVD_SAMPLE_INT rate) and (SamplesCount * SamplesAverageCount) <= 2048
        //----------------------------------------------------------------------------
        bool WillMeasureAcquisitionBeOptimized(const double sampleCount, const double avgCount, const double delay, const int mvdSampleInt)
        {
            if (avgCount * sampleCount <= 2048 && (delay - (avgCount + 1) * mvdSampleInt * 1e-8) <= EPSILON && (delay - avgCount * mvdSampleInt * 1e-8) >= 0) {
                return true;
            }
            return false;
        }

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
        //----------------------------------------------------------------------------
        // ActiveSettleControl class
        //----------------------------------------------------------------------------

        ActiveSettleControl::ActiveSettleControl() : settleEnabled(true), utInControl(false), isDcv(false), isUnitTestProgram(false), isTestKelvinProgram(false)
        {

        }

        ActiveSettleControl& ActiveSettleControl::_GetInstance()
        {
            static ActiveSettleControl instance;
            return instance;
        }

        ActiveSettleControl& ActiveSettleControl::GetInstance()
        {
                return _GetInstance();
        }

        void ActiveSettleControl::SetActiveSettle()
        {
            // MPS Apps work-around to enable/disable Active Settling
            // A global switch that applies to each VI100 used by the device test program.
            // By default, DCV as determined by UTL_DRIVER_MANAGER::IsUDSProgram() and Unit Test programs as determined by isUnitTestProgram, will run with active settling enabled and will not be affected by the MPS Apps work-around.
            // Existance of flag file, /tmp/vi100_tp_enable_active_settle, will determine that active settle should be enabled; Absence of that file will determine that active settle should be disabled.
            // Driver will have a anonymous bool tracking that last active settle mode is enabled vs disabled. Default value is enabled.
            // In ProcessEvent() for UTL_DRIVER_EVENT_PROGRAM_START, enable/disable the active settle mode based on last state and presence/absence of the flag file.
            // At the top of the properties Write() methods that write to DUT_CONNECT, FCM_CSR, FI_REF, FV_REF, ICL_REF, VCL_REF => check program type, flag file and last state to manipulate active settling as needed.
            // If active settling is disabled, then in the various Validate's that check settling and VI100_PR_WAIT::Read(), the check for being settled can be avoided.

            if (utInControl && !isTestKelvinProgram) {
#ifdef ENABLE_ACTIVE_SETTLE_CONTROL_STATE_REPORTING
                std::string enableStr("DISABLED");
                if (settleEnabled) enableStr.assign("ENABLED");
                std::cout << "ActiveSettleControl ACTIVE_SETTLE is not being changed " << enableStr << std::endl;
#endif
                return;
            }

            bool forceSettleEnabled(false);
            if (isDcv || isUnitTestProgram || isTestKelvinProgram) {
                forceSettleEnabled = true;
            }

            using namespace LTXC::PHX_VI100::SEG1::VIC;
            struct stat buffer;
            if ((true == settleEnabled) && (false == forceSettleEnabled) && (stat ("/tmp/vi100_tp_enable_active_settle", &buffer) != 0)) {
                // need to disable ACT_SETTLE
                Core::Register& reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
                const Core::Resource& vi100Rsrc(GetAllVi100Rsrc());
                for (Core::SegmentRsrcIter segIter(vi100Rsrc); !segIter.atEnd(); ++segIter) {
                    reg.setResource(*segIter);
                    reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE);
                }
#ifdef ENABLE_ACTIVE_SETTLE_CONTROL_STATE_REPORTING
                std::cout << "ActiveSettleControl ACTIVE_SETTLE is DISABLED"  << std::endl;
#endif
                settleEnabled = false;
            }
            else if ((false == settleEnabled) && ((true == forceSettleEnabled) || (stat ("/tmp/vi100_tp_enable_active_settle", &buffer) == 0))) {
                // need to enable ACT_SETTLE
                Core::Register& reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
                const Core::Resource& vi100Rsrc(GetAllVi100Rsrc());
                for (Core::SegmentRsrcIter segIter(vi100Rsrc); !segIter.atEnd(); ++segIter) {
                    reg.setResource(*segIter);
                    reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE | ACT_SETTLE_VAL_RESET);
                }
#ifdef ENABLE_ACTIVE_SETTLE_CONTROL_STATE_REPORTING
                std::cout << "ActiveSettleControl ACTIVE_SETTLE is ENABLED"  << std::endl;
#endif
                settleEnabled = true;
            }
        }

        bool ActiveSettleControl::SetActiveSettle(const unsigned& actSettleTime_us)
        {
            bool result(false);
            using namespace LTXC::PHX_VI100::SEG1::VIC;
            constexpr uint32_t actSettleTimeLsb(4);
            uint32_t actSettleTimeVal = static_cast<uint32_t>((actSettleTime_us + (actSettleTimeLsb - 1))/actSettleTimeLsb);
#ifdef ENABLE_ACTIVE_SETTLE_CONTROL_STATE_REPORTING
            std::cout << "ActiveSettleControl actSettleTime_us: " << actSettleTime_us << "(0x" << std::hex << actSettleTime_us << ") actSettleTimeVal: 0x"  << actSettleTimeVal << std::dec << std::endl;
#endif
            if (actSettleTimeVal < ACT_SETTLE_VAL_WE) {
                result = true;
                Core::Register& reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
                const Core::Resource& vi100Rsrc(GetAllVi100Rsrc());
                for (Core::SegmentRsrcIter segIter(vi100Rsrc); !segIter.atEnd(); ++segIter) {
                    reg.setResource(*segIter);
                    reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE | actSettleTimeVal);
                }
            }
#if 0
            else {
                std::ostringstream stm;
                stm << "ActiveSettleControl::SetActiveSettle: The value of actSettleTime_us results in an invalid ACT_SETTLE.VAL=0x"
                    << std::setw(8) << std::setfill('0') << std::hex << actSettleTimeVal << std::dec << ".\nSkipping modification of ACT_SETTLE!";
                std::cout << stm.str().c_str() << std::endl;

            }
#endif

            utInControl = true;
            if (result) {
                if (actSettleTimeVal) {
#ifdef ENABLE_ACTIVE_SETTLE_CONTROL_STATE_REPORTING
                    std::cout << "ActiveSettleControl ACTIVE_SETTLE from UT is ENABLED"  << std::endl;
#endif
                    settleEnabled = true;
                }
                else {
#ifdef ENABLE_ACTIVE_SETTLE_CONTROL_STATE_REPORTING
                    std::cout << "ActiveSettleControl ACTIVE_SETTLE from UT is DISABLED"  << std::endl;
#endif
                    settleEnabled = false;
                }
            }
            return result;
        }

        bool ActiveSettleControl::IsActiveSettleEnabled() const
        {
            // std::cout << " IsActiveSettleEnabled: " << settleEnabled << std::endl;
            return settleEnabled;
        }

        void ActiveSettleControl::SetIsDcv(bool isUDSProgram)
        {
            isDcv = isUDSProgram;
        }

        void ActiveSettleControl::SetIsUnitTestProgram(bool isUnitTestProg)
        {
            isUnitTestProgram = isUnitTestProg;
        }

        void ActiveSettleControl::SetIsTestKelvinTestProgram(bool isUnitTestProg)
        {
            isTestKelvinProgram = isUnitTestProg;
        }

        //----------------------------------------------------------------------------
        // End ActiveSettleControl class
        //----------------------------------------------------------------------------
#endif
        namespace N_AlarmInfo {
            //odr-use. If a constexpr static data member (C++11 - C++17) is ordr-used, a definition is still required, but it cannot have an initializer.
            constexpr CondInfo AlarmConditionInfo<VI_ALARM_CLAMP_MAX         >::table[];
            constexpr CondInfo AlarmConditionInfo<VI_ALARM_CLAMP_MIN         >::table[];
            constexpr CondInfo AlarmConditionInfo<VI_ALARM_GATE              >::table[];
            constexpr CondInfo AlarmConditionInfo<VI_ALARM_TEMP              >::table[];
            constexpr CondInfo AlarmConditionInfo<VI_ALARM_MEASURE_OVERFLOW  >::table[];
            constexpr CondInfo AlarmConditionInfo<VI_ALARM_MEASURE_UNDERFLOW >::table[];
            constexpr CondInfo AlarmConditionInfo<VI_ALARM_KELVIN_LOW        >::table[];
            constexpr CondInfo AlarmConditionInfo<VI_ALARM_KELVIN_HIGH       >::table[];
            constexpr CondInfo AlarmConditionInfo<VI_ALARM_MEASURE_TRIGGER   >::table[];
            constexpr CondInfo AlarmConditionInfo<VI_ALARM_SOURCE_TRIGGER    >::table[];
            constexpr CondInfo AlarmConditionInfo<VI_ALARM_OVERCURRENT       >::table[];
            N_BasicTableDerivative::AbsChnIdTable<unsigned> AlarmConditionInfo<VI_ALARM_CLAMP_MAX        >::fakeAlarmTable(DEF_ALARM_CONDITION);
            N_BasicTableDerivative::AbsChnIdTable<unsigned> AlarmConditionInfo<VI_ALARM_CLAMP_MIN        >::fakeAlarmTable(DEF_ALARM_CONDITION);
            N_BasicTableDerivative::AbsChnIdTable<unsigned> AlarmConditionInfo<VI_ALARM_GATE             >::fakeAlarmTable(DEF_ALARM_CONDITION);
            N_BasicTableDerivative::AbsChnIdTable<unsigned> AlarmConditionInfo<VI_ALARM_TEMP             >::fakeAlarmTable(DEF_ALARM_CONDITION);
            N_BasicTableDerivative::AbsChnIdTable<unsigned> AlarmConditionInfo<VI_ALARM_MEASURE_OVERFLOW >::fakeAlarmTable(DEF_ALARM_CONDITION);
            N_BasicTableDerivative::AbsChnIdTable<unsigned> AlarmConditionInfo<VI_ALARM_MEASURE_UNDERFLOW>::fakeAlarmTable(DEF_ALARM_CONDITION);
            N_BasicTableDerivative::RsrcNumTable <unsigned> AlarmConditionInfo<VI_ALARM_KELVIN_LOW       >::fakeAlarmTable(DEF_ALARM_CONDITION);
            N_BasicTableDerivative::RsrcNumTable <unsigned> AlarmConditionInfo<VI_ALARM_KELVIN_HIGH      >::fakeAlarmTable(DEF_ALARM_CONDITION);
            N_BasicTableDerivative::AbsChnIdTable<unsigned> AlarmConditionInfo<VI_ALARM_MEASURE_TRIGGER  >::fakeAlarmTable(DEF_ALARM_CONDITION);
            N_BasicTableDerivative::AbsChnIdTable<unsigned> AlarmConditionInfo<VI_ALARM_SOURCE_TRIGGER   >::fakeAlarmTable(DEF_ALARM_CONDITION);
            N_BasicTableDerivative::AbsChnIdTable<unsigned> AlarmConditionInfo<VI_ALARM_OVERCURRENT      >::fakeAlarmTable(DEF_ALARM_CONDITION);

            constexpr CondInfo AlarmTypesInfo::table[];


            //raise the conditions. The set bits in alarmConditons will raise.
            void RaiseFakeAlarm(const Core::ResourceItem& rsrcItem, int alarmType, unsigned alarmConditions) {
                if (!IsSingleSetBit(alarmType) || !(AlarmTypesInfo::mask & alarmType)) {
#ifdef SELF_TESTING
                    UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                                    "FakeAlarm error #1, notify driver developer. Either alarmtype is not supported or it is not single-bit value",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
#endif
                    return ;
                }

                switch(alarmType) {
                case VI_ALARM_CLAMP_MAX        :{ using T = AlarmConditionInfo<VI_ALARM_CLAMP_MAX        >; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); break; }
                case VI_ALARM_CLAMP_MIN        :{ using T = AlarmConditionInfo<VI_ALARM_CLAMP_MIN        >; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); break; }
                case VI_ALARM_GATE             :{ using T = AlarmConditionInfo<VI_ALARM_GATE             >; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); break; }
                case VI_ALARM_TEMP             :{ using T = AlarmConditionInfo<VI_ALARM_TEMP             >; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); break; }
                case VI_ALARM_MEASURE_OVERFLOW :{ using T = AlarmConditionInfo<VI_ALARM_MEASURE_OVERFLOW >; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); break; }
                case VI_ALARM_MEASURE_UNDERFLOW:{ using T = AlarmConditionInfo<VI_ALARM_MEASURE_UNDERFLOW>; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); break; }
                case VI_ALARM_KELVIN_LOW       :{ using T = AlarmConditionInfo<VI_ALARM_KELVIN_LOW       >; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); break; }
                case VI_ALARM_KELVIN_HIGH      :{ using T = AlarmConditionInfo<VI_ALARM_KELVIN_HIGH      >; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); break; }
                case VI_ALARM_MEASURE_TRIGGER  :{ using T = AlarmConditionInfo<VI_ALARM_MEASURE_TRIGGER  >; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); break; }
                case VI_ALARM_SOURCE_TRIGGER   :{ using T = AlarmConditionInfo<VI_ALARM_SOURCE_TRIGGER   >; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); break; }
                case VI_ALARM_OVERCURRENT      :{ using T = AlarmConditionInfo<VI_ALARM_OVERCURRENT      >; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); break; }

                    //special union measure types
                case VI_ALARM_CLAMP            :
                    { using T = AlarmConditionInfo<VI_ALARM_CLAMP_MAX        >; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); }
                    { using T = AlarmConditionInfo<VI_ALARM_CLAMP_MIN        >; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); }
                    break;
                case VI_ALARM_TRIGGER          :
                    { using T = AlarmConditionInfo<VI_ALARM_MEASURE_TRIGGER  >; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); }
                    { using T = AlarmConditionInfo<VI_ALARM_SOURCE_TRIGGER   >; (T::fakeAlarmTable[rsrcItem] |= T::mask & alarmConditions); }
                    break;
                }
                return;
            }

            //clear the conditions. The set bits in alarmCondtitions will cause clearing.
            void ClearFakeAlarm(const Core::ResourceItem& rsrcItem, int alarmType, unsigned alarmConditions) {
                if (!IsSingleSetBit(alarmType) || !(AlarmTypesInfo::mask & alarmType)) {
#ifdef SELF_TESTING
                    UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                                    "FakeAlarm error #2, notify driver developer. Either alarmtype is not supported or it is not single-bit value",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
#endif
                    return ;
                }

                switch(alarmType) {
                case VI_ALARM_CLAMP_MAX        :{ using T = AlarmConditionInfo<VI_ALARM_CLAMP_MAX        >; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); break; }
                case VI_ALARM_CLAMP_MIN        :{ using T = AlarmConditionInfo<VI_ALARM_CLAMP_MIN        >; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); break; }
                case VI_ALARM_GATE             :{ using T = AlarmConditionInfo<VI_ALARM_GATE             >; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); break; }
                case VI_ALARM_TEMP             :{ using T = AlarmConditionInfo<VI_ALARM_TEMP             >; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); break; }
                case VI_ALARM_MEASURE_OVERFLOW :{ using T = AlarmConditionInfo<VI_ALARM_MEASURE_OVERFLOW >; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); break; }
                case VI_ALARM_MEASURE_UNDERFLOW:{ using T = AlarmConditionInfo<VI_ALARM_MEASURE_UNDERFLOW>; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); break; }
                case VI_ALARM_KELVIN_LOW       :{ using T = AlarmConditionInfo<VI_ALARM_KELVIN_LOW       >; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); break; }
                case VI_ALARM_KELVIN_HIGH      :{ using T = AlarmConditionInfo<VI_ALARM_KELVIN_HIGH      >; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); break; }
                case VI_ALARM_MEASURE_TRIGGER  :{ using T = AlarmConditionInfo<VI_ALARM_MEASURE_TRIGGER  >; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); break; }
                case VI_ALARM_SOURCE_TRIGGER   :{ using T = AlarmConditionInfo<VI_ALARM_SOURCE_TRIGGER   >; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); break; }
                case VI_ALARM_OVERCURRENT      :{ using T = AlarmConditionInfo<VI_ALARM_OVERCURRENT      >; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); break; }

                    //special union measure types
                case VI_ALARM_CLAMP            :
                    { using T = AlarmConditionInfo<VI_ALARM_CLAMP_MAX        >; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); }
                    { using T = AlarmConditionInfo<VI_ALARM_CLAMP_MIN        >; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); }
                    break;
                case VI_ALARM_TRIGGER          :
                    { using T = AlarmConditionInfo<VI_ALARM_MEASURE_TRIGGER  >; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); }
                    { using T = AlarmConditionInfo<VI_ALARM_SOURCE_TRIGGER   >; (T::fakeAlarmTable[rsrcItem] &= T::mask & ~alarmConditions); }
                    break;
                }
                return;
            }

            unsigned GetFakeAlarm(const Core::ResourceItem& rsrcItem, int alarmType) {
                if (!IsSingleSetBit(alarmType) || !(AlarmTypesInfo::mask & alarmType)) {
#ifdef SELF_TESTING
                    UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                                    "FakeAlarm error #2, notify driver developer. Either alarmtype is not supported or it is not single-bit value",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
#endif
                    return UNKNOWN_ALARM;
                }

                unsigned alarmConditions = 0;

                switch(alarmType) {
                case VI_ALARM_CLAMP_MAX        :{ using T = AlarmConditionInfo<VI_ALARM_CLAMP_MAX        >; alarmConditions = T::fakeAlarmTable[rsrcItem]; break; }
                case VI_ALARM_CLAMP_MIN        :{ using T = AlarmConditionInfo<VI_ALARM_CLAMP_MIN        >; alarmConditions = T::fakeAlarmTable[rsrcItem]; break; }
                case VI_ALARM_GATE             :{ using T = AlarmConditionInfo<VI_ALARM_GATE             >; alarmConditions = T::fakeAlarmTable[rsrcItem]; break; }
                case VI_ALARM_TEMP             :{ using T = AlarmConditionInfo<VI_ALARM_TEMP             >; alarmConditions = T::fakeAlarmTable[rsrcItem]; break; }
                case VI_ALARM_MEASURE_OVERFLOW :{ using T = AlarmConditionInfo<VI_ALARM_MEASURE_OVERFLOW >; alarmConditions = T::fakeAlarmTable[rsrcItem]; break; }
                case VI_ALARM_MEASURE_UNDERFLOW:{ using T = AlarmConditionInfo<VI_ALARM_MEASURE_UNDERFLOW>; alarmConditions = T::fakeAlarmTable[rsrcItem]; break; }
                case VI_ALARM_KELVIN_LOW       :{ using T = AlarmConditionInfo<VI_ALARM_KELVIN_LOW       >; alarmConditions = T::fakeAlarmTable[rsrcItem]; break; }
                case VI_ALARM_KELVIN_HIGH      :{ using T = AlarmConditionInfo<VI_ALARM_KELVIN_HIGH      >; alarmConditions = T::fakeAlarmTable[rsrcItem]; break; }
                case VI_ALARM_MEASURE_TRIGGER  :{ using T = AlarmConditionInfo<VI_ALARM_MEASURE_TRIGGER  >; alarmConditions = T::fakeAlarmTable[rsrcItem]; break; }
                case VI_ALARM_SOURCE_TRIGGER   :{ using T = AlarmConditionInfo<VI_ALARM_SOURCE_TRIGGER   >; alarmConditions = T::fakeAlarmTable[rsrcItem]; break; }
                case VI_ALARM_OVERCURRENT      :{ using T = AlarmConditionInfo<VI_ALARM_OVERCURRENT      >; alarmConditions = T::fakeAlarmTable[rsrcItem]; break; }

                    //special union measure types
                case VI_ALARM_CLAMP            :
                    { using T = AlarmConditionInfo<VI_ALARM_CLAMP_MAX        >; alarmConditions |= T::fakeAlarmTable[rsrcItem]; break; }
                    { using T = AlarmConditionInfo<VI_ALARM_CLAMP_MIN        >; alarmConditions |= T::fakeAlarmTable[rsrcItem]; break; }
                    break;
                case VI_ALARM_TRIGGER          :
                    { using T = AlarmConditionInfo<VI_ALARM_MEASURE_TRIGGER  >; alarmConditions |= T::fakeAlarmTable[rsrcItem]; break; }
                    { using T = AlarmConditionInfo<VI_ALARM_SOURCE_TRIGGER   >; alarmConditions |= T::fakeAlarmTable[rsrcItem]; break; }
                    break;
                }
                return alarmConditions;
            }

        }
    }
}
