
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: CLIPON_BasicTests.cpp
//
// Purpose: Contains CLIPON Basic Test definition.
//
// History:
//      06/01/2015 B. White    Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


//#include "UDSDiagSupport.h"
//#include "utl_PinML.h"               // for utl_IPinML
#include "testerbus/manager/TesterBusIf.h"        // for Core::TesterBusIf
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h" // Resource::Instrument
#include "UnisonDlog.h"
#include "EventBusTest.h"


using namespace LTXC;
using namespace DCV;    // for DLOG


namespace {
    // return true is on simulator
    bool isSim() {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

#if EVENT_BUS_DEBUG
		int showDebug(1);
#else
		int showDebug(0);
#endif

void DIAG_DEBUG(char const *msga, char const *msgb)
{
	if (showDebug) {
		std::cout << msga << " : " << msgb << std::endl;
	}
}

};


//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

namespace {


// Setup and generate trigger (event).
// Args:
//   slot     - instrument slot
//   reg      - testerBus register object
//   trigReg  - names the FPGA and register which generates the event
//   trigLine - one of 6 possible events
void SetTrigger(int slot, Core::Register &reg, TriggerReg_t trigReg,
                       int trigLine)
{
    int  XDAT, wrData;
    char dlogMsg[128];

    int regAddr    = trigReg.srcAddr;
    int xdatOffset = trigReg.srcXdatOffset;
    int frc        = trigReg.srcFrc;
    int frcWe      = trigReg.srcFrcWe;

    XDAT = (1<<trigLine) << xdatOffset;
    wrData = XDAT | frc | frcWe;

    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg=0x%04X, "
            "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Force trigger", dlogMsg);
}


// Check to see if an event was received.
// Args:
//   slot         - instrument slot
//   reg          - testerBus register object
//   trigReg      - names the FPGA and register which is expecting the event
//   trigLineMask - select which events to check out of 6 possible events
static int GetTrigger(int slot, Core::Register &reg, TriggerReg_t trigReg, 
                      int trigLineMask)
{
    int  XDAT, rdData=0x0;
    char dlogMsg[128];

    int regAddr    = trigReg.desAddr;
    int xdatOffset = trigReg.desXdatOffset;

    rdData = reg.read(regAddr);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg=0x%04X, "
            "rd=0x%08X", slot, regAddr, rdData);
    DIAG_DEBUG("Read trigger", dlogMsg);

    XDAT = trigLineMask << xdatOffset;
    rdData &= XDAT;

    return rdData;
}

}

// Run trigger (event) test on the specified registers.
// Args:
//   slot     - instrument slot
//   reg      - testerBus register object
//   trigReg  - specifies the FPGA(s) and register(s) for both trigger
//              send and receive.
bool EventBusTest::DoTriggerTest(int slot, Core::Register &reg, TriggerReg_t trigReg)
{
    unsigned const TOTAL_TRIGGER_LINES = 6;
    bool status=true;
    char dlogMsg[128];
    int  expData=0, rdData=0, line=0;
    int  srcAddr, /*desAddr,*/ desXdatOffset, srcFrcWe;
    int  srcSegNum, desSegNum;
    std::string srcName, desName;
    int  lineMask = 0x3F;

    srcName       = trigReg.srcName;
    srcAddr       = trigReg.srcAddr;
    srcSegNum     = trigReg.srcSegNum;
    srcFrcWe      = trigReg.srcFrcWe;

    desName       = trigReg.desName;
    //desAddr       = trigReg.desAddr;
    desSegNum     = trigReg.desSegNum;
    desXdatOffset = trigReg.desXdatOffset;

    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    Core::RegisterBus &srcRegBus(instr->getRegisterBusByIndex(srcSegNum));
    Core::RegisterBus &desRegBus(instr->getRegisterBusByIndex(desSegNum));

    for (line=0; line<TOTAL_TRIGGER_LINES; line++) {

        // Set source trigger
        reg.setRegisterBus(srcRegBus);
        SetTrigger(slot, reg, trigReg, line);

        // delay 100 usec
        UTL::TIME.Wait(100e-6);

        // Read destination trigger 
        reg.setRegisterBus(desRegBus); 
        rdData = GetTrigger(slot, reg, trigReg, lineMask);

        // dlog
        expData = (1<<line) << desXdatOffset;
        if (isSim()) {
            rdData = expData;
        }

        snprintf(dlogMsg, sizeof(dlogMsg), "%s->%s: line=%d", 
                 srcName.c_str(), desName.c_str(), line);
        status &= DCV::GenericDlog::DLog(-1, slot, 0, rdData, expData, 
                                expData, expData, DLOG_SCALE_NONE,
                                DLOG_UNIT_HEX32, dlogMsg, 0);
    }

    // Force off
    Core::RegisterBus &RegBus(instr->getRegisterBusByIndex(srcSegNum));
    reg.setRegisterBus(RegBus); 
    reg.write(srcAddr, srcFrcWe);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg=0x%04X, "
            "wr=0x%08X", slot, srcAddr, srcFrcWe);
    DIAG_DEBUG("Force trigger off", dlogMsg);

    return status;
}

