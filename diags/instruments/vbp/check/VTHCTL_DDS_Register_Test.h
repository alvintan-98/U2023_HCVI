//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2016 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: VTHCTL_DDS_Register_Test.h
// Created: Apr 11, 2016
// Description:
//             Definition of class related to VTHCTL DDS Register Test.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#if !defined(VTHCTL_DDS_Register_H)
#define VTHCTL_DDS_Register_H

#if !defined(INCLUDED_DCVBASE_H)
#include<DCVBase.h>
#endif

#include<Unison.h>

class VTHCTL_DDS_Register_Test : public DCVBase
{
   virtual void InitParams();               // Used to initialize Task data
   virtual void TaskSetup();                // Hardware setup
   virtual void TaskCleanup(bool is_reset); // Hardware teardown
   virtual void DCVTaskExecute();           // Used to execute a Task
   virtual void UpdateCharParams();         // Used to update Char parameter
};

UDSTASK_CLASS(VTHCTL_DDS_Register_Test)

#endif
