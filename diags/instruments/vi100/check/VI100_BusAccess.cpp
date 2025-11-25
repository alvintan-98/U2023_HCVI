
/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_BusAccess.cpp
//
// Purpose: This test checks the communication from segment FPGA to all the instrument peripheral components
//          such as the ADCs, cal switches, connect switches, and DACs using the different data patterns
//
// History:
//          06/04/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "VI100_BusAccess.h"
#include "VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "UDSDiagSupport.h"                          // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "DCVBase.h"
#include "config/phx_vi100/VI100Globals.h"
#include "dev/PinGroupFilter.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"  // VI100 register defs
#include "support_lib/vi100/config/vi100ConfigSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace Core;
using namespace DCVAPI;
using namespace DCV;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;

namespace{
    const int MVD_ADC_TEST_ID      =     0;
    const int FORCE_DAC_TEST_ID    = 10000;
    const int CLAMP_DAC_TEST_ID    = 20000;
    const int RAIL_DAC_TEST_ID     = 30000;
    const int CAL_IO_RELAY_TEST_ID = 40000;
}

// ----------------------------------------------------------------------------

// ============================================================================
// MVD ADC(LTC2358)
// 1. Select one channel per group of eight channels
// 2. Set FCM_CSR.MVD_RNG
// 3. Start a conversion on the MVD ADC : write MVD_ADC_CSR reg, MVD_ADC_CSR_MVD1_ADC_ACT bit
// 4. Read back from DBG_MVD_SSPAN reg,
//    read the Soft SPAN bit and channel id bit fields
//    to confirm the last SoftSpan setting
// 5. Set instrument Measure Differential to default state
// ============================================================================

bool VI100_BusAccess::TestMvdAdc(const utl_IPinML& iPins)
{
    bool testPassed(true);
    VI100_DcvUtil::SafeMode(iPins);
    // Select one channel per group of eight channels
    UTL::PinML viOneAPinPerEight;
    utl_IPinML viOneAIPinPerEight;
    VI100_DcvUtil::GetEveryEightAPins(iPins, viOneAPinPerEight, viOneAIPinPerEight);

    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(viOneAIPinPerEight.GetFilteredTesterBusResource());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    //MVD range  FCM_CSR.MVD_RNG  SSCH data
    //   U3V            0             1
    //    3V            1             3
    //    6V            2             7
    unsigned int const mvdAdcRngData[] = { 0x0 , 0x1, 0x2};
    unsigned int const expectDbgMvdSspan[] = { 0x1 , 0x3, 0x7};
    
    int const sizeMvdAdcRngData(sizeof(mvdAdcRngData) / sizeof(mvdAdcRngData[0]));

    int  testId(MVD_ADC_TEST_ID);
    for (int dataIdx = 0; dataIdx < sizeMvdAdcRngData; ++dataIdx) {

        testId = testId + dataIdx*100;
        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {

            int const slot(segItr.getSlotId());
            reg.setResource(*segItr);
            
            int mvdAdcRngValue =
            (FCM_CSR_MVD_RNG_WE | (FCM_CSR_MVD_RNG & (mvdAdcRngData[dataIdx] << FCM_CSR_MVD_RNG_OFFSET))) ;

            reg.write(FCM_CSR, mvdAdcRngValue);
            //std::cout << std::hex << mvdAdcRngValue << std::endl;
            
            int mvdAdcCsrAct = MVD_ADC_CSR_MVD_ADC_ACT_WE | MVD_ADC_CSR_MVD2_ADC_ACT | MVD_ADC_CSR_MVD1_ADC_ACT;
            reg.write(MVD_ADC_CSR, mvdAdcCsrAct);
            
            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
                int chan = (rItr.getInstrRelativeId() / PHX_VI100::NUM_RESOURCES_PER_CHANNEL) + 1;

                int readDbgMvdSspanData(-1);
                int dbgMvdSspan(0x000);

                readDbgMvdSspanData  =  reg.read(DBG_MVD_SSPAN);
                //std::cout << readDbgMvdSspanData << std::endl;
                dbgMvdSspan = (readDbgMvdSspanData & DBG_MVD_SSPAN_SSCH1) >>  DBG_MVD_SSPAN_SSCH1_OFFSET;
                //std::cout << dbgMvdSspan << std::endl;

                if (VI100_DcvUtil::isSim())
                    dbgMvdSspan = expectDbgMvdSspan[dataIdx];

                testPassed &= GenericDlog::DLog(
                    /* testID   */ testId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ dbgMvdSspan,
                    /* expected */ expectDbgMvdSspan[dataIdx],
                    /* loLim    */ expectDbgMvdSspan[dataIdx],
                    /* hiLim    */ expectDbgMvdSspan[dataIdx],
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_HEX16,
                    /* comment  */ "Differential Voltage Measure ADC Range Code read");
            }; // RsrcItemIter
        }; // SegmentRsrcIter
    }; // writeRegData

    // Set instrument Measure Differential to default state
    VI.InitializeMeasure(viOneAPinPerEight);
   
    return testPassed;
}

