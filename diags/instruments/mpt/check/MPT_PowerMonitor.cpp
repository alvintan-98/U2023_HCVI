/*************************************************************************\
* (c) Copyright 2012-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Ming Fu
// Module: PowerMonitor.cpp
// Created: 2011/10/01
// Description:
//  Instrument-specific portion of the Power Monitor test.
//  Defines a structure which describes how the supplies are connected to the monitor ports,
//  and then calls a common library function to actually do the test.
//
// History:
//  2012/11/15  -mfu- Implemented Power Monitor Test for MAX16046 device
//
//////////////////////////////////////////////////////////////////////////////////////

#include "MPT_BasicTests.h"               // class definition.
#include "MPT_Check_TestID_Registry.h"    // for MPT_ck_Registry
#include "genericDlog.h"      // for GenericDlog::
#include "dev/DcvPowerMonitor.h"

using namespace LTXC;
using namespace DCVAPI;

namespace /*unnamed*/ {


    // The limit values in this structure are initialized to at compile time.
    // The XML limits are filled in during Execute()
    dcvPwrMonChInfo mon1Channels[] =
    {
        {   /* channel  */ 0,
            /* name     */ "SEQA_Ch1_P0V9",
            /* expected */ 0.9,
            /* loLim    */ 0.75,
            /* hiLim    */ 1.05
        },
        {   /* channel  */ 1,
            /* name     */ "SEQA_Ch2_P1V5",
            /* expected */ 1.5,
            /* loLim    */ 1.4,
            /* hiLim    */ 1.65
        },
        {   /* channel  */ 2,
            /* name     */ "SEQA_Ch3_P2V5",
            /* expected */ 2.5,
            /* loLim    */ 2.25,
            /* hiLim    */ 2.75
        },
        {   /* channel  */ 3,
            /* name     */ "SEQA_Ch4_P1V8",
            /* expected */ 1.8,
            /* loLim    */ 1.7,
            /* hiLim    */ 1.9
        },
        {   /* channel  */ 4,
            /* name     */ "SEQA_Ch5_1V1",
            /* expected */ 1.1,
            /* loLim    */ 0.95,
            /* hiLim    */ 1.2
        },
        {   /* channel  */ 5,
            /* name     */ "SEQA_Ch6_N2V5",
            /* expected */ 1.1,
            /* loLim    */ 0.835,
            /* hiLim    */ 2.085
        },
        {   /* channel  */ 6,
            /* name     */ "SEQA_Ch7_P6V4", 
            /* expected */ 3.2,
            /* loLim    */ 3.0,
            /* hiLim    */ 3.5
        },
        {   /* channel  */ 7,
            /* name     */ "SEQA_Ch8_P1V0", 
            /* expected */ 1.0,
            /* loLim    */ 0.85,
            /* hiLim    */ 1.15
        },
        {   /* channel  */ 8,
            /* name     */ "SEQA_Ch9_P4V5",
            /* expected */ 5.0,
            /* loLim    */ 4.75,
            /* hiLim    */ 5.25
        },
        {   /* channel  */ 9,
            /* name     */ "SEQA_Ch10_P3V3",
            /* expected */ 3.3,
            /* loLim    */ 3.15,
            /* hiLim    */ 3.45
        },
        {   /* channel  */ 10,
            /* name     */ "SEQA_Ch11_P5V0",
            /* expected */ 5.0,
            /* loLim    */ 4.75,
            /* hiLim    */ 5.25
        },
        {   /* channel  */ 11,
            /* name     */ "SEQA_Ch12_Seq_B_Pass",
            /* expected */ 2.6,
            /* loLim    */ 1.4,
            /* hiLim    */ 5.5
        }
    };

    const dcvPwrMonChInfo mon2Channels[] =
    {
        {   /* channel  */ 0,
            /* name     */ "SEQB_Ch1_P20VCG",
            /* expected */ 4.83,
            /* loLim    */ 3.5,
            /* hiLim    */ 5.5
        },
        {   /* channel  */ 1,
            /* name     */ "SEQB_Ch2_P1V2GTX",
            /* expected */ 1.2,
            /* loLim    */ 1.0,
            /* hiLim    */ 1.35
        },
        {   /* channel  */ 2,
            /* name     */ "SEQB_Ch3_P4V5",
            /* expected */ 5.0,
            /* loLim    */ 4.75,
            /* hiLim    */ 5.25
        },
        {   /* channel  */ 3,
            /* name     */ "SEQB_Ch4_P1V8CG",
            /* expected */ 1.80,
            /* loLim    */ 1.65,
            /* hiLim    */ 1.95
        },
        {   /* channel  */ 4,
            /* name     */ "SEQB_Ch5_P2V3CG",
            /* expected */ 2.30,
            /* loLim    */ 2.1,
            /* hiLim    */ 2.5
        },
        {   /* channel  */ 5,
            /* name     */ "SEQB_Ch6_P3V3CG",
            /* expected */ 3.3,
            /* loLim    */ 3.15,
            /* hiLim    */ 3.45
        },
        {   /* channel  */ 6,
            /* name     */ "SEQB_Ch7_P2V0X",
            /* expected */ 2.0,
            /* loLim    */ 1.80,
            /* hiLim    */ 2.20
        },
        {   /* channel  */ 7,
            /* name     */ "SEQB_Ch8_P17V5CG",
            /* expected */ 4.42,
            /* loLim    */ 3.7,
            /* hiLim    */ 4.9
        },
        {   /* channel  */ 8,
            /* name     */ "SEQB_Ch9_P12VCG",
            /* expected */ 2.95,
            /* loLim    */ 2.5,
            /* hiLim    */ 3.5
        },
        {   /* channel  */ 9,
            /* name     */ "SEQB_Ch10_P2V0M",
            /* expected */ 2.0,
            /* loLim    */ 1.8,
            /* hiLim    */ 2.2
        },
        {   /* channel  */ 10,
            /* name     */ "SEQB_Ch11_P1V0GTX",
            /* expected */ 1.0,
            /* loLim    */ 0.85,
            /* hiLim    */ 1.15
        },
        {   /* channel  */ 11,
            /* name     */ "SEQB_Ch12_P16VCLMP",
            /* expected */ 3.93,
            /* loLim    */ 3.25,
            /* hiLim    */ 4.3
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

LTXC::DCVAPI::DiagStatus MPT_PowerMonitorTest::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(MPT_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Power Monitor"); 

    bool testPassed(true);
    testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo1, iPins);
    testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo2, iPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

