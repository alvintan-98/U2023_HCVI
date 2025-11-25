#pragma once
/*************************************************************************\
* (c) Copyright 2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "DCVBase.h"

//****************************************************************************
//* The following code should be put into DCVBase class for final integration
//****************************************************************************
const	UTL::IntS		REG_SEGMENT					= 2;

//****************************************************************************
//* The end of the final integration code to DCVBase class
//****************************************************************************

class VTHCTL_PowerMonitor : public DCVBase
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

}; // end VTHCTL_PowerMonitor

UDSTASK_CLASS(VTHCTL_PowerMonitor)