// ----------------------------------------------------------------------------

// ============================================================================
// Force DAC(LTC2664)
// 1. select one channel per group of four channels.
// 2. For each channel, write 0x00FAAAAA to DBG_FDAC.
// 3. For each channel, write 0x00F55555 to DBG_FDAC.
// 4. Read DBG_FDAC_PREV register, datalog read value with expected value of 0x00FAAAAA.
// 5. For each channel, write 0x00F00000 to DBG_FDAC.
// 6. Read DBG_FDAC_PREV register, datalog read value with expected value of 0x00F55555.
// 7. For each channel, write 0x00FFFFFF to DBG_FDAC.
// 8. Read DBG_FDAC_PREV register, datalog read value with expected value of 0x00F00000.
// 9. For each channel, write 0x00FAAAAA to DBG_FDAC.
//10. Read DBG_FDAC_PREV register, datalog read value with expected value of 0x00FFFFFF.
// ============================================================================

bool VI100_BusAccess::TestForceDac(const utl_IPinML& iPins)
{
    // select one channel per group of four channels.
    UTL::PinML viOneAPinPerBank;
    utl_IPinML viOneAIPinPerBank;
    VI100_DcvUtil::GetEveryFourAPins(iPins, viOneAPinPerBank, viOneAIPinPerBank);

    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(viOneAIPinPerBank.GetFilteredTesterBusResource());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    // Prepare data patterns consisting of all As, 5s, 0s and Fs for 20-bit long.
    unsigned int const writeDataPat[] = {0x00FAAAAA, 0x00F55555, 0x00F00000, 0x00FFFFFF};
    int const numDataPat(sizeof(writeDataPat) / sizeof(writeDataPat[0]));

    int  testId(FORCE_DAC_TEST_ID);
    bool testPassed(true);

    for (int patIdx = 0; patIdx < numDataPat; ++patIdx) {

        int valDacWrite(writeDataPat[patIdx]);
        testId = testId + patIdx *100;
        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {

            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);

            int slot = (*segItr).getSlotId();
            // Write data pattern to Force DAC, DBG_FDAC reg
            //   Do a second write to DAC to shift data in and get a readback from the first write.
            for (int idxWr = 0; idxWr < 2; ++idxWr) {
                if (idxWr == 0)
                    reg.write(DBG_FDAC, valDacWrite);
                else
                    reg.write(DBG_FDAC, 0xF11111); // Write data differ from data pattern as No-Op code
            }

            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {

                int chan = (rItr.getInstrRelativeId() / PHX_VI100::NUM_RESOURCES_PER_CHANNEL) + 1;

                Core::Register &reg(hwc.getRegister());
                reg.setResource(*rItr);

                int valDacRead(-1);

                // Read DBG_FDAC_PREV register, datalog read value with expected value of write data
                valDacRead = reg.read(DBG_FDAC_PREV);
                if (VI100_DcvUtil::isSim())
                    valDacRead = valDacWrite;

                testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ valDacRead,
                        /* expected */ valDacWrite,
                        /* loLim    */ valDacWrite,
                        /* hiLim    */ valDacWrite,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_HEX16,
                        /* comment  */"Force DAC data pattern");
            } // RsrcItemIter
        } // SegmentRsrcIter
    } // writeDataPat

    return testPassed;
}

