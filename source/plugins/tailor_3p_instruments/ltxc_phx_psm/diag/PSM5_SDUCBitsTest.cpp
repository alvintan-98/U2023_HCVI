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
// Module: PSM5_SDUCBitsTest.cpp
//
// Purpose: Checks the connectivity of the SDU cbits to DUT.
//
// History:
//          08/12/2021 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include "dev/PinGroupFilter.h"
#include "dev/DcvApiGenericDlog.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "testerbus/resource/SegmentRsrcIter.h"
#include "genericDlog.h"
#include "DcvApiDiagSupport.h"
#include "PSM_TestID_Registry.h"
#include "config/phx_sdu/SDUGlobals.h"
#include "PSM5_DiagUtil.h"
#include "XDB/Phoenix/derived/registers/SDU.h"
#include "PSM5_SDUCBitsTest.h"
#include "PSM5_Dlog.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::SDU::SEG1::SDU;

void PSM5_SDUCBitsTest::wrCbit(const utl_IPinML& iPins, int regNum, unsigned int wrVal)
{

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

    const Core::Resource groupRsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());

    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {   
        // Push resource into the hardware context for access.Node
        Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
        reg.setResource(hwc.getResource());

        int selReg(0);
        switch(regNum) {
            case 0: selReg = CBIT000_OUT; break;
            case 1: selReg = CBIT016_OUT; break;
            case 2: selReg = CBIT032_OUT; break;
            case 3: selReg = CBIT048_OUT; break;
            case 4: selReg = CBIT064_OUT; break;
            case 5: selReg = CBIT080_OUT; break;
            case 6: selReg = CBIT096_OUT; break;
            case 7: selReg = CBIT112_OUT; break;
        }

        reg.write(selReg, wrVal);
    }
}

bool PSM5_SDUCBitsTest::runtest(const utl_IPinML& iPins)
{
    bool isSim(TesterBusIf::isSimMode());
    int verbose(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);

    if (verbose & SIM_TRACE)
        Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

    const Core::Resource groupRsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());

    for (int regIdx = 0; regIdx < 8; ++regIdx) {
        wrCbit(iPins, regIdx, 0xFFFF0000);  //reset all CBITs in this register
    }

    int expData1 = 0xFFFFFFFF;  //CBIT reads back '1' unless enabled (Open collector)
    int expData2 = 0xFFFFFFFF;
    int expData3 = 0xFFFFFFFF;
    int expData4 = 0xFFFFFFFF;

    const int maxCBitsUsed = MAX_CHANNELS_PER_BOARD_SDUCBIT/2;
    for (int cbitIdx = 0; cbitIdx < maxCBitsUsed; cbitIdx+=2) {

        //Which of the 8 CBIT register are we writing to?
        int wrReg = cbitIdx/16;

        //Calculate writes value based on cbitNum
        int resetVal  = 0xFFFF0000;   //value to reset CBIT
        int setVal = 0xFFFF0000 | (1 << (cbitIdx % 16));  //value to set CBIT

        wrCbit(iPins, wrReg, setVal);  //Write CBIT ON

        hwc.usDelay().wait(reg.getTag(100).get());


        expData1 = 0xFFFFFFFF;  //CBIT reads back '1' unless enabled (Open collector)
        expData2 = 0xFFFFFFFF;
        expData3 = 0xFFFFFFFF;
        expData4 = 0xFFFFFFFF;

        //Calculate which register will hold the bit to check
        //and the expected readback value based on cbitNum
        int rdReg = (cbitIdx & 0x60) >> 5;  //div 32
        int whichBit = 3 << (cbitIdx % 32);

        //Set the the appropriate bit in the correct expData
        switch (rdReg) {
            case 0: expData1 -= whichBit; break;
            case 1: expData2 -= whichBit; break;
            case 2: expData3 -= whichBit; break;
            case 3: expData4 -= whichBit; break;
        }

        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
            int const slot(segItr.getSlotId());
            int cage = slot/FIRST_THCTL_SLOT;

            // Push resource into the hardware context for access.Node
            Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
            reg.setResource(hwc.getResource());
            int cbitVal1 = reg.read(CBIT000_IN);//CBITS   1 -  32
            int cbitVal2 = reg.read(CBIT032_IN);//CBITS  33 -  64
            int cbitVal3 = reg.read(CBIT064_IN);//CBITS  65 -  96
            int cbitVal4 = reg.read(CBIT096_IN);//CBITS  97 -  128


            for (int cbitRegIdx = 0; cbitRegIdx < 4; ++cbitRegIdx) {

                std::stringstream cbitDataDlogMsg;
                int cbitDataDlogId(2*cbitIdx + cbitRegIdx);
                const int chan(cbitIdx + 1);
                unsigned int cbitData(0);
                unsigned int cbitDataExpect(0);

                switch (cbitRegIdx) {
                    case 0:
                        cbitDataDlogMsg << "Testing CBIT " << chan << " / " <<  (chan + 1) << " - Reading CBIT0000_IN";
                        cbitData = cbitVal1;
                        cbitDataExpect = expData1;
                        break;
                    case 1:
                        cbitDataDlogMsg << "Testing CBIT " << chan << " / " <<  (chan + 1) << " - Reading CBIT0032_IN";
                        cbitData = cbitVal2;
                        cbitDataExpect = expData2;
                        break;
                    case 2:
                        cbitDataDlogMsg << "Testing CBIT " << chan << " / " <<  (chan + 1) << " - Reading CBIT0064_IN";
                        cbitData = cbitVal3;
                        cbitDataExpect = expData3;
                        break;
                    case 3:
                        cbitDataDlogMsg << "Testing CBIT " << chan << " / " <<  (chan + 1) << " - Reading CBIT0096_IN";
                        cbitData = cbitVal4;
                        cbitDataExpect = expData4;
                        break;
                }

                if(isSim)
                    cbitData = cbitDataExpect;

                statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                        /* testID   */ cbitDataDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ cbitData,
                        /* expected */ cbitDataExpect,
                        /* loLim    */ cbitDataExpect,
                        /* hiLim    */ cbitDataExpect,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DLOG_UNIT_HEX32,
                        /* comment  */ cbitDataDlogMsg.str().c_str());

            }
        }

        wrCbit(iPins, wrReg, resetVal);  //Write CBIT OFF
    }


    if (verbose & SIM_TRACE)
        Core::TesterBusIf().disableLog();

    return (statusPSM5Cage[0]&statusPSM5Cage[1]);
}


