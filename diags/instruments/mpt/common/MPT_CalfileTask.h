//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2013 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Nat Greco
// Module: MPT_CalfileTask.h
// Created: January 08, 2013
// Description:
//             Class definition for Calfile Utilities. These will be run as
//             mandatory tasks.
//
// History:
//            2013/03/15  -nbg- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"
#include "../common/MptPpmuTestSupport.h"  //DC specs and global vars
#include <vector>

namespace LTXC {
  namespace MP1 {
    class MP1BoardCalData;
  }
}

//class to load and save calfactors
class MPT_CalfileTask : public LTXC::DCVAPI::DcvTaskBase
{
 public:
   MPT_CalfileTask() {};
   ~MPT_CalfileTask() {};

   void InitParams(const utl_IPinML&);
   void TaskSetup(const utl_IPinML&);
   LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins) ;
   void TaskCleanup(const utl_IPinML&);
   void UpdateCharParams(const utl_IPinML&);
};

