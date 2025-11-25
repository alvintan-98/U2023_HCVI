#pragma once

/*************************************************************************\
* (c) Copyright 2017-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: AT1x_TimingCal.h
//
// Purpose: 
//
// History:
//          06/07/2017 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "common/AT1x_DiagUtil.h"


class utl_IPinML;
class DcvMeter;

class AT1x_TimingCal : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void SaveCalDataToFile(int slot,int channel, double value) {};
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  bool init(const utl_IPinML& iPins) { return true; };
  AT1x_TimingCal();
  virtual ~AT1x_TimingCal() {};

private:
  bool runtest(const utl_IPinML& iPins, DcvMode dcvMode);
  bool measVtermVhighVlow(
    utl_IPinML ifirstPinsAcrossAdcBanks,
    int slot,
    int segment,
    LTXC::Core::RegisterBus & regBus,
    std::map <int, double> & vLowPctRiseMap,
    std::map <int, double> & vMidPctRiseMap,
    std::map <int, double> & vHighPctRiseMap,
    std::map <int, double> & vLowPctFallMap,
    std::map <int, double> & vMidPctFallMap,
    std::map <int, double> & vHighPctFallMap
  );

  std::map<int, LTXC::Core::Resource> perBoardFirstSegRsrcMap;
  int verbose;
  int samples;
  int avgCount;
  int phaseShiftCount;
  double resolution;
  double riseTimeExpect;
  double fallTimeExpect;
  double avgBaseLimit;
  double maxMinBaseLimit;
  double vtermExpect;
  double vhighExpect;
  double vlowExpect;
  double vtermBaseLimit;
  double vhighBaseLimit;
  double vlowBaseLimit;
  double vtermLowPctRise;
  double vtermMidPctRise;
  double vtermHighPctRise;
  double vtermLowPctFall;
  double vtermMidPctFall;
  double vtermHighPctFall;
  std::vector<double> t_ch2tref_tcRiseOffsets;
  std::vector<double> t_ch2tref_tcFallOffsets;
  double riseTimeLoLimit;
  double riseTimeHiLimit;
  double fallTimeLoLimit;
  double fallTimeHiLimit;
  double avgTimeExpect;
  double avgTimeLoLimit;
  double avgTimeHiLimit;
  double maxMinRiseTimeLoLimit;
  double maxMinRiseTimeHiLimit;
  double maxMinFallTimeLoLimit;
  double maxMinFallTimeHiLimit;
  double vtermHiLimit;
  double vtermLoLimit;
  double vhighHiLimit;
  double vhighLoLimit;
  double vlowHiLimit;
  double vlowLoLimit;

  double loHiRiseExpect;
  double loHiRiseLoLimit;
  double loHiRiseHiLimit;
  double hiLoFallExpect;
  double hiLoFallLoLimit;
  double hiLoFallHiLimit;

  int riseTimeDlogId;
  int fallTimeDlogId;
  int avgRiseTimeDlogId;
  int avgFallTimeDlogId;
  int avgRiseFallTimeDlogId;
  int maxRiseTimeDlogId;
  int minRiseTimeDlogId;
  int maxFallTimeDlogId;
  int minFallTimeDlogId;
  int vtermDlogId;
  int vhighDlogId;
  int vlowDlogId;
  int loHiRiseDlogId;
  int hiLoFallDlogId;
  int avgLoHiRiseDlogId;
  int avgHiLoFallDlogId;

  std::stringstream riseTimeDlogMsg;
  std::stringstream riseTimeDbgDlogMsg;
  std::stringstream fallTimeDlogMsg;
  std::stringstream fallTimeDbgDlogMsg;
  std::stringstream avgRiseTimeDlogMsg;
  std::stringstream avgFallTimeDlogMsg;
  std::stringstream avgRiseFallTimeDlogMsg;
  std::stringstream maxRiseTimeDlogMsg;
  std::stringstream minRiseTimeDlogMsg;
  std::stringstream maxFallTimeDlogMsg;
  std::stringstream minFallTimeDlogMsg;
  std::stringstream vtermDbgDlogMsg;
  std::stringstream vtermDlogMsg;
  std::stringstream vhighDbgDlogMsg;
  std::stringstream vhighDlogMsg;
  std::stringstream vlowDbgDlogMsg;
  std::stringstream vlowDlogMsg;
  std::stringstream loHiRiseDbgDlogMsg;
  std::stringstream loHiRiseDlogMsg;
  std::stringstream hiLoFallDbgDlogMsg;
  std::stringstream hiLoFallDlogMsg;
  std::stringstream avgLoHiRiseDlogMsg;
  std::stringstream avgHiLoFallDlogMsg;
};