LTXC::DCVAPI::DiagStatus PSM5_SDUCBitsTest::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);
    PSM5_Dlog::Reference().setup(skipPsm5Check, true); // true is for loadboard

    PinML validSDUCBitPins;
    if (skipPsm5Check) {
        validSlots.clear(); // skip slot validation since iPins contain the pins of this instrument

        // filter out unused channels
        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
        Psm5DiagUtil::GetValidSDUPinML(iPins, pins, validSlots, validSDUCBitPins, skipPsm5Check);
    } else {
        const char *pinList;
        DCVAPI::DiagSupportAPI::GetCharParameter("PinList", pinList);
        // Due to a bug in GetCharParameter, must copy the string to a temp buffer
        // before calling GetCharParameter again.
        pinListBuff = std::string(pinList);

        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("SlotList", slotList);
        std::string const slotListBuff(slotList);
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);

        PinML allSDUCBitPins(pinListBuff.c_str());
        Psm5DiagUtil::GetValidSDUPinML(iPins, allSDUCBitPins, validSlots, validSDUCBitPins, skipPsm5Check);
    }

    if (validSDUCBitPins.GetNumPins() > 0) {
        utl_IPinML validSDUCBitIPins = UTL_GetInternalPinML(validSDUCBitPins);
        runtest(validSDUCBitIPins);   // pass the full pin list
    } else {
        statusPSM5Cage[0] = statusPSM5Cage[1] = false;
    }

    if (!skipPsm5Check) {
        //Datalog PSM5 for status
        const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
            int slotNum(slotItr.getSlotId());
            int cage = slotNum/FIRST_THCTL_SLOT;

            if (statusPSM5Cage[cage])
                GenericDlog::DLogPassMessage(slotNum, 0, 0, "", "");
            else
                GenericDlog::DLogFailMessage(slotNum, 0, 0, "", "");
        }
    }

    return DCVAPI::DIAGSTATUS_PASS;
}


void PSM5_SDUCBitsTest::TaskCleanup(const utl_IPinML& iPins)
{
    const PinML allSDUCBitPins(skipPsm5Check ? UTL_GetPinMLFromPgid(iPins.GetPgid()) : pinListBuff.c_str());
    PinML validSDUCBitPins;
    Psm5DiagUtil::GetValidSDUPinML(iPins, allSDUCBitPins, validSlots, validSDUCBitPins, skipPsm5Check);

    if (validSDUCBitPins.GetNumPins() > 0) {
        const utl_IPinML validSDUCBitIPins(UTL_GetInternalPinML(validSDUCBitPins));

        for (int regIdx = 0; regIdx < 8; ++regIdx) {
            wrCbit(validSDUCBitIPins, regIdx, 0xFFFF0000);  //reset all CBITs in this register
        }
    }
}

