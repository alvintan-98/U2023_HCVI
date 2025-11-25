//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2010 by LTXC,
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
//* Module:  ThctlPcieBusTest.h
//*
//* Purpose: The header file of fan speed test.
//*
//* History:
//*          11/03/2010 - Created.
//*
//*************************************************************************************

#include "DCVBase.h"

//****************************************************************************
//* The following code should be put into DCVBase class for final integration
//****************************************************************************
const	UTL::IntS		REG_SEGMENT					= 2;

//****************************************************************************
//* The end of the final integration code to DCVBase class
//****************************************************************************

class ThPcieBusTask : public DCVBase
{
	public:
    virtual void InitParams()               // Used to initialize Task data
    {
        // Characterization parameters are currently not supported by
        // the DiagBridgeTM test method, but this is where and how you
        // would create them.
       if( DCVTrace )
          std::cout << std::endl << "Executing -> " << GetInternalName() << "::InitParams()" << std::endl;
    }

    virtual void TaskSetup()                // Hardware setup
    {
        // Hardware setup should be done here.
       if( DCVTrace )
          std::cout << std::endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << std::endl;
    }

	virtual void DCVTaskExecute();

	virtual void TaskCleanup(bool is_reset) // Cleanup hardware setup
	{
		//
		// Undo your hardware setup here. This function will be called in case of a user reset.
           if( DCVTrace )
              std::cout << std::endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << std::endl;
	}

	virtual void UpdateCharParams()         // Used to update Char parameters
	{
		//
		// This function is called when the characterization parameters are
		// modified and should be used to validate the input values for the
		// characterization parameters.
           if( DCVTrace )
              std::cout << std::endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << std::endl;
	}

	private:

    static void *  PioRegProc(void *arg);
    static void *  PioMemProc(void *arg);
    static void *  DmaMemProc(void *arg);

}; // end ThPcieBusTask

UDSTASK_CLASS(ThPcieBusTask)


