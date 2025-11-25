//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2018 by Cohu, Milpitas, California.                                 //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Hossein Moghadam
// Module: SD_PpmuVoltageClamp.h
// Created: September 30, 2018
// Description:
//    Class definition for HSI2x PPMU Voltage Clamp tasks.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"

class SD_PpmuVoltageClamp : public LTXC::DCVAPI::DcvTaskBase
{
private:
  int taskMode;
  int numTestPoints;
  double vcRgnUpprHighPt;
  double vcRgnUpprLowPt;
  double vcRgnLwrHighPt;
  double vcRgnLwrLowPt;
  bool loadDefaultCal;
  bool clearCoeffsC2C3;

  int c0DlogId;
  int c1DlogId;
  int vcDlogIdBase;

public:
  SD_PpmuVoltageClamp();
  ~SD_PpmuVoltageClamp() {};
   
  void InitParams(const utl_IPinML&);
  void GetParams();
  void TaskSetup(const utl_IPinML&);
  LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
  void TaskCleanup(const utl_IPinML&);
  void UpdateCharParams(const utl_IPinML&);
};

