/**************************************************************************
 * (c) Copyright 2023-2023, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : VI100_RelayCount.cpp
//
// Purpose:
//              Relay Count Test
// History:
//
///////////////////////////////////////////////////////////////////////////

#include "VI100_RelayCount.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"
#include "UDSDiagSupport.h"
#include "libdiags/DcvUtils/DcvRelayCounterUtil.h"
#include "VI100_Check_TestID_Registry.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"
#include "XDB/Phoenix/derived/registers/RSC_ONLY.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h" // VI100 registers
#include "config/phx_vi100/VI100Globals.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100::SEG0::CPIN;
using namespace LTXC::RSC_ONLY::RSCC::RSC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;

namespace {

    constexpr unsigned int RELAY_COUNT_INIT_ADDR(256);
    constexpr unsigned int RELAY_COUNT_INIT_FLAG(0xDEFC0DED);

    typedef struct RelayData {
        unsigned int addr;
        int segNum;
        std::string name;
        std::string refName;
        int testId;
    } RelayData;

    const std::vector<RelayData> relayDataTable
    {
        { 0, 1, "BHF_SHF", "K40", 1000 },
            { 4, 1, "BLF_SLF", "K42", 2000 },
            { 8, 1, "BHS_SHS", "K3", 3000 },
            { 12, 1, "BLS_SLS", "K5", 4000 },
            { 16, 1, "BHG_SHG", "K41", 5000 },
            { 20, 1, "HF_A", "K4_ch1", 6000 },
            { 24, 1, "HF_B", "K5_ch1", 7000 },
            { 28, 1, "HF_CAL", "K2_ch1", 8000 },
            { 32, 1, "HF_A", "K4_ch2", 9000 },
            { 36, 1, "HF_B", "K5_ch2", 10000 },
            { 40, 1, "HF_CAL", "K2_ch2", 11000 },
            { 44, 1, "HF_A", "K4_ch3", 12000 },
            { 48, 1, "HF_B", "K5_ch3", 13000 },
            { 52, 1, "HF_CAL", "K2_ch3", 14000 },
            { 56, 1, "HF_A", "K4_ch4", 15000 },
            { 60, 1, "HF_B", "K5_ch4", 16000 },
            { 64, 1, "HF_CAL", "K2_ch4", 17000 },
            { 68, 1, "HF_A", "K4_ch5", 18000 },
            { 72, 1, "HF_B", "K5_ch5", 19000 },
            { 76, 1, "HF_CAL", "K2_ch5", 20000 },
            { 80, 1, "HF_A", "K4_ch6", 21000 },
            { 84, 1, "HF_B", "K5_ch6", 22000 },
            { 88, 1, "HF_CAL", "K2_ch6", 23000 },
            { 92, 1, "HF_A", "K4_ch7", 24000 },
            { 96, 1, "HF_B", "K5_ch7", 25000 },
            { 100, 1, "HF_CAL", "K2_ch7", 26000 },
            { 104, 1, "HF_A", "K4_ch8", 27000 },
            { 108, 1, "HF_B", "K5_ch8", 28000 },
            { 112, 1, "HF_CAL", "K2_ch8", 29000 },
            { 116, 1, "HF_A", "K4_ch9", 30000 },
            { 120, 1, "HF_B", "K5_ch9", 31000 },
            { 124, 1, "HF_CAL", "K2_ch9", 32000 },
            { 128, 1, "HF_A", "K4_ch10", 33000 },
            { 132, 1, "HF_B", "K5_ch10", 34000 },
            { 136, 1, "HF_CAL", "K2_ch10", 35000 },
            { 140, 1, "HF_A", "K4_ch11", 36000 },
            { 144, 1, "HF_B", "K5_ch11", 37000 },
            { 148, 1, "HF_CAL", "K2_ch11", 38000 },
            { 152, 1, "HF_A", "K4_ch12", 39000 },
            { 156, 1, "HF_B", "K5_ch12", 40000 },
            { 160, 1, "HF_CAL", "K2_ch12", 41000 },
            { 164, 1, "HF_A", "K4_ch13", 42000 },
            { 168, 1, "HF_B", "K5_ch13", 43000 },
            { 172, 1, "HF_CAL", "K2_ch13", 44000 },
            { 176, 1, "HF_A", "K4_ch14", 45000 },
            { 180, 1, "HF_B", "K5_ch14", 46000 },
            { 184, 1, "HF_CAL", "K2_ch14", 47000 },
            { 188, 1, "HF_A", "K4_ch15", 48000 },
            { 192, 1, "HF_B", "K5_ch15", 49000 },
            { 196, 1, "HF_CAL", "K2_ch15", 50000 },
            { 200, 1, "HF_A", "K4_ch16", 51000 },
            { 204, 1, "HF_B", "K5_ch16", 52000 },
            { 208, 1, "HF_CAL", "K2_ch16", 53000 },
            { 212, 1, "Ganging", "K18_Seg1", 54000 },
            { 216, 1, "500mA", "K8_Seg1", 55000 },
            { 220, 1, "50mA", "K11_Seg1", 56000 },
            { 224, 1, "5mA", "K13_Seg1", 57000 },
            { 228, 1, "500uA", "K10_Seg1", 58000 },
            { 232, 1, "50uA", "K12_Seg1", 59000 },
            { 236, 1, "5uA", "K14_Seg1", 60000 },
            { 240, 1, "500nA", "K9_Seg1", 61000 },
            { 244, 1, "CHF_SHF", "K16_Seg1", 62000 },
            { 248, 1, "CLF_SLF", "K17_Seg1", 63000 },
            { 252, 1, "Rail_CAL", "K1_Seg1", 64000 },
            { 20, 2, "HF_A", "K4_ch17", 101000 },
            { 24, 2, "HF_B", "K5_ch17", 102000 },
            { 28, 2, "HF_CAL", "K2_ch17", 103000 },
            { 32, 2, "HF_A", "K4_ch18", 104000 },
            { 36, 2, "HF_B", "K5_ch18", 105000 },
            { 40, 2, "HF_CAL", "K2_ch18", 106000 },
            { 44, 2, "HF_A", "K4_ch19", 107000 },
            { 48, 2, "HF_B", "K5_ch19", 108000 },
            { 52, 2, "HF_CAL", "K2_ch19", 109000 },
            { 56, 2, "HF_A", "K4_ch20", 110000 },
            { 60, 2, "HF_B", "K5_ch20", 111000 },
            { 64, 2, "HF_CAL", "K2_ch20", 112000 },
            { 68, 2, "HF_A", "K4_ch21", 113000 },
            { 72, 2, "HF_B", "K5_ch21", 114000 },
            { 76, 2, "HF_CAL", "K2_ch21", 115000 },
            { 80, 2, "HF_A", "K4_ch22", 116000 },
            { 84, 2, "HF_B", "K5_ch22", 117000 },
            { 88, 2, "HF_CAL", "K2_ch22", 118000 },
            { 92, 2, "HF_A", "K4_ch23", 119000 },
            { 96, 2, "HF_B", "K5_ch23", 120000 },
            { 100, 2, "HF_CAL", "K2_ch23", 121000 },
            { 104, 2, "HF_A", "K4_ch24", 122000 },
            { 108, 2, "HF_B", "K5_ch24", 123000 },
            { 112, 2, "HF_CAL", "K2_ch24", 124000 },
            { 116, 2, "HF_A", "K4_ch25", 125000 },
            { 120, 2, "HF_B", "K5_ch25", 126000 },
            { 124, 2, "HF_CAL", "K2_ch25", 127000 },
            { 128, 2, "HF_A", "K4_ch26", 128000 },
            { 132, 2, "HF_B", "K5_ch26", 129000 },
            { 136, 2, "HF_CAL", "K2_ch26", 130000 },
            { 140, 2, "HF_A", "K4_ch27", 131000 },
            { 144, 2, "HF_B", "K5_ch27", 132000 },
            { 148, 2, "HF_CAL", "K2_ch27", 133000 },
            { 152, 2, "HF_A", "K4_ch28", 134000 },
            { 156, 2, "HF_B", "K5_ch28", 135000 },
            { 160, 2, "HF_CAL", "K2_ch28", 136000 },
            { 164, 2, "HF_A", "K4_ch29", 137000 },
            { 168, 2, "HF_B", "K5_ch29", 138000 },
            { 172, 2, "HF_CAL", "K2_ch29", 139000 },
            { 176, 2, "HF_A", "K4_ch30", 140000 },
            { 180, 2, "HF_B", "K5_ch30", 141000 },
            { 184, 2, "HF_CAL", "K2_ch30", 142000 },
            { 188, 2, "HF_A", "K4_ch31", 143000 },
            { 192, 2, "HF_B", "K5_ch31", 144000 },
            { 196, 2, "HF_CAL", "K2_ch31", 145000 },
            { 200, 2, "HF_A", "K4_ch32", 146000 },
            { 204, 2, "HF_B", "K5_ch32", 147000 },
            { 208, 2, "HF_CAL", "K2_ch32", 148000 },
            { 212, 2, "Ganging", "K18_Seg2", 149000 },
            { 216, 2, "500mA", "K8_Seg2", 150000 },
            { 220, 2, "50mA", "K11_Seg2", 151000 },
            { 224, 2, "5mA", "K13_Seg2", 152000 },
            { 228, 2, "500uA", "K10_Seg2", 153000 },
            { 232, 2, "50uA", "K12_Seg2", 154000 },
            { 236, 2, "5uA", "K14_Seg2", 155000 },
            { 240, 2, "500nA", "K9_Seg2", 156000 },
            { 244, 2, "CHF_SHF", "K16_Seg2", 157000 },
            { 248, 2, "CLF_SLF", "K17_Seg2", 158000 },
            { 252, 2, "Rail_CAL", "K1_Seg2", 159000 }
    };

}


bool VI100_RelayCount::runtestReset(const utl_IPinML& iPins)
{
    using namespace DcvRlyCntUtil;

    bool status(true);
    bool isSim(TesterBusIf::isSimMode());
    const char *filesDirectoryPathStr;

    bool saveDataMapOnce(true);
    std::map<std::string,RelayData> relayDataMap;

    DiagSupportLib::GetCharParameter("FilesDirectoryPath", filesDirectoryPathStr);

    std::string filesDirectoryPath = std::string(filesDirectoryPathStr);

    PinGroupFilter filtPinsPerSlot(iPins, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr != slotPinsGrpBySlotMap.end(); ++slotItr) {
        int slot = slotItr->first;
        utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 

        std::string inputFileTitle("");
        std::string inputFileName("");
        std::string outputFileName("");

        std::vector<RelayInfo> inputFileData;

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

        const Core::Resource slotRsrc(iPinsPerSlot.GetFilteredTesterBusResource());

        Core::Register &reg(hwc.getRegister());

        Core::Instrument *myInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (!myInstr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(LTXC::Cosmos::RuntimeError, "Core::Instrument object not found", detail.str());

            continue;
        }

        //Update counts
        reg.setResource(slotRsrc);
        reg.setRegisterBus(myInstr->getRegisterBusByIndex(0));

        reg.write(CALBUS, CALBUS_STORE_ALL);
        hwc.usDelay().wait(reg.getTag(50000).get()); //wait time complete operation

        //Enable fram
        reg.setRegisterBus(myInstr->getRegisterBusByIndex(1));
        reg.write(RSC_CSR, (RSC_CSR_FACTORY_MODE_WE | RSC_CSR_FACTORY_MODE));

        reg.setRegisterBus(myInstr->getRegisterBusByIndex(2));
        reg.write(RSC_CSR, (RSC_CSR_FACTORY_MODE_WE | RSC_CSR_FACTORY_MODE));

        int prevSegNum(-1);
        for (auto it = relayDataTable.begin(); it != relayDataTable.end(); ++it) {

            RelayInfo rlyDataBuff;
            unsigned int count(123456789);
            int segNum(it->segNum);

            if (prevSegNum != segNum) {
                reg.setRegisterBus(myInstr->getRegisterBusByIndex(segNum));
                prevSegNum = segNum;
            }

            if (isSim) {
                count = it->testId*1000;
            } else {
                reg.write(RSC_FRAMDAT_P, it->addr);
                count = reg.read(RSC_FRAMDAT);
            }

            rlyDataBuff.name = it->refName;
            rlyDataBuff.count = count;

            if (saveDataMapOnce)
                relayDataMap[it->refName] = *it;

            inputFileData.push_back(rlyDataBuff);
        }

        saveDataMapOnce = false;

        getInputFileNameTitle(slot, inputFileName, inputFileTitle);

        outputFileName = filesDirectoryPath + "Output_" + inputFileName;
        inputFileName = filesDirectoryPath + inputFileName;

        if (createInputFile(inputFileName, inputFileTitle,  inputFileData)) {
            GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,"A problem occured reading instrument relay data input file: ", inputFileName.c_str());
            continue;
        }

        launchRelayCountGUI(inputFileName, outputFileName);

        std::vector<RelayInfo> outputFileData;

        if (readOutputFile(outputFileName, outputFileData)) {
            GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,"A problem occured reading relay script output file: ", outputFileName.c_str());
            continue;
        }

        prevSegNum = -1;
        for (auto it = outputFileData.begin(); it != outputFileData.end(); ++it) {

            int segNum(relayDataMap[it->name].segNum);

            if (prevSegNum != segNum) {
                reg.setRegisterBus(myInstr->getRegisterBusByIndex(segNum));
                prevSegNum = segNum;
            }

            if (!isSim) {
                reg.write(RSC_FRAMDAT_P, relayDataMap[it->name].addr);
                reg.write(RSC_FRAMDAT, 0);
            }

            std::string dlogMsg = "Reset " + it->name + " - " + relayDataMap[it->name].name;

            status &= GenericDlog::DLog(
                    /* testID   */ relayDataMap[it->name].testId,
                    /* slot     */ slot,
                    /* chan     */ 0,
                    /* value    */ 0,
                    /* expected */ TR_NO_FLOAT,
                    /* loLim    */ TR_NO_FLOAT,
                    /* hiLim    */ TR_NO_FLOAT,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_NONE,
                    /* comment  */ dlogMsg.c_str());
        }
    }

    return status;
}


