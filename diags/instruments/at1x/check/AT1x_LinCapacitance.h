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
// Module: AT1x_LinCapacitance.h
//
// Purpose: 
//
// History:
//          08/01/2017 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "common/AT1x_DiagUtil.h"

namespace UTL {
  class FloatS1D;
  class PinM;
  class PinML;
};

class utl_IPinML;
class DcvMeter;

class AT1x_LinCapacitance : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  bool init(const utl_IPinML& iPins) { return true; };
  AT1x_LinCapacitance();
  virtual ~AT1x_LinCapacitance() {};

private:
  bool runtest(const utl_IPinML& iPins, DcvMode dcvMode);
  bool measVhighVlow(
    UTL::PinML pins,
    utl_IPinML iPins,
    int slot,
    std::map <int, double> & v20PerMap,
    std::map <int, double> & v50PerMap,
    std::map <int, double> & v80PerMap
  );
  int verbose;
  int samples;
  int avgCount;
  int numTestPoints;
  double resolution;
  double vhighExpect;
  double vhighLoLimit;
  double vhighHiLimit;
  double vlowExpect;
  double vlowLoLimit;
  double vlowHiLimit;
  double riseTime1nfExpect;
  double riseTime1nfLoLimit;
  double riseTime1nfHiLimit;
  double riseTime10nfExpect;
  double riseTime10nfLoLimit;
  double riseTime10nfHiLimit;
  int requiredMeasCount;
  int maxSkipMeasCount;

  int vhighDlogId;
  int vlowDlogId;
  int riseTime1nfDlogId;
  int riseTime10nfDlogId;
  int measCount1nfDlogId;
  int measCount10nfDlogId;
  int skipCount1nfDlogId;
  int skipCount10nfDlogId;

  std::stringstream vhighDbgDlogMsg;
  std::stringstream vhighDlogMsg;
  std::stringstream vlowDbgDlogMsg;
  std::stringstream vlowDlogMsg;
};

