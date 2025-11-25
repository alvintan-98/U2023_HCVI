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
//* Module:  ThctlClocksTest.cxx
//*
//* Purpose: The header file of clock test
//*
//* History:
//*          07/28/2010 - Created.
//*
//*************************************************************************************

#include "DCVBase.h"

//****************************************************************************
//* The following code should be put into DCVBase class for final integration
//****************************************************************************
const	UTL::IntS		REG_SEGMENT					= 1;

//****************************************************************************
//* The end of the final integration code to DCVBase class
//****************************************************************************

class ThClocksTask : public DCVBase
{

	public:

    bool executeCleanUp;

    void InitParams();               // Used to initialize Task data

    void TaskSetup()                // Hardware setup
    {
        // Hardware setup should be done here.
       if( DCVTrace )
          std::cout << std::endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << std::endl;
    }

	virtual void DCVTaskExecute();

	void TaskCleanup(bool is_reset); // Cleanup hardware setup

	void UpdateCharParams()         // Used to update Char parameters
	{
		//
		// This function is called when the characterization parameters are
		// modified and should be used to validate the input values for the
		// characterization parameters.
           if( DCVTrace )
              std::cout << std::endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << std::endl;
	}

};

UDSTASK_CLASS(ThClocksTask)


