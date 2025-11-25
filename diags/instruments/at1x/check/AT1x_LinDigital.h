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
// Module : AT1x_LinDigital.h
// Created: 09/08/2017
// Purpose: Class declarations for AT1x_LinDigital Check task.
//              
// History:
//           08/28/2017   -athongkh- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI
#include "common/AT1x_DiagUtil.h"
 

class AT1x_LinDigital : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  AT1x_LinDigital();
  virtual ~AT1x_LinDigital() {};

private:
  bool runtest(const utl_IPinML& iPins, DcvMode dcvMode);
  bool checkLdrLevels(const utl_IPinML& iPins, int slot, LTXC::Core::RegisterBus &regBus);
  bool measLinDdrVoh(
    const utl_IPinML& iPins,
    int slot,
    LTXC::Core::RegisterBus &regBus,
    std::map<int, double> & vohMeasMap);
  bool measLinDdrRiseFall(
    const utl_IPinML& iPins,
    int slot,
    LTXC::Core::RegisterBus &regBus,
    std::map<int, double> & vohMeasMap);
  bool doWfmsMeasure(
    const utl_IPinML& iPins,
    std::map<int, double> & measMap,
    double measExpect,
    double loLimit,
    double hiLimit,
    int dlogId,
    const std::stringstream & dlogMsg,
    bool needToLog = true);
  bool logDeltaMeasure(
    const utl_IPinML& iPins,
    std::map<int, double> & measRefMap1,
    std::map<int, double> & measRefMap2,
    std::map<int, double> & measMap,
    double measExpect,
    double loLimit,
    double hiLimit,
    int dlogId,
    const std::stringstream & dlogMsg);
  bool writeReceiveLevel(const utl_IPinML& iPins, int value);
  bool readReceiveLevel(
    const utl_IPinML& iPins,
    int slot,
    double expect,
    double loLimit,
    double hiLimit,
    int dlogId,
    const std::stringstream & dlogMsg);

  // generic parameters
  int verbose;
  int wfmsAvgCount;
  int timingAvgCount;
  double linVHigh;
  double linVLow;
  int samples;
  double resolution;
  int requiredMeasCount;
  int maxSkipMeasCount;
  AT1xDcvUtil *dcvUtil;
  int thctlSlotNum;

  int lowLevelExpect;
  int lowLevelLoLimit;
  int lowLevelHiLimit;
  int lowLevelDlogId;
  std::stringstream lowLevelDlogMsg;

  int highLevelExpect;
  int highLevelLoLimit;
  int highLevelHiLimit;
  int highLevelDlogId;
  std::stringstream highLevelDlogMsg;

  double linReceiveVohExpect;
  double linReceiveVohLoLimit;
  double linReceiveVohHiLimit;
  int linReceiveVohDlogId;
  std::stringstream linReceiveVohDlogMsg;

  double linLoadedVohExpect;
  double linLoadedVohLoLimit;
  double linLoadedVohHiLimit;
  int linLoadedVohDlogId;
  std::stringstream linLoadedVohDlogMsg;

  double linLoadedDeltaVohExpect;
  double linLoadedDeltaVohLoLimit;
  double linLoadedDeltaVohHiLimit;
  int linLoadedDeltaVohDlogId;
  std::stringstream linLoadedDeltaVohDlogMsg;

  double linLdrOpenVohExpect;
  double linLdrOpenVohLoLimit;
  double linLdrOpenVohHiLimit;
  int linLdrOpenVohDlogId;
  std::stringstream linLdrOpenVohDlogMsg;

  double linLdrOpenDeltaVohExpect;
  double linLdrOpenDeltaVohLoLimit;
  double linLdrOpenDeltaVohHiLimit;
  int linLdrOpenDeltaVohDlogId;
  std::stringstream linLdrOpenDeltaVohDlogMsg;

  double linDigOpenVohExpect;
  double linDigOpenVohLoLimit;
  double linDigOpenVohHiLimit;
  int linDigOpenVohDlogId;
  std::stringstream linDigOpenVohDlogMsg;

  double linDigOpenDeltaVohExpect;
  double linDigOpenDeltaVohLoLimit;
  double linDigOpenDeltaVohHiLimit;
  int linDigOpenDeltaVohDlogId;
  std::stringstream linDigOpenDeltaVohDlogMsg;

  double linReceiveVolExpect;
  double linReceiveVolLoLimit;
  double linReceiveVolHiLimit;
  int linReceiveVolDlogId;
  std::stringstream linReceiveVolDlogMsg;

  double slmsLvOpenRiseFallExpect;
  double slmsLvOpenRiseFallLoLimit;
  double slmsLvOpenRiseFallHiLimit;
  int slmsLvOpenRiseFallDlogId;
  std::string slmsLvOpenRiseFallDlogStr;

  double slmsLvClosedRiseFallExpect;
  double slmsLvClosedRiseFallLoLimit;
  double slmsLvClosedRiseFallHiLimit;
  int slmsLvClosedRiseFallDlogId;
  std::string slmsLvClosedRiseFallDlogStr;


  double slmsLvClosedOpenRiseFallExpect;
  double slmsLvClosedOpenRiseFallLoLimit;
  double slmsLvClosedOpenRiseFallHiLimit;
  int slmsLvClosedOpenRiseFallDlogId;
  std::stringstream slmsLvClosedOpenRiseFallDlogMsg;

  int openMeasCountDlogId;
  std::string openMeasCountDlogStr;
  int openSkipCountDlogId;
  std::string openSkipCountDlogStr;

  int closeMeasCountDlogId;
  std::string closeMeasCountDlogStr;
  int closeSkipCountDlogId;
  std::string closeSkipCountDlogStr;
};
