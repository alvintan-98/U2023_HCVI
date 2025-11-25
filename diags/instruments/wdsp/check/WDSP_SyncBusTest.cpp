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
// Module: WDSP_SyncBusTest.cpp
//
// Purpose: Tests the connectivity from the backplane to Kayak. Also tests
//          connectivity from Kayak to Sailboat Seg 1, Kayak to Sailboat Seg 2
//          and vice versa.
//
// History:
//          10/11/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_SyncBusTest.h"
#include "dev/PinGroupFilter.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPSupport.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h"                                       // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                          // for GenericDlog::
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"               // WDSP registers
#include "WDSP_Check_TestID_Registry.h"                           // for WDSP_ck_Registry
#include "../common/WDSP_DiagUtil.h"
#include "include/dev/UnisonDriver.h"
#include "include/DcvSync.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace WDSP_DIG;
using namespace WDSP_DIG::SEG1::SAIL;

namespace
{
    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

    int getChannelToLog(int instrumentRelativeId)
    {
        return (WDSPConfigSupport::getDspRelChannelId(instrumentRelativeId));
    }

}

LTXC::DCVAPI::DiagStatus WDSP_SyncBusTest::Execute(const utl_IPinML& iPins)
{
    using namespace WDSP_DIG::SPIBUS::KAYAK;
    bool testPassed = true;
    int testID = 0;
    int slot = 0;
    int seg = 0;
    int samples = 3200;
    int sampleRate = 1900000000; // 1.9Ghz
    int captureWait = ((double(samples)/double(sampleRate))*1.5*1000000)+0.5; // in usec
    int expectedCaptureState = 0x0;
    int expectedCaptureCnt = 3200;
    int expectedNumLoopsAct = 1;
    int expectedNumAvgAct = 1;
    int expectedTrgSyncCnt = 1;
    int expectedTrgCpuCnt = 0;
    utl_IPinML digAiPins;
    PinML digAPins;
    WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);

    DCV::GenericDlog::useRegistry(WDSP_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    GenericDlog::DLogSubtitle("Backplane Trigger Test");

    PinGroupFilter oneRsrcPerSlot(iPins, 0); // 1 per board
    utl_IPinML iPinsPerSlot(oneRsrcPerSlot.PinMLGroup());

    const Core::Resource gRsrc(iPinsPerSlot.GetFilteredTesterBusResource());

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    int writeVal = 0x1;
    PinGroupFilter oneRsrcPerSeg(digAiPins, 4); // 1 per seg
    utl_IPinML iPinsPerSeg(oneRsrcPerSeg.PinMLGroup());
    Core::Resource aRsrc(iPinsPerSeg.GetFilteredTesterBusResource());
    const WDSPSupport &suppRef(WDSPSupport::reference());

    for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)
    {
        char    message[128];
        int slot = slotItr.getSlotId();
        sprintf(message, "Memory init bit failed: Make sure Memory Init Check passes ");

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
        UTL_DRIVER_MANAGER *dspMgr = UTL_DRIVER_MANAGER::GetDriverManager();
        UTL_PROPERTY_MANAGER *dspPM = dspMgr->GetDriver(UTL_DRIVER_NAME_WDSP_DIG)->GetPropertyManager();    
        // call property UTL_WDSP_DIG_PR_INITIALIZE per slot
        for (utl_IPinMLIter pItr = iPinsPerSlot.Begin(); !pItr.End(); ++pItr)
        {
            PinML digPinML = UTL_GetPinMLFromPgid((*pItr).GetPgid());
            dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, digPinML, 1);
        }
    }

    for(Core::SlotRsrcIter slotItr(aRsrc);!slotItr.atEnd();++slotItr)
    {
        slot = slotItr.getSlotId();

        Core::Instrument &instr(slotItr.getInstrument());
        Core::RegisterBus &regBusKayak(instr.getRegisterBusByName("Kayak"));

        g_sync->syncBusInit(slot);   // initialize sync

        for (int line=0; line<8; line++)
        {
            // To enable driving to all lines 
            // (reg SSBA_SYS_SYN_DIR & SSBA_SYS_SYN_CTRL)
            g_sync->syncBusMasterEnable(slot, line); // causes the cpix to connect
        }
        for (int line=0; line<8; line++)
        {
            for (int testLine=0; testLine<8; testLine++)
            {
                for (Core::SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr)
                {
                    int chan = (*segItr).getFirstResourceItem().getInstrRelativeId();
                    int writeValShifted = writeVal << testLine;

                    reg.setResource(*segItr);
                    reg.write(DIG_CAPTURE_SZ, samples); // 3200 samples
                    reg.write(DIG_NUM_LOOPS_REQ, (DIG_NUM_LOOPS_REQ_VAL_WE | (0x1 << DIG_NUM_LOOPS_REQ_VAL_OFFSET)));
                    reg.write(DIG_NUM_AVG_REQ, (DIG_NUM_AVG_REQ_VAL_WE | (0x1 << DIG_NUM_AVG_REQ_VAL_OFFSET)));
                    reg.write(DIG_CONTROL, (DIG_CONTROL_CAPTURE_STOP | DIG_CONTROL_ARM_DELAY_EN_WE | (DIG_CONTROL_ARM_DELAY_EN & 0x0)));
                    reg.write(DIG_SYNC_BUS, (DIG_SYNC_BUS_START_ENABLE_WE | DIG_SYNC_BUS_START_ENABLE));

                    Core::Resource rsrc = *(segItr);
                    Core::HWContext::ResourcePusher push(hwc, rsrc);

                    WDSPDcvUtil::sailPoller(hwc, rsrc, "DIG_CAPTURE_BUSY");

                    reg.write(DIG_CONTROL, (DIG_CONTROL_CAPTURE_ARM_WE | DIG_CONTROL_CAPTURE_ARM));
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // wait 1 ms

                    reg.setRegisterBus( regBusKayak  );

                    reg.write(TRG_EXT_RCV_Kayak, writeValShifted); // enable the backplane synchronization input transceiver for each input channels
                    reg.write(TRG_INT_RCV_Kayak, writeValShifted); // enable the Kayak to Sailboat transceiver for each input channels
                    if (chan/4 == 0) { // Seg 1
                        reg.write(TRG_START_SEL_Kayak, (TRG_START_SEL_Kayak_CH1_WE | ((testLine << TRG_START_SEL_Kayak_CH1_OFFSET) & TRG_START_SEL_Kayak_CH1) | TRG_START_SEL_Kayak_CH3_WE | ((0 << TRG_START_SEL_Kayak_CH3_OFFSET) & TRG_START_SEL_Kayak_CH3)));
                    }
                    else if (chan/4 == 1) { // Seg 2
                        reg.write(TRG_START_SEL_Kayak, (TRG_START_SEL_Kayak_CH1_WE | ((0 << TRG_START_SEL_Kayak_CH1_OFFSET) & TRG_START_SEL_Kayak_CH1) | TRG_START_SEL_Kayak_CH3_WE | ((testLine << TRG_START_SEL_Kayak_CH3_OFFSET) & TRG_START_SEL_Kayak_CH3)));
                    }
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // wait 1 ms

                    reg.setResource(*segItr);
                    rsrc = *(segItr);

                    WDSPDcvUtil::sailPoller(hwc, rsrc, "DIG_SPI_BUSY");

                    g_sync->syncBusCPUTrigger(slot, line);
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // wait 1 ms

                    for (Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr)
                    {
                        int chan = (*rsrcItr).getFirstResourceItem().getInstrRelativeId();

                        Core::Resource rsrc = *(rsrcItr);
                        Core::HWContext::ResourcePusher pushit(hwc, rsrc);

                        WDSPDcvUtil::sailPoller(hwc, rsrc, "DIG_SPI_BUSY");

                        std::stringstream captureIdleMessage;
                        std::stringstream captureCntMessage;
                        std::stringstream numLoopsActMessage;
                        std::stringstream numAvgActMessage;
                        std::stringstream trgSyncCntMessage;
                        std::stringstream trgCpuCntMessage;
                        captureIdleMessage << "Forcing sync line " << line+1 << " - Checking line " << testLine+1 << ": Capture Engine Idle";
                        captureCntMessage << "Forcing sync line " << line+1 << " - Checking line " << testLine+1 << ": Capture Count";
                        numLoopsActMessage << "Forcing sync line " << line+1 << " - Checking line " << testLine+1 << ": Number Of Loops Actual";
                        numAvgActMessage << "Forcing sync line " << line+1 << " - Checking line " << testLine+1 << ": Number Of UTP Averages Actual";
                        trgSyncCntMessage << "Forcing sync line " << line+1 << " - Checking line " << testLine+1 << ": Number Of Sync Triggers";
                        trgCpuCntMessage << "Forcing sync line " << line+1 << " - Checking line " << testLine+1 << ": Number Of CPU Triggers";


                        if (testLine == line)
                        {
                            expectedCaptureState = 0x0;
                            expectedCaptureCnt = 3200;
                            expectedNumLoopsAct = 1;
                            expectedNumAvgAct = 1;
                            expectedTrgSyncCnt = 1;
                            expectedTrgCpuCnt = 0;
                        }
                        else
                        {
                            expectedCaptureState = 0x1;
                            expectedCaptureCnt = 0;
                            expectedNumLoopsAct = 0;
                            expectedNumAvgAct = 0;
                            expectedTrgSyncCnt = 0;
                            expectedTrgCpuCnt = 0;
                        }

                        hwc.usDelay().wait(reg.getTag(captureWait).get()); // wait for capture to complete
                        reg.setResource(*rsrcItr);
                        int digStatusInactiveCaptureStateRead = (isSim() ? expectedCaptureState : (reg.read(DIG_STATUS) & DIG_STATUS_CAPTURE_BUSY) >> DIG_STATUS_CAPTURE_BUSY_OFFSET);
                        testPassed &= GenericDlog::DLog(testID+(100*(line+1))+10, slot, getChannelToLog(chan), digStatusInactiveCaptureStateRead, expectedCaptureState, expectedCaptureState, expectedCaptureState, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, captureIdleMessage.str().c_str() );
                        int digCaptureCntRead = (isSim() ? expectedCaptureCnt : reg.read(DIG_CAPTURE_CNT));
                        testPassed &= GenericDlog::DLog(testID+(100*(line+1))+20, slot, getChannelToLog(chan), digCaptureCntRead, expectedCaptureCnt, expectedCaptureCnt, expectedCaptureCnt, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, captureCntMessage.str().c_str() );
                        int digNumLoopsActRead = (isSim() ? expectedNumLoopsAct : reg.read(DIG_NUM_LOOPS_ACT));
                        testPassed &= GenericDlog::DLog(testID+(100*(line+1))+30, slot, getChannelToLog(chan), digNumLoopsActRead, expectedNumLoopsAct, expectedNumLoopsAct, expectedNumLoopsAct, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, numLoopsActMessage.str().c_str() );
                        int digNumAvgActRead = (isSim() ? expectedNumAvgAct : reg.read(DIG_NUM_AVG_ACT));
                        testPassed &= GenericDlog::DLog(testID+(100*(line+1))+40, slot, getChannelToLog(chan), digNumAvgActRead, expectedNumAvgAct, expectedNumAvgAct, expectedNumAvgAct, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, numAvgActMessage.str().c_str() );
                        int digTrgSyncCntRead = (isSim() ? expectedTrgSyncCnt : reg.read(DIG_TRG_SYNC_CNT));
                        testPassed &= GenericDlog::DLog(testID+(100*(line+1))+50, slot, getChannelToLog(chan), digTrgSyncCntRead, expectedTrgSyncCnt, expectedTrgSyncCnt, expectedTrgSyncCnt, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, trgSyncCntMessage.str().c_str() );
                        int digTrgCpuCntRead = (isSim() ? expectedTrgCpuCnt : reg.read(DIG_TRG_CPU_CNT));
                        testPassed &= GenericDlog::DLog(testID+(100*(line+1))+60, slot, getChannelToLog(chan), digTrgCpuCntRead, expectedTrgCpuCnt, expectedTrgCpuCnt, expectedTrgCpuCnt, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, trgCpuCntMessage.str().c_str() );

                        // Stop the capture to cleanup
                        Core::HWContext::ResourcePusher push(hwc, aRsrc);
                        suppRef.StopCapture(hwc, false); // true clears overrange bit using ADC_OVERRANGE_CLR bit in DIG_CONTROL register
                    }
                }

            }
            // Stop the capture to cleanup
            Core::HWContext::ResourcePusher push(hwc, aRsrc);
            suppRef.StopCapture(hwc, false); // true clears overrange bit using ADC_OVERRANGE_CLR bit in DIG_CONTROL register
        }

        reg.setRegisterBus( regBusKayak  );
        reg.write(TRG_EXT_RCV_Kayak, 0x0); // disable the backplane synchronization input transceiver for all 8 input channels
        reg.write(TRG_INT_RCV_Kayak, 0x0); // disable the Kayak to Sailboat transceiver for all 8 input channels
    }

    GenericDlog::DLogSubtitle("Kayak to Sailboat Trigger Test");

    for(Core::SlotRsrcIter slotItr(aRsrc);!slotItr.atEnd();++slotItr)
    {
        for (SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr)
        {
            Core::Instrument &instr(segItr.getInstrument());
            Core::RegisterBus &regBusKayak(instr.getRegisterBusByName("Kayak"));

            slot = segItr.getSlotId();
            int relId((*segItr).getFirstResourceItem().getInstrRelativeId());
            int expectedVal = 0;
            seg = relId / MAX_RESOURCES_PER_SEGMENT;
            ++seg;  // segment number is one-based

            // push resource into the context.
            HWContext::ResourcePusher pushit(hwc,*segItr );
            reg.setResource(hwc.getResource());

            RegisterBus &regBus(segItr.getRegisterBus());
            switch (seg)
            {
                case 1: // Segment 1
                {
                    reg.setRegisterBus( regBusKayak  );
                    reg.write(DCV_TRIG_MON_SEG1_Kayak, (DCV_TRIG_MON_SEG1_Kayak_SEG1_OE_WE | DCV_TRIG_MON_SEG1_Kayak_SEG1_OE));
                    for (int trigNum=1; trigNum<8; trigNum++) // 7 triggers to test
                    {
                        int waitCount = 0;
                        std::stringstream lineMessage;
                        lineMessage << "Kayak->Sailboat-Seg-1: line=" << (trigNum);
                        expectedVal =  0x1 << (trigNum-1);

                        reg.setRegisterBus( regBusKayak  );
                        reg.write(DCV_TRIG_FRC_SEG1_Kayak, (DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC_WE | DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC | DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL_WE | (DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL & expectedVal)));

                        unsigned int readBack = (reg.read(DCV_TRIG_FRC_SEG1_Kayak) & (DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC | (DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL & expectedVal)));

                        while ((readBack != (DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC | (DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL & expectedVal))) & (waitCount <= 500))
                        {
                            waitCount += 1;
                            hwc.usDelay().wait(reg.getTag(settleTime/2).get()); // wait 500 us
                            reg.setRegisterBus( regBusKayak  );
                            readBack = (reg.read(DCV_TRIG_FRC_SEG1_Kayak) & (DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC | (DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL & expectedVal)));
                        }
                        if (waitCount >= 500)
                        {
                            std::cout << "Waited over 250 mSec.." << std::endl;
                            std::cout << "DCV_TRIG_FRC_SEG1_Kayak did not read back expected value." << readBack << std::endl;
                            std::cout << "readBack is supposed to be " << (DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC | (DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL & expectedVal)) << std::endl;
                        }

                        reg.setRegisterBus(regBus);

                        int sailTrgTestRead = (isSim() ? expectedVal : (reg.read(SAIL_TRG_TEST) & expectedVal));
                        testPassed &= GenericDlog::DLog(testID+(1000)+(10*(trigNum)), slot, kayakChan, sailTrgTestRead, expectedVal, expectedVal, expectedVal, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, lineMessage.str().c_str() );
                    }

                    reg.setRegisterBus( regBusKayak  );
                    reg.write(DCV_TRIG_MON_SEG1_Kayak, (DCV_TRIG_MON_SEG1_Kayak_SEG1_OE_WE | (DCV_TRIG_MON_SEG1_Kayak_SEG1_OE & 0x0)));
                    reg.write(DCV_TRIG_FRC_SEG1_Kayak, (DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC_WE | (DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC & 0x0) | DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL_WE | (DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL & 0x0)));

                    for (int trigNum=1; trigNum<8; trigNum++) // 7 triggers to test
                    {
                        std::stringstream lineMessage;
                        expectedVal =  0x1 << (trigNum-1);
                        lineMessage << "Sailboat-Seg-1->Kayak: line=" << (trigNum);
                        reg.setRegisterBus(regBus);
                        reg.write(SAIL_TRG_TEST, (SAIL_TRG_TEST_TRG_BUS_FRC_EN_WE | SAIL_TRG_TEST_TRG_BUS_FRC_EN | SAIL_TRG_TEST_TRG_BUS_FRC_WE | (SAIL_TRG_TEST_TRG_BUS_FRC & (expectedVal << SAIL_TRG_TEST_TRG_BUS_FRC_OFFSET))));

                        reg.setRegisterBus( regBusKayak  );
                        int dcvTrigMonRead = (isSim() ? expectedVal : (reg.read(DCV_TRIG_MON_SEG1_Kayak) & expectedVal));
                        testPassed &= GenericDlog::DLog(testID+(1100)+(10*(trigNum)), slot, kayakChan, dcvTrigMonRead, expectedVal, expectedVal, expectedVal, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, lineMessage.str().c_str() );
                    }

                    reg.setRegisterBus(regBus);
                    reg.write(SAIL_TRG_TEST, (SAIL_TRG_TEST_TRG_BUS_FRC_EN_WE | (SAIL_TRG_TEST_TRG_BUS_FRC_EN & 0x0)));
                    break;
                }
                case 2: // Segment 2
                {
                    reg.setRegisterBus( regBusKayak  );
                    reg.write(DCV_TRIG_MON_SEG2_Kayak, (DCV_TRIG_MON_SEG2_Kayak_SEG2_OE_WE | DCV_TRIG_MON_SEG2_Kayak_SEG2_OE));
                    for (int trigNum=1; trigNum<8; trigNum++) // 7 triggers to test
                    {
                        int waitCount = 0;
                        std::stringstream lineMessage;
                        lineMessage << "Kayak->Sailboat-Seg-2: line=" << (trigNum);
                        expectedVal =  0x1 << (trigNum-1);

                        reg.setRegisterBus( regBusKayak  );
                        reg.write(DCV_TRIG_FRC_SEG2_Kayak, (DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC_WE | DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC | DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL_WE | (DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL & expectedVal)));

                        unsigned int readBack = (reg.read(DCV_TRIG_FRC_SEG2_Kayak) & (DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC | (DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL & expectedVal)));

                        while ((readBack != (DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC | (DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL & expectedVal))) & (waitCount <= 500))
                        {
                            waitCount += 1;
                            hwc.usDelay().wait(reg.getTag(settleTime/2).get()); // wait 500 us
                            reg.setRegisterBus( regBusKayak  );
                            readBack = (reg.read(DCV_TRIG_FRC_SEG2_Kayak) & (DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC | (DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL & expectedVal)));
                        }
                        if (waitCount >= 500)
                        {
                            std::cout << "Waited over 250 mSec.." << std::endl;
                            std::cout << "DCV_TRIG_FRC_SEG2_Kayak did not read back expected value." /*<< readBack*/ << std::endl;
                        }

                        reg.setRegisterBus(regBus);

                        int sailTrgTestRead = (isSim() ? expectedVal : (reg.read(SAIL_TRG_TEST) & expectedVal));
                        testPassed &= GenericDlog::DLog(testID+(1000)+(10*(trigNum)), slot, kayakChan, sailTrgTestRead, expectedVal, expectedVal, expectedVal, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, lineMessage.str().c_str() );
                    }

                    reg.setRegisterBus( regBusKayak  );
                    reg.write(DCV_TRIG_MON_SEG2_Kayak, (DCV_TRIG_MON_SEG2_Kayak_SEG2_OE_WE | (DCV_TRIG_MON_SEG2_Kayak_SEG2_OE & 0x0)));
                    reg.write(DCV_TRIG_FRC_SEG2_Kayak, (DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC_WE | (DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC & 0x0) | DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL_WE | (DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL & 0x0)));

                    for (int trigNum=1; trigNum<8; trigNum++) // 7 triggers to test
                    {
                        std::stringstream lineMessage;
                        expectedVal =  0x1 << (trigNum-1);
                        lineMessage << "Sailboat-Seg-2->Kayak: line=" << (trigNum);
                        reg.setRegisterBus(regBus);
                        reg.write(SAIL_TRG_TEST, (SAIL_TRG_TEST_TRG_BUS_FRC_EN_WE | SAIL_TRG_TEST_TRG_BUS_FRC_EN | SAIL_TRG_TEST_TRG_BUS_FRC_WE | (SAIL_TRG_TEST_TRG_BUS_FRC & (expectedVal << SAIL_TRG_TEST_TRG_BUS_FRC_OFFSET))));

                        reg.setRegisterBus( regBusKayak  );
                        int dcvTrigMonRead = (isSim() ? expectedVal : (reg.read(DCV_TRIG_MON_SEG2_Kayak) & expectedVal));
                        testPassed &= GenericDlog::DLog(testID+(1100)+(10*(trigNum)), slot, kayakChan, dcvTrigMonRead, expectedVal, expectedVal, expectedVal, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, lineMessage.str().c_str() );
                    }

                    reg.setRegisterBus(regBus);
                    reg.write(SAIL_TRG_TEST, (SAIL_TRG_TEST_TRG_BUS_FRC_EN_WE | (SAIL_TRG_TEST_TRG_BUS_FRC_EN & 0x0)));
                    break;
                }
                default:
                {
                    break;
                }
            }
            // cleanup: set DCV_TRIG_MON_SEG1_Kayak back to initialized value
            reg.setRegisterBus( regBusKayak  );
            reg.write(DCV_TRIG_MON_SEG1_Kayak, (DCV_TRIG_MON_SEG1_Kayak_SEG1_OE_WE | (DCV_TRIG_MON_SEG1_Kayak_SEG1_OE)));
        }
    }
        
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_SyncBusTest::TaskCleanup(const utl_IPinML& iPins)
{
    using namespace WDSP_DIG::SPIBUS::KAYAK;
    int seg = 0;
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    utl_IPinML digAiPins;
    PinML digAPins;
    WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);
    PinGroupFilter oneRsrcPerSeg(digAiPins, 4); // 1 per seg
    utl_IPinML iPinsPerSeg(oneRsrcPerSeg.PinMLGroup());
    Core::Resource aRsrc(iPinsPerSeg.GetFilteredTesterBusResource());
    const WDSPSupport &suppRef(WDSPSupport::reference());

    for(Core::SlotRsrcIter slotItr(aRsrc);!slotItr.atEnd();++slotItr)
    {
        Core::Instrument &instr(slotItr.getInstrument());
        Core::RegisterBus &regBusKayak(instr.getRegisterBusByName("Kayak"));
        reg.setRegisterBus( regBusKayak  );
        reg.write(TRG_EXT_RCV_Kayak, 0x0); // disable the backplane synchronization input transceiver for all 8 input channels
        reg.write(TRG_INT_RCV_Kayak, 0x0); // disable the Kayak to Sailboat transceiver for all 8 input channels

        Core::HWContext::ResourcePusher push(hwc, aRsrc);
        suppRef.StopCapture(hwc, false); // true clears overrange bit using ADC_OVERRANGE_CLR bit in DIG_CONTROL register

    }

    for (SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
    {
        Core::Instrument &instr(segItr.getInstrument());
        Core::RegisterBus &regBusKayak(instr.getRegisterBusByName("Kayak"));
        int relId((*segItr).getFirstResourceItem().getInstrRelativeId());
        seg = relId / MAX_RESOURCES_PER_SEGMENT;
        ++seg;  // segment number is one-based

        // push resource into the context.
        HWContext::ResourcePusher pushit(hwc,*segItr );
        reg.setResource(hwc.getResource());

        RegisterBus &regBus(segItr.getRegisterBus());
        switch (seg)
        {
            case 1: // Segment 1
            {
                reg.setRegisterBus( regBusKayak  );
                reg.write(DCV_TRIG_MON_SEG1_Kayak, (DCV_TRIG_MON_SEG1_Kayak_SEG1_OE_WE | (DCV_TRIG_MON_SEG1_Kayak_SEG1_OE)));
                reg.write(DCV_TRIG_FRC_SEG1_Kayak, (DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC_WE | (DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC & 0x0) | DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL_WE | (DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL & 0x0)));
                reg.setRegisterBus(regBus);
                reg.write(SAIL_TRG_TEST, (SAIL_TRG_TEST_TRG_BUS_FRC_EN_WE | (SAIL_TRG_TEST_TRG_BUS_FRC_EN & 0x0)));
                break;
            }
            case 2: // Segment 2
            {
                reg.setRegisterBus( regBusKayak  );
                reg.write(DCV_TRIG_MON_SEG2_Kayak, (DCV_TRIG_MON_SEG2_Kayak_SEG2_OE_WE | (DCV_TRIG_MON_SEG2_Kayak_SEG2_OE)));
                reg.write(DCV_TRIG_FRC_SEG2_Kayak, (DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC_WE | (DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC & 0x0) | DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL_WE | (DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL & 0x0)));
                reg.setRegisterBus(regBus);
                reg.write(SAIL_TRG_TEST, (SAIL_TRG_TEST_TRG_BUS_FRC_EN_WE | (SAIL_TRG_TEST_TRG_BUS_FRC_EN & 0x0)));
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

