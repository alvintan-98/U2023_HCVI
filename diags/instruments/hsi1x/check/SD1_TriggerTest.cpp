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
// Module: SD1_DutIoTest.cpp
// Description:
//   Implementation of check that tests instrument to DUT connections.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "SD1_TriggerTest.h"
#include "cstdio"
#include "UTLProperty.h"
#include "SD1_Check_TestID_Registry.h"

#include "genericDlog.h"                             // for GenericDlog

#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter



#include "XDB/Phoenix/derived/registers/PHX_HSI1X.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace DCVAPI; // for PinGroupFilter
using namespace LTXC::PHX_HSI1X::SEG1::HELIOS;

// = = = = = = = = = = = = = = = = = = = = = = = = = = = = 
// SD1_TriggerTest
//    This will test the ability of the trigger MUX to select
//    which internal trigger is to be used by the SV3 module.
//    The external triggers will be tested in the DUT I/O check.
//
//    The register TRIG_CSR is used to:
//        Select FPGA vs DUT trigger
//        Send a trigger to the SV3 module from the HELIOS FPGA
//
// = = = = = = = = = = = = = = = = = = = = = = = = = = = = 
LTXC::DCVAPI::DiagStatus SD1_TriggerTest::Execute(const utl_IPinML& testPins)
{
    DCV::GenericDlog::useRegistry(SD1_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Trigger Lines Chk");

    printf("    Empty shell!\n");

    Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
    Core::Register &reg(hwc.getRegister());  //Used for register access
    const Core::Resource allPinRsrc(testPins.GetFilteredTesterBusResource());

    for(Core::SlotRsrcIter slotItr(allPinRsrc); !slotItr.atEnd(); ++slotItr)
    {
        reg.setResource(*slotItr);

        //Select FPGA trigger for both TRIG 1 and TRIG 2
        unsigned wrDat = TRIG_CSR_TRIG_SEL_1_WE | TRIG_CSR_TRIG_SEL_2_WE;
        reg.write(TRIG_CSR, wrDat);

        //Send TRIG 1 to HELIOS module (no WE needed)
        reg.write(TRIG_CSR, TRIG_CSR_SW_TRIG_1);  //NOTE: FPGA spec says this bit is self-clearing.

        //NOTE: There doesn't seem to be a simple register read from the SVD3 module to see
        //if the trigger has been received so we need to run a internal loop-back pattern here
        //and make sure it ran correctly.

        //ANALYZE TRIG_1 PATTERN RUN HERE

        //DATALOG TRIG_1 RESULTS HERE

        //Send TRIG 2 to HELIOS module (no WE needed)
        reg.write(TRIG_CSR, TRIG_CSR_SW_TRIG_2);  //NOTE: FPGA spec says this bit is self-clearing.

        //ANALYZE TRIG_2 PATTERN RUN HERE

        //DATALOG TRIG_2 RESULTS HERE

    }  //slot  loop

    return DCVAPI::DIAGSTATUS_DONE;
}