bool VI100_RelayCount::runtestReportCount(const utl_IPinML& iPins)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());

    PinGroupFilter filtPinsPerSlot(iPins, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
        int slot = slotItr->first;
        utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

        const Core::Resource slotRsrc(iPinsPerSlot.GetFilteredTesterBusResource());

        Core::Register &reg(hwc.getRegister());

        Core::Instrument *myInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (!myInstr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(LTXC::Cosmos::RuntimeError, "Core::Instrument object not found", detail.str());

            continue;
        }

        //Update counts
        reg.setRegisterBus(myInstr->getRegisterBusByIndex(0));

        reg.write(CALBUS, CALBUS_STORE_ALL);
        hwc.usDelay().wait(reg.getTag(50000).get()); //wait time complete operation

        //Enable fram
        reg.setRegisterBus(myInstr->getRegisterBusByIndex(1));
        reg.write(RSC_CSR, (RSC_CSR_FACTORY_MODE_WE | RSC_CSR_FACTORY_MODE));

        reg.setRegisterBus(myInstr->getRegisterBusByIndex(2));
        reg.write(RSC_CSR, (RSC_CSR_FACTORY_MODE_WE | RSC_CSR_FACTORY_MODE));

        int prevSegNum(-1);
        for (auto it = relayDataTable.begin(); it != relayDataTable.end(); ++it) {

            unsigned int count(123456789);
            int segNum(it->segNum);

            if (prevSegNum != segNum) {
                reg.setRegisterBus(myInstr->getRegisterBusByIndex(segNum));
                prevSegNum = segNum;
            }

            if (isSim) {
                count = it->testId*1000;
            } else {
                reg.write(RSC_FRAMDAT_P, it->addr);
                count = reg.read(RSC_FRAMDAT);
            }

            std::string dlogMsg = "Relay cycle count " + it->refName + " - " + it->name;

            status &= GenericDlog::DLog(
                    /* testID   */ it->testId,
                    /* slot     */ slot,
                    /* chan     */ 0,
                    /* value    */ count,
                    /* expected */ TR_NO_FLOAT,
                    /* loLim    */ TR_NO_FLOAT,
                    /* hiLim    */ TR_NO_FLOAT,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_NONE,
                    /* comment  */ dlogMsg.c_str());
        }
    }

    return status;
}