// ----------------------------------------------------------------------------

// ============================================================================
// Rail DAC (AD5685)
// (this one uses a 14-bit data interface and might need to make readback bits 23-20
//  and 3-0 don't care bits for ease of use in this diag):
// 1. Select one channel per group of 16 channels.
// 2. For each channel, write 0x900000 to DBG_RAIL_DAC to enable readback.
//
// 3. For each channel, write 0xF0AAAA to DBG_RAIL_DAC.
// 4. For each channel, write 0xF05555 to DBG_RAIL_DAC.
// 5. Read DBG_RAIL_DAC _PREV register, datalog read value with expected value of 0xF0AAAA.
// 6. For each channel, write 0xF00000 to DBG_RAIL_DAC.
// 7. Read DBG_RAIL_DAC _PREV register, datalog read value with expected value of 0xF05555.
// 8. For each channel, write 0xF0FFFF to DBG_RAIL_DAC.
// 9. Read DBG_RAIL_DAC _PREV register, datalog read value with expected value of 0xF00000.
//10. For each channel, write 0xF0AAAA to DBG_RAIL_DAC.
//11. Read DBG_RAIL_DAC _PREV register, datalog read value with expected value of 0xF0FFFF.
//
//12. For each channel, write 0x800000 to DBG_RAIL_DAC to disable readback.
// ============================================================================

bool VI100_BusAccess::TestRailDac(const utl_IPinML& iPins)
{
    // Select one channel per group of 16 channels.
    UTL::PinML viOneAPinPerSegment;
    utl_IPinML viOneAIPinPerSegment;
    VI100_DcvUtil::getOnePinPerSegment(iPins, viOneAPinPerSegment, viOneAIPinPerSegment);

    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(viOneAIPinPerSegment.GetFilteredTesterBusResource());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    // Prepare data patterns consisting of all As, 5s, 0s and Fs for 16-bit long.
    unsigned int const writeDataPat[] = {0xF0AAAA, 0xF05555, 0xF00000, 0xF0FFFF};
    int const numDataPat(sizeof(writeDataPat) / sizeof(writeDataPat[0]));

    int  testId(RAIL_DAC_TEST_ID);
    bool testPassed(true);

    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {

        Core::Register &reg(hwc.getRegister());
        reg.setResource(*segItr);

        // For each channel, write 0x900000 to DBG_RAIL_DAC to enable readback.
        reg.write(DBG_RAIL_DAC, 0x900000);
    }

    for (int patIdx = 0; patIdx < numDataPat; ++patIdx) {

        int valDacWrite(writeDataPat[patIdx]);
        int valDacRead(-1);
        testId = testId + patIdx * 100;

        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {

            int slot = (*segItr).getSlotId();
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);

            // Write data pattern to Rail DAC, DBG_RAIL_DAC reg
            // Do a second write to DAC to shift data in and get a readback from the first write.
            for (int idxWr = 0; idxWr < 2; ++idxWr) {
                if (idxWr == 0)
                    reg.write(DBG_RAIL_DAC, valDacWrite);
                else
                    reg.write(DBG_RAIL_DAC, 0xF01111); // Write data differ from data pattern as No-Op Code
            }
        
            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
            
                int chan = (rItr.getInstrRelativeId() / PHX_VI100::NUM_RESOURCES_PER_CHANNEL) + 1;

                Core::Register &reg(hwc.getRegister());
                reg.setResource(*rItr);

                // Read DBG_RAIL_DAC_PREV register, datalog read value with expected value of write data
                valDacRead = reg.read(DBG_RAIL_DAC_PREV);
                if (VI100_DcvUtil::isSim())
                    valDacRead = valDacWrite;

                testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ valDacRead,
                        /* expected */ valDacWrite,
                        /* loLim    */ valDacWrite,
                        /* hiLim    */ valDacWrite,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_HEX16,
                        /* comment  */"Rail DAC data pattern");
            } // RsrcItemIter
        } // SegmentRsrcIter
    } // writeDataPat

    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {

        Core::Register &reg(hwc.getRegister());
        reg.setResource(*segItr);

        // For each channel, write 0x800000 to DBG_RAIL_DAC to disable readback.
        reg.write(DBG_RAIL_DAC, 0x800000);
    }

    return testPassed;
}

