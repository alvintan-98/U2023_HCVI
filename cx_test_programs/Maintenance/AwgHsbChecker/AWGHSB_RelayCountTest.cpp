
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
// Module : AWGHSB_RelayCount.cpp
// Created: 10/26/2023
// Description:
//              Relay Count Test
// History:
//
///////////////////////////////////////////////////////////////////////////



#include "UDSDiagSupport.h"
#include "/vobs/diags/libdiags/DcvUtils/DcvRelayCounterUtil.h" //For launchRelayCountGUI
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"

#include "TestExecApi.h"
#include "DcvPmu.h"
#include "AwgHsbChecker.h"
#include "genericDlog.h" // for DCV::GenericDlog
#include <UTLDriverManager.h>
#include "/vobs/testscape/Source/IDrivers/AwgHsb/AwgHsbBoard.h"
#include "/vobs/testscape/Source/IDrivers/AwgHsb/AwgHsbRegisterMap.h"


using namespace LTXC;
using namespace DCV;
using namespace Core;
using namespace DcvRlyCntUtil;

namespace {

    typedef struct RelayData {
        int addr;
        std::string name;
        std::string refName;
        int testId;
    } RelayData;
    
    bool verbose(false);
    bool status(true);

    const std::vector<RelayData> relayDataTable
    {
        { 0 , "DUT_RLY_A_POS" , "CH1_DUT/IO_B0" , 1000 } , 
        { 1 , "DUT_RLY_A_NEG" , "CH1_DUT/IO_B1" , 2000 } , 
        { 2 , "DUT_RLY_REF_A" , "CH1_DUT/IO_B2" , 3000 } , 
        { 3 , "DUT_RLY_B_POS" , "CH1_DUT/IO_B3" , 4000 } , 
        { 4 , "DUT_RLY_B_NEG" , "CH1_DUT/IO_B4" , 5000 } , 
        { 5 , "DUT_RLY_REF_B" , "CH1_DUT/IO_B5" , 6000 } , 
        { 6 , "DUT_RLY_ACBUS_POS" , "CH1_DUT/IO_B6" , 7000 } , 
        { 7 , "DUT_RLY_ACBUS_NEG" , "CH1_DUT/IO_B7" , 8000 } , 
        { 8 , "ABUS_CAL_RLY_ABUS1_POS" , "CH1_ABUSCAL_B0" , 9000 } , 
        { 9 , "ABUS_CAL_RLY_ABUS3_NEG" , "CH1_ABUSCAL_B1" , 10000 } , 
        { 10 , "ABUS_CAL_RLY_FH_POS" , "CH1_ABUSCAL_B2" , 11000 } , 
        { 11 , "ABUS_CAL_RLY_FH_NEG" , "CH1_ABUSCAL_B3" , 12000 } , 
        { 12 , "ABUS_CAL_RLY_FL_NEG" , "CH1_ABUSCAL_B4" , 13000 } , 
        { 13 , "AC_SENSE_RLY_ABUS2_ABUS1" , "CH1_ABUSSENS_B0" , 14000 } , 
        { 14 , "AC_SENSE_RLY_ABUS4_ABUS3" , "CH1_ABUSSENS_B1" , 15000 } , 
        { 15 , "AC_SENSE_RLY_CAL_SH_FH" , "CH1_ABUSSENS_B2" , 16000 } , 
        { 16 , "AC_SENSE_RLY_CAL_SL_FL" , "CH1_ABUSSENS_B3" , 17000 } , 
        { 17 , "AC_SENSE_RLY_CAL_FL_GND" , "CH1_ABUSSENS_B4" , 18000 } , 
        { 18 , "SRC_OFFSET_RLY_INT_REF" , "CH1_SRCSEL_B0" , 19000 } , 
        { 19 , "SRC_OFFSET_RLY_DUT_REF" , "CH1_SRCSEL_B1" , 20000 } , 
        { 20 , "SRC_OFFSET_RLY_ABUS" , "CH1_SRCSEL_B2" , 21000 } , 
        { 21 , "SRC_OFFSET_RLY_GND" , "CH1_SRCSEL_B3" , 22000 } , 
        { 34 , "DUT_RLY_A_POS" , "CH2_DUT/IO_B0" , 23000 } , 
        { 35 , "DUT_RLY_A_NEG" , "CH2_DUT/IO_B1" , 24000 } , 
        { 36 , "DUT_RLY_REF_A" , "CH2_DUT/IO_B2" , 25000 } , 
        { 37 , "DUT_RLY_B_POS" , "CH2_DUT/IO_B3" , 26000 } , 
        { 38 , "DUT_RLY_B_NEG" , "CH2_DUT/IO_B4" , 27000 } , 
        { 39 , "DUT_RLY_REF_B" , "CH2_DUT/IO_B5" , 28000 } , 
        { 40 , "DUT_RLY_ACBUS_POS" , "CH2_DUT/IO_B6" , 29000 } , 
        { 41 , "DUT_RLY_ACBUS_NEG" , "CH2_DUT/IO_B7" , 30000 } , 
        { 42 , "ABUS_CAL_RLY_ABUS1_POS" , "CH2_ABUSCAL_B0" , 31000 } , 
        { 43 , "ABUS_CAL_RLY_ABUS3_NEG" , "CH2_ABUSCAL_B1" , 32000 } , 
        { 44 , "ABUS_CAL_RLY_FH_POS" , "CH2_ABUSCAL_B2" , 33000 } , 
        { 45 , "ABUS_CAL_RLY_FH_NEG" , "CH2_ABUSCAL_B3" , 34000 } , 
        { 46 , "ABUS_CAL_RLY_FL_NEG" , "CH2_ABUSCAL_B4" , 35000 } , 
        { 47 , "SRC_OFFSET_RLY_INT_REF" , "CH2_SRCSEL_B0" , 36000 } , 
        { 48 , "SRC_OFFSET_RLY_DUT_REF" , "CH2_SRCSEL_B1" , 37000 } , 
        { 49 , "SRC_OFFSET_RLY_ABUS" , "CH2_SRCSEL_B2" , 38000 } , 
        { 50 , "SRC_OFFSET_RLY_GND" , "CH2_SRCSEL_B3" , 39000 } , 
        { 23 , "ATTEN_OUT_RLY_6DB_POS_OUT" , "K1" , 40000 } , 
        { 81 , "ATTEN_USER_OUT_RLY_6DB_IN" , "K2" , 41000 } , 
        { 79 , "ATTEN_USER_OUT_RLY_3DB_OUT" , "K4" , 42000 } , 
        { 83 , "ATTEN_USER_OUT_RLY_6DB_BYPASS" , "K5" , 43000 } , 
        { 26 , "ATTEN_OUT_RLY_6DB_POS_BYPASS" , "K7" , 44000 } , 
        { 31 , "ATTEN_OUT_RLY_3DB_NEG_OUT" , "K10" , 45000 } , 
        { 33 , "ATTEN_OUT_RLY_3DB_NEG_BYPASS" , "K11" , 46000 } , 
        { 30 , "ATTEN_OUT_RLY_3DB_NEG_IN" , "K12" , 47000 } , 
        { 77 , "ATTEN_USER_OUT_RLY_6DB_BYPASS" , "K14" , 48000 } , 
        { 24 , "ATTEN_OUT_RLY_6DB_NEG_IN" , "K16" , 49000 } , 
        { 25 , "ATTEN_OUT_RLY_6DB_NEG_OUT" , "K19" , 50000 } , 
        { 29 , "ATTEN_OUT_RLY_3DB_POS_OUT" , "K20" , 51000 } , 
        { 75 , "ATTEN_USER_OUT_RLY_6DB_IN" , "K27" , 52000 } , 
        { 108 , "COMP_RLY_50_OHM_NEG" , "K28" , 53000 } , 
        { 28 , "ATTEN_OUT_RLY_3DB_POS_IN" , "K29" , 54000 } , 
        { 27 , "ATTEN_OUT_RLY_6DB_NEG_BYPASS" , "K30" , 55000 } , 
        { 85 , "ATTEN_USER_OUT_RLY_3DB_OUT" , "K31" , 56000 } , 
        { 32 , "ATTEN_OUT_RLY_3DB_POS_BYPASS" , "K33" , 57000 } , 
        { 22 , "ATTEN_OUT_RLY_6DB_POS_IN" , "K34" , 58000 } , 
        { 80 , "ATTEN_USER_OUT_RLY_3DB_BYPASS" , "K37" , 59000 } , 
        { 82 , "ATTEN_USER_OUT_RLY_6DB_OUT" , "K38" , 60000 } , 
        { 86 , "ATTEN_USER_OUT_RLY_3DB_BYPASS" , "K39" , 61000 } , 
        { 107 , "COMP_RLY_50_OHM_POS" , "K40" , 62000 } , 
        { 76 , "ATTEN_USER_OUT_RLY_6DB_OUT" , "K41" , 63000 } , 
        { 78 , "ATTEN_USER_OUT_RLY_3DB_IN" , "K44" , 64000 } , 
        { 84 , "ATTEN_USER_OUT_RLY_3DB_IN" , "K46" , 65000 } , 
        { 66 , "ATTEN_IN_RLY_6DB_NEG_IN" , "K47" , 66000 } , 
        { 73 , "ATTEN_IN_RLY_3DB_NEG_OUT" , "K49" , 67000 } , 
        { 63 , "ATTEN_IN_RLY_6DB_POS_IN" , "K50" , 68000 } , 
        { 69 , "ATTEN_IN_RLY_3DB_POS_IN" , "K51" , 69000 } , 
        { 71 , "ATTEN_IN_RLY_3DB_POS_BYPASS" , "K53" , 70000 } , 
        { 65 , "ATTEN_IN_RLY_6DB_POS_BYPASS" , "K54" , 71000 } , 
        { 106 , "COMP_RLY_GND_NEG" , "K55" , 72000 } , 
        { 103 , "COMP_RLY_DAC_POS" , "K56" , 73000 } , 
        { 74 , "ATTEN_IN_RLY_3DB_NEG_BYPASS" , "K57" , 74000 } , 
        { 64 , "ATTEN_IN_RLY_6DB_POS_OUT" , "K58" , 75000 } , 
        { 70 , "ATTEN_IN_RLY_3DB_POS_OUT" , "K60" , 76000 } , 
        { 72 , "ATTEN_IN_RLY_3DB_NEG_IN" , "K61" , 77000 } , 
        { 67 , "ATTEN_IN_RLY_6DB_NEG_OUT" , "K62" , 78000 } , 
        { 104 , "COMP_RLY_GND_POS" , "K63" , 79000 } , 
        { 105 , "COMP_RLY_DAC_NEG" , "K64" , 80000 } , 
        { 68 , "ATTEN_IN_RLY_6DB_NEG_BYPASS" , "K65" , 81000 } , 
        { 59 , "ATTEN_OUT_RLY_3DB_NEG_IN" , "K67" , 82000 } , 
        { 89 , "FILTER_RLY_50MHZ_IN_NEG" , "K68" , 83000 } , 
        { 90 , "FILTER_RLY_50MHZ_OUT_NEG" , "K69" , 84000 } , 
        { 87 , "FILTER_RLY_50MHZ_IN_POS" , "K70" , 85000 } , 
        { 88 , "FILTER_RLY_50MHZ_OUT_POS" , "K71" , 86000 } , 
        { 91 , "FILTER_RLY_70MHZ_IN_POS" , "K72" , 87000 } , 
        { 92 , "FILTER_RLY_70MHZ_OUT_POS" , "K73" , 88000 } , 
        { 93 , "FILTER_RLY_70MHZ_IN_NEG" , "K74" , 89000 } , 
        { 94 , "FILTER_RLY_70MHZ_OUT_NEG" , "K75" , 90000 } , 
        { 97 , "FILTER_RLY_100MHZ_IN_NEG" , "K76" , 91000 } , 
        { 98 , "FILTER_RLY_100MHZ_OUT_NEG" , "K77" , 92000 } , 
        { 95 , "FILTER_RLY_100MHZ_IN_POS" , "K78" , 93000 } , 
        { 96 , "FILTER_RLY_100MHZ_OUT_POS" , "K79" , 94000 } , 
        { 99 , "FILTER_RLY_BYPASS_IN_POS" , "K80" , 95000 } , 
        { 100 , "FILTER_RLY_BYPASS_OUT_POS" , "K81" , 96000 } , 
        { 101 , "FILTER_RLY_BYPASS_IN_NEG" , "K82" , 97000 } , 
        { 102 , "FILTER_RLY_BYPASS_OUT_NEG" , "K83" , 98000 } , 
        { 131 , "ATTEN_SYS_OUT_RLY_6DB_OUT" , "K84" , 99000 } , 
        { 61 , "ATTEN_OUT_RLY_3DB_POS_BYPASS" , "K87" , 100000 } , 
        { 57 , "ATTEN_OUT_RLY_3DB_POS_IN" , "K88" , 101000 } , 
        { 125 , "ATTEN_USER_OUT_RLY_3DB_OUT" , "K89" , 102000 } , 
        { 53 , "ATTEN_OUT_RLY_6DB_NEG_IN" , "K90" , 103000 } , 
        { 56 , "ATTEN_OUT_RLY_6DB_NEG_BYPASS" , "K93" , 104000 } , 
        { 55 , "ATTEN_OUT_RLY_6DB_POS_BYPASS" , "K96A" , 105000 } , 
        { 51 , "ATTEN_OUT_RLY_6DB_POS_IN" , "K96B" , 106000 } , 
        { 54 , "ATTEN_OUT_RLY_6DB_NEG_OUT" , "K98" , 107000 } , 
        { 134 , "ATTEN_SYS_OUT_RLY_3DB_OUT" , "K99" , 108000 } , 
        { 121 , "ATTEN_USER_OUT_RLY_6DB_IN" , "K103" , 109000 } , 
        { 156 , "COMP_RLY_50_OHM_POS" , "K104" , 110000 } , 
        { 60 , "ATTEN_OUT_RLY_3DB_NEG_OUT" , "K110" , 111000 } , 
        { 132 , "ATTEN_SYS_OUT_RLY_6DB_BYPASS" , "K111" , 112000 } , 
        { 124 , "ATTEN_USER_OUT_RLY_3DB_IN" , "K112" , 113000 } , 
        { 123 , "ATTEN_USER_OUT_RLY_6DB_BYPASS" , "K113" , 114000 } , 
        { 122 , "ATTEN_USER_OUT_RLY_6DB_OUT" , "K115" , 115000 } , 
        { 62 , "ATTEN_OUT_RLY_3DB_NEG_BYPASS" , "K116" , 116000 } , 
        { 157 , "COMP_RLY_50_OHM_NEG" , "K117" , 117000 } , 
        { 58 , "ATTEN_OUT_RLY_3DB_POS_OUT" , "K118" , 118000 } , 
        { 52 , "ATTEN_OUT_RLY_6DB_POS_OUT" , "K121" , 119000 } , 
        { 133 , "ATTEN_SYS_OUT_RLY_3DB_IN" , "K122" , 120000 } , 
        { 126 , "ATTEN_USER_OUT_RLY_3DB_BYPASS" , "K123" , 121000 } , 
        { 130 , "ATTEN_SYS_OUT_RLY_6DB_IN" , "K127" , 122000 } , 
        { 114 , "ATTEN_IN_RLY_6DB_NEG_BYPASS" , "K128" , 123000 } , 
        { 153 , "COMP_RLY_GND_POS" , "K130" , 124000 } , 
        { 109 , "ATTEN_IN_RLY_6DB_POS_IN" , "K131" , 125000 } , 
        { 117 , "ATTEN_IN_RLY_3DB_POS_BYPASS" , "K132" , 126000 } , 
        { 116 , "ATTEN_IN_RLY_3DB_POS_OUT" , "K133" , 127000 } , 
        { 112 , "ATTEN_IN_RLY_6DB_NEG_IN" , "K134" , 128000 } , 
        { 152 , "COMP_RLY_DAC_POS" , "K136" , 129000 } , 
        { 119 , "ATTEN_IN_RLY_3DB_NEG_OUT" , "K137" , 130000 } , 
        { 118 , "ATTEN_IN_RLY_3DB_NEG_IN" , "K139" , 131000 } , 
        { 115 , "ATTEN_IN_RLY_3DB_POS_IN" , "K140" , 132000 } , 
        { 120 , "ATTEN_IN_RLY_3DB_NEG_BYPASS" , "K141" , 133000 } , 
        { 154 , "COMP_RLY_DAC_NEG" , "K142" , 134000 } , 
        { 113 , "ATTEN_IN_RLY_6DB_NEG_OUT" , "K144" , 135000 } , 
        { 155 , "COMP_RLY_GND_NEG" , "K145" , 136000 } , 
        { 110 , "ATTEN_IN_RLY_6DB_POS_OUT" , "K146" , 137000 } , 
        { 111 , "ATTEN_IN_RLY_6DB_POS_BYPASS" , "K147" , 138000 } , 
        { 137 , "FILTER_RLY_50MHZ_OUT_POS" , "K152" , 139000 } , 
        { 136 , "FILTER_RLY_50MHZ_IN_POS" , "K153" , 140000 } , 
        { 139 , "FILTER_RLY_50MHZ_OUT_NEG" , "K154" , 141000 } , 
        { 138 , "FILTER_RLY_50MHZ_IN_NEG" , "K155" , 142000 } , 
        { 147 , "FILTER_RLY_100MHZ_OUT_NEG" , "K156" , 143000 } , 
        { 146 , "FILTER_RLY_100MHZ_IN_NEG" , "K157" , 144000 } , 
        { 145 , "FILTER_RLY_100MHZ_OUT_POS" , "K158" , 145000 } , 
        { 144 , "FILTER_RLY_100MHZ_IN_POS" , "K159" , 146000 } , 
        { 141 , "FILTER_RLY_70MHZ_OUT_POS" , "K160" , 147000 } , 
        { 140 , "FILTER_RLY_70MHZ_IN_POS" , "K161" , 148000 } , 
        { 143 , "FILTER_RLY_70MHZ_OUT_NEG" , "K162" , 149000 } , 
        { 142 , "FILTER_RLY_70MHZ_IN_NEG" , "K163" , 150000 } , 
        { 151 , "FILTER_RLY_BYPASS_OUT_NEG" , "K164" , 151000 } , 
        { 150 , "FILTER_RLY_BYPASS_IN_NEG" , "K165" , 152000 } , 
        { 149 , "FILTER_RLY_BYPASS_OUT_POS" , "K166" , 153000 } , 
        { 148 , "FILTER_RLY_BYPASS_IN_POS" , "K167" , 154000 } , 
        { 135 , "ATTEN_SYS_OUT_RLY_3DB_BYPASS" , "K194" , 155000 }

        };
    }
  
