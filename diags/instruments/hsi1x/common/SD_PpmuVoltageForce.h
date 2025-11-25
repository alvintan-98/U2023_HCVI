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
// Module: SD_PpmuVoltageForce.h
// Created: September 30, 2018
// Description:
//             Class definition for HSI2x PPMU Voltage Force tasks.
//
// History:
//            2018/09/30  -hmoghada- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"

class SD_PpmuVoltageForce : public LTXC::DCVAPI::DcvTaskBase
{
private:
  int taskMode;
  int numTestPoints;
  double fvHighPt;
  double fvLowPt;
  bool loadDefaultCal;
  bool clearCoeffsC2C3;

  int c0DlogId;
  int c1DlogId;
  int c2DlogId;
  int c3DlogId;
  int fvDlogIdBase;

public:
  SD_PpmuVoltageForce();
  ~SD_PpmuVoltageForce() {};

  void InitParams(const utl_IPinML&);
  void GetParams();
  void TaskSetup(const utl_IPinML&);
  LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
  void TaskCleanup(const utl_IPinML&);
  void UpdateCharParams(const utl_IPinML&);
};

