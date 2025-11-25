#pragma once

/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: AT1x_SlmsSharedBus.h
//
// Purpose: 
//
// History:
//          01/11/2018 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "common/AT1x_DiagUtil.h"


class utl_IPinML;
class DcvMeter;

// this class is for the Continuity DAC mesurement for cal 
class AT1x_SlmsSharedBus : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void SaveCalDataToFile(int slot,int channel, double value) {};
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  bool init(const utl_IPinML& iPins) { return true; };
  AT1x_SlmsSharedBus();
  virtual ~AT1x_SlmsSharedBus() {};

private:
  bool runtest(const utl_IPinML& iPins, DcvMode dcvMode);

  bool checkAbortAndStartStates(
    std::map < int, utl_IPinML > & iPinsPerSegMap,
    int expect,
    int dlogId,
    const std::stringstream & dlogMsg);

  int defaultDlogId;
  int setAbortDlogId;
  int clearAbortDlogId;
  int setStartDlogId;
  int clearStartDlogId;

  std::stringstream defaultDlogMsg;
  std::string setAbortDlogStr;
  std::string clearAbortDlogStr;
  std::string setStartDlogStr;
  std::string clearStartDlogStr;
};

