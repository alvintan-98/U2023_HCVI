//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2016 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,      
//*    modification or the distribution of such software programs and associated 
//*    documentation.                                                            
//*                                                                              
//*************************************************************************************
//*
//* Module:  VThctlFanSpeedTest.cxx
//*
//* Purpose: Test Fan speed controls on VTHCTL
//*
//* History:
//*          03/08/2016 - Created.
//*
//*************************************************************************************

#include "VThctlFanSpeedTest.h"
#include "SYSTEMDiag.h"
#include "TestIDRegistry.h"			// for localRegistry[]
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info

using namespace DCV;
using namespace UTL; // For Unison data type

using namespace LTXC::PHX_VTAP::SEG2::VTMC;
namespace {

  const StringS	ServoFanSpeedLimit[] = {"ServoFanSpeedLimit0", "ServoFanSpeedLimit1", "ServoFanSpeedLimit2"};


}
//**********************************************************************************
//* 
//**********************************************************************************
void 
ThFanSpeedTask::DCVTaskExecute()        // Used to execute a Task
{
	char 			comment[256];

    int             n;

    float           c_rpm[3];
    FloatS          expected_speed;
    FloatS          low_speed_limit;
    FloatS          high_speed_limit;

    const	IntS	chan 			= 1;

    int             test_id;

	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle("Fan Speed Test");



	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++)
	{
        StringS name;
		int		n		= 0;

		if (!TestSlot(slot)) continue;

        name = UTL_SYSTEMDIAG::GetInstrumentNameForSlot(slot);
        if (name != "PHX_VBP")
        {
            continue;
        }

        test_id = 0;

		// For old firmware, the reading may not be available immediately. The typical
		// waiting period is around 4.6 seconds, the 7 second time period should be
		// sufficient for the worst case. Otherwise it must be the hardware problem.
    for (int fan=0; fan<3; fan++){

      GetTaskLimits(ServoFanSpeedLimit[fan], expected_speed, low_speed_limit, high_speed_limit, 750.0, 500.0, 900.0);      
      unsigned int readData = 0;
      
      switch (fan){
      case 0:
        readData = UTL_SYSTEMDIAG::ReadRegister(MC_TACHV0, slot, 2, 0x003c);
        break;
      case 1:
        readData = UTL_SYSTEMDIAG::ReadRegister(MC_TACHV1, slot, 2, 0x003c);
        break;
      case 2:
        readData = UTL_SYSTEMDIAG::ReadRegister(MC_TACHV2, slot, 2, 0x003c);
        break; 
      }
            
      c_rpm[fan] = static_cast<double>(readData & MC_TACHV0_DAT);   
      c_rpm[fan] = 3.75*c_rpm[fan];     //SPR167999: limitis and measurements adjusted to display true RPM values
      
      sprintf(comment, "RPM value Fan %d", fan);
      m_dlog->DLog (test_id + (fan*10), comment, c_rpm[fan], low_speed_limit, high_speed_limit, U_NULL, "", slot, chan);
    }// for (int fan=1;

	}//for (int slot = 0;
  
} // end ThFanSpeedTask DCVTaskExecute
