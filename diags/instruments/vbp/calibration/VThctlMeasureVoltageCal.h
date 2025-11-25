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
//* Module:  VThctlMeasureVoltageCal.h
//*
//* Purpose: Header file of calibrate and verify measure voltage of VTHCTL
//*
//* History:
//*          03/08/2016 - Created.
//*
//*************************************************************************************

#include "DCVBase.h"

enum RunMode
{
	PMU_CALIBRATE = 0,
	PMU_LEVEL_CHECK,
	PMU_VERIFY
};

//****************************************************************************
//* The following code should be put into DCVBase class for final integration
//****************************************************************************
const	UTL::IntS		REG_SEGMENT					= 1;
//****************************************************************************
//* The end of the final integration code to DCVBase class
//****************************************************************************

class ThMeasureVoltageCalTask : public DCVBase
{

	public:
    void InitParams()               // Used to initialize Task data
    {
        // Characterization parameters are currently not supported by
        // the DiagBridgeTM test method, but this is where and how you
        // would create them.
       if( DCVTrace )
          std::cout << std::endl << "Executing -> " << GetInternalName() << "::InitParams()" << std::endl;
    }

    void TaskSetup()                // Hardware setup
    {
        // Hardware setup should be done here.
       if( DCVTrace )
          std::cout << std::endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << std::endl;
    }

	virtual void DCVTaskExecute();

	void TaskCleanup(bool is_reset) // Cleanup hardware setup
	{
		//
		// Undo your hardware setup here. This function will be called in case of a user reset.
           if( DCVTrace )
              std::cout << std::endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << std::endl;
	}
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

UDSTASK_CLASS(ThMeasureVoltageCalTask)


class ThMeasureVoltageVrfTask : public DCVBase
{

	public:
    void InitParams()               // Used to initialize Task data
    {
        // Characterization parameters are currently not supported by
        // the DiagBridgeTM test method, but this is where and how you
        // would create them.
       if( DCVTrace )
          std::cout << std::endl << "Executing -> " << GetInternalName() << "::InitParams()" << std::endl;
    }

    void TaskSetup()                // Hardware setup
    {
        // Hardware setup should be done here.
       if( DCVTrace )
          std::cout << std::endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << std::endl;
    }

	virtual void DCVTaskExecute();

	void TaskCleanup(bool is_reset) // Cleanup hardware setup
	{
		//
		// Undo your hardware setup here. This function will be called in case of a user reset.
           if( DCVTrace )
              std::cout << std::endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << std::endl;
	}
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

UDSTASK_CLASS(ThMeasureVoltageVrfTask)

class ThMeasureVoltageChkTask : public DCVBase
{

	public:
    void InitParams()               // Used to initialize Task data
    {
        // Characterization parameters are currently not supported by
        // the DiagBridgeTM test method, but this is where and how you
        // would create them.
       if( DCVTrace )
          std::cout << std::endl << "Executing -> " << GetInternalName() << "::InitParams()" << std::endl;
    }

    void TaskSetup()                // Hardware setup
    {
        // Hardware setup should be done here. 
       if( DCVTrace )
          std::cout << std::endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << std::endl;
    }

	virtual void DCVTaskExecute();

	void TaskCleanup(bool is_reset) // Cleanup hardware setup
	{
		//
		// Undo your hardware setup here. This function will be called in case of a user reset.
           if( DCVTrace )
              std::cout << std::endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << std::endl;
	}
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

UDSTASK_CLASS(ThMeasureVoltageChkTask)
