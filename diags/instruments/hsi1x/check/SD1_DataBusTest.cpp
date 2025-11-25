//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_DatabusTest.cpp
// Created: March 14, 2017
// Description:
//             Implementation of SD1 databus test functions.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "SD1_DataBusTest.h"
#include "cstdio"
#include "UTLProperty.h"
#include "SD1_Check_TestID_Registry.h"
#include "UDSDiagSupport.h"              //for DiagSupportLib::GetCharParameter

#include "genericDlog.h"                             // for GenericDlog

#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()

#include "testerbus/resource/SlotRsrcIter.h"     //for SlotRsrcIter
#include "testerbus/resource/RsrcItemIter.h"     //for RsrcItemIter

#include "XDB/Phoenix/derived/registers/PHX_HSI1X.h"
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace DCVAPI; // for PinGroupFilter
using namespace LTXC::PHX_HSI1X::SEG1::HELIOS;
using namespace LTXC::HELIOS::SV3D;
using Helios::SV3DResourceConverter;

namespace
{
    unsigned SPI0_TSTVAL(0x12345678);
    unsigned SPI1_TSTVAL(0x87654321);

    int spiBusTestId(1000);
};

void SD1_DataBusTest::TestJtagBus(const utl_IPinML& testPins)
{
    DCV::GenericDlog::DLogSubtitle("SV3 JTAG Bus Test");

    printf("    Empty shell!\n\n");

    Core::HWContext &hwc=Core::TesterBusIf().getThreadInfo().getHWContext();
    Core::Register &reg(hwc.getRegister());  //Used for register access
    const Core::Resource allPinRsrc(testPins.GetFilteredTesterBusResource());

    for(Core::SlotRsrcIter slotItr(allPinRsrc); !slotItr.atEnd(); ++slotItr)
    {
        reg.setResource(*slotItr);
    }
}

// = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = =
// TestSpiBus
// The object of this test is to ensure the proper operation of the SPI
// bus MUX that routes the SPI bus to the appropriate SV3 input.
// Test sequence:
//   1) Write a SV3 register that uses SPI bus 0 to SPI0_TSTVAL (0x12345678)
//   2) Write a SV3 register that uses SPI bus 1 to SPI1_TSTVAL (0x87654321)
//   3) Read the SV3 register that uses SPI bus 0 and compare it to original written value
//   4) Read the SV3 register that uses SPI bus 1 and compare it to original written value
// = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = =
void SD1_DataBusTest::TestSpiBus(const utl_IPinML& testPins)
{
    DCV::GenericDlog::DLogSubtitle("SV3 SPI Bus Test");

    Core::HWContext &hwc=Core::TesterBusIf().getThreadInfo().getHWContext();
    Core::Register &reg(hwc.getRegister());  //Used for register access
    const SV3DResourceConverter allLanes(testPins.GetFilteredTesterBusResource());

    int slotNum(0);
    int lowChan(-1);
    int upChan(-1);
    unsigned rdVal(-1);
    bool lowDone, upDone;

    for(Core::SlotRsrcIter slotLaneItr(allLanes); !slotLaneItr.atEnd(); ++slotLaneItr)
    {
	lowDone = false;
	upDone = false;
        slotNum = slotLaneItr.getSlotId();
//        for(Core::RsrcItemIter chanLaneItr(*slotLaneItr); !chanLaneItr.atEnd(); ++chanLaneItr)
//        { printf("Found channel %d (%s)\n", ((*chanLaneItr).getInstrRelativeId() - Helios::MAX_DUTCHANNELS_PER_BOARD), (*chanLaneItr).getName().c_str()); }

        for(Core::RsrcItemIter chanLaneItr(*slotLaneItr); !chanLaneItr.atEnd(); ++chanLaneItr)
        {
            int chNum((*chanLaneItr).getInstrRelativeId() - Helios::MAX_DUTCHANNELS_PER_BOARD);
            if ((chNum < 16) && !lowDone)
            {
                lowChan = chNum;
//                printf("Writing slot %d, channel #%d (%s) to 0x%X\n", slotNum, lowChan, (*chanLaneItr).getName().c_str(), SPI0_TSTVAL);
                reg.setResource(*chanLaneItr);
                reg.write(GBL_STAT_EMSK, SPI0_TSTVAL);
                lowDone = true;
            }
            else if ((chNum > 15) && !upDone)
            {
                upChan = chNum;
//                printf("Writing slot %d, channel #%d (%s) to 0x%X\n", slotNum, upChan, (*chanLaneItr).getName().c_str(), SPI1_TSTVAL);
                reg.setResource(*chanLaneItr);
                reg.write(GBL_STAT_EMSK, SPI1_TSTVAL);
                upDone = true;
            }
        }  //Resource loop for setup

        for(Core::RsrcItemIter chanLaneItr(*slotLaneItr); !chanLaneItr.atEnd(); ++chanLaneItr)
        {
            int chNum((*chanLaneItr).getInstrRelativeId() - Helios::MAX_DUTCHANNELS_PER_BOARD);
            if (chNum == lowChan)
            {
                reg.setResource(*chanLaneItr);
                rdVal = reg.read(GBL_STAT_EMSK);
                DCV::GenericDlog::DLog(spiBusTestId, "Testing SPI bus 0",
                                       rdVal, SPI0_TSTVAL, SPI0_TSTVAL,
                                       U_HEX32, "", slotNum, chNum);
            }
            else if (chNum == upChan)
            {
                reg.setResource(*chanLaneItr);
                rdVal = reg.read(GBL_STAT_EMSK);
                DCV::GenericDlog::DLog(spiBusTestId, "Testing SPI bus 1",
                                       rdVal, SPI1_TSTVAL, SPI1_TSTVAL,
                                       U_HEX32, "", slotNum, chNum);
            }
        }  //Resource loop for readback
    }  //Slot loop
}

LTXC::DCVAPI::DiagStatus SD1_DataBusTest::Execute(const utl_IPinML& Pins)
{
    DCV::GenericDlog::useRegistry(SD1_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Data Bus Chk");

    bool testJtag(false);
    bool testSpi(false);
    bool tmpBool;

    if (DiagSupportLib::GetCharParameter("RunJTAGCheck", tmpBool))
    { testJtag = tmpBool; }

    if (DiagSupportLib::GetCharParameter("RunSPICheck", tmpBool))
    { testSpi = tmpBool; }

    if (testJtag)
    { TestJtagBus(Pins); }

    if (testSpi)
    { TestSpiBus(Pins); }

    return DCVAPI::DIAGSTATUS_DONE;
}
