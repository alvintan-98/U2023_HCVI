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
// Module: SD_PpmuAdcMv.h
//
// Purpose: 
//
// History:
//          10/08/2018 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "DcvMeter.h"


class utl_IPinML;
class DcvMeter;

class SD_PpmuAdcMv : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void SaveCalDataToFile(int slot,int channel, double value) {};
  virtual void TaskSetup(const utl_IPinML&);
  virtual void TaskCleanup(const utl_IPinML&);
  bool init(const utl_IPinML& iPins) { return true; };
  SD_PpmuAdcMv();
  virtual ~SD_PpmuAdcMv() {};

private:
  bool runtest(const utl_IPinML& iPins, int dcvMode, int testType);
  void startMeasure(
    const utl_IPinML& iPins,
    int dcvMode,
    int testType,
    int adcAvgCount,
    double settlingDelay,
    double measDelay);
  double readMeasure(LTXC::Core::HWContext & hwc, int testType, double measExpect, int adcAvgCount);
};

