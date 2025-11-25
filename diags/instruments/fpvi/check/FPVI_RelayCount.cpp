
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2023-2023 by LTX-Credence, Milpitas, California.         //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module : FPVI_RelayCount.cpp
// Created: 10/26/2023
// Description:
//              Relay Count Test
// History:
//
///////////////////////////////////////////////////////////////////////////


#include "FPVI_RelayCount.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"
#include "UDSDiagSupport.h"
#include "libdiags/DcvUtils/DcvRelayCounterUtil.h"
#include "FPVI_Check_TestID_Registry.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"


using namespace LTXC;
using namespace LTXC::PHX_FPVI::SEG0::CPIN;
using namespace LTXC::PHX_FPVI::SEG1::CPIN;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;

namespace {

    typedef struct RelayData {
        int addr;
        std::string name;
        std::string refName;
        int testId;
    } RelayData;

    const int RELAY_DATA_TABLE_START_ADDR_OFFSET(7776);
    const int RELAY_COUNT_BYTE_SIZE(4);
    const int RELAY_COUNT_INIT_ADDR(7776);
    const unsigned int RELAY_COUNT_INIT_FLAG(0xDEFC0DED);

    const std::vector<RelayData> relayDataTable
    {
        { 8188, "BHF_SHF", "KB3", 0 },
            { 8184, "BLF_SLF", "KB4", 1000 },
//            { 8180, "BHG_SHG", "KB1", 2000 },
//            { 8176, "BAB1_LAB1", "KB6", 3000 },
//            { 8172, "BAB1_LAB2", "KB7", 4000 },
//            { 8168, "BAB1_LAB3", "KB9", 5000 },
//            { 8164, "BAB4_LAB4", "KB8", 6000 },
            { 8160, "FORCE_L1", "K1009", 7000 },
            { 8156, "FORCE_H1", "K1008", 8000 },
            { 8152, "FORCE_CAL_L1", "K1007", 9000 },
            { 8148, "FORCE_CAL_H1", "K1006", 10000 },
            { 8144, "FORCE_L2", "K2009", 11000 },
            { 8140, "FORCE_H2", "K2008", 12000 },
            { 8136, "FORCE_CAL_L2", "K2007", 13000 },
            { 8132, "FORCE_CAL_H2", "K2006", 14000 },
            { 8128, "FORCE_L3", "K3009", 15000 },
            { 8124, "FORCE_H3", "K3008", 16000 },
            { 8120, "FORCE_CAL_L3", "K3007", 17000 },
            { 8116, "FORCE_CAL_H3", "K3006", 18000 },
            { 8112, "FORCE_L4", "K4009", 19000 },
            { 8108, "FORCE_H4", "K4008", 20000 },
            { 8104, "FORCE_CAL_L4", "K4007", 21000 },
            { 8100, "FORCE_CAL_H4", "K4006", 22000 },
            { 8096, "FORCE_H5", "K5004", 23000 },
            { 8092, "FORCE_CAL_H5", "K5003", 24000 },
            { 8088, "FORCE_H6", "K6004", 25000 },
            { 8084, "FORCE_CAL_H6", "K6003", 26000 },
            { 8080, "FORCE_H7", "K7004", 27000 },
            { 8076, "FORCE_CAL_H7", "K7003", 28000 },
            { 8072, "FORCE_H8", "K8004", 29000 },
            { 8068, "FORCE_CAL_H8", "K8003", 30000 },
            { 8064, "HFA1", "K1010", 31000 },
            { 8060, "HFB1", "K1011", 32000 },
            { 8056, "HFC1", "K1003", 33000 },
            { 8052, "HFD1", "K1012", 34000 },
            { 8048, "HFALTA1", "K1001", 35000 },
            { 8044, "HFALTB1", "K1002", 36000 },
            { 8040, "HFA2", "K2010", 37000 },
            { 8036, "HFB2", "K2011", 38000 },
            { 8032, "HFC2", "K2003", 39000 },
            { 8028, "HFD2", "K2012", 40000 },
            { 8024, "HFALTA2", "K2001", 41000 },
            { 8020, "HFALTB2", "K2002", 42000 },
            { 8016, "HFA3", "K3010", 43000 },
            { 8012, "HFB3", "K3011", 44000 },
            { 8008, "HFC3", "K3003", 45000 },
            { 8004, "HFD3", "K3012", 46000 },
            { 8000, "HFALTA3", "K3001", 47000 },
            { 7996, "HFALTB3", "K3002", 48000 },
            { 7992, "HFA4", "K4010", 49000 },
            { 7988, "HFB4", "K4011", 50000 },
            { 7984, "HFC4", "K4003", 51000 },
            { 7980, "HFD4", "K4012", 52000 },
            { 7976, "HFALTA4", "K4001", 53000 },
            { 7972, "HFALTB4", "K4002", 54000 },
            { 7968, "HFA5", "K5005", 55000 },
            { 7964, "HFB5", "K5006", 56000 },
            { 7960, "HFC5", "K5007", 57000 },
            { 7956, "HFD5", "K5008", 58000 },
            { 7952, "HFALTA5", "K5001", 59000 },
            { 7948, "HFALTB5", "K5002", 60000 },
            { 7944, "HFA6", "K6005", 61000 },
            { 7940, "HFB6", "K6006", 62000 },
            { 7936, "HFC6", "K6007", 63000 },
            { 7932, "HFD6", "K6008", 64000 },
            { 7928, "HFALTA6", "K6001", 65000 },
            { 7924, "HFALTB6", "K6002", 66000 },
            { 7920, "HFA7", "K7005", 67000 },
            { 7916, "HFB7", "K7006", 68000 },
            { 7912, "HFC7", "K7007", 69000 },
            { 7908, "HFD7", "K7008", 70000 },
            { 7904, "HFALTA7", "K7001", 71000 },
            { 7900, "HFALTB7", "K7002", 72000 },
            { 7896, "HFA8", "K8005", 73000 },
            { 7892, "HFB8", "K8006", 74000 },
            { 7888, "HFC8", "K8007", 75000 },
            { 7884, "HFD8", "K8008", 76000 },
            { 7880, "HFALTA8", "K8001", 77000 },
            { 7876, "HFALTB8", "K8002", 78000 },
            { 7872, "LFA1", "K1013", 79000 },
            { 7868, "LFB1", "K1014", 80000 },
            { 7864, "LFC1", "K1015", 81000 },
            { 7860, "LFD1", "K1016", 82000 },
            { 7856, "LFALTA1", "K1004", 83000 },
            { 7852, "LFALTB1", "K1005", 84000 },
            { 7848, "LFA2", "K2013", 85000 },
            { 7844, "LFB2", "K2014", 86000 },
            { 7840, "LFC2", "K2015", 87000 },
            { 7836, "LFD2", "K2016", 88000 },
            { 7832, "LFALTA2", "K2004", 89000 },
            { 7828, "LFALTB2", "K2005", 90000 },
            { 7824, "LFA3", "K3013", 91000 },
            { 7820, "LFB3", "K3014", 92000 },
            { 7816, "LFC3", "K3015", 93000 },
            { 7812, "LFD3", "K3016", 94000 },
            { 7808, "LFALTA3", "K3004", 95000 },
            { 7804, "LFALTB3", "K3005", 96000 },
            { 7800, "LFA4", "K4013", 97000 },
            { 7796, "LFB4", "K4014", 98000 },
            { 7792, "LFC4", "K4015", 99000 },
            { 7788, "LFD4", "K4016", 100000 },
            { 7784, "LFALTA4", "K4004", 101000 },
            { 7780, "LFALTB4", "K4005", 102000 }
    };