void checkForResetInit();
bool runReportCountTest();
bool runResetTest();

extern "C" TESTAPP_API CCV_STATE AWGHSB_RelayCountTest(void)
{
    
    bool relayCycleCountReset(false);
    DiagSupportLib::GetCharParameter("RelayCycleCountReset", relayCycleCountReset);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    
    tester->DLogTestTitle("awghsb: Relay Count Test.");
    
    if (verbose)
        Core::TesterBusIf().enableLog();
        
    if (relayCycleCountReset)
    {
        runResetTest();
        AwgHsbLoadSwitchCount(g_slot);
    }
    else
    {
        runReportCountTest();
    }

    if (verbose)
        Core::TesterBusIf().disableLog();

    return CCV_PASSED;
}


bool writeEepromData(Core::Instrument* myInstr, Core::HWContext& hwc, const std::vector<unsigned>& valuesToWrite)
{
    if (!valuesToWrite.empty())
    {
        Core::Eeprom &relayCountEeprom(myInstr->getEeprom("relayCount"));
        Cosmos::ArrayOfOctet buff((unsigned char *) valuesToWrite.data(), valuesToWrite.size() * sizeof(unsigned), false);
        try
        {
            relayCountEeprom.writeArr(hwc, 0, buff);
        }
        catch (Cosmos::BaseException &err)
        {
            hwc.getCOut() << "IdEeprom write error: " << err.getErrorData().getDetail()
                          << ", " << myInstr->getEeprom("relayCount") << std::endl;
            Cosmos::BaseException::clearException();
            return false;
        }
    }
    return true;
}