// ----------------------------------------------------------------------------

// ============================================================================
// Clamp DAC (TLV5631):
// 1. Select one channel per group of four channels.
// 2. For each channel, write 0x800e to DBG_CDAC to enable readback.
// 3. For each channel, write 0 or 1 to DBG_CDAC (SDO returns first write)
// 4. Write to DBG_CHAN_SE to activate DBG_CAHN_SE_PREV hydrant
// 5. Set DBG_CHAN_SE_PREV_P to the corresponding channel and 
//    read DBG_CHAN_SE_PREV register, datalog read value with expected value of input << 4.
// 6. Repeats steps 3-5 for different patterns
// 7. Disable the SDO readback and put dac back to normal operation
// ============================================================================

bool VI100_BusAccess::TestClampDac(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    //Enable CAL_BYPASS and SDO readback
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        for(Core::SegmentRsrcIter segItr(*sItr); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            // Enable CAL_BYPASS
            reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE | FCM_CSR_CAL_BYPASS);
            Cosmos::MicroSecDelay::wait(3000);
            reg.write(DAC_CSR, DAC_CSR_SLOW_SPI_WE | DAC_CSR_SLOW_SPI);
        }
    }
    
    //reg.write(DAC_CSR, DAC_CSR_SLOW_SPI_WE | DAC_CSR_SLOW_SPI);
    int  testId(CLAMP_DAC_TEST_ID);
    bool testPassed(true);
    int wDataIdx(0);
    for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++wDataIdx) {
        int slot = (*pinItr).GetBoardSlot();
        int chan = (*pinItr).GetBoardChannel();
        if(chan % 4 == 0) {
            PinML testPin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
            utl_IPinML testiPin(UTL_GetInternalPinML(testPin));
            
            //  i  write  address   data
            //  0    0      0x3     0x400
            //  1    0      0x8     0x1F0 << 2
            //  2    1      0x8     0x1F0 << 2
            //  3    0      0x3     0x0
            //  4    0      0x8     0x3FF << 2
            int CDAC_WR[5] = { 0, 0, 1, 0, 0 };
            int CDAC_ADDR[5] = { 0x3, 0x8, 0x8, 0x3, 0x8 };
            int CDAC_DATA[5] = { 0x400, (0x1F0 + wDataIdx * 2) << 2, (0x1F0 + wDataIdx * 2) << 2, 0x0, 0x3FF << 2 };
            
            for(int i = 0; i < 5; i++) {
                reg.setResource(testiPin.GetFilteredTesterBusResource());
                int wData = ((CDAC_WR[i] << DBG_CDAC_READ_WRITE_OFFSET) |
                             (CDAC_ADDR[i] << DBG_CDAC_ADDRESS_OFFSET) |
                             (CDAC_DATA[i] << DBG_CDAC_DATA_OFFSET));
                reg.write(DBG_CDAC, wData);
                if(i == 2) {
                    Cosmos::MicroSecDelay::wait(3000);
                    reg.write(DBG_CDAC, wData);
                }
                if(i == 1) {
                    testId = CLAMP_DAC_TEST_ID + i * 100;
                    Cosmos::MicroSecDelay::wait(3000);
                    int rData = reg.read(DBG_CDAC) & 0xFFFFFF;
                    int expect(wData);
                    if(VI100_DcvUtil::isSim())
                        rData = expect;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ rData,
                        /* expected */ expect,
                        /* loLim    */ expect,
                        /* hiLim    */ expect,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_HEX16,
                        /* comment  */"Clamp DAC data pattern (Read from DBG_CDAC)");
                }
                if(i == 2) {
                    testId = CLAMP_DAC_TEST_ID + i * 100;
                    Cosmos::MicroSecDelay::wait(3000);
                    int rData = reg.read(DBG_CDAC_PREV) & 0xFFFFFF;
                    int expect(wData & 0xFFFFFF);
                    if(VI100_DcvUtil::isSim())
                        rData = expect;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan+1,
                        /* value    */ rData,
                        /* expected */ expect,
                        /* loLim    */ expect,
                        /* hiLim    */ expect,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_HEX16,
                        /* comment  */"Clamp DAC data pattern (Read from DBG_CDAC_PREV)");
                }
            }
        }
    }
    // Disable CAL_BYPASS and SDO readback
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        for(Core::SegmentRsrcIter segItr(*sItr); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            // Disable CAL_BYPASS
            reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE);
        }
    }
    VI.Initialize(viAPins);
