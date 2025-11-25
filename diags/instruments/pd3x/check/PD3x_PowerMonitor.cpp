/*************************************************************************\
 * (c) Copyright 2020, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_PowerMonitor.cpp
//
//  Instrument-specific portion of the Power Monitor test.
//  Defines a structure which describes how the supplies are connected to the monitor ports,
//  and then calls a common library function to actually do the test.
//
// History:
//          02/10/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "PD3x_PowerMonitor.h"               // class definition.
#include "PD3x_Chk_TestID_Registry.h"    // for PD3x_ck_Registry
#include "genericDlog.h"      // for GenericDlog::
#include "dev/DcvPowerMonitor.h"
#include "UnisonDiag.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "../common/PD3x_DiagUtil.h"

using namespace LTXC;
using namespace DCVAPI;

namespace /*unnamed*/ {


    dcvPwrMonChInfo mon1Channels[] =
    { /*  channel     name                      expected      loLim      hiLim  */
        /*  -------     ----                      --------      -----      -----  */
        {     0,     "P12VB_Mon1",                0.000,      0.000,     0.000   },
        {     3,     "P5V0",                      0.000,      0.000,     0.000   },
        {     4,     "P0V9",                      0.000,      0.000,     0.000   },
        {     5,     "P1V0",                      0.000,      0.000,     0.000   },
        {     6,     "P1V1",                      0.000,      0.000,     0.000   },
        {     7,     "P1V5",                      0.000,      0.000,     0.000   },
        {     9,     "P1V8",                      0.000,      0.000,     0.000   },
        {    10,     "P2V5",                      0.000,      0.000,     0.000   },
        {    11,     "P3V3",                      0.000,      0.000,     0.000   },
        {    12,     "P48V_ISense(A/V)",          0.000,      0.000,     0.000   },

    };
    dcvPwrMonChInfo mon2Channels[] =
    { /*  channel     name                      expected      loLim      hiLim  */
        /*  -------     ----                      --------      -----      -----  */
        {     0,     "P12VB_Mon2",                0.000,      0.000,     0.000   },
        {     3,     "P7V5",                      0.000,      0.000,     0.000   },
        {     4,     "N_RAIL",                    0.000,      0.000,     0.000   },
        {     5,     "P_RAIL",                    0.000,      0.000,     0.000   },
        {     6,     "V_RAIL",                    0.000,      0.000,     0.000   },
        {     7,     "N15V",                      0.000,      0.000,     0.000   },
        {     8,     "P15V",                      0.000,      0.000,     0.000   },

    };


    size_t sizeof_mon1 = sizeof(mon1Channels) / sizeof(mon1Channels[0]);
    size_t sizeof_mon2 = sizeof(mon2Channels) / sizeof(mon2Channels[0]);

    dcvPwrMonInfo pwrMonInfo1 = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0x80,
        /* numOfChToTest */ sizeof_mon1,
        /* channels      */ mon1Channels
    };

    dcvPwrMonInfo pwrMonInfo2 = {
        /* partName      */ "ADM1266",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0x82,
        /* numOfChToTest */ sizeof_mon2,
        /* channels      */ mon2Channels
    };
};


LTXC::DCVAPI::DiagStatus PD3x_PowerMonitor::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(PD3x_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    using namespace std;

    // Read task limits from XML file.
    for (unsigned i=0; i < sizeof_mon1; ++i) {
        DiagSupportLib::GetTaskLimits(mon1Channels[i].voltageName.c_str(),
                mon1Channels[i].voltageExpt,
                mon1Channels[i].volLowLimit,
                mon1Channels[i].volHighLimit,
                0.0, 0.0, 0.0);
    }
    for (unsigned i=0; i < sizeof_mon2; ++i) {
        DiagSupportLib::GetTaskLimits(mon2Channels[i].voltageName.c_str(),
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


void PD3x_PowerMonitor::TaskCleanup(const utl_IPinML& iPins)
{
    // Intentionally left blank
}


