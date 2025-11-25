 
#pragma once

///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2017 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Hossein Moghadam
// Module : AT1x_HVAuthzdConnect.h
// Created: 10/05/2017
// Purpose: Class declarations for AT1x_HVAuthzdConnect Check task.
//              
// History:
//           10/05/2017   -hmoghada- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI
#include "common/AT1x_DiagUtil.h"
 

class AT1x_HVAuthzdConnect : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
  AT1x_HVAuthzdConnect();
  virtual ~AT1x_HVAuthzdConnect() {};

private:

  bool runtest(const utl_IPinML& iPins, DcvMode dcvMode);
  
  
  
  // generic parameters
  int verbose;
  double regDelay;
  AT1xDcvUtil *dcvUtil;
  
  int initialBpHVAuthzdExpect;
  int initialBpHVAuthzdLoLimit;
  int initialBpHVAuthzdHiLimit;
  int initialBpHVAuthzdDlogId;
  std::stringstream initialBpHVAuthzdDlogMsg;
  
  int highSDUBpHVAuthzdExpect;
  int highSDUBpHVAuthzdLoLimit;
  int highSDUBpHVAuthzdHiLimit;
  int highSDUBpHVAuthzdDlogId;
  std::stringstream highSDUBpHVAuthzdDlogMsg;
  
  int lowSDUBpHVAuthzdExpect;
  int lowSDUBpHVAuthzdLoLimit;
  int lowSDUBpHVAuthzdHiLimit;
  int lowSDUBpHVAuthzdDlogId;
  std::stringstream lowSDUBpHVAuthzdDlogMsg;
  
};