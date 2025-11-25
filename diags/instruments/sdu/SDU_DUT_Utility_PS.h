//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2010 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: SDU_DUT_Utiltiy_PS.h
// Created: June 14, 2010
// Description:
//             Definition of class related to SDU DUT board utility power.
//
// History:
//            2010/06/14  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#if !defined(SDU_DUT_UTILITY_PS_H)
#define SDU_DUT_UTILITY_PS_H

#if !defined(INCLUDED_DCVBASE_H)
#include<DCVBase.h>
#endif


class SDU_DUT_Utility_PS_Test : public DCVBase
{
   virtual void InitParams();               // Used to initialize Task data
   virtual void TaskSetup();                // Hardware setup
   virtual void TaskCleanup(bool is_reset); // Hardware teardown
   virtual void DCVTaskExecute();           // Used to execute a Task
   virtual void UpdateCharParams();         // Used to update Char parameter
};

UDSTASK_CLASS(SDU_DUT_Utility_PS_Test)

#endif
