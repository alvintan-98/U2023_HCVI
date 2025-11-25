/****************************************************************************\
* (c) Copyright 2019-2020, Cohu, Inc.                                        *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_DigDdsRegRWTest.cpp
//
// Purpose: Tests the Read/Write for each instruction on the DDS. 
//
// History:
//          04/09/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_DigDdsRegRWTest.h"
#include "config/icpi_wdsp/WDSPGlobals.h"                         // for MAX_CHANNELS_PER_SEGMENT
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "instrument_generic/generic/Instrument.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h"                                       // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                          // for GenericDlog::
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"                   // WDSP registers
#include "WDSP_Check_TestID_Registry.h"                           // for WDSP_ck_Registry
#include "../common/WDSP_DiagUtil.h"
#include "include/dev/UnisonDriver.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace WDSP_DIG;
using namespace WDSP_DIG::SEG1::SAIL;

namespace
{
    const int numDds = 2; // Clk1074 & DIG DDS
    const int dds[numDds] = { 0x1 /*Clk1074*/, 0x3 /*DIG*/};
    const int freqTuningWord[numDds][4] = {{0x0000, 0x5A00, 0x0262, 0x0000},  // FTW for Clk1074 DDS
                                           {0x0000, 0xECC0, 0x1C4F, 0x0000}}; // FTW for DIG DDS

    const int instruction[] ={  0x10,   0x11,   0x12,   0x13,   0x14,   0x15,   0x16,   0x17,   0x18};
    int dataToWrite0[]={0x0099, 0x0090, 0x0012, 0x0000, 0x0000, 0x0005, 0x01FF, 0x0000, 0x0000};
    int dataToWrite1[]={0x1982, 0x0000, 0x0004, 0x0001, 0xECC0, 0x0000, 0x0000, 0x0000, 0x0000};
    int dataToWrite2[]={0x0000, 0x0000, 0x0000, 0x0000, 0x1C4F, 0x0000, 0x0000, 0x0000, 0x0000};
    int dataToWrite3[]={0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    const int numInst = sizeof(instruction)/sizeof(instruction[0]);

    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }
}

