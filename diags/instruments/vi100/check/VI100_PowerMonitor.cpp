/*************************************************************************\
* (c) Copyright 2021-, Cohu, Inc.                                         *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Module : VI100_PowerMonitor.cpp
//
// Purpose: This is a standardized test for CPI-based instruments which 
//          test the on-board power supplies and monitoring circuits
//
// History:
//          05/07/2021 Wayne Wang  Rev. 1.0  Created
///////////////////////////////////////////////////////////////////////////

#include "VI100_PowerMonitor.h"           // class definition.
#include "VI100_Check_TestID_Registry.h"  // for VI100_ck_Registry
#include "config/phx_vi100/VI100Globals.h"
#include "dev/DcvPowerMonitor.h"
#include "genericDlog.h"                 // for GenericDlog
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include "core/instrument_generic/generic/Instrument.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "../common/VI100_DiagUtil.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace std;
using namespace LTXC::VI100_SUP_LIB;

// ---------------------------------------------------------------------------

namespace /*unnamed*/ {

    // Note: Limits shown below are only for reference. Actual limits are
    // parsed from the XML file
    dcvPwrMonChInfo mon1Channels[] =
    { /*  channel     name                      expected      loLim      hiLim  */
      /*  -------     ----                      --------      -----      -----  */
        {     2,     "P12V_MON_0X80_VH3",        12,           11,        13    },
        {     3,     "P110V_MON_0X80_VH4",       11.88,        10.69,     13.07 },
        {     4,     "P0V9_MON_0X80_VP1",        0.9,          0.7,       1.1   },
        {     5,     "P1V0_MON_0X80_VP2",        1,            0.8,       1.2   },
        {     6,     "P1V1_MON_0X80_VP3",        1.1,          0.9,       1.3   },
        {     7,     "P1V5_MON_0X80_VP4",        1.5,          1.3,       1.7   },
        {     8,     "P1V8_MON_0X80_VP5",        1.8,          1.6,       2     },
        {     9,     "P2V5_MON_0X80_VP6",        2.5,          2.3,       2.7   },
        {     10,    "P3V3_MON_0X80_VP7",        3.3,          3.1,       3.5   }
    };
    
    dcvPwrMonChInfo mon2Channels[] =
    { /*  channel     name                      expected      loLim      hiLim  */
      /*  -------     ----                      --------      -----      -----  */
        {     2,     "P55V_MON_0X82_VH3",        11.83,         10,       13.1  },
        {     4,     "P5V5_MON_0X82_VP1",        5.5,          5.0,       6.0   },
        {     5,     "N5V5_MON_0X82_VP2",        5.5,          5.0,       6.0   },
        {     6,     "P15V5_MON_0X82_VP3",       15,           13,        17    },
        {     7,     "N15V5_MON_0X82_VP4",       15,           13,        17    },
        {     8,     "48V_I_SENSE_0X82_VP5",     0,            0.2,       0.42  },
        {     9,     "P5V_MON_0X82_VP6",         5,            4.5,       5.5   },
        {    10,     "N5V_MON_0X82_VP7",         5,            4.5,       5.5   },
        {    11,     "P15V_MON_0X82_VP8",        15,           13,        17    },
        {    12,     "N15V_MON_0X82_VP9",        15,           13,        17    },
    };

    dcvPwrMonChInfo mon3Channels[] =
    { /*  channel     name                      expected      loLim      hiLim  */
      /*  -------     ----                      --------      -----      -----  */
        {     6,    "P15V5_MEZZ_MON_0X84_VP3",   15.5,        13.5,        17.5  },
        {     7,    "N15V5_MEZZ_MON_0X84_VP4",   15.5,        13.5,        17.5  },
        {     9,    "P5V_MEZZ_MON_0X84_VP6",        5,         4.5,        5.5   },
        {    10,    "N5V_MEZZ_MON_0X84_VP7",        5,         4.5,        5.5   },
        {    11,    "P15V_MEZZ_MON_0X84_VP8",      15,          13,        17    },
        {    12,    "N15V_MEZZ_MON_0X84_VP9",      15,          13,        17    },
    };


    size_t sizeof_mon1 = sizeof(mon1Channels) / sizeof(mon1Channels[0]);
    size_t sizeof_mon2 = sizeof(mon2Channels) / sizeof(mon2Channels[0]);
    size_t sizeof_mon3 = sizeof(mon3Channels) / sizeof(mon3Channels[0]);

    dcvPwrMonInfo pwrMonInfo1 = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",
        /* devAddr       */  0x80,
        /* numOfChToTest */  sizeof_mon1,
        /* channels      */  mon1Channels
    };

    dcvPwrMonInfo pwrMonInfo2 = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",
        /* devAddr       */  0x82,
        /* numOfChToTest */  sizeof_mon2,
        /* channels      */  mon2Channels
    };
    
    dcvPwrMonInfo pwrMonInfo3 = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",
        /* devAddr       */  0x84,
        /* numOfChToTest */  sizeof_mon3,
        /* channels      */  mon3Channels
    };
};

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_PowerMonitor::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    bool testPassed(true);
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    VI100_DcvUtil::GetOnePinPerSlot(iPins, viOnePerSlotPins, viOnePerSlotiPins, -1);
    
    // Display Power Mon FW Rev
    for(utl_IPinMLIter slotItr = viOnePerSlotiPins.Begin(); !slotItr.End(); ++slotItr) {
      UTL::PinML monPins;
      int slot = (*slotItr).GetBoardSlot();
      monPins = UTL_GetPinMLFromPgid((*slotItr).GetPgid());
      utl_IPinML moniPins(UTL_GetInternalPinML(monPins));
      testPassed &= DcvPowerMonitor::displayPowerMonitorRevision(pwrMonInfo1, moniPins);
      testPassed &= DcvPowerMonitor::displayPowerMonitorRevision(pwrMonInfo2, moniPins);
      if (VI100ConfigSupport::getBoardTypeBySlotId(slot) == BoardType::VI100_32_BOARD) 
        testPassed &= DcvPowerMonitor::displayPowerMonitorRevision(pwrMonInfo3, moniPins);
    }

    // Display Power Mon Voltages
    for(utl_IPinMLIter slotItr = viOnePerSlotiPins.Begin(); !slotItr.End(); ++slotItr) {
        UTL::PinML monPins;
        int slot = (*slotItr).GetBoardSlot();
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
        for (unsigned i=0; i < sizeof_mon2; ++i) {
            ostringstream buff;
            buff << mon2Channels[i].voltageName.c_str();
            DiagSupportLib::GetTaskLimits(buff.str().c_str(),
                mon2Channels[i].voltageExpt,
                mon2Channels[i].volLowLimit,
                mon2Channels[i].volHighLimit,
                0.0, 0.0, 0.0);
        }
        testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo1, moniPins);
        testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo2, moniPins);
        if (VI100ConfigSupport::getBoardTypeBySlotId(slot) == BoardType::VI100_32_BOARD) {
            for (unsigned i=0; i < sizeof_mon3; ++i) {
                ostringstream buff;
                buff << mon3Channels[i].voltageName.c_str();
                DiagSupportLib::GetTaskLimits(buff.str().c_str(),
                    mon3Channels[i].voltageExpt,
                    mon3Channels[i].volLowLimit,
                    mon3Channels[i].volHighLimit,
                    0.0, 0.0, 0.0);
            }
            testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo3, moniPins);
        }
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

// ---------------------------------------------------------------------------

void VI100_PowerMonitor::TaskCleanup(const utl_IPinML& iPins)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------