bool processRelayData(const std::vector<unsigned>& resultVector, std::vector<RelayInfo>& inputFileData, bool isSim)
{
    for (auto it = relayDataTable.begin(); it != relayDataTable.end(); ++it)
    {
        RelayInfo rlyDataBuff;
        unsigned int count = isSim ? it->testId * 1000 : resultVector[it->addr];
        rlyDataBuff.name = it->refName;
        rlyDataBuff.count = count;
        inputFileData.push_back(rlyDataBuff);

    }
    return true;
}
 
Core::Instrument* getInstrument(UINT slot)
{
    Core::Instrument *myInstr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    if (!myInstr)
    {
        std::stringstream detail;
        detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
        COSMOS_THROW(LTXC::Cosmos::RuntimeError, "Core::Instrument object not found", detail.str());
        return nullptr;
    }
    return myInstr;
}

 

std::vector<unsigned> updateRelayCounts(const std::vector<RelayInfo>& outputFileData, std::vector<unsigned>& resultVector, UINT slot)
{
    std::vector<unsigned> valuesToWrite = resultVector;
    auto out = outputFileData.begin();
    for (auto it = relayDataTable.begin(); it != relayDataTable.end(); ++it)
    {
        if (out != outputFileData.end() && out->name == it->refName)
        {
            auto updatedCount = out->count;
            valuesToWrite[it->addr] = updatedCount;
            std::string dlogMsg = "Reset " + it->refName;
            status &= GenericDlog::DLog(it->testId, slot, 0, updatedCount, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_NONE, dlogMsg.c_str());
            ++out;
        }
    }
    return valuesToWrite;
}

