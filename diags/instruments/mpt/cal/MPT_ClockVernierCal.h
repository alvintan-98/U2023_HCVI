//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2012 by LTX-Credence, Milpitas, California.                         //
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
// Module: MPT_VernierCal.h
// Created: April 23, 2013
// Description:
//             Class defintion for MPT instrument clock vernier calibration.
//
// History:
//            2013/04/23  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "MPT_TCalBase.h"


class MPT_ClkVernCalCoarse : public MPT_TCalBase
{
  public:
   MPT_ClkVernCalCoarse();
   virtual ~MPT_ClkVernCalCoarse() {};

   virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
   virtual void TaskSetup(const utl_IPinML&) {};
   virtual void TaskCleanup(const utl_IPinML&);

  private:
   LTXC::DCVAPI::DiagStatus calClockVernCoarse(const utl_IPinML& iPins, int vernType);
};

class MPT_ClkVernCalFreq : public MPT_TCalBase
{
  public:
   MPT_ClkVernCalFreq();
   virtual ~MPT_ClkVernCalFreq() {};

   virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
   virtual void TaskSetup(const utl_IPinML&) {};
   virtual void TaskCleanup(const utl_IPinML&) {};

  private:
//   LTXC::DCVAPI::DiagStatus calClockVernFreq(const utl_IPinML& iPins, int vernType, freqList::iterator &freqItr);
};


