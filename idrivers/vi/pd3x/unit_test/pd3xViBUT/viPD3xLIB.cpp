/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
// This unit tests the connect state of the pd3x software, firmware, and hardware.
// BUT requires a tester with at least 1 PD3x board.

#include <iostream>
#include <set>
#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include "vi/pd3x/pd3xDriver.h"
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource::Instrument

#define ENABLE_SequentialStatesCpm12p5V     1
#define ENABLE_SequentialStatesCpm25V       1
#define ENABLE_RandomStatesCpm12p5V         1
#define ENABLE_RandomStatesCpm25V           1
#define ENABLE_RandomStatesBothCpms         1

using namespace LTXC;
using namespace LTXC::PD3x;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
using namespace UTL;

namespace {
    using namespace LTXC::PD3x;

    UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());

    //--------------------------------------------------------------------------------
    // This section has the utility functions for the test tracing
    //--------------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    std::string TestName(const std::string& prettyFunction)
    {
        size_t colons = prettyFunction.find("::");
        if (colons == std::string::npos)
            return "::";
        size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
        size_t end = colons - begin;
        return prettyFunction.substr(begin, end);
    }

    //--------------------------------------------------------------------------
    class TestMsg 
    {
    private:
        const std::string _test;
        const LTXC::Cosmos::CpuTickTime startTime;

    public:
        TestMsg(const std::string &prettyFunction) : _test(TestName(prettyFunction)) {
            std::cout << "-----------------------------" << std::endl;
            std::cout << "Entering TEST(" << _test << ")" << std::endl;
        }

        ~TestMsg() {
            std::cout << "Exiting  TEST(" << _test << ")" << std::endl;
            std::cout << "Elapsed time = " << LTXC::Cosmos::CpuTickTime().time(startTime) << std::endl;
            std::cout << "-----------------------------" << std::endl;
        }
    };

    //--------------------------------------------------------------------------------
    // This section has the utility functions to get environment variables and breakpoint
    //--------------------------------------------------------------------------------

    // setenv PD3x_BUT_TRACE 1
    int isButTrace() {
        static int butTrace = !!::getenv("PD3x_BUT_TRACE");
        return butTrace;
    }

    // setenv PD3x_RANDOM_12p5V "1 10 4 5 9 1 12"
    // Note: cannot use the MV LP states (3,7,8,15,19,20,23,24,26,27,31,32) for the 12p5V compliance mode
    std::string getRandomStatesCpm12p5V() {
        static char * randomStatesStr(::getenv("PD3x_RANDOM_12p5V"));
        static std::string randomStates(randomStatesStr != NULL ? randomStatesStr :
            "1 9 4 11 4 12 1 13 5 13 6 21 9 22 10 4 11 25 13 22 17 28 4 29 18 30 16 33 6 34 9 16 25 18");
        return randomStates;
    }

    // setenv PD3x_RANDOM_25V "1 3 4 5 9 1 7"
    std::string getRandomStatesCpm25V() {
        static char * randomStatesStr(::getenv("PD3x_RANDOM_25V"));
        static std::string randomStates(randomStatesStr != NULL ? randomStatesStr :
            "1 9 4 11 4 12 3 1 13 8 7 5 13 6 15 21 9 20 22 10 23 19 24 11 25 27 13 26 31 17 28 4 29 18 30 16 33 6 32 34 9 1 29 22 13 30 8 33 4 20");
        return randomStates;
    }

    // setenv PD3x_RANDOM_BOTH "1 3.1 4 5.1 9 1.1"
    std::string getRandomStatesBothCpms() {
        static char * randomStatesStr(::getenv("PD3x_RANDOM_BOTH"));
        static std::string randomStates(randomStatesStr != NULL ? randomStatesStr :
            "1 9 1 34.1 9 29.1 18.1 24.1 33 6 23.1 13.1 4 16.1 5 21 3.1 22.1 13 6.1 4 25.1 30.1 17.1 5.1 15.1 18 4.1 28 8.1 10 7.1 12 10.1 34 11 9.1 17 16 15.1 14.1 6 12.1 19.1 13 33.1 26.1 9 11.1 32.1 20.1 23.1 22 27.1 25 31.1 9.1 29 21.1 26.1 30 28.1 34");
        return randomStates;
    }

    void Breakpoint(char const *BPName) {
        if (RunTime.BreakpointActive(BPName)) {
            StringS UserStr = "At Breakpoint: ";
            UserStr += BPName;
            RunTime.Breakpoint(BPName, UserStr);
        }
    }

    //--------------------------------------------------------------------------------
    // This section has the utility functions to connect CalBus and force voltage
    //--------------------------------------------------------------------------------

    enum PD3xPmuCmdOptions {

        PMU_WRITE                 = 0x1,
        PMU_READ                  = 0x0,
        PMU_PARALLEL              = 0x1,
        PMU_SEQUENTIAL            = 0x0,
        PMU_REGISTER              = 0x1,
        PMU_RAM                   = 0x0,
        PMU_CENTRAL               = 0x1,
        PMU_PERPIN                = 0x0,
    };

    enum PD3xPmuCmdRsrcAddr {

        PMU_MON_SCALE_SHIFT_RA    = 0x3, //Reg = 1, Cent = 0,
        PMU_MON_SRC_SEL_RA        = 0x4, //Reg = 1, Cent = 0,
        PMU_EXT_FORCE_SENSE_RA    = 0x5, //Reg = 1, Cent = 0,  
    };

    enum PD3xPmuCmdDataBitFields {

        PMU_MON_OE_WE             = 1 << 10,
        PMU_MON_OE_OFFSET         = 9,
        PMU_MON_SHIFT_WE          = 1 << 8,
        PMU_MON_SHIFT_OFFSET      = 4,
        PMU_MON_SCALE_WE          = 1 << 3,
        PMU_MON_SCALE_OFFSET      = 0,

        PMU_SEL_DIAG_WE           = 1 << 11,
        PMU_SEL_DIAG_OFFSET       = 9,
        PMU_SEL_VPOS_WE           = 1 << 8,
        PMU_SEL_VPOS_OFFSET       = 4,
        PMU_SEL_VNEG_WE           = 1 << 3,
        PMU_SEL_VNEG_OFFSET       = 0,

        PMU_CON_EF_ES_WE          = 1 << 2,
        PMU_CON_EF                = 0x2,
        PMU_CON_ES                = 0x1,
        PMU_CON_EF_ES_OFFSET      = 0,
    };

    bool waitForBusyStatus(
        Core::Register &reg,
        const std::string &statItem,
        Core::HwStatus::Condition status,
        int timeout,
        int delay = 0) // additional delay if needed, default to 0us
    {
        Core::HwStatus::ItemPtr reset(reg.getStatusItem(statItem).get());
        Core::HwStatus::TagPtr resetTag(reg.getTag(delay));
        if (!Core::TesterBusIf().isSimMode())
            resetTag->append(Core::HwStatus::Event(reset, status), timeout);
        reg.waitForTag(resetTag);
        return reset->isClear();
    }

    void appendBusyStatus(
        Core::Register &reg,
        const std::string &statItem,
        Core::HwStatus::Condition status,
        int timeout,
        int delay = 0) // additional delay if needed, default to 0us
    {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::HwStatus::TagPtr settlingTag(reg.getTag(delay));
        if (!Core::TesterBusIf().isSimMode())
            settlingTag->append(Core::HwStatus::Event(reg.getStatusItem(statItem), status), timeout);
        hwc.usDelay() |= settlingTag.get(); // add the PE_BUSY bit to the HwContext::usDelay but don't wait here
    }

    void waitForSettling(const PinML& pins, const std::string &statItem)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        bool status(true);
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);
            status &= waitForBusyStatus(reg, statItem, Core::HwStatus::IsClear, 10000);
        }
        if (!status)
            std::cout << "Timeout wait for settling";
    }

    // bool checkBusyStatus(utl_IPinML const & iPins, unsigned int statusFlag, int totalTimeout, int stepTimeOut, std::string dbgMsg) {

    //     using namespace LTXC::PHX_PD3x::SEG1::PD3;

    //     Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    //     Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

    //     const Core::Resource groupRsrc(hwc.getResource());
    //     Core::Register &reg(hwc.getRegister());

    //     //pol CPSW BUSY bits
    //     const unsigned seg1(1);
    //     std::map<int,int>slotBusy;
    //     bool busy(true);
    //     int timeOutMax = totalTimeout/stepTimeOut; // loops * 500us each = 5ms
    //     for (int tryIdx = 0; busy; ++tryIdx)
    //     {
    //         busy = false;
    //         for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    //             // Push resource into the hardware context for access.
    //             Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
    //             Core::Register &reg(hwc.getRegister());
    //             reg.setResource(hwc.getResource());

    //             int slot = (*sItr).getSlotId();
    //             Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    //             if (!instr) {
    //                 std::stringstream detail;
    //                 detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
    //                 COSMOS_THROW(Cosmos::RuntimeError,
    //                     "Core::Instrument object not found", detail.str());
    //             }  // if instr

    //             Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
    //             reg.setRegisterBus(regBus);

    //             unsigned int switchesBusy = reg.read(STATUS);

    //             if (switchesBusy & statusFlag) {
    //                 busy = true;
    //                 slotBusy[slot]= true;
    //             }
    //         }
    //         if (tryIdx >= timeOutMax) {
    //             // indicate which slot and bit timeout
    //             for(std::map <int, int>::iterator it = slotBusy.begin(); it!=slotBusy.end() ; ++it){
    //                 int slot = it->first;
    //                 bool statusSw = it->second;

    //                 if(statusSw)
    //                     std::cout << "Slot: " << slot << " " << dbgMsg << " timed out. " << std::endl;
    //             }
    //             return true;//exit tryIdx loop
    //         }
    //         if (busy)
    //             hwc.usDelay().wait(reg.getTag(stepTimeOut).get()); // Delay in uS
    //     }

    //     return false;
    // }

    int buildPmuCmd(int rw, int parallel, int regBit, int centBit, int dacFunc, int rsrcAddr)
    {
        using namespace LTXC::PHX_PD3x::SEG1::PD3;

        int pmuSPICmd =
            (PE_SPI_CMD_RW_WE   | (rw       << PE_SPI_CMD_RW_OFFSET))     |
            (PE_SPI_CMD_PL_WE   | (parallel << PE_SPI_CMD_PL_OFFSET))     |
            (PE_SPI_CMD_REG_WE  | (regBit   << PE_SPI_CMD_REG_OFFSET))    |
            (PE_SPI_CMD_CENT_WE | (centBit  << PE_SPI_CMD_CENT_OFFSET))   |
            (PE_SPI_CMD_ADDR_WE | (0        << PE_SPI_CMD_ADDR_OFFSET))   |
            (PE_SPI_CMD_DAC_WE  | (dacFunc  << PE_SPI_CMD_DAC_OFFSET))    |
            (PE_SPI_CMD_RA_WE   | (rsrcAddr << PE_SPI_CMD_RA_OFFSET))     ;

        return pmuSPICmd;
    }

    int readPmu(Core::Register &reg, int chanPmu, int regBit, int dacFunc, int rsrcAddr, int rBitShift, int mask)
    {
        using namespace LTXC::PHX_PD3x::SEG1::PD3;

        waitForBusyStatus(reg, "PMU_SPI_BUSY", Core::HwStatus::IsClear, 10000);

        int const pmuSPICmd(buildPmuCmd(PMU_READ, PMU_SEQUENTIAL, regBit, PMU_PERPIN, dacFunc, rsrcAddr));
        int const cmd(pmuSPICmd | (PE_SPI_CMD_ADDR_WE | (chanPmu << PE_SPI_CMD_ADDR_OFFSET)));

        reg.write(PE_SPI_CMD, cmd);

        waitForBusyStatus(reg, "PMU_SPI_BUSY", Core::HwStatus::IsClear, 10000);

        return (reg.read(PE_SPI_RDAT) >> rBitShift & mask);
    }

    // void setPmuCmdWrite(const utl_IPinML& iPins, const int pmuSPICmd, const int pmuSPIData)
    // {
    //     using namespace LTXC::PHX_PD3x::SEG1::PD3;

    //     Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    //     Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

    //     const Core::Resource groupRsrc(hwc.getResource());
    //     Core::Register &reg(hwc.getRegister());

    //     //Write a PMU SPI command every PMU IC on the segment.
    //     if (pmuSPICmd & PE_SPI_CMD_PL) {
    //         for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
    //             Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    //             reg.setResource(hwc.getResource());

    //             reg.write(PE_SPI_WDAT, pmuSPIData);
    //             reg.write(PE_SPI_CMD, pmuSPICmd);
    //         }
    //         checkBusyStatus(iPins, STATUS_PMU_SPI_BUSY, 2000, 200, "PMU SPI parallel command");
    //     } else {
    //         //Write a PMU SPI command every on selected PMU channels on the segment.
    //         //This will iterate per PMU IC and write to a selected channel at a time on all PMU
    //         //to avoid having to wait for a command to finish on each individual resource channel.
    //         //(needs further testing on HW since consecutive write on same PMU could be problematic)
    //         for (int idxPmuCh = 0; idxPmuCh < 8; ++idxPmuCh) {
    //             for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
    //                 ///int const slot(segItr.getSlotId());
    //                 for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
    //                     int const chan(rItr.getInstrRelativeId());
    //                     int const chanPMU(chan%8);

    //                     if (chanPMU != idxPmuCh)
    //                         continue;

    //                     Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    //                     reg.setResource(hwc.getResource());

    //                     int valCmd = pmuSPICmd | (chanPMU << PE_SPI_CMD_ADDR_OFFSET);
    //                     reg.write(PE_SPI_WDAT, pmuSPIData);
    //                     reg.write(PE_SPI_CMD, valCmd);
    //                 }
    //             }
    //             checkBusyStatus(iPins, STATUS_PMU_SPI_BUSY, 2000, 200, "PMU SPI per channel command");
    //         }
    //     }
    // }

    // void setPmuExtSwitch(const utl_IPinML& iPins, int writeMode, const int swPmuExt)
    // {
    //     int setPmuExtSwitch = buildPmuCmd(PMU_WRITE, writeMode, PMU_REGISTER, PMU_PERPIN, 0, PMU_EXT_FORCE_SENSE_RA);

    //     int cmdData = PMU_CON_EF_ES_WE | (swPmuExt << PMU_CON_EF_ES_OFFSET);

    //     setPmuCmdWrite(iPins, setPmuExtSwitch, cmdData);
    // }

    //--------------------------------------------------------------------------------
    // This section has the utility functions to support state transitions and read results
    //--------------------------------------------------------------------------------

    enum {
        state1 = 1,
        state2,
        state3,
        state4,
        state5,
        state6,
        state7,
        state8,
        state9,
        state10,
        state11,
        state12,
        state13,
        state14,
        state15,
        state16,
        state17,
        state18,
        state19,
        state20,
        state21,
        state22,
        state23,
        state24,
        state25,
        state26,
        state27,
        state28,
        state29,
        state30,
        state31,
        state32,
        state33,
        state34,
        numOfStates = 34
    };

    struct TestState {
        int state;
        // inputs
        std::string dclConnS;
        std::string pmuConnS;
        std::string dclLdEnS;
        std::string dclLdTypeS;
        std::string pmuEnS;
        std::string pmuMeasTypeS;
        std::string pmuMeasPrecS;
        std::string forceModeS;
        std::string vPosRngInS;
        std::string currRangeInS;
        std::string rLoadInS;
        // outputs
        std::string rlyStateKPmuS;
        std::string rlyStateKAdcS;
        std::string instStateDclActLdS;
        std::string instStateDclResLdS;
        std::string instStatePmuS;
    };
    const TestState testStates[numOfStates] {
        {state1, "open",    "open",  "X", "X",  "X",  "X", "X", "X",       "X",    "X",        "X",  "open",  "open","bg","bg","bg"},
        {state2, "open",  "CLOSED",  "X", "X","off", "MI", "X", "X",       "X",    "X",        "X",  "open",  "open","bg","bg","bg"},
        {state3, "open",  "CLOSED",  "X", "X","off", "MV","LP", "X","001=DOUT",    "X",        "X","CLOSED",  "open","bg","bg","bg"}, // 25V only
        {state4, "open",  "CLOSED",  "X", "X","off", "MV","HP", "X",       "X",    "X",        "X",  "open","CLOSED","bg","bg","bg"},
        {state5, "open",  "CLOSED",  "X", "X", "ON", "MI", "X","FV",     "MI0",  "4uA",        "X","CLOSED",  "open","bg","bg","FG"}, // pe_rng_mi
        {state6, "open",  "CLOSED",  "X", "X", "ON", "MI", "X","FI",     "MI3",  "4mA",        "X","CLOSED",  "open","bg","bg","FG"}, // pe_rng_mi, default to 4mA
        {state7, "open",  "CLOSED",  "X", "X", "ON", "MV","LP","FV","001=DOUT","400uA",        "X","CLOSED",  "open","bg","bg","FG"}, // 25V only, pe_rng_mi
        {state8, "open",  "CLOSED",  "X", "X", "ON", "MV","LP","FI","001=DOUT",  "4mA",        "X","CLOSED",  "open","bg","bg","FG"}, // 25V only,  pe_rng_mi, default to 4mA
        {state9, "open",  "CLOSED",  "X", "X", "ON", "MV","HP","FV",       "X",  "4uA",        "X","CLOSED","CLOSED","bg","bg","FG"}, // pe_rng_mi
        {state10,"open",  "CLOSED",  "X", "X", "ON", "MV","HP","FI",       "X",  "4mA",        "X","CLOSED","CLOSED","bg","bg","FG"}, // pe_rng_mi, default to 4mA
        {state11,"CLOSED",  "open","off", "X",  "X",  "X", "X", "X",       "X",    "X",        "X","CLOSED",  "open","bg","bg","bg"},
        {state12,"CLOSED",  "open", "ON","AL",  "X",  "X", "X", "X",       "X",  "4mA",        "X","CLOSED",  "open","FG","bg","bg"}, // default to 4mA
        {state13,"CLOSED",  "open", "ON","RL",  "X",  "X", "X", "X",       "X",  "4uA","252K Ohms","CLOSED",  "open","bg","FG","bg"}, // pe_rload
        {state14,"CLOSED","CLOSED","off", "X","off", "MI", "X", "X",     "MI1", "40uA",        "X","CLOSED",  "open","bg","bg","bg"}, 
        {state15,"CLOSED","CLOSED","off", "X","off", "MV","LP", "X","001=DOUT",    "X",        "X","CLOSED",  "open","bg","bg","bg"}, // 25V only
        {state16,"CLOSED","CLOSED","off", "X","off", "MV","HP", "X",       "X",    "X",        "X","CLOSED","CLOSED","bg","bg","bg"},
        {state17,"CLOSED","CLOSED","off", "X", "ON", "MI", "X","FV",     "MI0",  "4uA",        "X","CLOSED",  "open","bg","bg","FG"}, // pe_rng_mi
        {state18,"CLOSED","CLOSED","off", "X", "ON", "MI", "X","FI",     "MI3",  "4mA",        "X","CLOSED",  "open","bg","bg","FG"}, // pe_rng_mi, default to 4mA
        {state19,"CLOSED","CLOSED","off", "X", "ON", "MV","LP","FV","001=DOUT","400uA",        "X","CLOSED",  "open","bg","bg","FG"}, // 25V only, pe_rng_mi
        {state20,"CLOSED","CLOSED","off", "X", "ON", "MV","LP","FI","001=DOUT",  "4mA",        "X","CLOSED",  "open","bg","bg","FG"}, // 25V only, pe_rng_mi, default to 4mA
        {state21,"CLOSED","CLOSED","off", "X", "ON", "MV","HP","FV",       "X",  "4uA",        "X","CLOSED","CLOSED","bg","bg","FG"}, // pe_rng_mi
        {state22,"CLOSED","CLOSED","off", "X", "ON", "MV","HP","FI",       "X",  "4mA",        "X","CLOSED","CLOSED","bg","bg","FG"}, // pe_rng_mi, default to 4mA
        {state23,"CLOSED","CLOSED", "ON","AL","off", "MV","LP", "X","001=DOUT","400uA",        "X","CLOSED",  "open","FG","bg","bg"}, // 25v only, default to 4mA
        {state24,"CLOSED","CLOSED", "ON","AL","off", "MV","LP", "X","001=DOUT",  "4mA",        "X","CLOSED",  "open","FG","bg","bg"}, // 25V only, default to 4mA
        {state25,"CLOSED","CLOSED", "ON","AL","off", "MV","HP", "X",       "X",  "4uA",        "X","CLOSED","CLOSED","FG","bg","bg"}, // default to 4mA
        {state26,"CLOSED","CLOSED", "ON","RL","off", "MV","LP", "X","001=DOUT", "40uA", "27K Ohms","CLOSED",  "open","bg","FG","bg"}, // 25V only, pe_rload
        {state27,"CLOSED","CLOSED", "ON","RL","off", "MV","LP", "X","001=DOUT","400uA",  "3K Ohms","CLOSED",  "open","bg","FG","bg"}, // 25V only, pe_rload
        {state28,"CLOSED","CLOSED", "ON","RL","off", "MV","HP", "X",       "X",  "4mA", "350 Ohms","CLOSED","CLOSED","bg","FG","bg"}, // pe_rload
        {state29,"CLOSED","CLOSED", "ON","AL", "ON", "MI", "X","FV",     "MI0",  "4uA",        "X","CLOSED",  "open","bg","bg","FG"}, // pe_rng_mi
        {state30,"CLOSED","CLOSED", "ON","AL", "ON", "MI", "X","FI",     "MI3",  "4mA",        "X","CLOSED",  "open","bg","bg","FG"}, // pe_rng_mi, default to 4mA
        {state31,"CLOSED","CLOSED", "ON","AL", "ON", "MV","LP","FV","001=DOUT","400uA",        "X","CLOSED",  "open","bg","bg","FG"}, // 25V only, pe_rng_mi
        {state32,"CLOSED","CLOSED", "ON","RL", "ON", "MV","LP","FI","001=DOUT",  "4mA",        "X","CLOSED",  "open","bg","bg","FG"}, // 25V only, pe_rng_mi, default to 4mA
        {state33,"CLOSED","CLOSED", "ON","RL", "ON", "MV","HP","FV",       "X",  "4uA",        "X","CLOSED","CLOSED","bg","bg","FG"}, // pe_rng_mi
        {state34,"CLOSED","CLOSED", "ON","RL", "ON", "MV","HP","FI",       "X",  "4mA",        "X","CLOSED","CLOSED","bg","bg","FG"}  // pe_rng_mi, default to 4mA
    };
    
    struct TestStateFW {
        int state;
        // Per Segment
        std::string gndDGS;
        std::string hRngS;
        // Per Resources
        std::string kPMUS;
        std::string kADCS;
        std::string softSpanS;
        // Mt Evans ASIC Internal
        // Measurement
        std::string monOeS;
        std::string monShiftS;
        std::string monScaleS;
        std::string selVPosS;
        std::string selVNegS;
          // Output Stage
        std::string selFBS;
        std::string iRxS;
        std::string iEnS;
        std::string cpuEnS;
          // DAC's Values
        std::string fV0S;
        std::string iohISinkS;
        std::string iolISourceS;
    };
    const TestStateFW testStatesFW[numOfStates] {
       //state gndDGS hRngS kPMUS kADCS sSpanS monOeS      monShiftS  monScaleS   selVPosS   selVNegS  selFBS   iRxS iEnS cpuEnS  fV0S  iohISinkS iolISourceS
        {state1,  "0", "*1", "0", "0", "111", "0",          "X",       "X",        "X",       "X",      "X",     "X", "0", "0",    "X",       "X",       "X"},
        {state2,  "0", "*1", "0", "0", "111", "0",          "X",       "X",        "X",       "X",      "X",     "X", "0", "0",    "X",       "X",       "X"},
        {state3,  "1", "*1", "1", "0", "111", "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG",      "X",     "X", "0", "0",    "X",       "X",       "X"}, // 25V only
        {state4,  "0", "*1", "0", "1", "111", "0",          "X",       "X",        "X",       "X",      "X",     "X", "0", "0",    "X",       "X",       "X"},
        {state5,  "1", "*1", "1", "0", "111", "1", "1111=+5.0V",   "110=4",      "MI0", "01=DOUT", "2=DOUT",   "4uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"},
        {state6,  "1", "*1", "1", "0", "111", "1", "1111=+5.0V",   "110=4",      "MI3", "01=DOUT",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"},
        {state7,  "1", "*1", "1", "0", "111", "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG", "2=DOUT", "400uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"}, // 25V only
        {state8,  "1", "*1", "1", "0", "111", "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"}, // 25V only
        {state9,  "0", "*1", "1", "1", "111", "0",          "X",       "X",        "X",       "X", "2=DOUT",   "4uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"},
        {state10, "0", "*1", "1", "1", "111", "0",          "X",       "X",        "X",       "X",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"},
        {state11, "0", "*1", "1", "0", "111", "0",          "X",       "X",        "X",       "X",   "0=FV",     "X", "0", "0",    "X",       "X",       "X"},
        {state12, "0", "*1", "1", "0", "111", "0",          "X",       "X",        "X",       "X",   "0=FV",   "4mA", "1", "1", "VREF",   "ISINK", "ISOURCE"},
        {state13, "0", "*1", "1", "0", "111", "0",          "X",       "X",        "X",       "X", "1=Load",   "4uA", "1", "1", "VREF",  "RLOADI",  "RLOADI"},
        {state14, "1", "*1", "1", "0", "111", "1", "1111=+5.0V",   "110=4",      "MI1", "01=DOUT",      "X",  "40uA", "0", "0",    "X",       "X",       "X"},
        {state15, "1", "*1", "1", "0", "111", "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG",      "X",     "X", "0", "0",    "X",       "X",       "X"}, // 25V only
        {state16, "0", "*1", "1", "1", "111", "0",          "X",       "X",        "X",       "X",      "X",     "X", "0", "0",    "X",       "X",       "X"},
        {state17, "1", "*1", "1", "0", "111", "1", "1111=+5.0V",   "110=4",      "MI0", "01=DOUT", "2=DOUT",   "4uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"},
        {state18, "1", "*1", "1", "0", "111", "1", "1111=+5.0V",   "110=4",      "MI3", "01=DOUT",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"},
        {state19, "1", "*1", "1", "0", "111", "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG", "2=DOUT", "400uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"}, // 25V only
        {state20, "1", "*1", "1", "0", "111", "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"}, // 25V only
        {state21, "0", "*1", "1", "1", "111", "0",          "X",       "X",        "X",       "X", "2=DOUT",   "4uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"},
        {state22, "0", "*1", "1", "1", "111", "0",          "X",       "X",        "X",       "X",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"},
        {state23, "1", "*1", "1", "0", "111", "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG",   "0=FV", "400uA", "1", "1", "VREF",   "ISINK", "ISOURCE"}, // 25V only
        {state24, "1", "*1", "1", "0", "111", "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG",   "0=FV",   "4mA", "1", "1", "VREF",   "ISINK", "ISOURCE"}, // 25V only
        {state25, "0", "*1", "1", "1", "111", "0",          "X",       "X",        "X",       "X",   "0=FV",   "4uA", "1", "1", "VREF",   "ISINK", "ISOURCE"},
        {state26, "1", "*1", "1", "0", "111", "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG", "1=Load",  "40uA", "1", "1", "VREF",  "RLOADI",  "RLOADI"}, // 25V only
        {state27, "1", "*1", "1", "0", "111", "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG", "1=Load", "400uA", "1", "1", "VREF",  "RLOADI",  "RLOADI"}, // 25V only
        {state28, "0", "*1", "1", "1", "111", "0",          "X",       "X",        "X",       "X", "1=Load",   "4mA", "1", "1", "VREF",  "RLOADI",  "RLOADI"},
        {state29, "1", "*1", "1", "0", "111", "1", "1111=+5.0V",   "110=4",      "MI0", "01=DOUT", "2=DOUT",   "4uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"},
        {state30, "1", "*1", "1", "0", "111", "1", "1111=+5.0V",   "110=4",      "MI3", "01=DOUT",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"},
        {state31, "1", "*1", "1", "0", "111", "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG", "2=DOUT", "400uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"}, // 25V only
        {state32, "1", "*1", "1", "0", "111", "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"}, // 25V only
        {state33, "0", "*1", "1", "1", "111", "0",          "X",       "X",        "X",       "X", "2=DOUT",   "4uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"},
        {state34, "0", "*1", "1", "1", "111", "0",          "X",       "X",        "X",       "X",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"}
    };

    struct TestStateHW {
        int state;
        // Per Resources
        // Mt Evans ASIC Internal
        // Measurement
        std::string monOeS;
        std::string monShiftS;
        std::string monScaleS;
        std::string selVPosS;
        std::string selVNegS;
        // Output Stage
        std::string selFBS;
        std::string iRxS;
        std::string iEnS;
        std::string cpuEnS;
        // DAC's Values
        std::string fV0S;
        std::string iohISinkS;
        std::string iolISourceS;
    };
    const TestStateHW testStatesHW[numOfStates] {
       //state    monOeS      monShiftS  monScaleS   selVPosS   selVNegS  selFBS   iRxS iEnS cpuEnS  fV0S  iohISinkS iolISourceS
        {state1,  "0",          "X",       "X",        "X",       "X",      "X",     "X", "0", "0",    "X",       "X",       "X"},
        {state2,  "0",          "X",       "X",        "X",       "X",      "X",     "X", "0", "0",    "X",       "X",       "X"},
        {state3,  "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG",      "X",     "X", "0", "0",    "X",       "X",       "X"}, // 25V only
        {state4,  "0",          "X",       "X",        "X",       "X",      "X",     "X", "0", "0",    "X",       "X",       "X"},
        {state5,  "1", "1111=+5.0V",   "110=4",      "MI0", "01=DOUT", "2=DOUT",   "4uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"},
        {state6,  "1", "1111=+5.0V",   "110=4",      "MI3", "01=DOUT",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"},
        {state7,  "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG", "2=DOUT", "400uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"}, // 25V only
        {state8,  "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"}, // 25V only
        {state9,  "0",          "X",       "X",        "X",       "X", "2=DOUT",   "4uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"},
        {state10, "0",          "X",       "X",        "X",       "X",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"},
        {state11, "0",          "X",       "X",        "X",       "X",   "0=FV",     "X", "0", "0",    "X",       "X",       "X"},
        {state12, "0",          "X",       "X",        "X",       "X",   "0=FV",   "4mA", "1", "1", "VREF",   "ISINK", "ISOURCE"},
        {state13, "0",          "X",       "X",        "X",       "X", "1=Load",   "4uA", "1", "1", "VREF",  "RLOADI",  "RLOADI"},
        {state14, "1", "1111=+5.0V",   "110=4",      "MI1", "01=DOUT",      "X",  "40uA", "0", "0",    "X",       "X",       "X"},
        {state15, "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG",      "X",     "X", "0", "0",    "X",       "X",       "X"}, // 25V only
        {state16, "0",          "X",       "X",        "X",       "X",      "X",     "X", "0", "0",    "X",       "X",       "X"},
        {state17, "1", "1111=+5.0V",   "110=4",      "MI0", "01=DOUT", "2=DOUT",   "4uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"},
        {state18, "1", "1111=+5.0V",   "110=4",      "MI3", "01=DOUT",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"},
        {state19, "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG", "2=DOUT", "400uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"}, // 25V only
        {state20, "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"}, // 25V only
        {state21, "0",          "X",       "X",        "X",       "X", "2=DOUT",   "4uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"},
        {state22, "0",          "X",       "X",        "X",       "X",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"},
        {state23, "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG",   "0=FV", "400uA", "1", "1", "VREF",   "ISINK", "ISOURCE"}, // 25V only
        {state24, "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG",   "0=FV",   "4mA", "1", "1", "VREF",   "ISINK", "ISOURCE"}, // 25V only
        {state25, "0",          "X",       "X",        "X",       "X",   "0=FV",   "4uA", "1", "1", "VREF",   "ISINK", "ISOURCE"},
        {state26, "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG", "1=Load",  "40uA", "1", "1", "VREF",  "RLOADI",  "RLOADI"}, // 26V only
        {state27, "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG", "1=Load", "400uA", "1", "1", "VREF",  "RLOADI",  "RLOADI"}, // 25V only
        {state28, "0",          "X",       "X",        "X",       "X", "1=Load",   "4mA", "1", "1", "VREF",  "RLOADI",  "RLOADI"},
        {state29, "1", "1111=+5.0V",   "110=4",      "MI0", "01=DOUT", "2=DOUT",   "4uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"},
        {state30, "1", "1111=+5.0V",   "110=4",      "MI3", "01=DOUT",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"},
        {state31, "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG", "2=DOUT", "400uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"}, // 25V only
        {state32, "1", "1010=+2.5V", "011=0.5", "001=DOUT",   "11=DG",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"}, // 25V only
        {state33, "0",          "X",       "X",        "X",       "X", "2=DOUT",   "4uA", "1", "1",   "FV", "ICLAMPL", "ICLAMPH"},
        {state34, "0",          "X",       "X",        "X",       "X",   "0=FV",   "4mA", "1", "1",  "VCH",      "FI",      "FI"}
    };

    struct ExpectDacHW {
        // DAC's Values
        std::string fV0S;
        std::string iohISinkS;
        std::string iolISourceS;
    };
    
    void setCurrRange(int state, Core::Register &reg)
    {
        TestState const & testState(testStates[state-1]);
        // set MiRange
        std::string const currRange(testState.currRangeInS);
        if (currRange == "4uA")
            reg.write(PE_RNG, PE_RNG_MI_WE | ((BIT_MI_RANGE_4uA << PE_RNG_MI_OFFSET) & PE_RNG_MI));
        else if (currRange == "40uA")
            reg.write(PE_RNG, PE_RNG_MI_WE | ((BIT_MI_RANGE_40uA << PE_RNG_MI_OFFSET) & PE_RNG_MI));
        else if (currRange == "400uA")
            reg.write(PE_RNG, PE_RNG_MI_WE | ((BIT_MI_RANGE_400uA << PE_RNG_MI_OFFSET) & PE_RNG_MI));
        else if (currRange == "4mA")
            reg.write(PE_RNG, PE_RNG_MI_WE | ((BIT_MI_RANGE_4mA << PE_RNG_MI_OFFSET) & PE_RNG_MI));

        // set RLOAD
        // 0 for 252K ohm (IRx = 'b00001)
        // 1 for 27K ohm  (IRx = 'b00010)
        // 2 for 3K ohm   (IRx = 'b00100)
        // 3 for 350 ohm  (IRx = 'b01000)
        // 4 for 50 ohm   (IRx = 'b10000)
        std::string const rLoad(testState.rLoadInS);
        if (rLoad == "252K Ohms")
            reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((0 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL));
        else if (rLoad == "27K Ohms")
            reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((1 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL));
        else if (rLoad == "3K Ohms")
            reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((2 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL));
        else if (rLoad == "350 Ohms")
            reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((3 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL));
        else if (rLoad == "50 Ohms")
            reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((4 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL));
    }

    void setComplianceMode(const PinML & pins, int state, double dState)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        RuntimeManager &runtimeManager(RuntimeManager::Reference());
        bool modeChanged(false);
        if (dState == state) // default 12p5V compliance
            modeChanged = runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V);
        else // 25V compliance
            modeChanged = runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_25V);
        if (modeChanged)
            VI.Initialize(pins);
    }

    void forwardSequentialStateCpm12p5V(const PinML & pins, int state)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        bool isFirstSeg(true);
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            int const slot((*segItr).getSlotId());
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);

            // To be used with SIM trace, write the state number to the FPGA_DIAG reg for the first segment
            if (isButTrace() && isFirstSeg) {
                reg.write(FPGA_DIAG, state);
                isFirstSeg = false;
            }

            switch (state) {
            case state1:
                // setting: "open",  "open",  "X",  "X", "X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL open, PMU open, DCL off, PMU off
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                break;
#if 0
            case state2:
                // setting: "open",  "CLOSED","X",  "X", "off","MI","X", "X"
                break;
#endif
#if 0
            case state3:
                // setting: "open",  "CLOSED","X",  "X", "off","MV","LP","X"
                break;
#endif
            case state4:
                // setting: "open",  "CLOSED","X",  "X", "off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                break;
            case state5:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU on, FV mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state6:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
#if 0
            case state7:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","LP","FV"
                break;
            case state8:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","LP","FI"
                break;
#endif
            case state9:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                break;
            case state10:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state11:
                // setting: "CLOSED","open",  "off","X", "X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU open
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                break;
            case state12:
                // setting: "CLOSED","open",  "ON", "AL","X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL on AL 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                break;
            case state13:
                // setting: "CLOSED","open",  "ON", "RL","X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL on RL
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((0 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 50 Ohms
                break;
#if 0
            case state14:
                // setting: "CLOSED","CLOSED","off","X", "off","MI","X", "X"
                break;
#endif
#if 0
            case state15:
                // setting: "CLOSED","CLOSED","off","X", "off","MV","LP","X"
                break;
#endif
            case state16:
                // setting: "CLOSED","CLOSED","off","X", "off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // PMU closed, DCL off, MI mode 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                // goto MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
                break;
            case state17:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU on, FV mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state18:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
#if 0
            case state19:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","LP","FV"
                break;
            case state20:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","LP","FI"
                break;
#endif
            case state21:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                break;
            case state22:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
#if 0
            case state23:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","LP", "X"
                break;
#endif
#if 0
            case state24:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","LP","X"
                break;
#endif
            case state25:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL ON AL
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_DUT_CONNECT, // VM
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                // goto MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
                break;
#if 0
            case state26:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","LP","X"
                break;
#endif
#if 0
            case state27:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","LP","X"
                break;
#endif
            case state28:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL on RL
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                // TODO: goto MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto HP
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                break;
            case state29:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL on AL, PMU on FV mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state30:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU on FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
#if 0
            case state31:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MV","LP","FV"
                break;
            case state32:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","LP","FI"
                break;
#endif
            case state33:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL on RL, PMU on FV mode, MV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((2 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 3K Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
                break;
            case state34:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU on FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            default:
                break;
            }
            if (state >= 1 && state <= 34)
                setCurrRange(state, reg);
            appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
        }
    }

    void backwardSequentialStateCpm12p5V(const PinML & pins, int state)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        bool isFirstSeg(true);
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            int const slot((*segItr).getSlotId());
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);

            // To be used with SIM trace, write the state number to the FPGA_DIAG reg for the first segment
            if (isFirstSeg) {
                reg.write(FPGA_DIAG, state);
                isFirstSeg = false;
            }

            switch (state) {
            case state34:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on RL, PMU on FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((3 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 27K Ohms
                break;
            case state33:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
#if 0
            case state32:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","LP","FI"
                break;
            case state31:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MV","LP","FV"
                break;
#endif
            case state30:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL on AL, PMU on FI mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto MI mode
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((4 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 252K Ohms
                break;
            case state29:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state28:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL enable with RL, PMU disable, MV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                // TODO: MV
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((3 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 27K Ohms
                break;
#if 0
            case state27:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","LP","X"
                break;
#endif
#if 0
            case state26:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","LP", "X"
                break;
#endif
            case state25:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL enable with AL, MV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                // TODO: MV
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                //reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
                break;
#if 0
            case state24:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","LP","X"
                break;
#endif
#if 0
            case state23:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","LP", "X"
                break;
#endif
            case state22:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL disable, PMU enable, FI mode, MV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT) |
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_LOAD_WE);
                // TODO: MV
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                break;
            case state21:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
#if 0
            case state20:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","LP","FI"
                break;
            case state19:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","LP","FV"
                break;
#endif
            case state18:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state17:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mod,
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state16:
                // setting: "CLOSED","CLOSED","off","X", "off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU disable, MV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                // TODO: MV
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
                break;
#if 0
            case state15:
                // setting: "CLOSED","CLOSED","off","X", "off","MV","LP","X"
                break;
#endif
#if 0
            case state14:
                // setting: "CLOSED","CLOSED","off","X", "off","MI","X", "X"
                break;
#endif
            case state13:
                // setting: "CLOSED","open",  "ON", "RL","X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU disconnect, DCL enable with RL
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((2 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 3K Ohms
                break;
            case state12:
                // setting: "CLOSED","open",  "ON", "AL","X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL enable with AL 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                break;
            case state11:
                // setting: "CLOSED","open",  "off","X", "X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL disable
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_LOAD_WE);
                break;
            case state10:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
               // DCL disconnect, PMU connect, PMU Enable with FI mode, MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT) |
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_CONNECT_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
                break;
            case state9:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode, MV mode, and HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
#if 0
            case state8:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","LP","FI"
                break;
            case state7:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","LP","FV"
                break;
#endif
            case state6:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto MI mode
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state5:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU enable, FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state4:
                // setting: "open",  "CLOSED","X",  "X", "off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU disable, MV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                break;
#if 0
            case state3:
                // setting: "open",  "CLOSED","X",  "X", "off","MV","LP","X"
                break;
#endif
#if 0
            case state2:
                // setting: "open",  "CLOSED","X",  "X", "off","MI","X", "X"
                break;
#endif
            case state1:
                // setting: "open",  "open",  "X",  "X", "X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // PMU disconnect
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_WE);
                break;
            default:
                break;
            }
            if (state >= 1 && state <= 34)
                setCurrRange(state, reg);
            appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
        }
    }

    void forwardSequentialStateCpm25V(const PinML & pins, int state)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        bool isFirstSeg(true);
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            int const slot((*segItr).getSlotId());
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);

            // To be used with SIM trace, write the state number to the FPGA_DIAG reg for the first segment
            if (isFirstSeg) {
                reg.write(FPGA_DIAG, state);
                isFirstSeg = false;
            }

            switch (state) {
            case state1:
                // setting: "open",  "open",  "X",  "X", "X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // Disconnect DCL and PMU, disable DCL and PMU
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                break;
#if 0
            case state2:
                // setting: "open",  "CLOSED","X",  "X", "off","MI","X", "X"
                break;
#endif
            case state3:
                // setting: "open",  "CLOSED","X",  "X", "off","MV","LP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // PMU connect, MV mode and LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // goto the -2V to +25V MV range
                break;
            case state4:
                // setting: "open",  "CLOSED","X",  "X", "off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto HP 
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // the 0V to +25V MV range
                break;
            case state5:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU enable, FV mode, and MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state6:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state7:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","LP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode, MV mode, and LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // the -2V to +25V MV range
                break;
            case state8:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","LP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state9:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode and HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // 1 for the 0V to +25V range
                break;
            case state10:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state11:
                // setting: "CLOSED","open",  "off","X", "X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL connect, PMU disconnect
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                break;
            case state12:
                // setting: "CLOSED","open",  "ON", "AL","X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL enable with AL
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                break;
            case state13:
                // setting: "CLOSED","open",  "ON", "RL","X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL with RL
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((2 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 3K Ohms
                break;
#if 0
            case state14:
                // setting: "CLOSED","CLOSED","off","X", "off","MI","X", "X"
                break;
#endif
            case state15:
                // setting: "CLOSED","CLOSED","off","X", "off","MV","LP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // PMU connect, DCL disable, MV mode and LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // the -2V to +25V MV range
                break;
            case state16:
                // setting: "CLOSED","CLOSED","off","X", "off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto HP
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // the 0V to +25V MV range
                break;
            case state17:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU enable, FV mode, and MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state18:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state19:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","LP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode, MV mode, LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // the -2V to +25V MV range
                break;
            case state20:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","LP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state21:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // the 0V to +25V MV range
                break;
            case state22:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state23:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","LP", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL enable with AL, MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                // TODO: MV
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // 0 for the -2V to +25V range
                break;
            case state24:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","LP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto MV mode, LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // the -2V to +25V MV range
                break;
            case state25:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto HP 
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // the 0V to +25V MV range
                break;
            case state26:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","LP", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL enable with RL, MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((1 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 350 Ohms
                // TODO: MV
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // 0 for the -2V to +25V range
                break;
            case state27:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","LP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto MV mode, LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // goto the -2V to +25V MV range
                break;
            case state28:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto HP
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // the 0V to +25V MV range
                break;
            case state29:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL enable with AL, PMU enable, FV mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state30:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state31:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MV","LP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode, MV mode, LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // the -2V to +25V MV range
                break;
            case state32:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","LP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto RL, FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((0 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 50 Ohms
                break;
            case state33:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // the 0V to +25V MV range
                break;
            case state34:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            default:
                break;
            }
            if (state >= 1 && state <= 34)
                setCurrRange(state, reg);
            appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
        }
    }

    void backwardSequentialStateCpm25V(const PinML & pins, int state)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        bool isFirstSeg(true);
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            int const slot((*segItr).getSlotId());
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);

            // To be used with SIM trace, write the state number to the FPGA_DIAG reg for the first segment
            if (isFirstSeg) {
                reg.write(FPGA_DIAG, state);
                isFirstSeg = false;
            }

            switch (state) {
            case state34:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // Connect DCL, connect PMU, DCL enable, RL, PMU enable, FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((4 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 252K Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT) |
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // goto the 0V to +25V MV range
                break;
            case state33:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state32:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","LP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode, LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto the -2V to +25V MV range
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                break;
            case state31:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MV","LP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL on AL, FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state30:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state29:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state28:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL RL, PMU disable, MV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((3 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 27K Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                // TODO: MV
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // the 0V to +25V MV range
                break;
            case state27:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","LP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto LP
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // goto the -2V to +25V MV range
                break;
            case state26:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","LP", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto MV mode
                // TODO: MV
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // 0 for the -2V to +25V range
                break;
            case state25:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL AL, MV mode, HP 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                // TODO: MV
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // the 0V to +25V MV range
                break;
            case state24:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","LP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto LP
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // the -2V to +25V MV range
                break;
            case state23:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","LP", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto MV mode
                // TODO: MV
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // 0 for the -2V to +25V range
                break;
            case state22:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL off, PMU on, FI mode, MV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // for the 0V to +25V MV range
                break;
            case state21:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state20:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","LP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode, LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // the -2V to +25V MV range
                break;
            case state19:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","LP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state18:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FI mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state17:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state16:
                // setting: "CLOSED","CLOSED","off","X", "off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU off, MV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                // TODO: MV
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // the 0V to +25V MV range
                break;
            case state15:
                // setting: "CLOSED","CLOSED","off","X", "off","MV","LP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto LP
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // the -2V to +25V MV range
                break;
#if 0
            case state14:
                // setting: "CLOSED","CLOSED","off","X", "off","MI","X", "X"
                break;
#endif
            case state13:
                // setting: "CLOSED","open",  "ON", "RL","X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU open, DCL on RL
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((2 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 3K Ohms
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_WE);
                break;
            case state12:
                // setting: "CLOSED","open",  "ON", "AL","X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL on AL
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                break;
            case state11:
                // setting: "CLOSED","open",  "off","X", "X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL off
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_LOAD_WE);
                break;
            case state10:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto DCL open, PMU closed, PMU on, FI mode, MV mode, HP
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_CONNECT_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // 1 for the 0V to +25V range
                break;
            case state9:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU on FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state8:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","LP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU on FI mode, LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // the -2V to +25V MV range (LP)
                break;
            case state7:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","LP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU on FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state6:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU on FI mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state5:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU on FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state4:
                // setting: "open",  "CLOSED","X",  "X", "off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU off, MV mode, HP 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // the 0V to +25V MV range
                break;
            case state3:
                // setting: "open",  "CLOSED","X",  "X", "off","MV","LP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto LP
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // goto the -2V to +25V MV range
                break;
#if 0
            case state2:
                // setting: "open",  "CLOSED","X",  "X", "off","MI","X", "X"
                break;
#endif
            case state1:
                // setting: "open",  "open",  "X",  "X", "X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // goto PMU open
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_WE);
                break;
            default:
                break;
            }
            if (state >= 1 && state <= 34)
                setCurrRange(state, reg);
            appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
        }
    }

    void goToRandomStateCpm12p5V(const PinML & pins, int state)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        bool isFirstSeg(true);
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            int const slot((*segItr).getSlotId());
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);

            // To be used with SIM trace, write the state number to the FPGA_DIAG reg for the first segment
            if (isFirstSeg) {
                reg.write(FPGA_DIAG, state);
                isFirstSeg = false;
            }

            switch (state) {
            case state1:
                // setting: "open",  "open",  "X",  "X", "X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL onen, PMU open
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                break;
#if 0
            case state2:
                // setting: "open",  "CLOSED","X",  "X", "off","MI","X", "X"
                break;
#endif
#if 0
            case state3:
                // setting: "open",  "CLOSED","X",  "X", "off","MV","LP","X"
                break;
#endif
            case state4:
                // setting: "open",  "CLOSED","X",  "X", "off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL open, DCL off
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                // PMU closed, PMU off, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                break;
            case state5:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL open, DCL off 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                // PMU closed, PMU on, FV mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state6:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL open, DCL off
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                // PMU closed, PMU on, FI mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
#if 0
            case state7:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","LP","FV"
                break;
            case state8:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","LP","FI"
                break;
#endif
            case state9:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL open, DCL off
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                // PMU closed, PMU on, FV mode, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                break;
            case state10:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL open, DCL off
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                // PMU closed, PMU on, FI mode, MV & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
                break;
            case state11:
                // setting: "CLOSED","open",  "off","X", "X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU open
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                break;
            case state12:
                // setting: "CLOSED","open",  "ON", "AL","X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU open, DCL on AL
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                break;
            case state13:
                // setting: "CLOSED","open",  "ON", "RL","X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU open, DCL on RL
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((1 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 350 Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                break;
#if 0
            case state14:
                // setting: "CLOSED","CLOSED","off","X", "off","MI","X", "X"
                break;
#endif
#if 0
            case state15:
                // setting: "CLOSED","CLOSED","off","X", "off","MV","LP","X"
                break;
#endif
            case state16:
                // setting: "CLOSED","CLOSED","off","X", "off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL off, PMU off, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                break;
            case state17:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL off, PMU on, FV mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state18:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL off, PMU on, FI mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
#if 0
            case state19:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","LP","FV"
                break;
            case state20:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","LP","FI"
                break;
#endif
            case state21:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL off, PMU on, FV mode, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // for the 0V to +6.25V range
                break;
            case state22:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL off, PMU on, FI mode, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                break;
#if 0
            case state23:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","LP", "X"
                break;
#endif
#if 0
            case state24:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","LP","X"
                break;
#endif
            case state25:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, AL, PMU off, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                break;
#if 0
            case state26:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","LP", "X"
                break;
#endif
#if 0
            case state27:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","LP","X"
                break;
#endif
            case state28:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, RL, PMU off, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((1 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 350 Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
                break;
            case state29:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, AL, PMU on, FV mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state30:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, AL, PMU on, FI mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
#if 0
            case state31:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MV","LP","FV"
                break;
            case state32:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","LP","FI"
                break;
#endif
            case state33:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, RL, PMU on, FV mode, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((2 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 3K Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
                break;
            case state34:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, RL, PMU on, FI mode, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((3 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 27K Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
                break;
            default:
                break;
            }
            if (state >= 1 && state <= 34)
                setCurrRange(state, reg);
            appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
        }
    }

    void goToRandomStateCpm25V(const PinML & pins, int state)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        bool isFirstSeg(true);
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            int const slot((*segItr).getSlotId());
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);

            // To be used with SIM trace, write the state number to the FPGA_DIAG reg for the first segment
            if (isFirstSeg) {
                reg.write(FPGA_DIAG, state);
                isFirstSeg = false;
            }

            switch (state) {
            case state1:
                // setting: "open",  "open",  "X",  "X", "X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL open, PMU open
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                break;
#if 0
            case state2:
                // setting: "open",  "CLOSED","X",  "X", "off","MI","X", "X"
                break;
#endif
            case state3:
                // setting: "open",  "CLOSED","X",  "X", "off","MV","LP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL open, PMU closed, PMU off, MV mode & LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range (LP)
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                break;
            case state4:
                // setting: "open",  "CLOSED","X",  "X", "off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL open, PMU closed, PMU off, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // goto the 0V to +25V MV range
                break;
            case state5:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // PMU closed, PMU on, FV mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state6:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // PMU closed, PMU on, FI mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                // goto MI mode
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state7:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","LP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // PMU closed, PMU on, FV mode, MV mode & LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range (LP)
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                break;
            case state8:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","LP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // PMU closed, PMU on, FI mode, MV mode & LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // the -2V to +25V MV range (LP)
                break;
            case state9:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // PMU closed, PMU on, FV mode, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // 1 for the 0V to +25V range
                break;
            case state10:
                // setting: "open",  "CLOSED","X",  "X", "ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // PMU closed, PMU on, FI mode, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // 1 for the 0V to +25V range
                break;
            case state11:
                // setting: "CLOSED","open",  "off","X", "X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU open
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                break;
            case state12:
                // setting: "CLOSED","open",  "ON", "AL","X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU open, DCL on, AL
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                break;
            case state13:
                // setting: "CLOSED","open",  "ON", "RL","X",  "X", "X", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU open, DCL on, RL
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((4 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 252K Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                break;
#if 0
            case state14:
                // setting: "CLOSED","CLOSED","off","X", "off","MI","X", "X"
                break;
#endif
            case state15:
                // setting: "CLOSED","CLOSED","off","X", "off","MV","LP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL off, PMU off, MV mode & LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                break;
            case state16:
                // setting: "CLOSED","CLOSED","off","X", "off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL off, PMU off, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // goto the 0V to +25V MV range
                break;
            case state17:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL off, PMU on, FV mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state18:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL off, PMU on, FI mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state19:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","LP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL off, PMU on, FV mode, MV mode & LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                break;
            case state20:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","LP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL off, PMU on, FI mode, MV mode & LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // the -2V to +25V MV range
                break;
            case state21:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL off, PMU on, FV mode, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // for the 0V to +25V MV range
                break;
            case state22:
                // setting: "CLOSED","CLOSED","off","X", "ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL off, PMU on, FI mode, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // for the 0V to +25V MV range
                break;
            case state23:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","LP", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, AL, PMU off, MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // 0 for the -2V to +25V range
                break;
            case state24:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","LP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, AL, PMU off, MV mode & LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                break;
            case state25:
                // setting: "CLOSED","CLOSED","ON", "AL","off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, AL, PMU off, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // goto the 0V to +25V MV range
                break;
            case state26:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","LP", "X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, RL, PMU off, MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((3 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 27K Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // 0 for the -2V to +25V range
                break;
            case state27:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","LP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, RL, PMU off, MV mode & LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((2 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 3K Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                break;
            case state28:
                // setting: "CLOSED","CLOSED","ON", "RL","off","MV","HP","X"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, RL, PMU off, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((1 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 350 Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // goto the 0V to +25V MV range
                break;
            case state29:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MI","X", "FV"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, AL, PMU on, FV mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state30:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MI","X", "FI"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, AL, PMU on, FI mode, MI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state31:
                // setting: "CLOSED","CLOSED","ON", "AL","ON", "MV","LP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, AL, PMU on, FV mode, MV mode & LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                break;
            case state32:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","LP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, RL, PMU on, FI mode, MV mode & LP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((0 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 50 Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                break;
            case state33:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","HP","FV"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, RL, PMU on, FV mode, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((1 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 350 Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // goto the 0V to +25V MV range
                break;
            case state34:
                // setting: "CLOSED","CLOSED","ON", "RL","ON", "MV","HP","FI"
                std::cout << "Transition to State# " << state << std::endl;
                // DCL closed, PMU closed, DCL on, RL, PMU on, FI mode, MV mode & HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((2 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 3K Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // goto the 0V to +25V MV range
                break;
            default:
                break;
            }
            if (state >= 1 && state <= 34)
                setCurrRange(state, reg);
            appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
        }
    }

    void goToRandomStateBothCpms(const PinML & pins, int state, double dState)
    {
        setComplianceMode(pins, state, dState);
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        bool isFirstSeg(true);
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            int const slot((*segItr).getSlotId());
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            utl_IPinML segPins(iPins);
            segPins.FilterToTesterBusRsrc(*segItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);

            // To be used with SIM trace, write the state number to the FPGA_DIAG reg for the first segment
            if (isFirstSeg) {
                reg.write(FPGA_DIAG, state);
                isFirstSeg = false;
            }

            switch (state) {
            case state1:
                // setting: 12p5V or 25V, "open",  "open",  "X",  "X", "X",  "X", "X", "X"
                std::cout << "Transition to State# " << dState << std::endl;
                // disconnect DCL and PMU
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                break;
#if 0
            case state2:
                // setting: 12p5V or 25V, "open",  "CLOSED","X",  "X", "off","MI","X", "X"
                break;
#endif
            case state3:
                // setting: 25V, "open",  "CLOSED","X",  "X", "off","MV","LP","X"
                std::cout << "Transition to State# " << dState << std::endl;
                // switch compliance mode to 25V to get to low accuracy (-2V to 25V)
                // connect PMU and PMU En off
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range (LP)
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                break;
            case state4:
                // setting: 12p5V or 25V, "open",  "CLOSED","X",  "X", "off","MV","HP","X"
                std::cout << "Transition to State# " << dState << std::endl;
                // connect PMU and PMU En off
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                if (dState == state)
                    reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                else
                    reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // goto the 0V to +25V MV range
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                break;
            case state5:
                // setting: 12p5V or 25V, "open",  "CLOSED","X",  "X", "ON", "MI","X", "FV"
                std::cout << "Transition to State# " << dState << std::endl;
                // connect PMU, PMU En on, and FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto MI mode
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                break;
            case state6:
                // setting: 12p5V or 25V, "open",  "CLOSED","X",  "X", "ON", "MI","X", "FI"
                std::cout << "Transition to State# " << dState << std::endl;
                // connect PMU, PMU En on, and FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                // goto MI mode
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state7:
                // setting: 25V, "open",  "CLOSED","X",  "X", "ON", "MV","LP","FV"
                std::cout << "Transition to State# " << dState << std::endl;
                // connect PMU, PMU En on, and FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range (LP)
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state8:
                // setting: 25V, "open",  "CLOSED","X",  "X", "ON", "MV","LP","FI"
                std::cout << "Transition to State# " << dState << std::endl;
                // connect PMU, PMU En on, and FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range (LP)
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                break;
            case state9:
                // setting: 12p5V or 25V, "open",  "CLOSED","X",  "X", "ON", "MV","HP","FV"
                std::cout << "Transition to State# " << dState << std::endl;
                // connect PMU, PMU En on, and FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                // MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                if (dState == state)
                    reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                else
                    reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // 1 for the 0V to +25V range
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state10:
                // setting: 12p5V or 25V, "open",  "CLOSED","X",  "X", "ON", "MV","HP","FI"
                std::cout << "Transition to State# " << dState << std::endl;
                // connect PMU, PMU En on, and FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                if (dState == state)
                    reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
                else
                    reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // 1 for the 0V to +25V range
                break;
            case state11:
                // setting: 12p5V or 25V, "CLOSED","open",  "off","X", "X",  "X", "X", "X"
                std::cout << "Transition to State# " << dState << std::endl;
                // connect DCL, disconnect PMU
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                break;
            case state12:
                // setting: 12p5V or 25V, "CLOSED","open",  "ON", "AL","X",  "X", "X", "X"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, disconnect PMU, DCL enable, DCL Active load
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD)); 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                break;
            case state13:
                // setting: 12p5V or 25V, "CLOSED","open",  "ON", "RL","X",  "X", "X", "X"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, disconnect PMU, DCL enable, DCL Resistive load
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD));
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((3 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 27K Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE);
                break;
#if 0
            case state14:
                // setting: 12p5V or 25V, "CLOSED","CLOSED","off","X", "off","MI","X", "X"
                break;
#endif
            case state15:
                // setting: 25V, "CLOSED","CLOSED","off","X", "off","MV","LP","X"
                std::cout << "Transition to State# " << dState << std::endl;
                // switch compliance mode to 25V to get to low accuracy (-2V to 25V)
                // Connect DCL, connect PMU, DCL disable, PMU disable
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                break;
            case state16:
                // setting: 12p5V or 25V, "CLOSED","CLOSED","off","X", "off","MV","HP","X"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL disable, PMU disable
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                // goto MV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                if (dState == state)
                    reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                else 
                    reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // goto the 0V to +25V MV range
                break;
            case state17:
                // setting: 12p5V or 25V, "CLOSED","CLOSED","off","X", "ON", "MI","X", "FV"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL disable, PMU enable, FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                // goto MI mode
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state18:
                // setting: 12p5V or 25V, "CLOSED","CLOSED","off","X", "ON", "MI","X", "FI"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL disable, PMU enable, FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto MI mode
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state19:
                // setting: 25V, "CLOSED","CLOSED","off","X", "ON", "MV","LP","FV"
                std::cout << "Transition to State# " << dState << std::endl;
                // 25V only
                // Connect DCL, connect PMU, DCL disable, PMU enable, FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                break;
            case state20:
                // setting: 25V, "CLOSED","CLOSED","off","X", "ON", "MV","LP","FI"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL disable, PMU enable, FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state21:
                // setting: 12p5V or 25V, "CLOSED","CLOSED","off","X", "ON", "MV","HP","FV"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL disable, PMU enable, FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto MV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                if (dState == state)
                    reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // for the 0V to +6.25V range
                else
                    reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // for the 0V to +25V MV range
                break;
            case state22:
                // setting: 12p5V or 25V, "CLOSED","CLOSED","off","X", "ON", "MV","HP","FI"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL disable, PMU enable, FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto MV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                if (dState == state)
                    reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                else
                    reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // for the 0V to +25V MV range
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE); 
                break;
            case state23:
                // setting: 12p5V or 25V, "CLOSED","CLOSED","ON", "AL","off","MV","LP", "X"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL enable, , AL, PMU disable
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD)); 
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // 0 for the -2V to +25V range
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                break;
            case state24:
                // setting: 25V, "CLOSED","CLOSED","ON", "AL","off","MV","LP","X"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL enable, AL, PMU disable
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD)); 
                break;
            case state25:
                // setting: 12p5V or 25V, "CLOSED","CLOSED","ON", "AL","off","MV","HP","X"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL enable, AL, PMU disable
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD)); 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                // goto MV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                if (dState == state)
                    reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
                else
                    reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // goto the 0V to +25V MV range
                break;
            case state26:
                // setting: 12p5V or 25V, "CLOSED","CLOSED","ON", "RL","off","MV","LP", "X"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL enable, RL, PMU disable
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // 0 for the -2V to +25V range
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD)); 
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((4 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 252K Ohms
                break;
            case state27:
                // setting: 25V, "CLOSED","CLOSED","ON", "RL","off","MV","LP","X"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL enable, RL, PMU disable
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD)); 
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((3 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 27K Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                break;
            case state28:
                // setting: 12p5V or 25V, "CLOSED","CLOSED","ON", "RL","off","MV","HP","X"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL enable, RL, PMU disable
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((2 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                // goto MV mode, HP
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                if (dState == state)
                    reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
                else
                    reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // goto the 0V to +25V MV range
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD)); 
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((2 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 3K Ohms
                break;
            case state29:
                // setting: 12p5V or 25V, "CLOSED","CLOSED","ON", "AL","ON", "MI","X", "FV"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL enable, AL, PMU enable, FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD)); 
                // goto MI mode
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state30:
                // setting: 12p5V or 25V, "CLOSED","CLOSED","ON", "AL","ON", "MI","X", "FI"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL enable, AL, PMU enable, FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD)); 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto MI mode
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | 0) ; // MI(0)
                break;
            case state31:
                // setting: 25V, "CLOSED","CLOSED","ON", "AL","ON", "MV","LP","FV"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL enable, AL, PMU enable, FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD)); 
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                break;
            case state32:
                // setting: 25V, "CLOSED","CLOSED","ON", "RL","ON", "MV","LP","FI"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL enable, RL, PMU enable, FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD)); 
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((1 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 350 Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                // goto the -2V to +25V MV range
                reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0);
                break;
            case state33:
                // setting: 12p5V or 25V, "CLOSED","CLOSED","ON", "RL","ON", "MV","HP","FV"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL enable, RL, PMU enable, FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                if (dState == state)
                    reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
                else
                    reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // goto the 0V to +25V MV range
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD)); 
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((0 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 50 Ohms
                break;
            case state34:
                // setting: 12p5V or 25V, "CLOSED","CLOSED","ON", "RL","ON", "MV","HP","FI"
                std::cout << "Transition to State# " << dState << std::endl;
                // Connect DCL, connect PMU, DCL enable, RL, PMU enable, FI mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT |
                    PE_DUT_CONNECT_DCL_LOAD_WE | ((2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET) & PE_DUT_CONNECT_DCL_LOAD)); 
                reg.write(PE_RLOAD, PE_RLOAD_VAL_WE | ((1 << PE_RLOAD_VAL_OFFSET) & PE_RLOAD_VAL)); // 350 Ohms
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                // goto MV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                if (dState == state)
                    reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
                else
                    reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // goto the 0V to +25V MV range
                break;
            default:
                break;
            }
            if (state >= 1 && state <= 34)
                setCurrRange(state, reg);
            appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
        }
    }

    void getStateResult(
        Core::HWContext& hwc,
        Core::Resource const &rsrc,
        int state,
        std::string const & instStateDclResLdS,
        TestState & readState,
        TestStateFW & readStateFW,
        TestStateHW & readStateHW,
        ExpectDacHW & expectDacHW)
    {
        Core::Register &reg(hwc.getRegister());
        int const chanId(rsrc.getInstrRelativeId());
        int const chanPmu(chanId%8);

        // read all registers
        int const dutConnReg (reg.read(PE_DUT_CONNECT));
        int const controlReg (reg.read(CONTROL));
        int const csrReg     (reg.read(PE_CSR));
        int const hwcfgReg   (reg.read(PE_HW_CFG));
        int const debug1Reg  (reg.read(PE_DEBUG1));
        int const adcRefReg  (reg.read(ADCREF_SW));
        int const cpm((controlReg & CONTROL_MODE) >> CONTROL_MODE_OFFSET);

        // get connect DCL
        int const dclConn((dutConnReg & PE_DUT_CONNECT_DCL_CONNECT) >> PE_DUT_CONNECT_DCL_CONNECT_OFFSET);
        readState.dclConnS = (dclConn == 0 ? "open" : "CLOSED");

        // get connect PMU
        int const pmuConn((dutConnReg & PE_DUT_CONNECT_PMU_CONNECT) >> PE_DUT_CONNECT_PMU_CONNECT_OFFSET);
        readState.pmuConnS = (pmuConn == 0 ? "open" : "CLOSED");

        // get DCL Load En and DCL Load Type
        int const dclLdEn((dutConnReg & PE_DUT_CONNECT_DCL_LOAD) >> PE_DUT_CONNECT_DCL_LOAD_OFFSET);
        readState.dclLdEnS = "X";
        readState.dclLdTypeS = "X";
        if (dclConn != 0) {
            if (dclLdEn == 0) {
                readState.dclLdEnS = "off";
            } else {
                readState.dclLdEnS = "ON";
                if (dclLdEn == 1)
                    readState.dclLdTypeS = "AL";
                else
                    readState.dclLdTypeS = "RL";
            }
        }

        // get PMU En, PMU Meas Type/Precision, Force Mode (FV or FI)
        int const pmuEn((dutConnReg & PE_DUT_CONNECT_PMU_CONNECT) >> PE_DUT_CONNECT_PMU_CONNECT_OFFSET);
        int const forceMode((dutConnReg & PE_DUT_CONNECT_PMU_EN) >> PE_DUT_CONNECT_PMU_EN_OFFSET);
        int const pmuMeasType((dutConnReg & PE_DUT_CONNECT_MEASURE) >> PE_DUT_CONNECT_MEASURE_OFFSET);
        int const mvHvRng((csrReg & PE_CSR_MV_HV_RNG) >> PE_CSR_MV_HV_RNG_OFFSET);
        readState.pmuEnS = "X";
        readState.pmuMeasTypeS = "X";
        readState.pmuMeasPrecS = "X";
        readState.forceModeS = "X";
        if (pmuConn != 0) {
            if (pmuMeasType == 0) {
                readState.pmuMeasTypeS = "MI";
            } else {
                readState.pmuMeasTypeS = "MV";
                if (cpm == 0) {
                    readState.pmuMeasPrecS = "HP";
                } else {
                    if (mvHvRng == 0)
                        readState.pmuMeasPrecS = "LP";
                    else
                        readState.pmuMeasPrecS = "HP";
                } 
            }
            if (pmuEn == 1) {
                readState.pmuEnS = "ON";
                if (forceMode == 1)
                    readState.forceModeS = "FV";
                else if (forceMode == 2)
                    readState.forceModeS = "FI";
            } else { // 0 or 2 is off
                readState.pmuEnS = "off";
            }
        }

        // get relay state Mt. Event
        int const rlyStateKPmu((hwcfgReg & PE_HW_CFG_K_PMU) >> PE_HW_CFG_K_PMU_OFFSET);
        readState.rlyStateKPmuS = (rlyStateKPmu == 0 ? "open" : "CLOSED");

        // get relay state ADC
        int const rlyStateKAdc((hwcfgReg & PE_HW_CFG_K_ADC) >> PE_HW_CFG_K_ADC_OFFSET);
        readState.rlyStateKAdcS = (rlyStateKAdc == 0 ? "open" : "CLOSED");

        // get instrument state DCL Active Load, DCL Resistive Load, and PMU (background or foreground)
        int const foreGround((debug1Reg & PE_DEBUG1_FOREGROUND) >> PE_DEBUG1_FOREGROUND_OFFSET);
        readState.instStateDclActLdS = "bg";
        readState.instStateDclResLdS = "bg";
        readState.instStatePmuS = "bg";
        if (foreGround == 1)
            readState.instStateDclResLdS = "FG";
        else if (foreGround == 2)
            readState.instStateDclActLdS = "FG";
        else if (foreGround == 3)
            readState.instStatePmuS = "FG";

        // figure the state from the input parameters read from hardware
        readState.state = 0; // initialize to an unknown state number
        for (int stateIdx(0); stateIdx < numOfStates; ++stateIdx) {
            TestState const ts(testStates[stateIdx]);
            if (ts.dclConnS == readState.dclConnS && ts.pmuConnS == readState.pmuConnS &&
                ts.dclLdEnS == readState.dclLdEnS && ts.dclLdTypeS == readState.dclLdTypeS &&
                ts.pmuEnS == readState.pmuEnS && ts.pmuMeasTypeS == readState.pmuMeasTypeS &&
                ts.pmuMeasPrecS == readState.pmuMeasPrecS && ts.forceModeS == readState.forceModeS)
            {
                // found the row that has all input parameters matched between testState and readState
                readState.state = ts.state;
                break;
            }
        }

        // state23 and state24 are identical
        if ((state == state24 && readState.state == state23) || (state == state23 && readState.state == state24))
            readState.state = state;
        // state26 and state27 are identical
        if ((state == state27 && readState.state == state26) || (state == state26 && readState.state == state27))
            readState.state = state;
        
        // fill in the read state  fields for firmware
        readStateFW.state = readState.state;
        readStateFW.kPMUS = std::to_string(rlyStateKPmu);
        readStateFW.kADCS = std::to_string(rlyStateKAdc);
        
        // get gndDGS
        int const gndDGS((adcRefReg & ADCREF_SW_GND_DGS) >> ADCREF_SW_GND_DGS_OFFSET);
        readStateFW.gndDGS = std::to_string(gndDGS);
        
        // get hRng
        int const hRng((adcRefReg & ADCREF_SW_HRNG) >> ADCREF_SW_HRNG_OFFSET);
        readStateFW.hRngS = "*1";//std::to_string(hRng);
        
        // get SoftSpan
        readStateFW.softSpanS = "111";
        
        // get MON-OE
        int const monOe((hwcfgReg & PE_HW_CFG_MON_OE) >> PE_HW_CFG_MON_OE_OFFSET);
        readStateFW.monOeS = std::to_string(monOe);
        
        // get MON-SHIFT
        int const monShift((hwcfgReg & PE_HW_CFG_MON_SHFT) >> PE_HW_CFG_MON_SHFT_OFFSET);
        readStateFW.monShiftS = "X";
        if (monOe != 0)
        {
            readStateFW.monShiftS = ((monShift  == 0) ? "1010=+2.5V" : "1111=+5.0V");
        }
        
        // get MON-SCALE
        int const monScale((hwcfgReg & PE_HW_CFG_MON_SCALE) >> PE_HW_CFG_MON_SCALE_OFFSET);
        readStateFW.monScaleS = "X";
        if (monOe != 0)
        {
            readStateFW.monScaleS = ((monScale == 0) ? "011=0.5" : "110=4");
        }
        
        // get SEL-VPOS
        int const selVPos((hwcfgReg & PE_HW_CFG_SEL_VPOS) >> PE_HW_CFG_SEL_VPOS_OFFSET);
        readStateFW.selVPosS = "X";
        if (monOe != 0)
        {
            if (selVPos == 0)
                readStateFW.selVPosS = "GND";
            else if (selVPos == 1)
                readStateFW.selVPosS = "001=DOUT";
            else if (selVPos == 2)
                readStateFW.selVPosS = "Diag";
            else if (selVPos == 3)
                readStateFW.selVPosS = "MI0";
            else if (selVPos == 4)
                readStateFW.selVPosS = "MI1";
            else if (selVPos == 5)
                readStateFW.selVPosS = "MI2";
            else if (selVPos == 6)
                readStateFW.selVPosS = "MI3";
            else if (selVPos == 7)
                readStateFW.selVPosS = "MI4";
        }
        
        // get SEL-VNEG
        int const selVNeg((hwcfgReg & PE_HW_CFG_SEL_VNEG) >> PE_HW_CFG_SEL_VNEG_OFFSET);
        readStateFW.selVNegS = "X";
        if (monOe != 0)
        {
            if (selVNeg == 1)
                readStateFW.selVNegS = "01=DOUT";
            else if (selVNeg == 3)
                readStateFW.selVNegS = "11=DG";
        }
        
        // get SEL-FB
        int const selFB((hwcfgReg & PE_HW_CFG_SEL_FB) >> PE_HW_CFG_SEL_FB_OFFSET);
        readStateFW.selFBS = "X";
        if (selFB == 0)
            readStateFW.selFBS = "0=FV";
        else if (selFB == 1)
            readStateFW.selFBS = "1=Load";
        else if (selFB == 2)
            readStateFW.selFBS = "2=DOUT";
           
        // get IRx 
        int const iRx((hwcfgReg & PE_HW_CFG_IRX) >> PE_HW_CFG_IRX_OFFSET);
        readStateFW.iRxS = "X";
        if (iRx == 0)
            readStateFW.iRxS = instStateDclResLdS == "FG" ? "252K Ohms" : "4uA";
        else if (iRx == 1)
            readStateFW.iRxS = instStateDclResLdS == "FG" ? "27K Ohms"  : "40uA";
        else if (iRx == 2)
            readStateFW.iRxS = instStateDclResLdS == "FG" ? "3K Ohms"   : "400uA";
        else if (iRx == 3)
            readStateFW.iRxS = instStateDclResLdS == "FG" ? "350 Ohms"  : "4mA";
        else if (iRx == 4)
            readStateFW.iRxS = instStateDclResLdS == "FG" ? "50 Ohms"   : "24mA";
            
        // get I-En
        int const iEn((hwcfgReg & PE_HW_CFG_I_EN) >> PE_HW_CFG_I_EN_OFFSET);
        readStateFW.iEnS = std::to_string(iEn);
        
        // get CPU-EN
        int const cpuEn((hwcfgReg & PE_HW_CFG_CPU_EN) >> PE_HW_CFG_CPU_EN_OFFSET);
        readStateFW.cpuEnS = std::to_string(cpuEn);
        
        // get FV0
        int const fV0((hwcfgReg & PE_HW_CFG_FV0) >> PE_HW_CFG_FV0_OFFSET);
        readStateFW.fV0S = "X";
        int fV0Reg(0);
        if (fV0 == 1) {
            readStateFW.fV0S = "FV";
            fV0Reg = reg.read(PE_FV_COR) & PE_FV_COR_VAL;
        } else if (fV0 == 2) {
            readStateFW.fV0S = "VCH";
            fV0Reg = reg.read(PE_VCH_COR) & PE_VCH_COR_VAL;
        } else if (fV0 == 3) {
            readStateFW.fV0S = "VCL";
            fV0Reg = reg.read(PE_VCL_COR) & PE_VCL_COR_VAL;
        } else if (fV0 == 4) {
            readStateFW.fV0S = "VREF";
            fV0Reg = reg.read(PE_VREF_COR) & PE_VREF_COR_VAL;
        }
        std::ostringstream fV0RegSs;
        fV0RegSs << "0x" << std::hex << fV0Reg;
        expectDacHW.fV0S = fV0RegSs.str();
 
        // get IOH-Isink
        int const iohISink((hwcfgReg & PE_HW_CFG_ISINK) >> PE_HW_CFG_ISINK_OFFSET);
        readStateFW.iohISinkS = "X";
        int iohISinkReg(0);
        if (iohISink == 1) {
            readStateFW.iohISinkS = "FI";
            int const fiReg(reg.read(PE_FI_REF));
            double const fiVal(convertSignInt2Double(fiReg, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
            if (fiVal < 0.0)
                iohISinkReg = reg.read(PE_FIH_COR) & PE_FIH_COR_VAL;
            else
                iohISinkReg = reg.read(PE_FIL_COR) & PE_FIL_COR_VAL;
        } else if (iohISink == 2) {
            readStateFW.iohISinkS = "ICLAMPL";
            iohISinkReg = reg.read(PE_ICLAMPL_COR) & PE_ICLAMPL_COR_VAL;
        } else if (iohISink == 3) {
            readStateFW.iohISinkS = "ISINK";
            iohISinkReg = reg.read(PE_ISINK_COR) & PE_ISINK_COR_VAL;
        } else if (iohISink == 4) {
            readStateFW.iohISinkS = "RLOADI";
            iohISinkReg = reg.read(PE_RLOADIL_COR) & PE_RLOADIL_COR_VAL;
        }
        std::ostringstream iohISinkRegSs;
        iohISinkRegSs << "0x" << std::hex << iohISinkReg;
        expectDacHW.iohISinkS = iohISinkRegSs.str();
          
        // get IOL-Isource  
        int const iolISource((hwcfgReg & PE_HW_CFG_ISOURCE) >> PE_HW_CFG_ISOURCE_OFFSET);
        readStateFW.iolISourceS = "X";
        int iolISourceReg(0);
        if (iolISource == 1) {
            readStateFW.iolISourceS = "FI";
            int const fiReg(reg.read(PE_FI_REF));
            double const fiVal(convertSignInt2Double(fiReg, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
            if (fiVal >= 0.0)
                iolISourceReg = reg.read(PE_FIH_COR) & PE_FIH_COR_VAL;
            else
                iolISourceReg = reg.read(PE_FIL_COR) & PE_FIL_COR_VAL;
        } else if (iolISource == 2) {
            readStateFW.iolISourceS = "ICLAMPH";
            iolISourceReg = reg.read(PE_ICLAMPH_COR) & PE_ICLAMPH_COR_VAL;
        } else if (iolISource == 3) {
            readStateFW.iolISourceS = "ISOURCE";
            iolISourceReg = reg.read(PE_ISOURCE_COR) & PE_ISOURCE_COR_VAL;
        } else if (iolISource == 4) {
            readStateFW.iolISourceS = "RLOADI";
            iolISourceReg = reg.read(PE_RLOADIH_COR) & PE_RLOADIH_COR_VAL;
        }
        std::ostringstream iolISourceRegSs;
        iolISourceRegSs << "0x" << std::hex << iolISourceReg;
        expectDacHW.iolISourceS = iolISourceRegSs.str();

        // fill in the read state  fields for hardware
        readStateHW.state = readState.state;

        // get MON-OE
        //                                      regBit        dacFunc rsrcAddr rBitShift, mask
        int const monOeHW(readPmu(reg, chanPmu, PMU_REGISTER, 0,      3,       9,         0x1));
        readStateHW.monOeS = std::to_string(monOeHW);

        // get MON-SHIFT
        //                                         regBit        dacFunc rsrcAddr rBitShift, mask
        int const monShiftHW(readPmu(reg, chanPmu, PMU_REGISTER, 0,      3,       4,         0xF));
        std::ostringstream monShiftHWSs;
        monShiftHWSs << "0x" << std::hex << monShiftHW;
        readStateHW.monShiftS = monShiftHWSs.str();
        if (monOeHW != 0) {
            if (monShiftHW == 0)
                readStateHW.monShiftS = "0000=-2.5V";
            else if (monShiftHW == 1)
                readStateHW.monShiftS = "0001=-2V";
            else if (monShiftHW == 10)
                readStateHW.monShiftS = "1010=+2.5V";
            else if (monShiftHW == 14)
                readStateHW.monShiftS = "1110=+4.5V";
            else if (monShiftHW == 15)
                readStateHW.monShiftS = "1111=+5.0V";
        }

        // get MON-SCALE
        //                                         regBit        dacFunc rsrcAddr rBitShift, mask
        int const monScaleHW(readPmu(reg, chanPmu, PMU_REGISTER, 0,      3,       0,         0x7));
        readStateHW.monScaleS = "X";
        if (monOeHW != 0) {
            if (monScaleHW == 0)
                readStateHW.monScaleS = "000=0.0625";
            else if (monScaleHW == 1)
                readStateHW.monScaleS = "001=0.125";
            else if (monScaleHW == 2)
                readStateHW.monScaleS = "010=0.025";
            else if (monScaleHW == 3)
                readStateHW.monScaleS = "011=0.5";
            else if (monScaleHW == 4)
                readStateHW.monScaleS = "011=1";
            else if (monScaleHW == 5)
                readStateHW.monScaleS = "101=2";
            else if (monScaleHW == 6)
                readStateHW.monScaleS = "110=4";
            else if (monScaleHW == 7)
                readStateHW.monScaleS = "111=8";
        }

        // get SEL-VPOS
        //                                        regBit        dacFunc rsrcAddr rBitShift, mask
        int const selVPosHW(readPmu(reg, chanPmu, PMU_REGISTER, 0,      4,       4,         0x7));
        readStateHW.selVPosS = "X";
        if (monOeHW != 0) {
            if (selVPosHW == 0)
                readStateHW.selVPosS = "GND";
            else if (selVPosHW == 1)
                readStateHW.selVPosS = "001=DOUT";
            else if (selVPosHW == 2)
                readStateHW.selVPosS = "Diag";
            else if (selVPosHW == 3)
                readStateHW.selVPosS = "MI0";
            else if (selVPosHW == 4)
                readStateHW.selVPosS = "MI1";
            else if (selVPosHW == 5)
                readStateHW.selVPosS = "MI2";
            else if (selVPosHW == 6)
                readStateHW.selVPosS = "MI3";
            else if (selVPosHW == 7)
                readStateHW.selVPosS = "MI4";
        }

        // get SEL-VNEG
        //                                        regBit        dacFunc rsrcAddr rBitShift, mask
        int const selVNegHW(readPmu(reg, chanPmu, PMU_REGISTER, 0,      4,       0,         0x3));
        readStateHW.selVNegS = "X";
        if (monOeHW != 0) {
            if (selVNegHW == 0)
                readStateHW.selVNegS = "00=GND";
            else if (selVNegHW == 1)
                readStateHW.selVNegS = "01=DOUT";
            else if (selVNegHW == 2)
                readStateHW.selVNegS = "10=VLOAD";
            else if (selVNegHW == 3)
                readStateHW.selVNegS = "11=DG";
        }

        // get SEL-FB
        //                                      regBit        dacFunc rsrcAddr rBitShift, mask
        int const selFbHW(readPmu(reg, chanPmu, PMU_REGISTER, 0,      0,       2,         0x3));
        readStateHW.selFBS = "X";
        if (selFbHW == 0)
            readStateHW.selFBS = "0=FV";
        else if (selFbHW == 1)
            readStateHW.selFBS = "1=Load"; // 1=VLOAD
        else if (selFbHW == 2)
            readStateHW.selFBS = "2=DOUT";
        else if (selFbHW == 3)
            readStateHW.selFBS = "3=EXSEN";

        // get IRx 
        //                                    regBit        dacFunc rsrcAddr rBitShift, mask
        int const iRxHW(readPmu(reg, chanPmu, PMU_REGISTER, 0,      2,       0,         0x1F));
        std::ostringstream iRxHWSs;
        iRxHWSs << "0x" << std::hex << iRxHW;
        readStateHW.iRxS = iRxHWSs.str();
        if (iRxHW == 1)
            readStateHW.iRxS = instStateDclResLdS == "FG" ? "252K Ohms" : "4uA";
        if (iRxHW == 2)
            readStateHW.iRxS = instStateDclResLdS == "FG" ? "27K Ohms"  : "40uA";
        if (iRxHW == 4)
            readStateHW.iRxS = instStateDclResLdS == "FG" ? "3K Ohms"   : "400uA";
        if (iRxHW == 8)
            readStateHW.iRxS = instStateDclResLdS == "FG" ? "350 Ohms"  : "4mA";
        if (iRxHW == 16)
            readStateHW.iRxS = instStateDclResLdS == "FG" ? "50 Ohms"   : "24mA";

        // get I-En
        //                                    regBit        dacFunc rsrcAddr rBitShift, mask
        int const iEnHW(readPmu(reg, chanPmu, PMU_REGISTER, 0,      1,       7,         0x1));
        readStateHW.iEnS = std::to_string(iEnHW);

        // get CPU-EN
        //                                      regBit        dacFunc rsrcAddr rBitShift, mask
        int const cpuEnHW(readPmu(reg, chanPmu, PMU_REGISTER, 0,      0,       9,         0x1));
        readStateHW.cpuEnS = std::to_string(cpuEnHW);

        // get FV0
        //                                    regBit   dacFunc rsrcAddr rBitShift, mask
        int const fV0HW(readPmu(reg, chanPmu, PMU_RAM, 0,      0,       0,         0xFFFF));
        std::ostringstream fV0HWSs;
        fV0HWSs << "0x" << std::hex << fV0HW;
        readStateHW.fV0S = fV0HWSs.str();

        // get IOH-Isink
        //                                         regBit   dacFunc rsrcAddr rBitShift, mask
        int const iohISinkHW(readPmu(reg, chanPmu, PMU_RAM, 0,      3,       0,         0xFFFF));
        std::ostringstream iohISinkHWSs;
        iohISinkHWSs << "0x" << std::hex << iohISinkHW;
        readStateHW.iohISinkS = iohISinkHWSs.str();

        // get IOL-Isource
        //                                           regBit   dacFunc rsrcAddr rBitShift, mask
        int const iolISourceHW(readPmu(reg, chanPmu, PMU_RAM, 0,      2,       0,         0xFFFF));
        std::ostringstream iolISourceHWSs;
        iolISourceHWSs << "0x" << std::hex << iolISourceHW;
        readStateHW.iolISourceS = iolISourceHWSs.str();
    }

    void printInputError(double dState, Core::Resource const &rsrc, TestState const &testState, TestState const &readState)
    {
        std::cout << "Incorrect Input Conditions on State# " << dState
            << ", Chan=" << (rsrc.getInstrRelativeId() + 1)
            << ", Rsrc=" << rsrc
            << std::endl;
        std::cout << "Expect: state=" << testState.state
            << ", DclConn=" << testState.dclConnS
            << ", PmuConn=" << testState.pmuConnS
            << ", DclLdEn=" << testState.dclLdEnS
            << ", DclLdType=" << testState.dclLdTypeS
            << ", PmuEn=" << testState.pmuEnS
            << ", PmuMeasType=" << testState.pmuMeasTypeS
            << ", PmuMeasPrec=" << testState.pmuMeasPrecS
            << ", ForceMode=" << testState.forceModeS
            << std::endl;
        std::cout << "Read:   state=" << readState.state
            << ", DclConn=" << readState.dclConnS
            << ", PmuConn=" << readState.pmuConnS
            << ", DclLdEn=" << readState.dclLdEnS
            << ", DclLdType=" << readState.dclLdTypeS
            << ", PmuEn=" << readState.pmuEnS
            << ", pmuMeasType=" << readState.pmuMeasTypeS
            << ", pmuMeasPrec=" << readState.pmuMeasPrecS
            << ", ForceMode=" << readState.forceModeS
            << std::endl;
    }

    void printOutputError(double dState, Core::Resource const &rsrc, TestState const &testState, TestState const &readState)
    {
        std::cout << "Incorrect Output Results on State# " << dState
            << ", Chan=" << (rsrc.getInstrRelativeId() + 1)
            << ", Rsrc=" << rsrc
            << std::endl;
        std::cout << "Expect: state=" << testState.state
            << ", KPmu=" << testState.rlyStateKPmuS
            << ", KAdc=" << testState.rlyStateKAdcS
            << ", DclActLd=" << testState.instStateDclActLdS
            << ", DclResLd=" << testState.instStateDclResLdS
            << ", Pmu=" << testState.instStatePmuS
            << std::endl;
        std::cout << "Read:   state=" << readState.state
            << ", KPmu=" << readState.rlyStateKPmuS
            << ", KAdc=" << readState.rlyStateKAdcS
            << ", DclActLd=" << readState.instStateDclActLdS
            << ", DclResLd=" << readState.instStateDclResLdS
            << ", Pmu=" << readState.instStatePmuS
            << std::endl;
     } 
     
     void printFWRegBitError(
         double dState,
         Core::Resource const &rsrc,
         TestState const & testState,
         TestStateFW const &testStateFW,
         TestStateFW const &readStateFW)
     {
        std::cout << "Incorrect Firmware Register Bit Setting Results on State# " << dState
            << ", Chan=" << (rsrc.getInstrRelativeId() + 1)
            << ", Rsrc=" << rsrc
            << std::endl;
        std::cout << "Expect: state=" << setw(2) << testStateFW.state
            << ", GND_DGS=" << testStateFW.gndDGS
            << ", HRNG=" << testStateFW.hRngS
            << ", K_PMU=" << testStateFW.kPMUS
            << ", K_ADC=" << testStateFW.kADCS
            << ", SoftSpan=" << testStateFW.softSpanS
            << ", MON-OE=" << testStateFW.monOeS
            << ", MON-Shift=" << setw(10) << testStateFW.monShiftS
            << ", MON-Scale=" << setw(6) << testStateFW.monScaleS
            << ", SEL-VPos=" << setw(8) << testStateFW.selVPosS
            << ", SEL-VNeg=" << setw(7) << testStateFW.selVNegS
            << ", SEL-FB=" << setw(6) << testStateFW.selFBS
            << ", IRx=" << (testState.instStateDclResLdS == "FG" ? setw(9) : setw(5))
            << (testState.instStateDclResLdS == "FG" ? (testState.rLoadInS) : (testStateFW.iRxS))
            << ", I-En=" << testStateFW.iEnS
            << ", CPU-En=" << testStateFW.cpuEnS
            << ", FV0=" << setw(6) << testStateFW.fV0S
            << ", IOH-ISink="  << setw(7) << testStateFW.iohISinkS
            << ", IOL-ISource=" << setw(7) << testStateFW.iolISourceS
            << std::endl;
        std::cout << "Read:   state=" << setw(2) << readStateFW.state
            << ", GND_DGS=" << readStateFW.gndDGS
            << ", HRNG=" << readStateFW.hRngS
            << ", K_PMU=" << readStateFW.kPMUS
            << ", K_ADC=" << readStateFW.kADCS
            << ", SoftSpan=" << readStateFW.softSpanS
            << ", MON-OE=" << readStateFW.monOeS
            << ", MON-Shift=" << setw(10) << readStateFW.monShiftS
            << ", MON-Scale=" << setw(6) << readStateFW.monScaleS
            << ", SEL-VPos=" << setw(8) << readStateFW.selVPosS
            << ", SEL-VNeg=" << setw(7) << readStateFW.selVNegS
            << ", SEL-FB=" << setw(6) << readStateFW.selFBS
            << ", IRx=" << (testState.instStateDclResLdS == "FG" ? setw(9) : setw(5))
            << readStateFW.iRxS
            << ", I-En=" << readStateFW.iEnS
            << ", CPU-En=" << readStateFW.cpuEnS
            << ", FV0=" << setw(6) << readStateFW.fV0S
            << ", IOH-ISink="  << setw(7) << readStateFW.iohISinkS
            << ", IOL-ISource=" << setw(7) << readStateFW.iolISourceS
            << std::endl;
     }

     void printHWRegBitError(
         double dState,
         Core::Resource const &rsrc,
         TestState const &testState,
         TestStateHW const &testStateHW,
         TestStateHW const &readStateHW,
         ExpectDacHW & expectDacHW)
     {
        std::cout << "Incorrect Hardware Register Bit Setting Results on State# " << dState
            << ", Chan=" << (rsrc.getInstrRelativeId() + 1)
            << ", Rsrc=" << rsrc
            << std::endl;
        std::cout << "Expect: state=" << setw(2) << testStateHW.state
            << ", MON-OE=" << testStateHW.monOeS
            << ", MON-Shift=" << setw(10) << testStateHW.monShiftS
            << ", MON-Scale=" << setw(6) << testStateHW.monScaleS
            << ", SEL-VPos=" << setw(8) << testStateHW.selVPosS
            << ", SEL-VNeg=" << setw(7) << testStateHW.selVNegS
            << ", SEL-FB=" << setw(6) << testStateHW.selFBS
            << ", IRx=" << (testState.instStateDclResLdS == "FG" ? setw(9) : setw(5))
            << (testState.instStateDclResLdS == "FG" ? (testState.rLoadInS) : (testStateHW.iRxS))
            << ", I-En=" << testStateHW.iEnS
            << ", CPU-En=" << testStateHW.cpuEnS
            << ", FV0=" << setw(6) << expectDacHW.fV0S
            << ", IOH-ISink="  << setw(7) << expectDacHW.iohISinkS
            << ", IOL-ISource=" << setw(7) << expectDacHW.iolISourceS
            << std::endl;
        std::cout << "Read:   state=" << setw(2) << readStateHW.state
            << ", MON-OE=" << readStateHW.monOeS
            << ", MON-Shift=" << setw(10) << readStateHW.monShiftS
            << ", MON-Scale=" << setw(6) << readStateHW.monScaleS
            << ", SEL-VPos=" << setw(8) << readStateHW.selVPosS
            << ", SEL-VNeg=" << setw(7) << readStateHW.selVNegS
            << ", SEL-FB=" << setw(6) << readStateHW.selFBS
            << ", IRx=" << (testState.instStateDclResLdS == "FG" ? setw(9) : setw(5))
            << readStateHW.iRxS
            << ", I-En=" << readStateHW.iEnS
            << ", CPU-En=" << readStateHW.cpuEnS
            << ", FV0=" << setw(6) << readStateHW.fV0S
            << ", IOH-ISink="  << setw(7) << readStateHW.iohISinkS
            << ", IOL-ISource=" << setw(7) << readStateHW.iolISourceS
            << std::endl;
     }

     bool checkIrxErrorOnFw(TestState const & testState, TestStateFW const & testStateFW, TestStateFW const & readStateFW)
     {
         bool error(false); 
         if (testState.instStatePmuS == "FG") {
             if (testStateFW.iRxS != readStateFW.iRxS && testStateFW.iRxS != "X" && testState.currRangeInS != "X")
                 error = true;
         } else if (testState.instStateDclActLdS == "FG") {
             if (readStateFW.iRxS != "4mA")
                 error = true; 
         } else if (testState.instStateDclResLdS == "FG") {
             if (testState.rLoadInS != readStateFW.iRxS)
                 error = true;
             else if (testState.rLoadInS != readStateFW.iRxS)
                 error = true;
             else if (testState.rLoadInS != readStateFW.iRxS)
                 error = true;
             else if (testState.rLoadInS != readStateFW.iRxS)
                 error = true;
             else if (testState.rLoadInS != readStateFW.iRxS)
                 error = true;
         }
         return error;
     }

     bool checkIrxErrorOnHw(TestState const & testState, TestStateHW const & testStateHW, TestStateHW const & readStateHW)
     {
         bool error(false); 
         if (testState.instStatePmuS == "FG") {
             if (testStateHW.iRxS != readStateHW.iRxS && testStateHW.iRxS != "X" && testState.currRangeInS != "X")
                 error = true;
         } else if (testState.instStateDclActLdS == "FG") {
             if (readStateHW.iRxS != "4mA")
                 error = true; 
         } else if (testState.instStateDclResLdS == "FG") {
             if (testState.rLoadInS != readStateHW.iRxS)
                 error = true;
             else if (testState.rLoadInS != readStateHW.iRxS)
                 error = true;
             else if (testState.rLoadInS != readStateHW.iRxS)
                 error = true;
             else if (testState.rLoadInS != readStateHW.iRxS)
                 error = true;
             else if (testState.rLoadInS != readStateHW.iRxS)
                 error = true;
         }
         return error;
     }

}; // name space

//--------------------------------------------------------------------------------
// This section has the 12p5V and 25V compliance mode tests
//--------------------------------------------------------------------------------

#if ENABLE_SequentialStatesCpm12p5V
// Test the firmware state machine with sequential transitions on compliance mode (12p5V)
TEST(SequentialStatesCpm12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    // run on tester only

    PinML pins(isButTrace() ? "pin1" : "pgAll");
    CHECK(pins.Valid());
    utl_IPinML iPins = UTL_GetInternalPinML(pins);

    // states 2 and 14 (FNMI) are not supported starting from firmware 3.4.1
    std::set<int> verifiedStates =
        {1,3,4,5,6,7,8,9,10,11,12,13,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34};
    // States for the MV LP (Low Precision): 3,7,8,15,19,20,23,24,26,27,31,32
    std::vector<int> sequentialStates =
        {1,4,5,6,9,10,11,12,13,16,17,18,21,22,25,28,29,30,33,34};

    RuntimeManager &runtimeManager(RuntimeManager::Reference());
    // initialize to the default compliance mode
    if (runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V))
        VI.Initialize(pins);

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    for (int fwIdx(0); fwIdx < 2; ++fwIdx) {
        int const seqSize(sequentialStates.size());
        int idx(fwIdx==0 ? 0 : (seqSize-1));
        for (; (fwIdx == 0 ? (idx < seqSize) : (idx >= 0)); (fwIdx == 0 ? ++idx : --idx)) {
            int const stateIdx(sequentialStates[idx] - 1);
            TestState const & testState(testStates[stateIdx]);
            TestStateFW const & testStateFW(testStatesFW[stateIdx]);
            TestStateHW const & testStateHW(testStatesHW[stateIdx]);
            int const state(testState.state);

            if (fwIdx == 0)
                forwardSequentialStateCpm12p5V(pins, state);
            else
                backwardSequentialStateCpm12p5V(pins, state);

            waitForSettling(pins, "PE_BUSY");

            std::stringstream stateS;
            stateS << "State# ";
            stateS << state;
            Breakpoint(stateS.str().c_str());

            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.DisableInvalidPins();
            for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
                Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
                // Push resource into the context for access.
                Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                reg.setResource(rsrc.getFirstResourceItem());

                TestState readState;
                TestStateFW readStateFW;
                TestStateHW readStateHW;
                ExpectDacHW expectDacHW;
                getStateResult(hwc, rsrc, state, testState.instStateDclResLdS, readState, readStateFW, readStateHW, expectDacHW);

                // cannot check the results in simulator
                if (hwc.isSimMode())
                    continue;

                // check input conditions
                if (state != readState.state)
                    printInputError(state, rsrc, testState, readState);
                CHECK_EQUAL(state, readState.state);

                // check output results
                if (verifiedStates.count(state)) {
                    bool outputError(false);
                    if (testState.rlyStateKPmuS != readState.rlyStateKPmuS ||
                        testState.rlyStateKAdcS != readState.rlyStateKAdcS ||
                        testState.instStateDclActLdS != readState.instStateDclActLdS ||
                        testState.instStateDclResLdS != readState.instStateDclResLdS ||
                        testState.instStatePmuS != readState.instStatePmuS)
                    {
                        printOutputError(state, rsrc, testState, readState);
                        outputError = true;
                    }
                    CHECK_EQUAL(false, outputError);
                    
                    // check FW reg results
                    bool regBitErrorFW(false);
                    if ((testStateFW.gndDGS      != readStateFW.gndDGS      && testStateFW.gndDGS      != "X") ||
                        (testStateFW.hRngS       != readStateFW.hRngS       && testStateFW.hRngS       != "X") ||
                        (testStateFW.kPMUS       != readStateFW.kPMUS       && testStateFW.kPMUS       != "X") ||
                        (testStateFW.kADCS       != readStateFW.kADCS       && testStateFW.kADCS       != "X") ||
                        (testStateFW.softSpanS   != readStateFW.softSpanS   && testStateFW.softSpanS   != "X") ||
                        (testStateFW.monOeS      != readStateFW.monOeS      && testStateFW.monOeS      != "X") ||
                        (testStateFW.monShiftS   != readStateFW.monShiftS   && testStateFW.monShiftS   != "X") ||
                        (testStateFW.monScaleS   != readStateFW.monScaleS   && testStateFW.monScaleS   != "X") ||
                        (testStateFW.selVPosS    != readStateFW.selVPosS    && testStateFW.selVPosS    != "X") ||
                        (testStateFW.selVNegS    != readStateFW.selVNegS    && testStateFW.selVNegS    != "X") ||
                        (testStateFW.selFBS      != readStateFW.selFBS      && testStateFW.selFBS      != "X") ||
                        (checkIrxErrorOnFw(testState, testStateFW, readStateFW)                              ) ||
                        (testStateFW.iEnS        != readStateFW.iEnS        && testStateFW.iEnS        != "X") ||
                        (testStateFW.cpuEnS      != readStateFW.cpuEnS      && testStateFW.cpuEnS      != "X") ||
                        (testStateFW.fV0S        != readStateFW.fV0S        && testStateFW.fV0S        != "X") ||
                        (testStateFW.iohISinkS   != readStateFW.iohISinkS   && testStateFW.iohISinkS   != "X") ||
                        (testStateFW.iolISourceS != readStateFW.iolISourceS && testStateFW.iolISourceS != "X") )
                    {
                        printFWRegBitError(state, rsrc, testState, testStateFW, readStateFW);
                        regBitErrorFW = true;
                    }
                    CHECK_EQUAL(false, regBitErrorFW);

                    // check HW reg results
                    bool regBitErrorHW(false);
                    if ((testStateHW.monOeS      != readStateHW.monOeS      && testStateHW.monOeS      != "X") ||
                        (testStateHW.monShiftS   != readStateHW.monShiftS   && testStateHW.monShiftS   != "X") ||
                        (testStateHW.monScaleS   != readStateHW.monScaleS   && testStateHW.monScaleS   != "X") ||
                        (testStateHW.selVPosS    != readStateHW.selVPosS    && testStateHW.selVPosS    != "X") ||
                        (testStateHW.selVNegS    != readStateHW.selVNegS    && testStateHW.selVNegS    != "X") ||
                        (testStateHW.selFBS      != readStateHW.selFBS      && testStateHW.selFBS      != "X") ||
                        (checkIrxErrorOnHw(testState, testStateHW, readStateHW)                              ) ||
                        (testStateHW.iEnS        != readStateHW.iEnS        && testStateHW.iEnS        != "X") ||
                        (testStateHW.cpuEnS      != readStateHW.cpuEnS      && testStateHW.cpuEnS      != "X") ||
                        (expectDacHW.fV0S        != readStateHW.fV0S        && testStateHW.fV0S        != "X") ||
                        (expectDacHW.iohISinkS   != readStateHW.iohISinkS   && testStateHW.iohISinkS   != "X") ||
                        (expectDacHW.iolISourceS != readStateHW.iolISourceS && testStateHW.iolISourceS != "X") )
                    {
                        printHWRegBitError(state, rsrc, testState, testStateHW, readStateHW, expectDacHW);
                        regBitErrorHW = true;
                    }
                    CHECK_EQUAL(false, regBitErrorHW);
                }
            }
        }
    }
    // restore back to default compliance mode
    if (runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V))
        VI.Initialize(pins);
}
#endif

#if ENABLE_SequentialStatesCpm25V
// Test the firmware state machine with sequential transitions on compliance mode (25V)
TEST(SequentialStatesCpm25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on tester only

    PinML pins(isButTrace() ? "pin1" : "pgAll");
    CHECK(pins.Valid());
    utl_IPinML iPins = UTL_GetInternalPinML(pins);

    // states 2 and 14 (FNMI) are not supported starting from firmware 3.4.1
    std::set<int> verifiedStates =
        {1,3,4,5,6,7,8,9,10,11,12,13,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34};
    std::vector<int> sequentialStates =
        {1,3,4,5,6,7,8,9,10,11,12,13,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34};

    RuntimeManager &runtimeManager(RuntimeManager::Reference());
    // initialize to the default compliance mode
    if (runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_25V))
        VI.Initialize(pins);

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    for (int fwIdx(0); fwIdx < 2; ++fwIdx) {
        int const seqSize(sequentialStates.size());
        int idx(fwIdx==0 ? 0 : (seqSize-1));
        for (; (fwIdx == 0 ? (idx < seqSize) : (idx >= 0)); (fwIdx == 0 ? ++idx : --idx)) {
            int const stateIdx(sequentialStates[idx] - 1);
            TestState const & testState(testStates[stateIdx]);
            TestStateFW const & testStateFW(testStatesFW[stateIdx]);
            TestStateHW const & testStateHW(testStatesHW[stateIdx]);
            int const state(testState.state);

            if (fwIdx == 0)
                forwardSequentialStateCpm25V(pins, state);
            else
                backwardSequentialStateCpm25V(pins, state);

            waitForSettling(pins, "PE_BUSY");

            std::stringstream stateS;
            stateS << "State# ";
            stateS << state;
            Breakpoint(stateS.str().c_str());

            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.DisableInvalidPins();
            for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
                Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
                // Push resource into the context for access.
                Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                reg.setResource(rsrc.getFirstResourceItem());

                TestState readState;
                TestStateFW readStateFW;
                TestStateHW readStateHW;
                ExpectDacHW expectDacHW;
                getStateResult(hwc, rsrc, state, testState.instStateDclResLdS, readState, readStateFW, readStateHW, expectDacHW);

                // cannot check the results in simulator
                if (hwc.isSimMode())
                    continue;

                // check input conditions
                if (state != readState.state)
                    printInputError(state, rsrc, testState, readState);
                CHECK_EQUAL(state, readState.state);

                // check output results
                bool outputError(false);
                if (verifiedStates.count(state)) {
                    if (testState.rlyStateKPmuS != readState.rlyStateKPmuS ||
                        testState.rlyStateKAdcS != readState.rlyStateKAdcS ||
                        testState.instStateDclActLdS != readState.instStateDclActLdS ||
                        testState.instStateDclResLdS != readState.instStateDclResLdS ||
                        testState.instStatePmuS != readState.instStatePmuS)
                    {
                        printOutputError(state, rsrc, testState, readState);
                        outputError = true;
                    }
                    CHECK_EQUAL(false, outputError);
                    
                    // check FW reg results
                    bool regBitErrorFW(false);
                    if ((testStateFW.gndDGS      != readStateFW.gndDGS      && testStateFW.gndDGS      != "X") ||
                        (testStateFW.hRngS       != readStateFW.hRngS       && testStateFW.hRngS       != "X") ||
                        (testStateFW.kPMUS       != readStateFW.kPMUS       && testStateFW.kPMUS       != "X") ||
                        (testStateFW.kADCS       != readStateFW.kADCS       && testStateFW.kADCS       != "X") ||
                        (testStateFW.softSpanS   != readStateFW.softSpanS   && testStateFW.softSpanS   != "X") ||
                        (testStateFW.monOeS      != readStateFW.monOeS      && testStateFW.monOeS      != "X") ||
                        (testStateFW.monShiftS   != readStateFW.monShiftS   && testStateFW.monShiftS   != "X") ||
                        (testStateFW.monScaleS   != readStateFW.monScaleS   && testStateFW.monScaleS   != "X") ||
                        (testStateFW.selVPosS    != readStateFW.selVPosS    && testStateFW.selVPosS    != "X") ||
                        (testStateFW.selVNegS    != readStateFW.selVNegS    && testStateFW.selVNegS    != "X") ||
                        (testStateFW.selFBS      != readStateFW.selFBS      && testStateFW.selFBS      != "X") ||
                        (checkIrxErrorOnFw(testState, testStateFW, readStateFW)                              ) ||
                        (testStateFW.iEnS        != readStateFW.iEnS        && testStateFW.iEnS        != "X") ||
                        (testStateFW.cpuEnS      != readStateFW.cpuEnS      && testStateFW.cpuEnS      != "X") ||
                        (testStateFW.fV0S        != readStateFW.fV0S        && testStateFW.fV0S        != "X") ||
                        (testStateFW.iohISinkS   != readStateFW.iohISinkS   && testStateFW.iohISinkS   != "X") ||
                        (testStateFW.iolISourceS != readStateFW.iolISourceS && testStateFW.iolISourceS != "X") )
                    {
                        printFWRegBitError(state, rsrc, testState, testStateFW, readStateFW);
                        regBitErrorFW = true;
                    }
                    CHECK_EQUAL(false, regBitErrorFW);

                    // check HW reg results
                    bool regBitErrorHW(false);
                    if ((testStateHW.monOeS      != readStateHW.monOeS      && testStateHW.monOeS      != "X") ||
                        (testStateHW.monShiftS   != readStateHW.monShiftS   && testStateHW.monShiftS   != "X") ||
                        (testStateHW.monScaleS   != readStateHW.monScaleS   && testStateHW.monScaleS   != "X") ||
                        (testStateHW.selVPosS    != readStateHW.selVPosS    && testStateHW.selVPosS    != "X") ||
                        (testStateHW.selVNegS    != readStateHW.selVNegS    && testStateHW.selVNegS    != "X") ||
                        (testStateHW.selFBS      != readStateHW.selFBS      && testStateHW.selFBS      != "X") ||
                        (checkIrxErrorOnHw(testState, testStateHW, readStateHW)                              ) ||
                        (testStateHW.iEnS        != readStateHW.iEnS        && testStateHW.iEnS        != "X") ||
                        (testStateHW.cpuEnS      != readStateHW.cpuEnS      && testStateHW.cpuEnS      != "X") ||
                        (expectDacHW.fV0S        != readStateHW.fV0S        && testStateHW.fV0S        != "X") ||
                        (expectDacHW.iohISinkS   != readStateHW.iohISinkS   && testStateHW.iohISinkS   != "X") ||
                        (expectDacHW.iolISourceS != readStateHW.iolISourceS && testStateHW.iolISourceS != "X"))
                    {
                        printHWRegBitError(state, rsrc, testState, testStateHW, readStateHW, expectDacHW);
                        regBitErrorHW = true;
                    }
                    CHECK_EQUAL(false, regBitErrorHW);
                }
            }
        }
    }
    // restore back to default compliance mode
    if (runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V))
        VI.Initialize(pins);
}
#endif

#if ENABLE_RandomStatesCpm12p5V
// Test the firmware state machine with random transitions (jumping from one state to next state randomy)
TEST(RandomStatesCpm12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on tester only

    PinML pins(isButTrace() ? "pin1" : "pgAll");
    CHECK(pins.Valid());
    utl_IPinML iPins = UTL_GetInternalPinML(pins);

    // states 2 and 14 (FNMI) are not supported starting from firmware 3.4.1
    std::set<int> verifiedStates =
        {1,3,4,5,6,7,8,9,10,11,12,13,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34};
    // States for the MV LP (Low Precision): 3,7,8,15,19,20,23,24,26,27,31,32
    std::set<int> supportStates =
        {1,4,5,6,9,10,11,12,13,16,17,18,21,22,25,28,29,30,33,34};

    std::istringstream ss(getRandomStatesCpm12p5V());
    std::string token;
    std::vector<int> randomStates;
    while(std::getline(ss, token, ' ')) {
        int const randomState(atoi(token.c_str()));
        if (supportStates.count(randomState)) {
            randomStates.push_back(randomState);
            //std::cout << randomStates.back() << std::endl;
        }
    }

    RuntimeManager &runtimeManager(RuntimeManager::Reference());
    // initialize to the default compliance mode
    if (runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V))
        VI.Initialize(pins);

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    int prevState(0);
    for (int idx(0); idx <= randomStates.size(); ++idx) {
        int stateIdx(0); // intiaize to state1
        if (idx == randomStates .size()) { // last loop
            if (prevState == state1)
                break; // done since the previous state was state1 already
        } else {
            stateIdx = randomStates[idx] - 1;
        }
        TestState const & testState(testStates[stateIdx]);
        TestStateFW const & testStateFW(testStatesFW[stateIdx]);
        TestStateHW const & testStateHW(testStatesHW[stateIdx]);
        int const state(testState.state);
        prevState = state;

        goToRandomStateCpm12p5V(pins, state);

        waitForSettling(pins, "PE_BUSY");

        std::stringstream stateS;
        stateS << "State# ";
        stateS << state;
        Breakpoint(stateS.str().c_str());

        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
            Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            reg.setResource(rsrc.getFirstResourceItem());

            TestState readState;
            TestStateFW readStateFW;
            TestStateHW readStateHW;
            ExpectDacHW expectDacHW;
            getStateResult(hwc, rsrc, state, testState.instStateDclResLdS, readState, readStateFW, readStateHW, expectDacHW);

            // cannot check the results in simulator
            if (hwc.isSimMode())
                continue;

            // check input conditions
            if (state != readState.state)
                printInputError(state, rsrc, testState, readState);
            CHECK_EQUAL(state, readState.state);

            // check output results
            bool outputError(false);
            if (verifiedStates.count(state)) {
                if (testState.rlyStateKPmuS != readState.rlyStateKPmuS ||
                    testState.rlyStateKAdcS != readState.rlyStateKAdcS ||
                    testState.instStateDclActLdS != readState.instStateDclActLdS ||
                    testState.instStateDclResLdS != readState.instStateDclResLdS ||
                    testState.instStatePmuS != readState.instStatePmuS)
                {
                    printOutputError(state, rsrc, testState, readState);
                    outputError = true;
                }
                CHECK_EQUAL(false, outputError);
                
                // check FW reg results
                bool regBitErrorFW(false);
                if ((testStateFW.monOeS      != readStateFW.monOeS      && testStateFW.monOeS      != "X") ||
                    (testStateFW.monShiftS   != readStateFW.monShiftS   && testStateFW.monShiftS   != "X") ||
                    (testStateFW.monScaleS   != readStateFW.monScaleS   && testStateFW.monScaleS   != "X") ||
                    (testStateFW.selVPosS    != readStateFW.selVPosS    && testStateFW.selVPosS    != "X") ||
                    (testStateFW.selVNegS    != readStateFW.selVNegS    && testStateFW.selVNegS    != "X") ||
                    (testStateFW.selFBS      != readStateFW.selFBS      && testStateFW.selFBS      != "X") ||
                    (checkIrxErrorOnFw(testState, testStateFW, readStateFW)                              ) ||
                    (testStateFW.iEnS        != readStateFW.iEnS        && testStateFW.iEnS        != "X") ||
                    (testStateFW.cpuEnS      != readStateFW.cpuEnS      && testStateFW.cpuEnS      != "X") ||
                    (testStateFW.fV0S        != readStateFW.fV0S        && testStateFW.fV0S        != "X") ||
                    (testStateFW.iohISinkS   != readStateFW.iohISinkS   && testStateFW.iohISinkS   != "X") ||
                    (testStateFW.iolISourceS != readStateFW.iolISourceS && testStateFW.iolISourceS != "X") )
                {
                    printFWRegBitError(state, rsrc, testState, testStateFW, readStateFW);
                    regBitErrorFW = true;
                }
                CHECK_EQUAL(false, regBitErrorFW);

                // check HW reg results
                bool regBitErrorHW(false);
                if ((testStateHW.monOeS      != readStateHW.monOeS      && testStateHW.monOeS      != "X") ||
                    (testStateHW.monShiftS   != readStateHW.monShiftS   && testStateHW.monShiftS   != "X") ||
                    (testStateHW.monScaleS   != readStateHW.monScaleS   && testStateHW.monScaleS   != "X") ||
                    (testStateHW.selVPosS    != readStateHW.selVPosS    && testStateHW.selVPosS    != "X") ||
                    (testStateHW.selVNegS    != readStateHW.selVNegS    && testStateHW.selVNegS    != "X") ||
                    (testStateHW.selFBS      != readStateHW.selFBS      && testStateHW.selFBS      != "X") ||
                    (checkIrxErrorOnHw(testState, testStateHW, readStateHW)                              ) ||
                    (testStateHW.iEnS        != readStateHW.iEnS        && testStateHW.iEnS        != "X") ||
                    (testStateHW.cpuEnS      != readStateHW.cpuEnS      && testStateHW.cpuEnS      != "X") ||
                    (expectDacHW.fV0S        != readStateHW.fV0S        && testStateHW.fV0S        != "X") ||
                    (expectDacHW.iohISinkS   != readStateHW.iohISinkS   && testStateHW.iohISinkS   != "X") ||
                    (expectDacHW.iolISourceS != readStateHW.iolISourceS && testStateHW.iolISourceS != "X") )
                {
                    printHWRegBitError(state, rsrc, testState, testStateHW, readStateHW, expectDacHW);
                    regBitErrorHW = true;
                }
                CHECK_EQUAL(false, regBitErrorHW);
            }
        }
    }
    // restore back to default compliance mode
    if (runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V))
        VI.Initialize(pins);
}
#endif

#if ENABLE_RandomStatesCpm25V
// Test the firmware state machine with random transitions (jumping from one state to next state randomy)
TEST(RandomStatesCpm25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on tester only

    PinML pins(isButTrace() ? "pin1" : "pgAll");
    CHECK(pins.Valid());
    utl_IPinML iPins = UTL_GetInternalPinML(pins);

    // states 2 and 14 (FNMI) are not supported starting from firmware 3.4.1
    std::set<int> verifiedStates =
        {1,3,4,5,6,7,8,9,10,11,12,13,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34};
    std::set<int> supportStates =
        {1,3,4,5,6,7,8,9,10,11,12,13,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34};

    std::istringstream ss(getRandomStatesCpm25V());
    std::string token;
    std::vector<int> randomStates;
    while(std::getline(ss, token, ' ')) {
        int const randomState(atoi(token.c_str()));
        if (supportStates.count(randomState)) {
            randomStates.push_back(randomState);
            //std::cout << randomStates.back() << std::endl;
        }
    }

    RuntimeManager &runtimeManager(RuntimeManager::Reference());
    // initialize to the default compliance mode
    if (runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_25V))
        VI.Initialize(pins);

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    int prevState(0);
    for (int idx(0); idx <= randomStates.size(); ++idx) {
        int stateIdx(0); // intiaize to state1
        if (idx == randomStates .size()) { // last loop
            if (prevState == state1)
                break; // done since the previous state was state1 already
        } else {
            stateIdx = randomStates[idx] - 1;
        }
        TestState const & testState(testStates[stateIdx]);
        TestStateFW const & testStateFW(testStatesFW[stateIdx]);
        TestStateHW const & testStateHW(testStatesHW[stateIdx]);
        int const state(testState.state);
        prevState = state;

        goToRandomStateCpm25V(pins, state);

        waitForSettling(pins, "PE_BUSY");

        std::stringstream stateS;
        stateS << "State# ";
        stateS << state;
        Breakpoint(stateS.str().c_str());

        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
            Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            reg.setResource(rsrc.getFirstResourceItem());

            TestState readState;
            TestStateFW readStateFW;
            TestStateHW readStateHW;
            ExpectDacHW expectDacHW;
            getStateResult(hwc, rsrc, state, testState.instStateDclResLdS, readState, readStateFW, readStateHW, expectDacHW);

            // cannot check the results in simulator
            if (hwc.isSimMode())
                continue;

            // check input conditions
            if (state != readState.state)
                printInputError(state, rsrc, testState, readState);
            CHECK_EQUAL(state, readState.state);

            // check output results
            bool outputError(false);
            if (verifiedStates.count(state)) {
                if (testState.rlyStateKPmuS != readState.rlyStateKPmuS ||
                    testState.rlyStateKAdcS != readState.rlyStateKAdcS ||
                    testState.instStateDclActLdS != readState.instStateDclActLdS ||
                    testState.instStateDclResLdS != readState.instStateDclResLdS ||
                    testState.instStatePmuS != readState.instStatePmuS)
                {
                    printOutputError(state, rsrc, testState, readState);
                    outputError = true;
                }
                CHECK_EQUAL(false, outputError);
                
                // check FW reg results
                bool regBitErrorFW(false);
                if ((testStateFW.gndDGS      != readStateFW.gndDGS      && testStateFW.gndDGS      != "X") ||
                    (testStateFW.hRngS       != readStateFW.hRngS       && testStateFW.hRngS       != "X") ||
                    (testStateFW.kPMUS       != readStateFW.kPMUS       && testStateFW.kPMUS       != "X") ||
                    (testStateFW.kADCS       != readStateFW.kADCS       && testStateFW.kADCS       != "X") ||
                    (testStateFW.softSpanS   != readStateFW.softSpanS   && testStateFW.softSpanS   != "X") ||
                    (testStateFW.monOeS      != readStateFW.monOeS      && testStateFW.monOeS      != "X") ||
                    (testStateFW.monShiftS   != readStateFW.monShiftS   && testStateFW.monShiftS   != "X") ||
                    (testStateFW.monScaleS   != readStateFW.monScaleS   && testStateFW.monScaleS   != "X") ||
                    (testStateFW.selVPosS    != readStateFW.selVPosS    && testStateFW.selVPosS    != "X") ||
                    (testStateFW.selVNegS    != readStateFW.selVNegS    && testStateFW.selVNegS    != "X") ||
                    (testStateFW.selFBS      != readStateFW.selFBS      && testStateFW.selFBS      != "X") ||
                    (checkIrxErrorOnFw(testState, testStateFW, readStateFW)                              ) ||
                    (testStateFW.iEnS        != readStateFW.iEnS        && testStateFW.iEnS        != "X") ||
                    (testStateFW.cpuEnS      != readStateFW.cpuEnS      && testStateFW.cpuEnS      != "X") ||
                    (testStateFW.fV0S        != readStateFW.fV0S        && testStateFW.fV0S        != "X") ||
                    (testStateFW.iohISinkS   != readStateFW.iohISinkS   && testStateFW.iohISinkS   != "X") ||
                    (testStateFW.iolISourceS != readStateFW.iolISourceS && testStateFW.iolISourceS != "X") )
                {
                    printFWRegBitError(state, rsrc, testState, testStateFW, readStateFW);
                    regBitErrorFW = true;
                }
                CHECK_EQUAL(false, regBitErrorFW);

                // check HW reg results
                bool regBitErrorHW(false);
                if ((testStateHW.monOeS      != readStateHW.monOeS      && testStateHW.monOeS      != "X") ||
                    (testStateHW.monShiftS   != readStateHW.monShiftS   && testStateHW.monShiftS   != "X") ||
                    (testStateHW.monScaleS   != readStateHW.monScaleS   && testStateHW.monScaleS   != "X") ||
                    (testStateHW.selVPosS    != readStateHW.selVPosS    && testStateHW.selVPosS    != "X") ||
                    (testStateHW.selVNegS    != readStateHW.selVNegS    && testStateHW.selVNegS    != "X") ||
                    (testStateHW.selFBS      != readStateHW.selFBS      && testStateHW.selFBS      != "X") ||
                    (checkIrxErrorOnHw(testState, testStateHW, readStateHW)                              ) ||
                    (testStateHW.iEnS        != readStateHW.iEnS        && testStateHW.iEnS        != "X") ||
                    (testStateHW.cpuEnS      != readStateHW.cpuEnS      && testStateHW.cpuEnS      != "X") ||
                    (expectDacHW.fV0S        != readStateHW.fV0S        && testStateHW.fV0S        != "X") ||
                    (expectDacHW.iohISinkS   != readStateHW.iohISinkS   && testStateHW.iohISinkS   != "X") ||
                    (expectDacHW.iolISourceS != readStateHW.iolISourceS && testStateHW.iolISourceS != "X") )
                {
                    printHWRegBitError(state, rsrc, testState, testStateHW, readStateHW, expectDacHW);
                    regBitErrorHW = true;
                }
                CHECK_EQUAL(false, regBitErrorHW);
            }
        }
    }
    // restore back to default compliance mode
    if (runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V))
        VI.Initialize(pins);
}
#endif

#if ENABLE_RandomStatesBothCpms
// Test the firmware state machine with random transitions (jumping from one state to next state randomy)
TEST(RandomStatesBothCpms)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on tester only

    PinML pins(isButTrace() ? "pin1" : "pgAll");
    CHECK(pins.Valid());
    utl_IPinML iPins = UTL_GetInternalPinML(pins);

    // states 2 and 14 (FNMI) are not supported starting from firmware 3.4.1
    std::set<int> verifiedStates =
        {1,3,4,5,6,7,8,9,10,11,12,13,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34};
    // States for the MV LP (Low Precision): 3,7,8,15,19,20,23,24,26,27,31,32
    std::set<double> supportStates =
        {1,1.1,3.1,4,4.1,5,5.1,6,6.1,7.1,8.1,9,9.1,10,10.1,11,11.1,12,12.1,13,13.1,15.1,16,16.1,17,17.1,18,
         18.1,19.1,20.1,21,21.1,22,22.1,23.1,24.1,25,25.1,26.1,27.1,28,28.1,29,29.1,30,30.1,31.1,32.1,33,33.1,34,34.1};

    std::istringstream ss(getRandomStatesBothCpms());
    std::string token;
    std::vector<double> randomStates;
    while(std::getline(ss, token, ' ')) {
        double const randomState(atof(token.c_str()));
        if (supportStates.count(randomState)) {
            randomStates.push_back(randomState);
            //std::cout << randomStates.back() << std::endl;
        }
    }

    RuntimeManager &runtimeManager(RuntimeManager::Reference());
    // initialize to the default compliance mode
    if (runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V))
        VI.Initialize(pins);

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    int prevState(0);
    for (int idx(0); idx <= randomStates.size(); ++idx) {
        int stateIdx(0); // intiaize to state1
        double dState(state1);
        if (idx == randomStates .size()) { // last loop
            if (prevState == state1)
                break; // done since the previous state was state1 already
        } else {
            stateIdx = static_cast<int>(randomStates[idx]) - 1;
            dState = randomStates[idx];
        }
        TestState const & testState(testStates[stateIdx]);
        TestStateFW const & testStateFW(testStatesFW[stateIdx]);
        TestStateHW const & testStateHW(testStatesHW[stateIdx]);
        int const state(testState.state);
        prevState = state;

        goToRandomStateBothCpms(pins, state, dState);

        waitForSettling(pins, "PE_BUSY");

        std::stringstream stateS;
        stateS << "State# ";
        stateS << state;
        Breakpoint(stateS.str().c_str());

        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
            Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            reg.setResource(rsrc.getFirstResourceItem());

            TestState readState;
            TestStateFW readStateFW;
            TestStateHW readStateHW;
            ExpectDacHW expectDacHW;
            getStateResult(hwc, rsrc, state, testState.instStateDclResLdS, readState, readStateFW, readStateHW, expectDacHW);

            // cannot check the results in simulator
            if (hwc.isSimMode())
                continue;

            // check input conditions
            if (state != readState.state)
                printInputError(dState, rsrc, testState, readState);
            CHECK_EQUAL(state, readState.state);

            // check output results
            bool outputError(false);
            if (verifiedStates.count(state)) {
                if (testState.rlyStateKPmuS != readState.rlyStateKPmuS ||
                    testState.rlyStateKAdcS != readState.rlyStateKAdcS ||
                    testState.instStateDclActLdS != readState.instStateDclActLdS ||
                    testState.instStateDclResLdS != readState.instStateDclResLdS ||
                    testState.instStatePmuS != readState.instStatePmuS)
                {
                    printOutputError(dState, rsrc, testState, readState);
                    outputError = true;
                }
                CHECK_EQUAL(false, outputError);
                
                // check FW reg results
                bool regBitErrorFW(false);
                if ((testStateFW.gndDGS      != readStateFW.gndDGS      && testStateFW.gndDGS      != "X") ||
                    (testStateFW.hRngS       != readStateFW.hRngS       && testStateFW.hRngS       != "X") ||
                    (testStateFW.kPMUS       != readStateFW.kPMUS       && testStateFW.kPMUS       != "X") ||
                    (testStateFW.kADCS       != readStateFW.kADCS       && testStateFW.kADCS       != "X") ||
                    (testStateFW.softSpanS   != readStateFW.softSpanS   && testStateFW.softSpanS   != "X") ||
                    (testStateFW.monOeS      != readStateFW.monOeS      && testStateFW.monOeS      != "X") ||
                    (testStateFW.monShiftS   != readStateFW.monShiftS   && testStateFW.monShiftS   != "X") ||
                    (testStateFW.monScaleS   != readStateFW.monScaleS   && testStateFW.monScaleS   != "X") ||
                    (testStateFW.selVPosS    != readStateFW.selVPosS    && testStateFW.selVPosS    != "X") ||
                    (testStateFW.selVNegS    != readStateFW.selVNegS    && testStateFW.selVNegS    != "X") ||
                    (testStateFW.selFBS      != readStateFW.selFBS      && testStateFW.selFBS      != "X") ||
                    (checkIrxErrorOnFw(testState, testStateFW, readStateFW)                              ) ||
                    (testStateFW.iEnS        != readStateFW.iEnS        && testStateFW.iEnS        != "X") ||
                    (testStateFW.cpuEnS      != readStateFW.cpuEnS      && testStateFW.cpuEnS      != "X") ||
                    (testStateFW.fV0S        != readStateFW.fV0S        && testStateFW.fV0S        != "X") ||
                    (testStateFW.iohISinkS   != readStateFW.iohISinkS   && testStateFW.iohISinkS   != "X") ||
                    (testStateFW.iolISourceS != readStateFW.iolISourceS && testStateFW.iolISourceS != "X") )
                {
                    printFWRegBitError(state, rsrc, testState, testStateFW, readStateFW);
                    regBitErrorFW = true;
                }
                CHECK_EQUAL(false, regBitErrorFW);

                // check HW reg results
                bool regBitErrorHW(false);
                if ((testStateHW.monOeS      != readStateHW.monOeS      && testStateHW.monOeS      != "X") ||
                    (testStateHW.monShiftS   != readStateHW.monShiftS   && testStateHW.monShiftS   != "X") ||
                    (testStateHW.monScaleS   != readStateHW.monScaleS   && testStateHW.monScaleS   != "X") ||
                    (testStateHW.selVPosS    != readStateHW.selVPosS    && testStateHW.selVPosS    != "X") ||
                    (testStateHW.selVNegS    != readStateHW.selVNegS    && testStateHW.selVNegS    != "X") ||
                    (testStateHW.selFBS      != readStateHW.selFBS      && testStateHW.selFBS      != "X") ||
                    (checkIrxErrorOnHw(testState, testStateHW, readStateHW)                              ) ||
                    (testStateHW.iEnS        != readStateHW.iEnS        && testStateHW.iEnS        != "X") ||
                    (testStateHW.cpuEnS      != readStateHW.cpuEnS      && testStateHW.cpuEnS      != "X") ||
                    (expectDacHW.fV0S        != readStateHW.fV0S        && testStateHW.fV0S        != "X") ||
                    (expectDacHW.iohISinkS   != readStateHW.iohISinkS   && testStateHW.iohISinkS   != "X") ||
                    (expectDacHW.iolISourceS != readStateHW.iolISourceS && testStateHW.iolISourceS != "X") )
                {
                    printHWRegBitError(state, rsrc, testState, testStateHW, readStateHW, expectDacHW);
                    regBitErrorHW = true;
                }
                CHECK_EQUAL(false, regBitErrorHW);
            }
        }
    }
    // restore back to default compliance mode
    if (runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V))
        VI.Initialize(pins);
}
#endif
