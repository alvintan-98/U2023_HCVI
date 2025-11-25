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
//* Module:  SDU_Register.h
//*
//* Purpose: The header file of SDU register test.
//*
//* History:
//*          08/25/2010  -mpb-  Created.
//*
//*************************************************************************************

#if !defined(SDU_REGISTER_H)
#define SDU_REGISTER_H

#include "DCVBase.h"


#if !defined(SDU_REGTEST_H)
#include "SDU_RegTest.h"
#endif

using namespace DCV;

class SDU_Register_Test : public DCVBase
{
  private:

  public:
   void InitParams()               // Used to initialize Task data
   {
      // Characterization parameters are currently not supported by
      // the DiagBridgeTM test method, but this is where and how you
      // would create them.
   }

   void TaskSetup()                // Hardware setup
   {
      // Hardware setup should be done here.
   }

   virtual void DCVTaskExecute();           // Used to execute a Task

   void TaskCleanup(bool is_reset) // Cleanup hardware setup
   {
      //
      // Undo your hardware setup here. This function will be called in case of a user reset.
   }

   void UpdateCharParams()         // Used to update Char parameters
   {
      //
      // This function is called when the characterization parameters are
      // modified and should be used to validate the input values for the
      // characterization parameters.
   }

   // ****************************************************************************
   // The following code should be put into DCVBase class for final integration
   // ****************************************************************************
   // Need to find out how to implement this function
//   boolean	IsSduCard(int slot) { return true; }
};

UDSTASK_CLASS(SDU_Register_Test)

#endif
