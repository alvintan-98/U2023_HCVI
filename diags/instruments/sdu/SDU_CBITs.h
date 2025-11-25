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
// Module: SDU_CBITs.h
// Created: June 15, 2010
// Description:
//             Definition of class related to SDU CBITs
//
// History:
//            2010/06/15  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#if !defined(SDU_CBITS_H)
#define SDU_CBITS_H

#if !defined(INCLUDED_DCVBASE_H)
#include<DCVBase.h>
#endif


class SDU_CBITs_Test : public DCVBase
{
   virtual void InitParams();               // Used to initialize Task data
   virtual void TaskSetup();                // Hardware setup
   virtual void TaskCleanup(bool is_reset); // Hardware teardown
   virtual void DCVTaskExecute();           // Used to execute a Task
   virtual void UpdateCharParams();         // Used to update Char parameter

   //Get_CBIT_Status - Read all four CBIT status registers
   void Get_CBIT_Status(int slotNum,
                        unsigned int &cbitVal1,
                        unsigned int &cbitVal2,
                        unsigned int &cbitVal3,
                        unsigned int &cbitVal4);

   //Write specified CBIT resister to specified value.
   void WrCbit(int slotNum, int regNum, unsigned int wrVal);
};

UDSTASK_CLASS(SDU_CBITs_Test)

#endif