#if 0
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    VI100_DcvUtil::GetOnePinPerSlot(iPins, viOnePerSlotPins, viOnePerSlotiPins, -1);
    //Enable CAL_BYPASS and SDO readback
    for(utl_IPinMLIter slotItr = viOnePerSlotiPins.Begin(); !slotItr.End(); ++slotItr) {
        int slot = (*slotItr).GetBoardSlot();
        if(VI100ConfigSupport::getBoardTypeBySlotId(slot) == BoardType::VI100_16_BOARD) {
            const Core::Resource pinsRsrc(UTL_PHX_HWTYPE_VI100_16);
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            for(Core::SegmentRsrcIter segItr(pinsRsrc); !segItr.atEnd(); ++segItr) {
                Core::Register &reg(hwc.getRegister());
                reg.setResource(*segItr);
        
                // Enable CAL_BYPASS
                reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE | FCM_CSR_CAL_BYPASS);
        
                // For each channel, write 0x800E to DBG_CDAC to disable readback.
                int valDacEnable = (DBG_CDAC_ADDRESS & 0x8000) | (DBG_CDAC_DATA & 0x00E);
                reg.write(DBG_CDAC, valDacEnable);
            }
        }
        else if(VI100ConfigSupport::getBoardTypeBySlotId(slot) == BoardType::VI100_32_BOARD) {
            const Core::Resource pinsRsrc(UTL_PHX_HWTYPE_VI100_32);
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            for(Core::SegmentRsrcIter segItr(pinsRsrc); !segItr.atEnd(); ++segItr) {
                Core::Register &reg(hwc.getRegister());
                reg.setResource(*segItr);
        
                // Enable CAL_BYPASS
                reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE | FCM_CSR_CAL_BYPASS);
        
                // For each channel, write 0x800E to DBG_CDAC to disable readback.
                int valDacEnable = (DBG_CDAC_ADDRESS & 0x8000) | (DBG_CDAC_DATA & 0x00E);
                reg.write(DBG_CDAC, valDacEnable);
            }
        }
        
    }
    
    // Select one channel per group of four channels.
    UTL::PinML viOneAPinPerBank;
    utl_IPinML viOneAIPinPerBank;
    VI100_DcvUtil::GetEveryFourAPins(iPins, viOneAPinPerBank, viOneAIPinPerBank);

    // Give a default state to prevent un-known state. Vmax, Vmin is arbitrary
    VI.SetClampsV(viOneAPinPerBank, VI100_DcvUtil::r10V, -VI100_DcvUtil::r5V);

    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(viOneAIPinPerBank.GetFilteredTesterBusResource());
    const Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    // SDO only returns the lsb << 4. So patterns used to toggle 1 and 0
    unsigned int const writeDataPat[] = {0x1, 0x0, 0x0, 0x1, 0x1, 0x1, 0x0};
    //unsigned int const writeDataPat[] = {0x8E, 0x155, 0x1AA, 0x111, 0x100};
    int const numDataPat(sizeof(writeDataPat) / sizeof(writeDataPat[0]));

    int  testId(CLAMP_DAC_TEST_ID);
    bool testPassed(true);
    for (int patIdx = 0; patIdx < numDataPat; ++patIdx) {

        int valDacWrite(writeDataPat[patIdx]);
        int valDacRead(-1);
        testId = CLAMP_DAC_TEST_ID + patIdx * 100;
        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {

            int slot = (*segItr).getSlotId();
            int ADDRESS_PTR[8] = {};
            int expect(0);
            int vi100Flag(0);
            if(VI100ConfigSupport::getBoardTypeBySlotId(slot) == BoardType::VI100_16_BOARD) {
                ADDRESS_PTR[0] = 8;
                ADDRESS_PTR[1] = 56;
                ADDRESS_PTR[2] = 24;
                ADDRESS_PTR[3] = 40;
                expect = valDacWrite & 0x1;
                vi100Flag = 1;
            }
            else if(VI100ConfigSupport::getBoardTypeBySlotId(slot) == BoardType::VI100_32_BOARD) {
                ADDRESS_PTR[0] = 8;
                ADDRESS_PTR[1] = 56;
                ADDRESS_PTR[2] = 24;
                ADDRESS_PTR[3] = 40;
                ADDRESS_PTR[4] = 8;
                ADDRESS_PTR[5] = 56;
                ADDRESS_PTR[6] = 24;
                ADDRESS_PTR[7] = 40;
                expect = valDacWrite & 0x1;
                vi100Flag = 1;
            }
                
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);

            // Write data pattern to Clamp DAC, DBG_CHAN_SE_PREV_P reg,
            // Do a second write to DAC to shift data in and get a readback from the first write.
            for (int idxWr = 0; idxWr < 2; ++idxWr) {
                if (idxWr == 0) {
                    reg.write(DBG_CDAC, valDacWrite);
                    Cosmos::MicroSecDelay::wait(1000);//1ms delay 
                }
                else {
                    reg.write(DBG_CDAC, 0x0); // Write data differ from data pattern as No-Op Code
                    Cosmos::MicroSecDelay::wait(1000);//1ms delay 
                }
            }

            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
            
                int chan = (rItr.getInstrRelativeId() / PHX_VI100::NUM_RESOURCES_PER_CHANNEL) + 1;
                
                int addressPtrIdx(-1);
                addressPtrIdx = chan / VI100_DcvUtil::channelPerBank;

                Core::Register &reg(hwc.getRegister());
                reg.setResource(*rItr);

                // Need to write DBG_CHAN_SE to activate DBG_CHAN_SE_PREV 
                reg.write(DBG_CHAN_SE, DBG_CHAN_SE_BUSY); 

                // Write DBG_CHAN_SE_PREV_P for read address pointer
                reg.write(DBG_CHAN_SE_PREV_P, ADDRESS_PTR[addressPtrIdx]);

                // Read DBG_CHAN_SE_PREV register, datalog read value with expected value of write data
                valDacRead = reg.read(DBG_CHAN_SE_PREV);
                if(vi100Flag == 1)
                    valDacRead = valDacRead & 0x1;
                if (VI100_DcvUtil::isSim())
                    valDacRead = expect;

                //int expect = valDacWrite << 4;
                //int expect = valDacWrite & 0x1;
                testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ valDacRead,
                        /* expected */ expect,
                        /* loLim    */ expect,
                        /* hiLim    */ expect,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_HEX16,
                        /* comment  */"Clamp DAC data pattern");
            } // RsrcItemIter
        } // SegmentRsrcIter
    } // writeDataPat

    // Disable CAL_BYPASS and SDO readback
    for(utl_IPinMLIter slotItr = viOnePerSlotiPins.Begin(); !slotItr.End(); ++slotItr) {
        int slot = (*slotItr).GetBoardSlot();
        if(VI100ConfigSupport::getBoardTypeBySlotId(slot) == BoardType::VI100_16_BOARD) {
            const Core::Resource pinsRsrc(UTL_PHX_HWTYPE_VI100_16);
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            for(Core::SegmentRsrcIter segItr(pinsRsrc); !segItr.atEnd(); ++segItr) {
                Core::Register &reg(hwc.getRegister());
                reg.setResource(*segItr);
        
                // Enable CAL_BYPASS
                reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE);
        
                // For each channel, write 0x8006 to DBG_CDAC to disable readback.
                int valDacEnable = (DBG_CDAC_ADDRESS & 0x8000) | (DBG_CDAC_DATA & 0x006);
                reg.write(DBG_CDAC, valDacEnable);
            }
        }
        else if(VI100ConfigSupport::getBoardTypeBySlotId(slot) == BoardType::VI100_32_BOARD) {
            const Core::Resource pinsRsrc(UTL_PHX_HWTYPE_VI100_32);
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            for(Core::SegmentRsrcIter segItr(pinsRsrc); !segItr.atEnd(); ++segItr) {
                Core::Register &reg(hwc.getRegister());
                reg.setResource(*segItr);
        
                // Enable CAL_BYPASS
                reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE);
        
                // For each channel, write 0x8006 to DBG_CDAC to disable readback.
                int valDacEnable = (DBG_CDAC_ADDRESS & 0x8000) | (DBG_CDAC_DATA & 0x006);
                reg.write(DBG_CDAC, valDacEnable);
            }
        }
        
    }


    // Set Clamps on all channels to default value 
    // (the diags will write data to DAC_A, so it needs to be put in a good state at the end of the test).
    VI.Initialize(viOneAPinPerBank);
