//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2018 by LTX-Credence, Milpitas, California.                         //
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
// Module: SD_PpmuCurrentClamp.h
// Created: February 26, 2013
// Description:
//             Class definition for HSI2x PPMU Current Clamp check
//
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"

class SD_PpmuCurrentClamp : public LTXC::DCVAPI::DcvTaskBase
{
public:
  int taskMode;
  int ichNumPts;
  int iclNumPts;
  double ichHighPt;
  double ichLowPt;
  double iclHighPt;
  double iclLowPt;
  bool loadDefaultCal;
  bool clearCoeffsC2C3;

  SD_PpmuCurrentClamp()
  {
    loadDefaultCal = true;
    clearCoeffsC2C3 = false;
  };
  ~SD_PpmuCurrentClamp() {};

  void InitParams(const utl_IPinML&);
  void GetParams();
  void TaskSetup(const utl_IPinML&);
  LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  void TaskCleanup(const utl_IPinML&);
  void UpdateCharParams(const utl_IPinML&);
}
;