void VI100_RelayCount::checkForResetInit(const utl_IPinML& iPins)
{
    int verbose(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);

    PinGroupFilter filtPinsPerSlot(iPins, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr != slotPinsGrpBySlotMap.end(); ++slotItr) {
        int slot = slotItr->first;
        utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 
        bool resetCounts[] = {false, false, false};

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

        const Core::Resource slotRsrc(iPinsPerSlot.GetFilteredTesterBusResource());

        Core::Register &reg(hwc.getRegister());

        Core::Instrument *myInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (!myInstr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(LTXC::Cosmos::RuntimeError, "Core::Instrument object not found", detail.str());

            continue;
        }

        //Enable fram
        reg.setRegisterBus(myInstr->getRegisterBusByIndex(1));
        reg.write(RSC_CSR, (RSC_CSR_FACTORY_MODE_WE | RSC_CSR_FACTORY_MODE));

        reg.setRegisterBus(myInstr->getRegisterBusByIndex(2));
        reg.write(RSC_CSR, (RSC_CSR_FACTORY_MODE_WE | RSC_CSR_FACTORY_MODE));

        //Check for init flag
        for (Core::SegmentRsrcIter segItr(slotRsrc); !segItr.atEnd(); ++segItr) {
            unsigned int flag(123456789);
            int segNum = segItr.getFirstResourceItem().getInstrRelativeId() / PHX_VI100::MAX_RESOURCES_PER_SEGMENT + 1;

            reg.setResource(*segItr);

            reg.write(RSC_FRAMDAT_P, RELAY_COUNT_INIT_ADDR);
            flag = reg.read(RSC_FRAMDAT);

            if (verbose & 0x1)
                std::cout << "Slot " << slot << " flag code is 0x" << std::hex << flag << std::dec << std::endl;

            resetCounts[segNum] = (flag != RELAY_COUNT_INIT_FLAG);
        }

        //Reset applicable segment relays
        int prevSegNum(-1);
        for (auto it = relayDataTable.begin(); it != relayDataTable.end(); ++it) {

            int segNum(it->segNum);

            if (!resetCounts[segNum])
                continue;

            if (prevSegNum != segNum) {
                reg.setRegisterBus(myInstr->getRegisterBusByIndex(segNum));
                prevSegNum = segNum;
            }

            reg.write(RSC_FRAMDAT_P, it->addr);
            reg.write(RSC_FRAMDAT, 0);
        }

        //Set reset initialized segments to the reset-done flag.
        for (Core::SegmentRsrcIter segItr(slotRsrc); !segItr.atEnd(); ++segItr) {
            int segNum = segItr.getFirstResourceItem().getInstrRelativeId() / PHX_VI100::MAX_RESOURCES_PER_SEGMENT + 1;

            if (!resetCounts[segNum])
                continue;

            reg.setResource(*segItr);

            reg.write(RSC_FRAMDAT_P, RELAY_COUNT_INIT_ADDR);
            reg.write(RSC_FRAMDAT, RELAY_COUNT_INIT_FLAG);

            std::stringstream resetMsg;
            resetMsg << "Slot" << slot << ": Relays count initialization reset executed for " << segItr->getRegisterBus().getName();
            GenericDlog::DLogTestMessage(1, resetMsg.str().c_str());
        }

        //Disable fram
        reg.setRegisterBus(myInstr->getRegisterBusByIndex(1));
        reg.write(RSC_CSR, RSC_CSR_FACTORY_MODE_WE);

        reg.setRegisterBus(myInstr->getRegisterBusByIndex(2));
        reg.write(RSC_CSR, RSC_CSR_FACTORY_MODE_WE);
    }
}