#endif

    return testPassed;
}

// ----------------------------------------------------------------------------

// ============================================================================
// Cal/IO relays (MAX4822):
// 1. Open all channels HS_CAL_L, LS_CAL_L, B_HS_L, A_HS_L, A_LS_L switches.
// 2. Open all resistors HF_CAL and HS_CAL switches.(resistor HS_CAL is generic call which mean HS_CAL_xxx ) 
// 3. On all Even (0,2,4...) channels, write TEST_SDO bit in IORLY_SE register.
// 4. On all Odd (1,3,5...) channels, write TEST_SDO bit in IORLY_SE register.
// 5. Wait for all channels BUSY bit in IORLY_SE register to clear.
// 6. Read SDO[12:1] in IO_PREV register, datalog read value with expected value of 0x155.
// 7. On all Even (0,2,4...) channels, write TEST_SDO bit in IORLY_SE register.
// 8. Wait for all channels BUSY bit in IORLY_SE register to clear.
// 9. Read SDO[12:1] in IO_PREV register, datalog read value with expected value of 0x2AA.
// ============================================================================

bool VI100_BusAccess::TestCalIoRelays(const utl_IPinML& iPins)
{
    PinML      viAPins;
    utl_IPinML viAIPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAIPins);
    VI100_DcvUtil::SafeMode(viAPins);

    // Translate utl_IPinML to Core::Resource
    Core::Resource allPinsRsrc(viAIPins.GetFilteredTesterBusResource());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    
    // Open all channels HS_CAL_L, LS_CAL_L, B_HS_L, A_HS_L, A_LS_L switches.
    int chRlyVal = IORLY_SE_HS_CAL_L | IORLY_SE_LS_CAL_L | IORLY_SE_A_HS_L | IORLY_SE_B_HS_L | IORLY_SE_A_LS_L;
    VI100_DcvUtil::ConnectChannelSwitches(viAIPins, chRlyVal, VI100_DcvUtil::DISCONNECT);

    // Open all resistors HF_CAL and HS_CAL switches.(resistor HS_CAL is generic call which mean HS_CAL_xxx )
    VI100_DcvUtil::ConnectVI100CalResistor(viAIPins, -1.0, VI100_DcvUtil::DISCONNECT); // Parameter 'double resistor'=-1.0 for open all

    PinML      viOneAPinPerSeg;
    utl_IPinML viOneAIPinPerSeg;
    VI100_DcvUtil::getOnePinPerSegment(viAIPins, viOneAPinPerSeg, viOneAIPinPerSeg);

    int regReadVal1(-1); // for read SDO[7:1]
    int regReadVal2(-1); // for read SDO[12:8]
    int regIoPrevVal(0);
    int regIoPrevValExp(0);

    int testId(CAL_IO_RELAY_TEST_ID);
    bool testPassed(true);
    const char* dLogMsg("");

    Core::Resource pinsRsrc(viOneAIPinPerSeg.GetFilteredTesterBusResource());

    dLogMsg = "Cal I/O Relay";
