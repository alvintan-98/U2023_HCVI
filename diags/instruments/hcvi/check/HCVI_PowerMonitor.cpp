/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_PowerMonitor.cpp
//
// Purpose: Monitor the channel voltage level of the power manager and sequencer IC (ADM1266).
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_PowerMonitor.h"           // class definition.
#include "../common/HCVI_DiagUtil.h"
#include "dev/DcvPowerMonitor.h"
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_CheckTestIdRegistry.h"    // for HCVI_ck_Registry
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter

using namespace LTXC;
using namespace DCVAPI;
using namespace std;

// ---------------------------------------------------------------------------

namespace /*unnamed*/ {

    // Note: Actual limits are parsed from the XML file.
    dcvPwrMonChInfo mon1Channels[] =
    { /*  channel       name      expected  loLim  hiLim  */
      /*  -------   -----------   --------  -----  -----  */
        {     2,     "P12V_MON",      0.0,   0.0,    0.0   },
        {     4,     "P0V9_MON",      0.0,   0.0,    0.0   },
        {     5,     "P1V0_MON",      0.0,   0.0,    0.0   },
        {     6,     "P1V1_MON",      0.0,   0.0,    0.0   },
        {     7,     "P1V5_MON",      0.0,   0.0,    0.0   },
        {     8,     "P1V8_MON",      0.0,   0.0,    0.0   },
        {     9,     "P2V5_MON",      0.0,   0.0,    0.0   },
        {    10,     "P3V3_MON",      0.0,   0.0,    0.0   },
        {    11,  "P5V_RLY_MON",      0.0,   0.0,    0.0   },
        {    12, "P12V_RLY_MON",      0.0,   0.0,    0.0   },
        {    16,  "48V_I_SENSE",      0.0,   0.0,    0.0   },
    };

    size_t sizeof_mon1 = sizeof(mon1Channels) / sizeof(mon1Channels[0]);

    dcvPwrMonInfo pwrMonInfo1 = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",
        /* devAddr       */  0x80,
        /* numOfChToTest */  sizeof_mon1,
        /* channels      */  mon1Channels
    };
};

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_PowerMonitor::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(HCVI_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    bool testPassed(true);
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    HCVI_DcvUtil::getOnePinPerSlot(iPins, viOnePerSlotPins, viOnePerSlotiPins);
    
    // Display Power Mon FW Rev
    for(utl_IPinMLIter slotItr = viOnePerSlotiPins.Begin(); !slotItr.End(); ++slotItr) {
        UTL::PinML monPins;
        monPins = UTL_GetPinMLFromPgid((*slotItr).GetPgid());
        utl_IPinML moniPins(UTL_GetInternalPinML(monPins));
        testPassed &= DcvPowerMonitor::displayPowerMonitorRevision(pwrMonInfo1, moniPins);
    }

    // Display Power Mon Voltages
    for(utl_IPinMLIter slotItr = viOnePerSlotiPins.Begin(); !slotItr.End(); ++slotItr) {
        UTL::PinML monPins;
        monPins = UTL_GetPinMLFromPgid((*slotItr).GetPgid());
        utl_IPinML moniPins(UTL_GetInternalPinML(monPins));
        
        // Read task limits from XML file.
        for (unsigned i=0; i < sizeof_mon1; ++i) {
            ostringstream buff;
            buff << mon1Channels[i].voltageName.c_str();
            DiagSupportLib::GetTaskLimits(buff.str().c_str(),
                mon1Channels[i].voltageExpt,
                mon1Channels[i].volLowLimit,
                mon1Channels[i].volHighLimit,
                0.0, 0.0, 0.0);
        }
        testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo1, moniPins);
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

// ---------------------------------------------------------------------------