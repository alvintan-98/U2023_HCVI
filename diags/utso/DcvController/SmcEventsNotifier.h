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
// Author: Vasil Sargsyan
// Module: SmcEventsNotifier.h
// Created: May 6, 2011
// Description:
//             Definition of class related to Smc Events Notifier.
//
// History:
//            2011/05/06  -mpb- Created.
//

//////////////////////////////////////////////////////////////////////////////////////

#if !defined(SMC_EVENTS_NOTIFIER_H)
#define SMC_EVENTS_NOTIFIER_H

#if !defined(INCLUDED_DCVBASE_H)
#include<DCVBase.h>
#endif


class SmcEventsNotifier : public DCVBase
{
   virtual void InitParams();               // Used to initialize Task data
   virtual void TaskSetup();                // Hardware setup
   virtual void TaskCleanup(bool is_reset); // Hardware teardown
   virtual void DCVTaskExecute();           // Used to execute a Task
   virtual void UpdateCharParams();         // Used to update Char parameter
};

UDSTASK_CLASS(SmcEventsNotifier)

#endif