//#if 1
//    regIoPrevValExp = 0x3E0;
//#else
//    regIoPrevValExp = 0x0;
//#endif

    // Translate utl_IPinML to Core::Resource
    Core::Resource onePinPerSegRsrc(viOneAIPinPerSeg.GetFilteredTesterBusResource());
    for (Core::RsrcItemIter rItr(onePinPerSegRsrc); !rItr.atEnd(); ++rItr) {

        int slot = (*rItr).getSlotId();
        int chan = (rItr.getInstrRelativeId() / PHX_VI100::NUM_RESOURCES_PER_CHANNEL) + 1;

        Core::Register &reg(hwc.getRegister());
        reg.setResource(*rItr);
        
        reg.write(IORLY_SE, IORLY_SE_TEST_SDO);
//std::cout << "pin:" << *rItr << std::endl;
        // Read SDO[12:1] in IO_PREV register, datalog read value with expected value.
        // First, write IO_PREV_P reg [2:0] PTR bit for hydrant address
        // Second, Read IO_PREV reg [14:1] VAL bit
        {
            reg.write(IO_PREV_P, 0x2); // Address 0x2 for read SDO 11,3,2,1
            regReadVal1 = (reg.read(IO_PREV) >> 12) & 0x3F;
            reg.write(IO_PREV_P, 0x6); // Address 0x6 for read SDO 12,6,5,4
            regReadVal2 = ((reg.read(IO_PREV) >> 12) & 0x3F) << 4;
            regIoPrevVal = regReadVal2 | regReadVal1; // SDO 12,6,5,4,11,3,2,1
            regIoPrevValExp = 0x0;
        }

        if (VI100_DcvUtil::isSim())
            regIoPrevVal = regIoPrevValExp;

        testPassed &= GenericDlog::DLog(
                /* testID   */ testId,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ regIoPrevVal,
                /* expected */ regIoPrevValExp,
                /* loLim    */ regIoPrevValExp,
                /* hiLim    */ regIoPrevValExp,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_HEX16,
                /* comment  */ dLogMsg);
    } // RsrcItemIter

    return testPassed;
}

LTXC::DCVAPI::DiagStatus VI100_BusAccess::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(VI100_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    bool testMvdAdc      = true;
    bool testForceDac    = true;
    bool testRailDac     = true;
    bool testClampDac    = true;
    bool testCalIoRelays = true;
    DiagSupportLib::GetCharParameter("TestMvdAdc"     , testMvdAdc);
    DiagSupportLib::GetCharParameter("TestForceDac"   , testForceDac);
    DiagSupportLib::GetCharParameter("TestRailDac"    , testRailDac);
    DiagSupportLib::GetCharParameter("TestClampDac"   , testClampDac);
    DiagSupportLib::GetCharParameter("TestCalIoRelays", testCalIoRelays);

    if (testMvdAdc   == true)
        TestMvdAdc(iPins);
    if (testForceDac == true)
        TestForceDac(iPins);
    if (testRailDac  == true)
        TestRailDac(iPins);
    if (testClampDac == true)
        TestClampDac(iPins);
    if (testCalIoRelays == true)
        TestCalIoRelays(iPins);

    return DCVAPI::DIAGSTATUS_PASS;
}
