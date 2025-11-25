/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Lew Mullen
// Module: PowerMonitor.cpp
// Created: 2013/04/18
// Description:
//	Instrument-specific portion of the Power Monitor test.
//	Defines a structure which describes how the supplies are connected to the monitor ports,
//	and then calls a common library function to actually do the test.
//
// History:
//	2012/11/15  -mfu- Implemented Power Monitor Test for MAX16046 device
//
//////////////////////////////////////////////////////////////////////////////////////

#include "SDU_PowerMonitor.h"
#include "SDU_TestID_Registry.h"
#include "genericDlog.h"           // for GenericDlog
#include "dev/DcvPowerMonitor.h"
#include "utl_PinML.h"               // for utl_IPinML

using namespace LTXC;
using namespace DCVAPI;

//----------------------------------------------------------
// On SDU, skip channel 0, 1, 2 and 11 of MAX16046. They are unused.
//----------------------------------------------------------

namespace /*unnamed*/ {

	// SDU only has one monitor

	// The limit values in this structure are initialized to at compile time.
	// The XML limits are filled in during Execute()
    dcvPwrMonChInfo mon1Channels[] =
	{
		{	/* channel  */ 3,
			/* name     */ "P3V3",
			/* expected */ 3.30,   
			/* loLim    */ 2.97,
			/* hiLim    */ 3.63
		},
		{	/* channel  */ 4,
			/* name     */ "P1V2",
			/* expected */ 1.20,   
			/* loLim    */ 1.08,
			/* hiLim    */ 1.32
		},                  
        {	/* channel  */ 5,
			/* name     */ "P5V",
			/* expected */ 5.0,
        	/* loLim    */ 4.5,
        	/* hiLim    */ 5.5
		},
		{	/* channel  */ 6,
			/* name     */ "P0V9",
			/* expected */ 0.9,
        	/* loLim    */ 0.81,
        	/* hiLim    */ 0.99
		},
		{	/* channel  */ 7,
			/* name     */ "P2V5",
			/* expected */ 2.5,
        	/* loLim    */ 2.25,
        	/* hiLim    */ 2.75
		},
        {	/* channel  */ 8,
			/* name     */ "P1V8",
			/* expected */ 1.8,
        	/* loLim    */ 1.62,
        	/* hiLim    */ 1.98
		},
		{	/* channel  */ 9,
			/* name     */ "P1V5",
			/* expected */ 1.5,
        	/* loLim    */ 1.35,
        	/* hiLim    */ 1.65
		},
		{	/* channel  */ 10,
			/* name     */ "P1V1",
			/* expected */ 1.1,
        	/* loLim    */ 0.99,
        	/* hiLim    */ 1.21
		}
	};
	size_t sizeof_mon1 = sizeof(mon1Channels) / sizeof(mon1Channels[0]);

	dcvPwrMonInfo pwrMonInfo = {
		/* partName      */ "MAX16046",
		/* busName       */ "CpiB2",    
		/* devAddr       */ 0xA0,
		/* numOfChToTest */ sizeof_mon1,
		/* channels      */ mon1Channels
	};
};

LTXC::DCVAPI::DiagStatus SDU_PowerMonitorTest::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(SDU_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("SDU Power Monitor Test");

	bool testPassed(true);
	testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo, iPins);

	return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

