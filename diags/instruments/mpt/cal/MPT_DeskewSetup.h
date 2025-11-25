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
// Module: MPT_DeskewSetup.h
// Created: January 93, 2015
// Description:
//             Class defintion for MPT De-skew setup.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "MPT_TCalBase.h"

class MPT_DeskewSetup : public MPT_TCalBase
{
public:
  MPT_DeskewSetup();
  virtual ~MPT_DeskewSetup() ;
  
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) ;

};
