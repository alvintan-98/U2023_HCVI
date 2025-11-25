/**************************************************************************
 * (c) Copyright 2025-2025, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : HCVI_RelayCount.cpp
//
// Purpose:
//             Display or Reset the relay count values 
//
///////////////////////////////////////////////////////////////////////////

#include "HCVI_RelayCount.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"
#include "UDSDiagSupport.h"
#include "libdiags/DcvUtils/DcvRelayCounterUtil.h"
#include "HCVI_CheckTestIdRegistry.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"
#include "XDB/Phoenix/derived/registers/RSC_ONLY.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h" // HCVI registers
#include "config/phx_hcvi/HCVIGlobals.h"

using namespace LTXC;
using namespace LTXC::PHX_HCVI::SEG0::CPIN;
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
        { 0, 1, "CALBUS_HF", "K40_1", 1000 },
        { 4, 1, "CALBUS_LF", "K42_1", 2000 },
        { 8, 1, "CALBUS_HS", "K3_1", 3000 },
        { 12, 1, "CALBUS_LS", "K5_1", 4000 },
        { 16, 1, "CALBUS_G", "K41_1", 5000 },
        { 20, 1, "RLY_LF_A_1_L_CH1", "K397_CH1", 6000 },
        { 24, 1, "RLY_LF_A_2_L_CH1", "K398_CH1", 7000 },
        { 28, 1, "RLY_LF_A_3_L_CH1", "K393_CH1", 8000 },
        { 32, 1, "RLY_LF_A_4_L_CH1", "K394_CH1", 9000 },
        { 36, 1, "RLY_LF_B_1_L_CH1", "K399_CH1", 10000 },
        { 40, 1, "RLY_LF_B_2_L_CH1", "K400_CH1", 11000 },
        { 44, 1, "RLY_LF_B_3_L_CH1", "K395_CH1", 12000 },
        { 48, 1, "RLY_LF_B_4_L_CH1", "K396_CH1", 13000 },
        { 52, 1, "RLY_LF_A_1_L_CH2", "K397_CH2", 14000 },
        { 56, 1, "RLY_LF_A_2_L_CH2", "K398_CH2", 15000 },
        { 60, 1, "RLY_LF_A_3_L_CH2", "K393_CH2", 16000 },
        { 64, 1, "RLY_LF_A_4_L_CH2", "K394_CH2", 17000 },
        { 68, 1, "RLY_LF_B_1_L_CH2", "K399_CH2", 18000 },
        { 72, 1, "RLY_LF_B_2_L_CH2", "K400_CH2", 19000 },
        { 76, 1, "RLY_LF_B_3_L_CH2", "K395_CH2", 20000 },
        { 80, 1, "RLY_LF_B_4_L_CH2", "K396_CH2", 21000 },
        { 84, 1, "RLY_HF_A_1_L_CH1", "K385_CH1", 22000 },
        { 88, 1, "RLY_HF_A_2_L_CH1", "K386_CH1", 23000 },
        { 92, 1, "RLY_HF_A_3_L_CH1", "K381_CH1", 24000 },
        { 96, 1, "RLY_HF_A_4_L_CH1", "K382_CH1", 25000 },
        { 100, 1, "RLY_HF_B_1_L_CH1", "K387_CH1", 26000 },
        { 104, 1, "RLY_HF_B_2_L_CH1", "K388_CH1", 27000 },
        { 108, 1, "RLY_HF_B_3_L_CH1", "K383_CH1", 28000 },
        { 112, 1, "RLY_HF_B_4_L_CH1", "K384_CH1", 29000 },
        { 116, 1, "RLY_HF_A_1_L_CH2", "K385_CH2", 30000 },
        { 120, 1, "RLY_HF_A_2_L_CH2", "K386_CH2", 31000 },
        { 124, 1, "RLY_HF_A_3_L_CH2", "K381_CH2", 32000 },
        { 128, 1, "RLY_HF_A_4_L_CH2", "K382_CH2", 33000 },
        { 132, 1, "RLY_HF_B_1_L_CH2", "K387_CH2", 34000 },
        { 136, 1, "RLY_HF_B_2_L_CH2", "K388_CH2", 35000 },
        { 140, 1, "RLY_HF_B_3_L_CH2", "K383_CH2", 36000 },
        { 144, 1, "RLY_HF_B_4_L_CH2", "K384_CH2", 37000 },
        { 148, 1, "RLY_LF_1_CAL_L_CH1", "K437_CH1", 38000 },
        { 152, 1, "RLY_LF_2_CAL_L_CH1", "K438_CH1", 39000 },
        { 156, 1, "RLY_LF_3_CAL_L_CH1", "K433_CH1", 40000 },
        { 160, 1, "RLY_LF_4_CAL_L_CH1", "K434_CH1", 41000 },
        { 164, 1, "RLY_LF_5_CAL_L_CH1", "K439_CH1", 42000 },
        { 168, 1, "RLY_LF_6_CAL_L_CH1", "K440_CH1", 43000 },
        { 172, 1, "RLY_LF_1_CAL_L_CH2", "K437_CH2", 44000 },
        { 176, 1, "RLY_LF_2_CAL_L_CH2", "K438_CH2", 45000 },
        { 180, 1, "RLY_LF_3_CAL_L_CH2", "K433_CH2", 46000 },
        { 184, 1, "RLY_LF_4_CAL_L_CH2", "K434_CH2", 47000 },
        { 188, 1, "RLY_LF_5_CAL_L_CH2", "K439_CH2", 48000 },
        { 192, 1, "RLY_LF_6_CAL_L_CH2", "K440_CH2", 49000 },
        { 196, 1, "RLY_HF_1_CAL_L_CH1", "K425_CH1", 50000 },
        { 200, 1, "RLY_HF_2_CAL_L_CH1", "K426_CH1", 51000 },
        { 204, 1, "RLY_HF_3_CAL_L_CH1", "K421_CH1", 52000 },
        { 208, 1, "RLY_HF_4_CAL_L_CH1", "K422_CH1", 53000 },
        { 212, 1, "RLY_HF_5_CAL_L_CH1", "K427_CH1", 54000 },
        { 216, 1, "RLY_HF_6_CAL_L_CH1", "K428_CH1", 55000 },
        { 220, 1, "RLY_HF_1_CAL_L_CH2", "K425_CH2", 56000 },
        { 224, 1, "RLY_HF_2_CAL_L_CH2", "K426_CH2", 57000 },
        { 228, 1, "RLY_HF_3_CAL_L_CH2", "K421_CH2", 58000 },
        { 232, 1, "RLY_HF_4_CAL_L_CH2", "K422_CH2", 59000 },
        { 236, 1, "RLY_HF_5_CAL_L_CH2", "K427_CH2", 60000 },
        { 240, 1, "RLY_HF_6_CAL_L_CH2", "K428_CH2", 61000 },
        { 244, 1, "RLY_HF_CAL_5UA_L", "K18", 62000 },
        { 248, 1, "RLY_HF_CAL_50UA_L", "K115", 63000 },
        { 252, 1, "RLY_HF_CAL_500UA_L", "K114", 64000 },
        { 256, 1, "RLY_HF_CAL_5MA_L", "K113", 65000 },
        { 260, 1, "RLY_HF_CAL_50MA_L", "K112", 66000 },
        { 264, 1, "RLY_HF_CAL_500MA_L", "K111", 67000 },
        { 268, 1, "RLY_HF_CAL_5A_L", "K110", 68000 },
        { 272, 1, "RLY_HF_1_CAL_30A_L", "K106", 69000 },
        { 276, 1, "RLY_HF_2_CAL_30A_L", "K107", 70000 },
        { 280, 1, "RLY_HF_3_CAL_30A_L", "K108", 71000 },
        { 284, 1, "RLY_HF_4_CAL_30A_L", "K109", 72000 },
        { 288, 1, "RLY_GND_CAL", "K117", 73000 },
        { 292, 2, "RLY_LF_A_1_L_CH3", "K397_CH3", 101000 },
        { 296, 2, "RLY_LF_A_2_L_CH3", "K398_CH3", 102000 },
        { 300, 2, "RLY_LF_A_3_L_CH3", "K393_CH3", 103000 },
        { 304, 2, "RLY_LF_A_4_L_CH3", "K394_CH3", 104000 },
        { 308, 2, "RLY_LF_B_1_L_CH3", "K399_CH3", 105000 },
        { 312, 2, "RLY_LF_B_2_L_CH3", "K400_CH3", 106000 },
        { 316, 2, "RLY_LF_B_3_L_CH3", "K395_CH3", 107000 },
        { 320, 2, "RLY_LF_B_4_L_CH3", "K396_CH3", 108000 },
        { 324, 2, "RLY_LF_A_1_L_CH4", "K397_CH4", 109000 },
        { 328, 2, "RLY_LF_A_2_L_CH4", "K398_CH4", 110000 },
        { 332, 2, "RLY_LF_A_3_L_CH4", "K393_CH4", 111000 },
        { 336, 2, "RLY_LF_A_4_L_CH4", "K394_CH4", 112000 },
        { 340, 2, "RLY_LF_B_1_L_CH4", "K399_CH4", 113000 },
        { 344, 2, "RLY_LF_B_2_L_CH4", "K400_CH4", 114000 },
        { 348, 2, "RLY_LF_B_3_L_CH4", "K395_CH4", 115000 },
        { 352, 2, "RLY_LF_B_4_L_CH4", "K396_CH4", 116000 },
        { 356, 2, "RLY_HF_A_1_L_CH3", "K385_CH3", 117000 },
        { 360, 2, "RLY_HF_A_2_L_CH3", "K386_CH3", 118000 },
        { 364, 2, "RLY_HF_A_3_L_CH3", "K381_CH3", 119000 },
        { 368, 2, "RLY_HF_A_4_L_CH3", "K382_CH3", 120000 },
        { 372, 2, "RLY_HF_B_1_L_CH3", "K387_CH3", 121000 },
        { 376, 2, "RLY_HF_B_2_L_CH3", "K388_CH3", 122000 },
        { 380, 2, "RLY_HF_B_3_L_CH3", "K383_CH3", 123000 },
        { 384, 2, "RLY_HF_B_4_L_CH3", "K384_CH3", 124000 },
        { 388, 2, "RLY_HF_A_1_L_CH4", "K385_CH4", 125000 },
        { 392, 2, "RLY_HF_A_2_L_CH4", "K386_CH4", 126000 },
        { 396, 2, "RLY_HF_A_3_L_CH4", "K381_CH4", 127000 },
        { 400, 2, "RLY_HF_A_4_L_CH4", "K382_CH4", 128000 },
        { 404, 2, "RLY_HF_B_1_L_CH4", "K387_CH4", 129000 },
        { 408, 2, "RLY_HF_B_2_L_CH4", "K388_CH4", 130000 },
        { 412, 2, "RLY_HF_B_3_L_CH4", "K383_CH4", 131000 },
        { 416, 2, "RLY_HF_B_4_L_CH4", "K384_CH4", 132000 },
        { 420, 2, "RLY_LF_1_CAL_L_CH3", "K437_CH3", 133000 },
        { 424, 2, "RLY_LF_2_CAL_L_CH3", "K438_CH3", 134000 },
        { 428, 2, "RLY_LF_3_CAL_L_CH3", "K433_CH3", 135000 },
        { 432, 2, "RLY_LF_4_CAL_L_CH3", "K434_CH3", 136000 },
        { 436, 2, "RLY_LF_5_CAL_L_CH3", "K439_CH3", 137000 },
        { 440, 2, "RLY_LF_6_CAL_L_CH3", "K440_CH3", 138000 },
        { 444, 2, "RLY_LF_1_CAL_L_CH4", "K437_CH4", 139000 },
        { 448, 2, "RLY_LF_2_CAL_L_CH4", "K438_CH4", 140000 },
        { 452, 2, "RLY_LF_3_CAL_L_CH4", "K433_CH4", 141000 },
        { 456, 2, "RLY_LF_4_CAL_L_CH4", "K434_CH4", 142000 },
        { 460, 2, "RLY_LF_5_CAL_L_CH4", "K439_CH4", 143000 },
        { 464, 2, "RLY_LF_6_CAL_L_CH4", "K440_CH4", 144000 },
        { 468, 2, "RLY_HF_1_CAL_L_CH3", "K425_CH3", 145000 },
        { 472, 2, "RLY_HF_2_CAL_L_CH3", "K426_CH3", 146000 },
        { 476, 2, "RLY_HF_3_CAL_L_CH3", "K421_CH3", 147000 },
        { 480, 2, "RLY_HF_4_CAL_L_CH3", "K422_CH3", 148000 },
        { 484, 2, "RLY_HF_5_CAL_L_CH3", "K427_CH3", 149000 },
        { 488, 2, "RLY_HF_6_CAL_L_CH3", "K428_CH3", 150000 },
        { 492, 2, "RLY_HF_1_CAL_L_CH4", "K425_CH4", 151000 },
        { 496, 2, "RLY_HF_2_CAL_L_CH4", "K426_CH4", 152000 },
        { 500, 2, "RLY_HF_3_CAL_L_CH4", "K421_CH4", 153000 },
        { 504, 2, "RLY_HF_4_CAL_L_CH4", "K422_CH4", 154000 },
        { 508, 2, "RLY_HF_5_CAL_L_CH4", "K427_CH4", 155000 },
        { 512, 2, "RLY_HF_6_CAL_L_CH4", "K428_CH4", 156000 },
    };

}


bool HCVI_RelayCount::runtestReset(const utl_IPinML& iPins)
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


bool HCVI_RelayCount::runtestReportCount(const utl_IPinML& iPins)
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


void HCVI_RelayCount::checkForResetInit(const utl_IPinML& iPins)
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
            int segNum = segItr.getFirstResourceItem().getInstrRelativeId() / PHX_HCVI::NUM_RESOURCES_PER_SEGMENT_HCVI + 1;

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
            int segNum = segItr.getFirstResourceItem().getInstrRelativeId() / PHX_HCVI::NUM_RESOURCES_PER_SEGMENT_HCVI + 1;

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


LTXC::DCVAPI::DiagStatus HCVI_RelayCount::Execute(const utl_IPinML& iPins)
{
    bool relayCycleCountReset(false);
    int verbose(0);
    DiagSupportLib::GetTaskParameter("RelayCycleCountReset", relayCycleCountReset, false);
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    DCV::GenericDlog::useRegistry(HCVI_ck_Registry);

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


void HCVI_RelayCount::TaskCleanup(const utl_IPinML& iPins)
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
