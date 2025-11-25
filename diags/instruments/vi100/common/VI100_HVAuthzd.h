///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2021- by LTX-Credence, Milpitas, California.             //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module : VI100_HVAuthzd.h
// Purpose: Class declarations for VI100_HVAuthzd enable and disable
//
// History:
//           05/14/2021  -Wayne Wang  -Created
//
///////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"

class utl_IPinML;

class VI100_HVAuthzdEnable : public LTXC::DCVAPI::DcvTaskBase 
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};

class VI100_HVAuthzdDisable : public LTXC::DCVAPI::DcvTaskBase 
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};