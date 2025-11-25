//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2013 by LTX-Credence, Milpitas, California.                         //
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
// Module: SD_PpmuVoltageMeasureChk.h
// Created: September 30, 2018
// Description:
//             Class definition for HSI2x PPMU Voltage Measure 
//             Tasks.
//
// History:
//            2018/09/30  -hmoghada- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"


class SD_PpmuVoltageMeasureChk : public LTXC::DCVAPI::DcvTaskBase
{
public:
  int taskMode;
  int numTestPoints;
  double mvHighPt;
  double mvLowPt;
  bool loadDefaultCal;
  bool clearCoeffsC2C3;

  SD_PpmuVoltageMeasureChk() 
  {
    loadDefaultCal = true;
    clearCoeffsC2C3 = false;
  };
  ~SD_PpmuVoltageMeasureChk() {};

  void InitParams(const utl_IPinML&);
  void GetParams();
  void TaskSetup(const utl_IPinML&);
  LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
  void TaskCleanup(const utl_IPinML&);
  void UpdateCharParams(const utl_IPinML&);
};
