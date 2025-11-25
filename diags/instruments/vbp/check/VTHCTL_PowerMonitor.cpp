/*************************************************************************\
* (c) Copyright 2016 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Adel Sawaya
// Module: PowerMonitor.cpp
// Created: 2016/03/10
// Description:
//	Instrument-specific portion of the Power Monitor test.
//	Defines a structure which describes how the supplies are connected to the monitor ports,
//	and then calls a common library function to actually do the test.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#include "VTHCTL_PowerMonitor.h"
#include "TestIDRegistry.h"
#include "dev/DcvPowerMonitor.h"
#include "utl_PinML.h"               // for utl_IPinML
#include "dev/PinGroupFilter.h"

#define FIRST_VTREF_SLOT     31
#define SECOND_VTREF_SLOT     63

using namespace LTXC;
using namespace DCVAPI;

//----------------------------------------------------------
// Skip channel 0, 1, 2 and 11 of MAX16046. They are unused.
//----------------------------------------------------------

namespace /*unnamed*/ {

	// The limit values in this structure are initialized at compile time.
	// The XML limits are filled in during Execute()

	// BackPlane
    dcvPwrMonChInfo mon1Channels[] =
	{	/* channel     name   expected      loLim      hiLim  */
		/* -------     ----   --------      -----      -----  */
		{     0,     "P0V9",     0.887,      0.842,     0.932 },
		{     1,     "P1V1",     1.084,      1.029,     1.139 },
		{     2,     "P1V5",     1.479,      1.404,     1.554 },
		{     3,     "P1V8",     1.775,      1.685,     1.865 },
		{     4,     "P2V5",     2.475,      2.350,     2.600 },
		{     5,     "P3V3",     3.267,      3.097,     3.437 },
		{     6,     "P5V0",     1.238,      1.176,     1.300 }
	};
	size_t sizeof_mon1 = sizeof(mon1Channels) / sizeof(mon1Channels[0]);
	dcvPwrMonInfo pwrMonInfo = {
		/* partName      */ "MAX16046",
		/* busName       */ "Vbp0",    
		/* devAddr       */ 0xA0,
		/* numOfChToTest */ sizeof_mon1,
		/* channels      */ mon1Channels
	};

  //VTREF
    dcvPwrMonChInfo mon2Channels[] =
	{	/* channel     name   expected       loLim      hiLim  */
		/* -------     ----   --------       -----      -----  */
		{     0,     "P3V3",     3.254,       2.765,      3.579},
		{     1,     "P5V",      4.930,       4.190,      5.423 },
		{     2,     "P1V2_VR",  1.183,       1.006,      1.301 },
		{     3,     "P3V3_PLL", 3.254,       2.765,      3.579 },
		{     4,     "P5V",      4.950,       4.208,      5.446 },
		{     5,     "P15V",     0.739,       0.345,      0.813 },
		{     6,     "N15V",     1.580,       1.430,      1.774 },
		{     7,     "P20V",     0.986,       0.838,      1.084 },
		{     8,     "N20V",     1.281,       1.101,      1.520 }
	};
	size_t sizeof_mon2 = sizeof(mon2Channels) / sizeof(mon2Channels[0]);


	dcvPwrMonInfo pwrMonInfo2 = {
		/* partName      */ "MAX16046",
		/* busName       */ "VTRefPwrSeq",    
		/* devAddr       */ 0xA0,
		/* numOfChToTest */ sizeof_mon2,
		/* channels      */ mon2Channels
	};

};//namespace /*unnamed*/ {

//LTXC::DCVAPI::DiagStatus VTHCTL_PowerMonitor::Execute(const utl_IPinML& iPins)
void 
VTHCTL_PowerMonitor::DCVTaskExecute()        // Used to execute a Task
{
    DCV::GenericDlog::useRegistry(localRegistry);

    const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
    
    SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.
    
    ///DCV::GenericDlog::DLogTestTitle("Power Monitor BackPlane Test");
      ///DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo, taskConfiguredIPinML);

    PinGroupFilter filtGrpBy1(taskConfiguredIPinML, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    

		for (int slot = 1; slot < MAX_PHX_SLOTS; slot++)
		{
        
			if (!TestSlot(slot)) continue;

      if (((slot == FIRST_THCTL_SLOT) || (slot == SECOND_THCTL_SLOT)) ){
        DCV::GenericDlog::DLogTestTitle("Power Monitor BackPlane Test");
        DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo, taskConfiguredIPinML);
      }
      if ((slot == FIRST_VTREF_SLOT) || (slot == SECOND_VTREF_SLOT)){
        DCV::GenericDlog::DLogTestTitle("Power Monitor VTREF Test");
        DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo2, taskConfiguredIPinML);
        
      }
    }
    
};