LTXC::DCVAPI::DiagStatus WDSP_DigDdsRegRWTest::Execute(const utl_IPinML& iPins)
{
    using namespace WDSP_DIG::SPIBUS::KAYAK;
    bool testPassed = true;
    int testID = 0;
    char    message[128];

    DCV::GenericDlog::useRegistry(WDSP_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Pick one resource per segment
    PinGroupFilter oneRsrcPerSlot(iPins, 0); // 1 per board
    utl_IPinML iPinsPerSlot(oneRsrcPerSlot.PinMLGroup());

    const Core::Resource gRsrc(iPinsPerSlot.GetFilteredTesterBusResource());

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)
    {
        int slot = slotItr.getSlotId();

        Core::Instrument &instr(slotItr.getInstrument());
        Core::RegisterBus &regBus(instr.getRegisterBusByName("Kayak"));
        reg.setRegisterBus( regBus  );
        Core::Resource rsrc = *(slotItr);
        Core::HWContext::ResourcePusher pushit(hwc, rsrc);

        reg.write(CLK_DDS_CSR_Kayak, (CLK_DDS_CSR_Kayak_DDS_RST | CLK_DDS_CSR_Kayak_DDS_RST_WE)); // reset the dds
        WDSPDcvUtil::kayakStatusPoller(hwc, rsrc);
        reg.write(CLK_DDS_CSR_Kayak, (CLK_DDS_CSR_Kayak_DDS_RST_WE)); // unset reset of the dds
        WDSPDcvUtil::kayakStatusPoller(hwc, rsrc);

        // check for DDS busy
        WDSPDcvUtil::kayakStatusPoller(hwc, rsrc);

        for(int ddsIndex = 0; ddsIndex < numDds; ddsIndex++) // Test both Clk1074 and DIG DDS
        {
            if (ddsIndex == 0)
                GenericDlog::DLogSubtitle("Clk1074 DDS");
            else if (ddsIndex == 1)
                GenericDlog::DLogSubtitle("DIG DDS");

            dataToWrite0[4] = freqTuningWord[ddsIndex][0];
            dataToWrite1[4] = freqTuningWord[ddsIndex][1];
            dataToWrite2[4] = freqTuningWord[ddsIndex][2];
            dataToWrite3[4] = freqTuningWord[ddsIndex][3];

            reg.write(CLK_DDS_CSR_Kayak, (dds[ddsIndex] | CLK_DDS_CSR_Kayak_DDS_SEL_WE)); // Select the DIG DDS.

            // Write data to memory for each instruction
            for(int index = 0; index<numInst; ++index)
            {
                reg.write(CLK_DDS_DATA0_Kayak, dataToWrite0[index]); // write data0
                reg.write(CLK_DDS_DATA1_Kayak, dataToWrite1[index]); // write data1
                reg.write(CLK_DDS_DATA2_Kayak, dataToWrite2[index]); // write data2
                reg.write(CLK_DDS_DATA3_Kayak, dataToWrite3[index]); // write data3

                reg.write(CLK_DDS_INS_Kayak, ((instruction[index] << CLK_DDS_INS_Kayak_INST_OFFSET) | CLK_DDS_INS_Kayak_INST_WE | CLK_DDS_INS_Kayak_RW_WE)); // set to instruction, and set RW to Write (0)

                // check for DDS busy
                WDSPDcvUtil::kayakStatusPoller(hwc, rsrc);
            }

            // Read data from memory for each instruction
            for(int index = 0; index<numInst; ++index)
            {
                reg.write(CLK_DDS_INS_Kayak, ((instruction[index] << CLK_DDS_INS_Kayak_INST_OFFSET) | CLK_DDS_INS_Kayak_INST_WE | CLK_DDS_INS_Kayak_RW | CLK_DDS_INS_Kayak_RW_WE)); // set RW to Read (1)

                // check for DDS busy
                WDSPDcvUtil::kayakStatusPoller(hwc, rsrc);

                std::stringstream sstream;
                sstream << "0x" << std::hex << instruction[index];
                std::string instString = sstream.str();

                strcpy(message, "DATA0 Inst: ");
                strcat(message, instString.c_str());
                int readData0 = isSim() ? dataToWrite0[index] : reg.read(CLK_DDS_DATA0_Kayak); // read data0
                testPassed &= GenericDlog::DLog(testID+(ddsIndex*1000)+(index*100)+10, slot, kayakChan, readData0, dataToWrite0[index], dataToWrite0[index], dataToWrite0[index], DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, message);

                strcpy(message, "DATA1 Inst: ");
                strcat(message, instString.c_str());
                int readData1 = isSim() ? dataToWrite1[index] :  reg.read(CLK_DDS_DATA1_Kayak); // read data1
                testPassed &= GenericDlog::DLog(testID+(ddsIndex*1000)+(index*100)+20, slot, kayakChan, readData1, dataToWrite1[index], dataToWrite1[index], dataToWrite1[index], DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, message);

                strcpy(message, "DATA2 Inst: ");
                strcat(message, instString.c_str());
                int readData2 = isSim() ? dataToWrite2[index] :  reg.read(CLK_DDS_DATA2_Kayak); // read data2
                testPassed &= GenericDlog::DLog(testID+(ddsIndex*1000)+(index*100)+30, slot, kayakChan, readData2, dataToWrite2[index], dataToWrite2[index], dataToWrite2[index], DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, message);

                strcpy(message, "DATA3 Inst: ");
                strcat(message, instString.c_str());
                int readData3 = isSim() ? dataToWrite3[index] :  reg.read(CLK_DDS_DATA3_Kayak); // read data3
                testPassed &= GenericDlog::DLog(testID+(ddsIndex*1000)+(index*100)+40, slot, kayakChan, readData3, dataToWrite3[index], dataToWrite3[index], dataToWrite3[index], DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, message);
            } // for(int index = 0; index<numInst; ++index)
        }

        // Restore board
        reg.write(CLK_DDS_CSR_Kayak, (CLK_DDS_CSR_Kayak_DDS_RST | CLK_DDS_CSR_Kayak_DDS_RST_WE)); // reset the dds
        reg.write(CLK_DDS_CSR_Kayak, (CLK_DDS_CSR_Kayak_DDS_RST_WE)); // unset reset of the dds

        for(int ddsIndex = 0; ddsIndex < numDds; ddsIndex++)
        {
            reg.write(CLK_DDS_CSR_Kayak, (dds[ddsIndex] | CLK_DDS_CSR_Kayak_DDS_SEL_WE)); // Select the DIG DDS.

            dataToWrite0[4] = freqTuningWord[ddsIndex][0];
            dataToWrite1[4] = freqTuningWord[ddsIndex][1];
            dataToWrite2[4] = freqTuningWord[ddsIndex][2];
            dataToWrite3[4] = freqTuningWord[ddsIndex][3];

            // Reset to default state
            for(int index = 0; index<numInst; ++index)
            {
                if((index == 0 /*0x10*/) | (index == 1 /*0x11*/) | (index == 4 /*0x14*/))
                {
                    reg.write(CLK_DDS_DATA0_Kayak, dataToWrite0[index]); // write data0
                    reg.write(CLK_DDS_DATA1_Kayak, dataToWrite1[index]); // write data1
                    reg.write(CLK_DDS_DATA2_Kayak, dataToWrite2[index]); // write data2
                    reg.write(CLK_DDS_DATA3_Kayak, dataToWrite3[index]); // write data3

                    reg.write(CLK_DDS_INS_Kayak, ((instruction[index] << CLK_DDS_INS_Kayak_INST_OFFSET) | CLK_DDS_INS_Kayak_INST_WE | CLK_DDS_INS_Kayak_RW_WE)); // set to instruction, and set RW to Write (0)

                    // check for DDS busy
                    WDSPDcvUtil::kayakStatusPoller(hwc, rsrc);
                }
            }
        }
        // TODO: re-initialize the clock subsystem. Possible solution is to use the postload event.

    } // for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_DigDdsRegRWTest::TaskCleanup(const utl_IPinML& iPins)
{
//    const int numDds = 2; // Clk1074 & DIG DDS
//    const int dds[numDds] = { 0x1 /*Clk1074*/, 0x3 /*DIG*/};
//    const int freqTuningWord[numDds][4] = {{0x0000, 0x5A00, 0x0262, 0x0000},  // FTW for Clk1074 DDS
//                                           {0x0000, 0xECC0, 0x1C4F, 0x0000}}; // FTW for DIG DDS
//    int instruction[] ={  0x10,   0x11,   0x12,   0x13,   0x14,   0x15,   0x16,   0x17,   0x18};
//    int dataToWrite0[]={0x0099, 0x0090, 0x0012, 0x0000, 0x0000, 0x0005, 0x01FF, 0x0000, 0x0000};
//    int dataToWrite1[]={0x0902, 0x0000, 0x0004, 0x0001, 0xECC0, 0x0000, 0x0000, 0x0000, 0x0000};
//    int dataToWrite2[]={0x0000, 0x0000, 0x0000, 0x0000, 0x1C4F, 0x0000, 0x0000, 0x0000, 0x0000};
//    int dataToWrite3[]={0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
//    int numInst = sizeof(instruction)/sizeof(instruction[0]);

    using namespace WDSP_DIG::SPIBUS::KAYAK;
    bool testPassed = true;
    char    message[128];
    PinGroupFilter oneRsrcPerSlot(iPins, 0); // 1 per board
    utl_IPinML iPinsPerSlot(oneRsrcPerSlot.PinMLGroup());
    utl_IPinML digAiPins;
    PinML digAPins;
    WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);
    sprintf(message, "Memory init bit failed: Make sure Memory Init Check passes ");

    const Core::Resource gRsrc(iPinsPerSlot.GetFilteredTesterBusResource());

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    UTL_DRIVER_MANAGER *dspMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_PROPERTY_MANAGER *dspPM = dspMgr->GetDriver(UTL_DRIVER_NAME_WDSP_DIG)->GetPropertyManager();    
    UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)
    {
        Core::Instrument &instr(slotItr.getInstrument());
        Core::RegisterBus &regBus(instr.getRegisterBusByName("Kayak"));
        reg.setRegisterBus( regBus  );

        reg.write(CLK_DDS_CSR_Kayak, (CLK_DDS_CSR_Kayak_DDS_RST | CLK_DDS_CSR_Kayak_DDS_RST_WE)); // reset the dds
        reg.write(CLK_DDS_CSR_Kayak, (CLK_DDS_CSR_Kayak_DDS_RST_WE)); // unset reset bit of the dds

        for(int ddsIndex = 0; ddsIndex < numDds; ddsIndex++)
        {
            reg.write(CLK_DDS_CSR_Kayak, (dds[ddsIndex] | CLK_DDS_CSR_Kayak_DDS_SEL_WE)); // Select the DIG DDS.

            dataToWrite0[4] = freqTuningWord[ddsIndex][0];
            dataToWrite1[4] = freqTuningWord[ddsIndex][1];
            dataToWrite2[4] = freqTuningWord[ddsIndex][2];
            dataToWrite3[4] = freqTuningWord[ddsIndex][3];

            // Reset to default state
            for(int index = 0; index<numInst; ++index)
            {
                if((index == 0 /*0x10*/) | (index == 1 /*0x11*/) | (index == 4 /*0x14*/))
                {
                    reg.write(CLK_DDS_DATA0_Kayak, dataToWrite0[index]); // write data0
                    reg.write(CLK_DDS_DATA1_Kayak, dataToWrite1[index]); // write data1
                    reg.write(CLK_DDS_DATA2_Kayak, dataToWrite2[index]); // write data2
                    reg.write(CLK_DDS_DATA3_Kayak, dataToWrite3[index]); // write data3

                    reg.write(CLK_DDS_INS_Kayak, ((instruction[index] << CLK_DDS_INS_Kayak_INST_OFFSET) | CLK_DDS_INS_Kayak_INST_WE | CLK_DDS_INS_Kayak_RW_WE)); // set to instruction, and set RW to Write (0)

                    // check for DDS busy
                    Core::Resource rsrc = *(slotItr);
                    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                    WDSPDcvUtil::kayakStatusPoller(hwc, rsrc);
                }
            }
        }
        // TODO: re-initialize the clock subsystem. Possible solution is to use the postload event.
        //UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
        //dvrMgr->GetDriver("WDSP")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
    }

    for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)
    {
        int slot = slotItr.getSlotId();

        for (Core::SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr)
        {
            int memInitRead = 0;
            int chan = (*segItr).getFirstResourceItem().getInstrRelativeId();
            reg.setResource(*segItr);

            memInitRead = (isSim() ? 1 : ((reg.read(SAIL_STATUS) & SAIL_STATUS_DIG_DDR_INIT_DONE) >> SAIL_STATUS_DIG_DDR_INIT_DONE_OFFSET));

            if (memInitRead == 0) {
                testPassed &= GenericDlog::DLog(10000, slot, WDSPConfigSupport::getDspRelChannelId(chan), memInitRead, 1, 1, 1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, message );
            }
        }
    }

    if (testPassed)
    {
        // call property UTL_WDSP_DIG_PR_INITIALIZE per slot
        PinGroupFilter oneRsrcPerSlot(iPins, 0); // 1 per board
        utl_IPinML iPinsPerSlot(oneRsrcPerSlot.PinMLGroup());
        for (utl_IPinMLIter pItr = iPinsPerSlot.Begin(); !pItr.End(); ++pItr)
        {
            PinML digPinML = UTL_GetPinMLFromPgid((*pItr).GetPgid());
            dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, digPinML, 1);
        }
    }
}
