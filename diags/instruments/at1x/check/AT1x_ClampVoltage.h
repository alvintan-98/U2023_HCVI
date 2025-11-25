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
// Author : Anthony Thongkham
// Module : AT1x_ClampVoltage.h
// Created: 09/01/2017
// Purpose: Class declarations for AT1x_ClampVoltage Check task.
//              
// History:
//           08/28/2017   -athongkh- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI
#include "common/AT1x_DiagUtil.h"
 

class AT1x_ClampVoltage : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  AT1x_ClampVoltage();
  virtual ~AT1x_ClampVoltage() {};

private:
  bool runtest(const utl_IPinML& iPins, DcvMode dcvMode);
  bool measVClampUsingTdAndSlmsVForce(const utl_IPinML& iPins, int slot, LTXC::Core::RegisterBus &regBus);
  bool measVClampUsingTdAndThctlIForce(const utl_IPinML& iPins, int slot, LTXC::Core::RegisterBus &regBus);
  bool measVClampUsingWfms(const utl_IPinML& iPins, int slot, LTXC::Core::RegisterBus &regBus);
  bool doWfmsMeasure(
    const utl_IPinML& iPins,
    double measExpect,
    double loLimit,
    double hiLimit,
    int dlogId,
    const std::stringstream & dlogMsg);

  std::map<int, LTXC::Core::Resource> perBoardFirstSegRsrcMap;

  // generic parameters
  int verbose;
  int wfmsAvgCount;
  int tdReadAvgCount;
  double slmsVForce;
  double thctlISource;
  double linVHigh;
  double linVLow;
  AT1xDcvUtil *dcvUtil;
  int thctlSlotNum;

  // measure clamp voltage using transient detect and SLMS VForce
  double clampAt29VExpect;
  double clampAt29VLoLimit;
  double clampAt29VHiLimit;
  int clampAt29VDlogId;
  std::stringstream clampAt29VDlogMsg;

  // measure clamp voltage using transient detect and THCTL IForce 
  double clampAtNeg1p8VExpect;
  double clampAtNeg1p8VLoLimit;
  double clampAtNeg1p8VHiLimit;
  int clampAtNeg1p8VDlogId;
  std::stringstream clampAtNeg1p8VDlogMsg;

  // measure clamp voltage using WFMS
  double clampAt12p5VExpect;
  double clampAt12p5VLoLimit;
  double clampAt12p5VHiLimit;
  int clampAt12p5VDlogId;
  std::stringstream clampAt12p5VDlogMsg;
  double clampAt6p8VExpect;
  double clampAt6p8VLoLimit;
  double clampAt6p8VHiLimit;
  int clampAt6p8VDlogId;
  std::stringstream clampAt6p8VDlogMsg;
};


