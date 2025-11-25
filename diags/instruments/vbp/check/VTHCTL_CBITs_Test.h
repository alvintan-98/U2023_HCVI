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
// Module: VTHCTL_CBITs.h
// Created: Mar 10, 2016
// Description:
//             Definition of class related to VTHCTL CBITs
//
//
//////////////////////////////////////////////////////////////////////////////////////

#if !defined(VTHCTL_CBITS_TEST_H)
#define VTHCTL_CBITS_TEST_H

#if !defined(INCLUDED_DCVBASE_H)
#include<DCVBase.h>
#endif

#include<Unison.h>

class VTHCTL_CBITs_Test : public DCVBase
{
   virtual void InitParams();               // Used to initialize Task data
   virtual void TaskSetup();                // Hardware setup
   virtual void TaskCleanup(bool is_reset); // Hardware teardown
   virtual void DCVTaskExecute();           // Used to execute a Task
   virtual void UpdateCharParams();         // Used to update Char parameter

   //Get_CBIT_Status - Read all four CBIT status registers
   void Get_CBIT_Status(int slotNum,
                        unsigned int &cbitVal,
                        unsigned int &expect);

   //Write specified CBIT resister to specified value.
   void WrCbit(int slotNum, int regNum, unsigned int wrVal);
};

UDSTASK_CLASS(VTHCTL_CBITs_Test)

#endif
