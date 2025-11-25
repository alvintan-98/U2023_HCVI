/*************************************************************************\
* (c) Copyright 2015-2017 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_PowerMonitor.cpp
// Created: 2015/10/23
// Description:
//	Instrument-specific portion of the Power Monitor test.
//	Defines a structure which describes how the supplies are connected to the monitor ports,
//	and then calls a common library function to actually do the test.
//
// History:
//	2015/10/23  - Create
//
//////////////////////////////////////////////////////////////////////////////////////

#include <string>
#include "DPS1_Checker.h"
#include "DPS1_Check_TestID_Registry.h"
#include "genericDlog.h"           // for GenericDlog
#include "UDSDiagSupport.h"
#include "instruments/dps1/common/DPS1_DiagUtil.h"

using namespace LTXC;
using namespace UTL;
using namespace DCVAPI;
using namespace PowerMonTest;

	// DPS1 has two monitor devices

	// The limit values in this structure are initialized at compile time.
	// The XML limits are filled in during Execute()
	// 
    mydcvPwrMonChInfo mon1Channels[] =
	{	/* channel     name             powerDownTest expected  loLim   hiLim   factor */
		/* -------   ----------------   ------------- --------  ------  ------  -------*/
		{     0,     "48V_I_Sense",     false,        0.400,    0.010,  0.500,	1	},
		{     1,     "Unused_PWR_Gd",   false,        0.1,      -10.0,  10.00,	1	},
		{     2,     "Unused_Mon1Ch2",  false,        0.1,      -10.0,  10.00,	1	},
		{     3,     "P0V9IC",          false,        0.9,      0.80,   1.000,	1.01370	},
		{     4,     "P1V2IC",          false,        1.2,      1.15,   1.250,	1.00976	},
		{     5,     "P5V0BI",          false,        5.0,      4.5,    5.5,	1.00976	},
		{     6,     "P0V9BI",          false,        0.9,      0.80,   1.00,	1.00976	},
		{     7,     "P2V5BI",          false,        2.5,      2.25,   2.75,	1.00976	},
		{     8,     "P1V8BI",          false,        1.8,      1.62,   1.98,	1.00976	},
		{     9,     "P1V5BI",          false,        1.5,      1.35,   1.65,	1.00976	},
		{    10,     "P1V1BI",          false,        1.1,      0.99,   1.21,	1.00976	},
		{    11,     "P3V3BI",          false,        3.3,      2.97,   3.63,	1.00976	},
	};
	size_t sizeof_mon1 = sizeof(mon1Channels) / sizeof(mon1Channels[0]);

    mydcvPwrMonChInfo mon2Channels[] =
	{	/* channel     name             powerDownTest expected  loLim   hiLim   factor */
		/* -------   ----------------   ------------- --------  ------  ------  -------*/
		{     0,     "P12V0P",          false,        12.0,     10.20,  13.80,	3.84228	},
		{     1,     "P12V0A",          false,        12.0,     11.0,   13.0,	3.84228	},
		{     2,     "Unused_P6V8",     false,        0.1,      -10.0,  10.00,	1	},
		{     3,     "N5V5",            false,        -3.5,     -4.10,  -2.89,	-1.15473},
		{     4,     "N3V5",            false,        -5.5,     -5.80,  -5.19,	-1.82149},
	};
	size_t sizeof_mon2 = sizeof(mon2Channels) / sizeof(mon2Channels[0]);

	mydcvPwrMonInfo pwrMonInfo_1 = {
		/* partName      */ "MAX16046",
		/* busName       */ "CpiB2",
		/* devAddr       */ 0xA0,
		/* numOfChToTest */ sizeof_mon1,
		/* channels      */ mon1Channels
	};

	mydcvPwrMonInfo pwrMonInfo_2 = {
		/* partName      */ "MAX16046",
		/* busName       */ "CpiB2",
		/* devAddr       */ 0xA4,
		/* numOfChToTest */ sizeof_mon2,
		/* channels      */ mon2Channels
	};

LTXC::DCVAPI::DiagStatus PowerMonitorTest::Execute(const utl_IPinML& iPins)
{
	DCV::GenericDlog::useRegistry(DPS1_ck_Registry);
   	DCV::GenericDlog::DLogTestTitle("Power Monitor");

	bool    testPassed(true), test1LimitsFound(true), test2LimitsFound(true);

	int     verbose     = 1;
	DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	        verbose);

	mydcvPwrMonChInfo *info1 = mon1Channels;
	mydcvPwrMonChInfo *info2 = mon2Channels;
	size_t             size1 = sizeof_mon1;
	size_t             size2 = sizeof_mon2;

	// Get the limits from the .xml file
	for(unsigned int i = 0; i < size1; i++, info1++)
	{
		std::string limitName("Limit");
		limitName += info1->voltageName;
		bool foundLimit = DiagSupportLib::GetTaskLimits(limitName.c_str(),
			info1->voltageExpt, info1->volLowLimit, info1->volHighLimit,
			info1->voltageExpt, info1->volLowLimit, info1->volHighLimit);
		if (!foundLimit) {
			test1LimitsFound = false;
#			ifdef DEBUG
			std::cout << "Error in DPS1_PowerMonitorTest: Could not find limit " << '"' << limitName << '"' << " in XML file." << std::endl;
#			endif /* DEBUG */
		}
	}

	testPassed &= (test1LimitsFound ? MyDcvPowerMonitor::doPowerMonitorTest(pwrMonInfo_1, iPins) : false);

	for(unsigned int i = 0; i < size2; i++, info2++)
	{
		std::string limitName("Limit");
		limitName += info2->voltageName;
		bool foundLimit = DiagSupportLib::GetTaskLimits(limitName.c_str(),
			info2->voltageExpt, info2->volLowLimit, info2->volHighLimit,
			info2->voltageExpt, info2->volLowLimit, info2->volHighLimit);
		if (!foundLimit) {
			test2LimitsFound = false;
#			ifdef DEBUG
			std::cout << "Error in DPS1_PowerMonitorTest: Could not find limit " << '"' << limitName << '"' << " in XML file." << std::endl;
#			endif /* DEBUG */
		}
	}

	testPassed &= (test2LimitsFound ? MyDcvPowerMonitor::doPowerMonitorTest(pwrMonInfo_2, iPins) : false);

	return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

