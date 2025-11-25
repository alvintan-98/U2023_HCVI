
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
// Module: SD_DacOverlap.h
// Created: September 30, 2018
// Description:
//             Class definition for HSI2x DAC Factory Calibration.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"


class SD_DacOverlap : public LTXC::DCVAPI::DcvTaskBase
{
public:
  double measDelay;
  bool   dacSwingRangeChk;
  int    taskMode;
  unsigned int DAC_CODE_1,  DAC_CODE_2,  DAC_CODE_3,  // set 1
    DAC_CODE_4,  DAC_CODE_5,  DAC_CODE_6,  // set 2
    DAC_CODE_7,  DAC_CODE_8,  DAC_CODE_9,  // set 3
    DAC_CODE_10, DAC_CODE_11, DAC_CODE_12, // set 4
    DAC_CODE_13, DAC_CODE_14, DAC_CODE_15, // set 5
    DAC_CODE_16, DAC_CODE_17, DAC_CODE_18, // set 6
    DAC_CODE_19, DAC_CODE_20, DAC_CODE_21; // set 7

  SD_DacOverlap() {};
  ~SD_DacOverlap() {};
   
  void InitParams(const utl_IPinML&);
  void GetParams();
  void TaskSetup(const utl_IPinML&);
  LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  void TaskCleanup(const utl_IPinML&);
  void UpdateCharParams(const utl_IPinML&);
};


