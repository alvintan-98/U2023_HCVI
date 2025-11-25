
/*************************************************************************\
* (c) Copyright 2012, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_PeFaultCheck.cxx
//
// Purpose: Contains MPT PE Fault Check definition.
//
// History:
//          12/17/2012 Ming Fu.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"  //MP1 register defs
#include "utl_PinML.h"               // for utl_IPinML
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/instrument_generic/generic/Instrument.h"         // Instrument
#include "genericDlog.h"                   // for GenericDlog::
#include "MPT_Common_TestID_Registry.h"    // for MPT_cmn_Registry
#include "SYSTEMDiag.h"                    // for UTL_SYSTEMDIAG access
#include "MPT_PeFaultCheck.h"              // for class definition.

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;  //for DLOG
using namespace LTXC::PHX_MP1::SEG1::PAT; //TODO
using namespace UTL;

#define MAX_PE   7

/*
** Execute is intended for monitoring the Alarms
*/
LTXC::DCVAPI::DiagStatus MPT_PeFaultCheck::Execute(const utl_IPinML& iPins)
{
    int  regAddr = PE_FAULT, rdData, expVal=0x0, slot=0, segNum=1;
    bool status=true, simMode=false;
    char dlogMsg[128];

    GenericDlog::useRegistry(MPT_cmn_Registry);
    GenericDlog::DLogTestTitle("PeFaultCheck");

    // Get test mode
    simMode = UTL_SYSTEMDIAG::IsSimulationMode();

    // Get resources
    PinGroupFilter filtGrpBy0(iPins, 0);
    utl_IPinML pinGrpBy0(filtGrpBy0.PinMLGroup());
    Core::Resource rsrcBy0(pinGrpBy0.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo()
                                            .getHWContext());
    Core::Register &reg(hwc.getRegister());

    //loop on all resources (segNum=1, regFmt=0).
    for(Core::RsrcItemIter rItr(rsrcBy0); !rItr.atEnd(); ++rItr) {
        slot = rItr.getSlotId();

        // regFmt=0: it is bus register. set the right segment
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);  

        // Check PE_FAULT register
        rdData = reg.read(regAddr) & PE_FAULT_AL_FLAG;
        if (simMode) {
            rdData = expVal;
        }

        // dlog
        snprintf(dlogMsg, sizeof(dlogMsg), "PE_FAULT");
        status &= DCV::GenericDlog::DLog(-1, slot, 0, rdData, expVal,
                                expVal, expVal, DLOG_SCALE_NONE,
                                DLOG_UNIT_HEX32, dlogMsg, 0);
    }
     
    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}