    bool waitRelayCountUpdate(Core::HWContext &hwc, Core::Instrument *myInstr, const int timeOutMs) {

        Core::Register &reg(hwc.getRegister());

        reg.setRegisterBus(myInstr->getRegisterBusByIndex(1));

        int busy(0x0);
        int count(0);

        while(count < timeOutMs) {
            hwc.usDelay().wait(reg.getTag(1000).get());
            busy = reg.read(I2C_CSR);
            count++;

            if (!(busy & I2C_CSR_RSC_BUSY))
                return true;
        }

        return false;
    }

}

bool FPVI_RelayCount::runtestReset(const utl_IPinML& iPins)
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

    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
        int slot = slotItr->first;
        utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 

        std::string inputFileTitle("");
        std::string inputFileName("");
        std::string outputFileName("");

        std::vector<RelayInfo> inputFileData;

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

        const Core::Resource slotrsrc(iPinsPerSlot.GetFilteredTesterBusResource());
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, slotrsrc);

        Core::Instrument *myInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (!myInstr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(LTXC::Cosmos::RuntimeError, "Core::Instrument object not found", detail.str());

            continue;
        }

        Core::Eeprom &rlyEep(myInstr->getEeprom("RelaysCyclesCount"));

        for (auto it = relayDataTable.begin(); it != relayDataTable.end(); ++it) {

            RelayInfo rlyDataBuff;
            unsigned char buff[RELAY_COUNT_BYTE_SIZE];
            unsigned int count(123456789);

            if (isSim) {
                count = it->testId*1000;
            } else {
                rlyEep.read(hwc, it->addr-RELAY_DATA_TABLE_START_ADDR_OFFSET, buff, RELAY_COUNT_BYTE_SIZE);

                count = (buff[3] << 24) | (buff[2] << 16) | (buff[1] << 8) | buff[0];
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

        unsigned char resetBuff[RELAY_COUNT_BYTE_SIZE] = {0};
        for (auto it = outputFileData.begin(); it != outputFileData.end(); ++it) {

            if (!isSim)
                rlyEep.write(hwc, relayDataMap[it->name].addr-RELAY_DATA_TABLE_START_ADDR_OFFSET, resetBuff, RELAY_COUNT_BYTE_SIZE);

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


bool FPVI_RelayCount::runtestReportCount(const utl_IPinML& iPins)
{
    bool status(true);
    bool isSim(TesterBusIf::isSimMode());

    PinGroupFilter filtPinsPerSlot(iPins, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
        int slot = slotItr->first;
        utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 

        Core::Instrument *myInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (!myInstr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(LTXC::Cosmos::RuntimeError, "Core::Instrument object not found", detail.str());

            continue;
        }

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

        Core::Register &reg(hwc.getRegister());

        //Update counts
        reg.setRegisterBus(myInstr->getRegisterBusByIndex(0));

        reg.write(CALBUS, CALBUS_STORE_ALL);

        //wait time to complete operation
        if (!waitRelayCountUpdate(hwc, myInstr, 1000))
            std::cout << "TIMEOUT::Switch count update " << std::endl;

        const Core::Resource slotrsrc(iPinsPerSlot.GetFilteredTesterBusResource());
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, slotrsrc);

        Core::Eeprom &rlyEep(myInstr->getEeprom("RelaysCyclesCount"));

        for (auto it = relayDataTable.begin(); it != relayDataTable.end(); ++it) {

            unsigned char buff[RELAY_COUNT_BYTE_SIZE];
            unsigned int count(123456789);

            if (isSim) {
                count = it->testId*1000;
            } else {
                rlyEep.read(hwc, it->addr-RELAY_DATA_TABLE_START_ADDR_OFFSET, buff, RELAY_COUNT_BYTE_SIZE);

                count = (buff[3] << 24) | (buff[2] << 16) | (buff[1] << 8) | buff[0];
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


void FPVI_RelayCount::checkForResetInit(const utl_IPinML& iPins)
{
    bool isSim(TesterBusIf::isSimMode());
    int verbose(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);

    PinGroupFilter filtPinsPerSlot(iPins, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr != slotPinsGrpBySlotMap.end(); ++slotItr) {
        int slot = slotItr->first;
        utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 
        bool resetCounts(false);
        unsigned char buff[RELAY_COUNT_BYTE_SIZE];
        unsigned int flag(0x12345678);

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

        const Core::Resource slotrsrc(iPinsPerSlot.GetFilteredTesterBusResource());
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, slotrsrc);

        Core::Instrument *myInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (!myInstr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(LTXC::Cosmos::RuntimeError, "Core::Instrument object not found", detail.str());

            continue;
        }

        Core::Eeprom &rlyEep(myInstr->getEeprom("RelaysCyclesCount"));

        if (!isSim)
            rlyEep.read(hwc, RELAY_COUNT_INIT_ADDR-RELAY_DATA_TABLE_START_ADDR_OFFSET, buff, RELAY_COUNT_BYTE_SIZE);

        flag = (buff[3] << 24) | (buff[2] << 16) | (buff[1] << 8) | buff[0];

        //Check for init flag
        if (verbose & 0x1)
            std::cout << "Slot " << slot << " flag code is 0x" << std::hex << flag << std::dec << std::endl;

        resetCounts = (flag != RELAY_COUNT_INIT_FLAG);

        if (!resetCounts)
            continue;

        //Reset all relays if applicable
        unsigned char resetBuff[RELAY_COUNT_BYTE_SIZE] = {0};
        for (auto it = relayDataTable.begin(); it != relayDataTable.end(); ++it) {

            if (!isSim)
                rlyEep.write(hwc, it->addr-RELAY_DATA_TABLE_START_ADDR_OFFSET, resetBuff, RELAY_COUNT_BYTE_SIZE);
        }

        //Set reset initialized segments to the reset-done flag.
        unsigned char resetInitFlag[RELAY_COUNT_BYTE_SIZE] = {0};
        resetInitFlag[0] = (RELAY_COUNT_INIT_FLAG >> 0) & 0xFF;
        resetInitFlag[1] = (RELAY_COUNT_INIT_FLAG >> 8) & 0xFF;
        resetInitFlag[2] = (RELAY_COUNT_INIT_FLAG >> 16) & 0xFF;
        resetInitFlag[3] = (RELAY_COUNT_INIT_FLAG >> 24) & 0xFF;
        if (!isSim)
            rlyEep.write(hwc, RELAY_COUNT_INIT_ADDR-RELAY_DATA_TABLE_START_ADDR_OFFSET, resetInitFlag, RELAY_COUNT_BYTE_SIZE);

        std::stringstream resetMsg;
        resetMsg << "Slot" << slot << ": Relays count initialization reset executed";
        GenericDlog::DLogTestMessage(1, resetMsg.str().c_str());
    }
}


LTXC::DCVAPI::DiagStatus FPVI_RelayCount::Execute(const utl_IPinML& iPins)
{

    bool relayCycleCountReset(false);
    int verbose(0);
    DiagSupportLib::GetTaskParameter("RelayCycleCountReset", relayCycleCountReset, false);
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    DCV::GenericDlog::useRegistry(FPVI_ck_Registry);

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


void FPVI_RelayCount::TaskCleanup(const utl_IPinML& iPins)
{
}
