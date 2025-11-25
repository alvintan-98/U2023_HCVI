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
//* Module:  VThctlRegisterTest.h
//*
//* Purpose: The header file of VTHCTL register test.
//*
//* History:
//*          03/08/2016 - Created.
//*
//*************************************************************************************

#if !defined(VTHCTL_REGISTER_TEST_H)
#define VTHCTL_REGISTER_TEST_H

#include "DCVBase.h"

#if !defined(VTHCTL_REGTEST_H)
#include "PHX_VTAP_RegTest.h"
#endif

class ThRegTestTask : public DCVBase
{
  private:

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

UDSTASK_CLASS(ThRegTestTask)

#endif
