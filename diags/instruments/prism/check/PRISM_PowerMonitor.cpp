/*************************************************************************\
* (c) Copyright 2018-2019, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Author : Sukhjot Bassi
// Module : PRISM_PowerMonitor.cpp
// Created: 02/22/2019
// Purpose:
///////////////////////////////////////////////////////////////////////////
#include "PRISM_PowerMonitor.h"               // class definition.
#include "PRISM_Check_TestID_Registry.h"    // for PRISM_ck_Registry
#include "genericDlog.h"      // for GenericDlog::
#include "dev/DcvPowerMonitor.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "PinSupport.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace std;

// ---------------------------------------------------------------------------

namespace /*unnamed*/ {

    // The limit values in this structure are initialized to at compile time.
    // The XML limits are filled in during Execute()
    dcvPwrMonChInfo mon1Channels[] =
    {
        {   /* channel  */ 0,
            /* name     */ "SEQ1_Ch1_48V_I_SENSE",
            /* expected */ 0.8,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 1,
            /* name     */ "SEQ1_Ch2_INST_PWR_GOOD",
            /* expected */ 2.5,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 3,
            /* name     */ "SEQ1_Ch4_N6V0BI",
            /* expected */ 3.0,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 4,
            /* name     */ "SEQ1_Ch5_P8V5",
            /* expected */ 1.2,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 5,
            /* name     */ "SEQ1_Ch6_P5VBI",
            /* expected */ 5.0,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 6,
            /* name     */ "SEQ1_Ch7_P0V9BI",
            /* expected */ 0.9,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 7,
            /* name     */ "SEQ1_Ch8_P2V5BI",
            /* expected */ 2.5,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 8,
            /* name     */ "SEQ1_Ch9_P1V8BI",
            /* expected */ 1.8,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 9,
            /* name     */ "SEQ1_Ch10_P1V5BI",
            /* expected */ 1.5,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 10,
            /* name     */ "SEQ1_Ch11_P1V1BI",
            /* expected */ 1.1,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 11,
            /* name     */ "SEQ1_Ch12_P3V3BI",
            /* expected */ 3.3,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        }
    };
#if 0
    dcvPwrMonChInfo mon1Channels[] =
    { /*  channel     name                      expected      loLim      hiLim  */
      /*  -------     ----                      --------      -----      -----  */
        {     0,     "SEQ1_Ch1_48V_I_SENSE",     0.887,      0.754,     0.976   },
        {     1,     "SEQ1_Ch2_INST_PWR_GOOD",   1.479,      1.257,     1.627   },
        {     3,     "SEQ1_Ch4_N6V0BI",          1.775,      1.508,     1.952   },
        {     4,     "SEQ1_Ch5_P8V5",            2.155,      1.832,     2.371   },
        {     5,     "SEQ1_Ch6_P5VBI",           2.000,      1.700,     2.200   },
        {     6,     "SEQ1_Ch7_P0V9BI",          3.267,      2.777,     3.594   },
        {     7,     "SEQ1_Ch8_P2V5BI",          0.990,      0.842,     1.089   },
        {     8,     "SEQ1_Ch9_P1V8BI",          3.201,      2.721,     3.521   },
        {     9,     "SEQ1_Ch10_P1V5BI",         4.950,      4.208,     5.446   },
        {    10,     "SEQ1_Ch11_P1V1BI",         0.467,      0.397,     0.513   },
        {    11,     "SEQ1_Ch12_P3V3BI",         2.813,      2.391,     3.094   }

    };
        dcvPwrMonChInfo mon2Channels[] =
    { /*  channel     name                      expected      loLim      hiLim  */
      /*  -------     ----                      --------      -----      -----  */
        {     0,     "SEQ2_Ch1_P1V0",             0.887,      0.754,     0.976   },
        {     1,     "SEQ2_Ch2_P1V5",             1.479,      1.257,     1.627   },
        {     2,     "SEQ2_Ch3_P1V8",             2.813,      2.391,     3.094   }        
        {     3,     "SEQ2_Ch4_P2V5_FPGA",        1.775,      1.508,     1.952   },
        {     4,     "SEQ2_Ch5_P2V0_FPGA_AVE",    2.155,      1.832,     2.371   },
        {     5,     "SEQ2_Ch7_P3V3_FPGA",        2.000,      1.700,     2.200   },
        {     6,     "SEQ2_Ch7_P3V3_FPGA",        3.267,      2.777,     3.594   },
        {     7,     "SEQ2_Ch8_P7VR_AVE",         0.990,      0.842,     1.089   },
        {     8,     "SEQ2_Ch9_N5VR_AVE",         3.201,      2.721,     3.521   },
        {     9,     "SEQ2_Ch10_P6VR_AVE",        4.950,      4.208,     5.446   },
        {    10,     "SEQ2_Ch11_N4VR_AVE",        0.467,      0.397,     0.513   },

    };
#endif


