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
//* Module:  VThctlTemperatureTest.cxx
//*
//* Purpose: Test the temperature sensors on VTHCTL
//*
//* History:
//*          03/08/2016 - Created.
//*
//*************************************************************************************

#include "VThctlTemperatureTest.h"
#include "SYSTEMDiag.h"
#include "TestIDRegistry.h"			// for localRegistry[]

using namespace DCV;
using namespace UTL; // For Unison data type

const StringS TemperatureReadingLimit 	= "TemperatureReadingLimit";

//**********************************************************************************
//* 
//**********************************************************************************
void 
ThTempSensorTask::DCVTaskExecute()        // Used to execute a Task
{
	FloatS			expected_data;
	FloatS			lo_limit;
	FloatS			hi_limit; 

	const int		AUTO_INCREMENT	= 100;

    int             test_id;

	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle("Temperature Sensor Test");

	GetTaskLimits (TemperatureReadingLimit, expected_data, lo_limit, hi_limit, 
						35.0, 15.0, 55.0);

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++)
	{
        StringS     name;

		if (!TestSlot(slot)) continue;

        test_id = 0;

        name = UTL_SYSTEMDIAG::GetInstrumentNameForSlot(slot);
        if (name != "PHX_VBP")
        {
            continue;
        }

		// There are ten temperature sensors on THCTL, the readings of the temperature
		// should be between 15 and 55 degree.
		for (UnsignedS i = 0; i < 10; ++i)
		{
			char	comment[80];
			FloatS	temperature;

			sprintf(comment, "Temperature sensor #%d", i.GetScalarValue());

			temperature = UTL_SYSTEMDIAG::GetTempSensor(slot, i, expected_data);

			m_dlog->DLog(test_id, slot, i, temperature,
					expected_data, lo_limit, hi_limit, DLOG_SCALE_NONE,
					DLOG_UNIT_DEGREE, comment, 1);
            test_id += AUTO_INCREMENT;
		}	
	}

} // end ThTempSensorTask::DCVTaskExecute()
