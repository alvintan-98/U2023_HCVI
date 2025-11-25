/*************************************************************************\
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Anthony T.
// Module: PowerMonitor.cpp
// Created: 10/14/2014
// Description:
//  Instrument-specific portion of the Power Monitor test.
//  Defines a structure which describes how the supplies are connected to the monitor ports,
//  and then calls a common library function to actually do the test.
//
// History:
//  10/14/2014  -Anthony T.- Implemented Power Monitor Test for PD.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "utl_PinML.h"
#include "common/PD1_DiagUtil.h"
#include "PD1_BasicTests.h"               // class definition.
#include "PD1_Check_TestID_Registry.h"    // for PD_ck_Registry
#include "dev/DcvPowerMonitor.h"
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"

using namespace LTXC;
using namespace DCVAPI;

namespace /*unnamed*/ {


    // The limit values in this structure are initialized to at compile time.
    // The XML limits are filled in during Execute()
    dcvPwrMonChInfo monChannelsPd1[] =
    {       /* channel        name        expected  loLim    hiLim     */ 
   	    /* =======       =======      ========  =====    ======    */
        {        0,          "P0V9",         0.9,    0.72,   1.08      },
        {        1,          "P1V0",         1.0,    0.80,   1.20      },
        {        2,          "1V1",          1.1,    0.88,   1.32      },
        {        3,          "P1V5",         1.5,    1.20,   1.80      },
        {        4,          "P1V8",         1.8,    1.44,   2.16      },
        {        5,          "P2V5",         2.5,    2.00,   3.00      },
        {        6,          "P3V3",         3.3,    2.64,   3.96      },
        {        7,          "P5V0",         5.0,    4.00,   5.60      },
        {        8,          "N18V0",        1.0,    0.70,   1.30      },
        {        9,          "P12V5",        5.0,    4.00,   5.60      },
        {       10,          "PCLAMP",       2.5,    1.00,   4.00      },
        {       11,          "NCLAMP",       1.3,    0.95,   1.65      },
    };

    size_t sizeofMonPd1 = sizeof(monChannelsPd1) / sizeof(monChannelsPd1[0]);

    dcvPwrMonInfo pwrMonInfoPd1 = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0xA0,
        /* numOfChToTest */ sizeofMonPd1,
        /* channels      */ monChannelsPd1
    };

    dcvPwrMonChInfo monChannelsPd2_1[] =
    {       /* channel        name        expected  loLim    hiLim     */ 
	    /* =======       =======      ========  =====    ======    */
        {        0,          "P0V9",         0.9,    0.81,   0.99      },
        {        1,          "P1V0",         1.0,    0.90,   1.10      },
        {        2,          "1V8",          1.8,    1.62,   1.98      },
        {        3,          "P2V5",         2.5,    2.25,   2.75      },
        {        4,          "P3V3",         3.3,    2.97,   3.63      },
        {        5,          "P5V0",         5.0,    4.50,   5.50      },
        {        6,          "P15V0",        5.0,    4.50,   5.50      },
        {        7,          "P22V5",        4.0,    3.60,   4.40      },
        {        8,          "N13V0",        1.73,   1.56,   1.90      },
        {        9,          "N15V0",        2.0,    1.80,   2.20      },
        {       10,          "P1V1",         1.1,    0.99,   1.21      },
    };

    size_t sizeofMonPd2_1 = sizeof(monChannelsPd2_1) / sizeof(monChannelsPd2_1[0]);

    dcvPwrMonInfo pwrMonInfoPd2_1 = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0xA0,
        /* numOfChToTest */ sizeofMonPd2_1,
        /* channels      */ monChannelsPd2_1
    };

    dcvPwrMonChInfo monChannelsPd2_2[] =
    {       /* channel        name        expected  loLim    hiLim     */ 
	    /* =======       =======      ========  =====    ======    */
        {       0,           "P5V0_MEZZ",    5.0,    4.50,   5.50      },
        {       1,           "P3V3_MEZZ",    3.3,    2.97,   3.63      },
        {       2,           "P15V0_MEZZ",   4.3,    3.87,   4.73      },
        {       3,           "N15V0_MEZZ",   2.0,    1.80,   2.20      },
        {       4,           "P16V0_MEZZ",   4.6,    3.91,   5.29      },
        {       5,           "NCLAMP_MEZZ",  1.4,    1.19,   1.61      },
        {       6,           "PCLAMP_MEZZ",  2.6,    2.34,   2.86      },
    };

    size_t sizeofMonPd2_2 = sizeof(monChannelsPd2_2) / sizeof(monChannelsPd2_2[0]);

    dcvPwrMonInfo pwrMonInfoPd2_2 = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0xA4,
        /* numOfChToTest */ sizeofMonPd2_2,
        /* channels      */ monChannelsPd2_2
    };

};

LTXC::DCVAPI::DiagStatus PD_PowerMonitorTest::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(PD_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    UTL::PinML pd1Pins;
    UTL::PinML pd2Pins;
    PDDcvUtil::GetPinMLFromIPinMLForPdx(iPins, pd1Pins, pd2Pins);
    utl_IPinML pd1IPins = UTL_GetInternalPinML(pd1Pins);
    utl_IPinML pd2IPins = UTL_GetInternalPinML(pd2Pins);

    bool testPassed(true);
    if (pd1IPins.GetNumPins()) {
        testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfoPd1, pd1IPins);
    } if (pd2IPins.GetNumPins()) {
        testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfoPd2_1, pd2IPins);
        testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfoPd2_2, pd2IPins);
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

