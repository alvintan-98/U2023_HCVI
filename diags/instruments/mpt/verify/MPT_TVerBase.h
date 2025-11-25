//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: MPT_TVerBase.h
// Description:
//             Base class defintion for MPT instrument verification tasks.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"




class MPT_TVerBase :  public LTXC::DCVAPI::DcvTaskBase
{
 public:
   unsigned int debugPrint();
   bool debugEnable;
   unsigned int DEBUG_BITS;

    MPT_TVerBase();
    virtual ~MPT_TVerBase() {};

  protected:
   bool simMode;
   int m_slot, m_chan, m_trefSrc;

};

