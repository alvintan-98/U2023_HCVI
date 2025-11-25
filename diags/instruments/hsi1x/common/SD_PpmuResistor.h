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
// Module: SD_PpmuResistor.h
//
// Purpose: 
//
// History:
//          10/11/2018 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "DcvMeter.h"


class utl_IPinML;
class DcvMeter;

class SD_PpmuResistor : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void SaveCalDataToFile(int slot,int channel, double value) {};
  virtual void TaskSetup(const utl_IPinML&);
  virtual void TaskCleanup(const utl_IPinML&);
  bool init(const utl_IPinML& iPins) { return true; };
  SD_PpmuResistor();
  virtual ~SD_PpmuResistor() {};

private:
  bool runtest(const utl_IPinML& iPins, int dcvMode);

  struct ResInfo {
    int regVal;
    double resVal;
    DcvMeter::Measure_Range dmmMeasRange;
    double dmmMeasResolution;
    double irange;

    ResInfo() {}
    ResInfo(int reg, double res, DcvMeter::Measure_Range range, double resolution) :
      regVal(reg), resVal(res), dmmMeasRange(range), dmmMeasResolution(resolution)
    {
    }
    ResInfo & operator=(const ResInfo & other)
    {
      if (&other != this) {
        regVal = other.regVal;
        resVal = other.resVal;
        dmmMeasRange = other.dmmMeasRange;
        dmmMeasResolution = other.dmmMeasResolution;
        irange = other.irange;
      }
      return *this;
    }
  };

  std::vector<ResInfo> regValToResValVec;
  bool getRegValFromResVal(double resVal, ResInfo & resInfo);
};

