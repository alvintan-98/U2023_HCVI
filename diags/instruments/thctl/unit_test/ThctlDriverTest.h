//*****************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2010 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United
//*  States.  All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,
//*    modification or the distribution of such software programs and
//*    associated documentation.
//*
//*****************************************************************************
//*
//* Module:  ThctlDriverTest.h
//*
//* Purpose: Header file for unit tests.
//*
//*****************************************************************************

#if !defined(_THCTL_DRIVER_TEST_H_)
#define _THCTL_DRIVER_TEST_H_

#include "DCVBase.h"

#include "genericDlog.h"
#include "dev/ThctlBoardCalData.h"

enum RunMode
{
	PMU_CALIBRATE = 0,
	PMU_LEVEL_CHECK,
	PMU_VERIFY
};

//****************************************************************************
//* The following code should be put into DCVBase class for final integration
//****************************************************************************
const	IntS		REG_SEGMENT					= 1;
//****************************************************************************
//* The end of the final integration code to DCVBase class
//****************************************************************************

class ThctlDriverTest : public DCVBase
{

	public:


    void InitParams()               // Used to initialize Task data
    {
        // Characterization parameters are currently not supported by
        // the DiagBridgeTM test method, but this is where and how you
        // would create them.
        std::cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    }

    void TaskSetup()                // Hardware setup
    {
        // Hardware setup should be done here.
        std::cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
    }

	virtual void DCVTaskExecute();

	void TaskCleanup(bool is_reset) // Cleanup hardware setup
	{
		//
		// Undo your hardware setup here. This function will be called in case of a user reset.
		std::cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
	}
	void UpdateCharParams()         // Used to update Char parameters
	{
		//
		// This function is called when the characterization parameters are
		// modified and should be used to validate the input values for the
		// characterization parameters.
		std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
	}

   // Individual test functions.
   int TestForceVoltageCal  (int slot, ThctlBoardCalData *ptr );
   int TestForceCurrentCal  (int slot, ThctlBoardCalData *ptr );
   int TestMeasureVoltageCal(int slot, ThctlBoardCalData *ptr );
   int TestResistorCal      (int slot, ThctlBoardCalData *ptr );

};

UDSTASK_CLASS(ThctlDriverTest)


#endif // _THCTL_DRIVER_TEST_H_
