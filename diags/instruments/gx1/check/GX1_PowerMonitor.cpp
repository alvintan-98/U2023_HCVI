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

#include "GX1_Checker.h"
#include "GX1_Check_TestID_Registry.h"
#include "genericDlog.h"           // for GenericDlog
#include "dev/DcvPowerMonitor.h"
#include "PinSupport.h"
#include "map"
#include "vector"
#include "UDSDiagSupport.h"

using namespace LTXC;
using namespace DCVAPI;

//----------------------------------------------------------
// On SDU, skip channel 0, 1, 2 and 11 of MAX16046. They are unused.
//----------------------------------------------------------

namespace /*unnamed*/ {

	// GX1 only has one monitor

	// The limit values in this structure are initialized at compile time.
	// The XML limits are filled in during Execute()
	// 
    dcvPwrMonChInfo mon1Channels[] =
	{	/* channel     name   expected      loLim      hiLim  */
		/* -------     ----   --------      -----      -----  */
		{     0,     "P0V9",     0.9,       0.81,      0.99   },
		{     1,     "P1V5",     1.5,       1.35,      1.65   },
		{     2,     "P2V5",     2.5,       2.25,      2.75   },
		{     3,     "P1V8",     1.8,       1.62,      1.98   },
		{     4,     "P17V",     2.161,     1.945,     2.377  },
		{     5,     "N2V0",     0.35,      0.15,      0.55   },
		{     6,    "P1V35",     1.35,      1.22,      1.48   },
		{     7,     "P1V0",     1.0,       0.9,       1.1    },
		{     8,     "P7V0",     3.416,     3.074,     3.758  },
		{     9,     "P3V3",     3.3,       2.97,      3.63   },
		{    10,      "P5V",     5.0,       4.5,       5.5    },
		{    11,     "P2V0",     2.0,       1.8,       2.2    },
	};
	size_t sizeof_mon1 = sizeof(mon1Channels) / sizeof(mon1Channels[0]);

	dcvPwrMonChInfo spearlet_mon1Channels[] =
	{	/* channel     name   expected      loLim      hiLim  */
		/* -------     ----   --------      -----      -----  */
		{     0,     "P0V9",     0.9,       0.81,      0.99   },
		{     1,     "P1V5",     1.5,       1.35,      1.65   },
		{     2,     "P2V5",     2.5,       2.25,      2.75   },
		{     3,     "P1V8",     1.8,       1.62,      1.98   },
		{	  4,     "P1V1",     1.1,       0.99,      1.21   }, // different vs spearless
		{     5,     "N2V0",     0.35,      0.15,      0.55   },
		{     6,    "P1V35",     1.35,      1.22,      1.48   },
		{     7,     "P1V0",     1.0,       0.9,       1.1    },
        {	  8,     "P6V7",6.70/2.0,  6.03/2.0,  7.37/2.0    }, // different vs spearless
		{     9,     "P3V3",     3.3,       2.97,      3.63   },
		{    10,      "P5V",     5.0,       4.5,       5.5    },
		{    11,     "P2V0",     2.0,       1.8,       2.2    },
	};
	size_t sizeof_spearlet_mon1 = sizeof(spearlet_mon1Channels) / sizeof(spearlet_mon1Channels[0]);

	dcvPwrMonInfo pwrMonInfo = {
		/* partName      */ "MAX16046",
		/* busName       */ "CpiB2",
		/* devAddr       */ 0xA0,
		/* numOfChToTest */ sizeof_mon1,
		/* channels      */ mon1Channels
	};
	dcvPwrMonInfo spearlet_pwrMonInfo = {
		/* partName      */ "MAX16046",
		/* busName       */ "CpiB2",
		/* devAddr       */ 0xA0,
		/* numOfChToTest */ sizeof_spearlet_mon1,
		/* channels      */ spearlet_mon1Channels
	};

};

LTXC::DCVAPI::DiagStatus PowerMonitorTest::Execute(const utl_IPinML& iPins)
{
	dcvPwrMonChInfo *info;
	size_t           size;
	bool             spearlet =false;
	bool             testPassed;

    DCV::GenericDlog::useRegistry(GX1_ck_Registry);

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
	if(taskName.compare("Spearlet Power Monitor Chk") == 0)
	{
		spearlet = true;
	}

	if(spearlet)
	{
    	DCV::GenericDlog::DLogTestTitle("Spearlet Power Monitor");
		info = spearlet_mon1Channels;
		size = sizeof_spearlet_mon1;
	}
	else
	{
    	DCV::GenericDlog::DLogTestTitle("Power Monitor Chk");
		info = mon1Channels;
		size = sizeof_mon1;
	}

	// Get the limits from the .xml file
	for(unsigned int i = 0; i < size; i++, info++)
	{
		std::string limitName("Limit");
		limitName += info->voltageName;
		bool foundLimit = DiagSupportLib::GetTaskLimits(limitName.c_str(),
			info->voltageExpt, info->volLowLimit, info->volHighLimit,
			info->voltageExpt, info->volLowLimit, info->volHighLimit);
		if (!foundLimit) {
#ifdef DEBUG
			std::cout << "Error in GX1_PowerMonitorTest: Could not find limit " << '"' << limitName << '"' << " in XML file." << std::endl;
#endif /* DEBUG */
		}
	}

	if (spearlet)
	{
		testPassed = DcvPowerMonitor::doPowerMonitorTest(spearlet_pwrMonInfo, iPins);
	}
	else
	{
		testPassed = DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo, iPins);
	}

	return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