    dcvPwrMonChInfo mon2Channels[] =
    {
        {   /* channel  */ 0,
            /* name     */ "SEQ2_Ch1_P1V0",
            /* expected */ 1.0,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 1,
            /* name     */ "SEQ2_Ch2_P1V5",
            /* expected */ 1.5,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 2,
            /* name     */ "SEQ2_Ch3_P1V8",
            /* expected */ 1.8,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 3,
            /* name     */ "SEQ2_Ch4_P2V5_FPGA",
            /* expected */ 2.5,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 4,
            /* name     */ "SEQ2_Ch5_P2V0_FPGA_AVE",
            /* expected */ 2.0,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 6,
            /* name     */ "SEQ2_Ch7_P3V3_FPGA",
            /* expected */ 3.3,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 7,
            /* name     */ "SEQ2_Ch8_P7VR_AVE",
            /* expected */ 3.0,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 8,
            /* name     */ "SEQ2_Ch9_N5VR_AVE",
            /* expected */ 3.0,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 9,
            /* name     */ "SEQ2_Ch10_P6VR_AVE",
            /* expected */ 3.2,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        },
        {   /* channel  */ 10,
            /* name     */ "SEQ2_Ch11_N4VR_AVE",
            /* expected */ 2.9,
            /* loLim    */ 0.0,
            /* hiLim    */ 5.0
        }
    };
    size_t sizeof_mon1 = sizeof(mon1Channels) / sizeof(mon1Channels[0]);
    size_t sizeof_mon2 = sizeof(mon2Channels) / sizeof(mon2Channels[0]);

    dcvPwrMonInfo pwrMonInfo1 = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0xA0,
        /* numOfChToTest */ sizeof_mon1,
        /* channels      */ mon1Channels
    };

    dcvPwrMonInfo pwrMonInfo2 = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0xA4,
        /* numOfChToTest */ sizeof_mon2,
        /* channels      */ mon2Channels
    };
};

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_PowerMonitor::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());;

    // Get the board variation (e.g. -00 or -01).  Test limits vary based on
    // board variation.  It is sufficient to look at just the fisrt board rev,
    // because we do not support mixed 2-channel / 8-channel PRISM boards in
    // the same tester.
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    int slot = rsrc.getFirstResourceItem().getSlotId();
    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    std::string variation("");
    if (instr) {
        const Core::InstrumentId &instrId(instr->getId());
        variation = instrId.variationId();
    }
    else {
        ostringstream buff;
        buff << slot;
        COSMOS_THROW(Cosmos::RuntimeError, "Instrument not found for slot", buff.str());
    }

    // Read task limits from XML file.
    for (unsigned i=0; i < sizeof_mon1; ++i) {
        ostringstream buff;
        buff << mon1Channels[i].voltageName.c_str() << "_" << variation;
        DiagSupportLib::GetTaskLimits(buff.str().c_str(),
            mon1Channels[i].voltageExpt,
            mon1Channels[i].volLowLimit,
            mon1Channels[i].volHighLimit,
            0.0, 0.0, 0.0);
    }
    for (unsigned i=0; i < sizeof_mon2; ++i) {
        ostringstream buff;
        buff << mon2Channels[i].voltageName.c_str() << "_" << variation;
        DiagSupportLib::GetTaskLimits(buff.str().c_str(),
            mon2Channels[i].voltageExpt,
            mon2Channels[i].volLowLimit,
            mon2Channels[i].volHighLimit,
            0.0, 0.0, 0.0);
    }

    bool testPassed(true);
    testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo1, iPins);
    testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo2, iPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

// ---------------------------------------------------------------------------

void PRISM_PowerMonitor::TaskCleanup(const utl_IPinML& iPins)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------