bool runResetTest()
{
    bool removeFiles(true);
    DiagSupportLib::GetCharParameter("RemoveDataFiles", removeFiles);
    bool isSim = TesterBusIf::isSimMode();
    const char *filesDirectoryPathStr = tester->GetGParmString("FilesDirectoryPath");
    std::string filesDirectoryPath = std::string(filesDirectoryPathStr);
    UINT slot = g_slot;
 
    if (verbose) tester->DLogTestSubtitle("awghsb: Relay Count Run Reset.");
 
    Core::HWContext hwc;
    Core::Instrument* myInstr = getInstrument(slot);
    if(myInstr == nullptr) return false;

    // Gets a copy of the current switch count of the driver map
    std::vector<unsigned> resultVector = AwgHsbGetSwitchCount(slot);
   
    std::vector<RelayInfo> inputFileData;
    processRelayData(resultVector, inputFileData, isSim);
 
    std::string inputFileTitle, inputFileName, outputFileName;
    getInputFileNameTitle(slot, inputFileName, inputFileTitle);
    outputFileName = filesDirectoryPath + "Output_" + inputFileName;
    inputFileName = filesDirectoryPath + inputFileName;
 
    if (verbose) std::cout << "getInputFileNameTitle: Input File Name  " << inputFileName << " , OutPut File Name:  " << outputFileName << " , Input File Title: " << inputFileTitle << std::endl;
 
    if (createInputFile(inputFileName, inputFileTitle, inputFileData)) {
        GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0, "A problem occured reading instrument relay data input file: ", inputFileName.c_str());
        return false;
    }
 
    launchRelayCountGUI(inputFileName, outputFileName);
    //Delete input file
    if(removeFiles)
    {
        std::remove(inputFileName.c_str());
    }
    
    std::vector<RelayInfo> outputFileData;
    if (readOutputFile(outputFileName, outputFileData)) {
        GenericDlog::DLogTestMessage(0, "No relay selected to be reset. Window exited");
        return false;
    }
 
    std::vector<unsigned> valuesToWrite  = updateRelayCounts(outputFileData, resultVector, slot);
    
    //Delete output file
    if(removeFiles)
    {
        std::remove(outputFileName.c_str());
    }
 
    return writeEepromData(myInstr, hwc, valuesToWrite);
}
 
bool runReportCountTest()
{
    if (verbose) tester->DLogTestSubtitle("awghsb: Relay Count Report Count.");
    bool status = true;
    bool isSim = TesterBusIf::isSimMode();
    UINT slot = g_slot;
 
    //Gets a copy of the current switch count of the driver map
    std::vector<unsigned> resultVector = AwgHsbGetSwitchCount(slot);
 
    for (auto it = relayDataTable.begin(); it != relayDataTable.end(); ++it)
    {
        unsigned int count = isSim ? it->testId * 1000 : resultVector[it->addr];
        std::string dlogMsg = "Relay Cycle Count: " + it->refName + " - " + it->name;
        status &= GenericDlog::DLog(it->testId, slot, 0, count, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_NONE, dlogMsg.c_str());
    }
    return status;

}
