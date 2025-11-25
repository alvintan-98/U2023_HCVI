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
//* Module:  VThctlEventBusTest.cxx
//*
//* Purpose: The header file of event bus test.
//*
//* History:
//*          03/08/2016 - Created.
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

class ThEventBusTask : public DCVBase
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

    unsigned int SlotToMask(int slot); 

    bool DoSlotAlign(int slot); 

    bool RdSrxAlign(int slot); 

    unsigned int CheckCpinRx(int slot); 

    unsigned int CheckEvswRx(int slot);

    void trig(int slot); 

    void slv_ent(int slot); 

    void slog_filter(int slot); 

    unsigned int check_evsw_mc(int slot); 

    unsigned int ThEventLinkUp(int slot);

}; // end ThEventBusTask

UDSTASK_CLASS(ThEventBusTask)
