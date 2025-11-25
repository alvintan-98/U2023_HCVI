//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014-2015 by LTX-Credence, Milpitas, California.                    //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Anthony Thongkham
// Module: PD1_CalfileTask.h
// Created: October 13, 2014
// Description:
//             Class definition for Calfile Utilities. These will be run as 
//             mandatory tasks.
//
// History:
//            10/13/2014  Anthony T. Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"
#include <vector>

namespace LTXC {
  namespace PD {
    class PDCalData;
  }
}

//class to load and save calfactors
class PD_CalfileTask : public LTXC::DCVAPI::DcvTaskBase
{
 public:
   PD_CalfileTask() {};
   ~PD_CalfileTask() {};

   void InitParams(const utl_IPinML&);
   void TaskSetup(const utl_IPinML&);
   LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins) ;
   void TaskCleanup(const utl_IPinML&);
   void UpdateCharParams(const utl_IPinML&);
};

