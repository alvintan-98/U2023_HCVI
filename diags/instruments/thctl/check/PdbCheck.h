#pragma once


//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2012 by LTXC,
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
//* Module:  PdbCheck.h
//*
//* Purpose: Test case for Pdb functions.
//*
//* History:
//*          2012-10-16 - Created.
//*
//*************************************************************************************

#include "DCVBase.h"


class PdbTestTask : public DCVBase
{

	public:


    void InitParams();

    void TaskSetup()                // Hardware setup
    {
        // Hardware setup should be done here.
       if( DCVTrace )
          std::cout << std::endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << std::endl;
    }

	virtual void DCVTaskExecute();

	void TaskCleanup(bool is_reset) // Cleanup hardware setup
	{
		// Undo your hardware setup here. This function will be called in case of a user reset.
           if( DCVTrace )
              std::cout << std::endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << std::endl;
	}
	void UpdateCharParams()
	{
		// This function is called when the characterization parameters are
		// modified and should be used to validate the input values for the
		// characterization parameters.
           if( DCVTrace )
              std::cout << std::endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << std::endl;
	}

};

UDSTASK_CLASS(PdbTestTask)


