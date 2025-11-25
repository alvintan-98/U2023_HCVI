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
// Author : Adel Sawaya
// Module : AT1x_DCV_Lib.cpp
// Created: 11/02/2017
// Purpose: Class declarations for CentralAttenuator Check Cal and Vrf tasks.
//              
// History:
//           11/02/2017   -asawaya- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI
#include "common/AT1x_DiagUtil.h"
 

class AT1x_CentralAttenuator : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  AT1x_CentralAttenuator();
  virtual ~AT1x_CentralAttenuator() {};
private:
  bool runtest(const utl_IPinML& iPins, DcvMode dcvMode);

  std::map<int, LTXC::Core::Resource> perBoardFirstSegRsrcMap;
};