LTXC::DCVAPI::DiagStatus VI100_RelayCount::Execute(const utl_IPinML& iPins)
{
    bool relayCycleCountReset(false);
    int verbose(0);
    DiagSupportLib::GetTaskParameter("RelayCycleCountReset", relayCycleCountReset, false);
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    if (verbose & 0x8)
        Core::TesterBusIf().enableLog();

    checkForResetInit(iPins);

    if (relayCycleCountReset)
        runtestReset(iPins);
    else
        runtestReportCount(iPins);

    if (verbose & 0x8)
        Core::TesterBusIf().disableLog();

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void VI100_RelayCount::TaskCleanup(const utl_IPinML& iPins)
{
    PinGroupFilter filtPinsPerSlot(iPins, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr != slotPinsGrpBySlotMap.end(); ++slotItr) {
        int slot = slotItr->first;

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

        Core::Register &reg(hwc.getRegister());

        Core::Instrument *myInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (!myInstr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(LTXC::Cosmos::RuntimeError, "Core::Instrument object not found", detail.str());

            continue;
        }

        //Disable fram
        reg.setRegisterBus(myInstr->getRegisterBusByIndex(1));
        reg.write(RSC_CSR, RSC_CSR_FACTORY_MODE_WE);

        reg.setRegisterBus(myInstr->getRegisterBusByIndex(2));
        reg.write(RSC_CSR, RSC_CSR_FACTORY_MODE_WE);

    }
}
