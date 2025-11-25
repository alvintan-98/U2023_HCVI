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
// Module: AT1x_MeasureVoltage.h
//
// Purpose: 
//
// History:
//          03/15/2017 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "common/AT1x_DiagUtil.h"


class utl_IPinML;
class DcvMeter;

class AT1x_HwOffsetPreCal : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void SaveCalDataToFile(int slot,int channel, double value) {};
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  bool init(const utl_IPinML& iPins) { return true; };
  AT1x_HwOffsetPreCal();
  virtual ~AT1x_HwOffsetPreCal() {};

private:
  bool runtest(const utl_IPinML& iPins, DcvMode dcvMode);
  bool doWfmsMeasure(
    const utl_IPinML& iPins,
    std::map<int, double> & measMap,
    double measExpect,
    double loLimit,
    double hiLimit,
    int dlogId,
    const std::stringstream & dlogMsg,
    bool needToLog = true);

  AT1xDcvUtil *dcvUtil;
  std::map<int, LTXC::Core::Resource> perBoardFirstSegRsrcMap;
  std::map<int, LTXC::Core::Resource> perBoardRsrcMap;
  int verbose;
  int wfmsAvgCount;
};

class AT1x_InputVoltagePreCal : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void SaveCalDataToFile(int slot,int channel, double value) {};
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  bool init(const utl_IPinML& iPins) { return true; };
  AT1x_InputVoltagePreCal();
  virtual ~AT1x_InputVoltagePreCal() {};

private:
  bool runtest(const utl_IPinML& iPins, DcvMode dcvMode);

  AT1xDcvUtil *dcvUtil;
  std::map<int, LTXC::Core::Resource> perBoardFirstSegRsrcMap;
  std::map<int, LTXC::Core::Resource> perBoardRsrcMap;
};

class AT1x_MeasureVoltage : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void SaveCalDataToFile(int slot,int channel, double value) {};
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  bool init(const utl_IPinML& iPins) { return true; };
  AT1x_MeasureVoltage();
  virtual ~AT1x_MeasureVoltage() {};

private:
  bool runtest(const utl_IPinML& iPins, DcvMode dcvMode);

  AT1xDcvUtil *dcvUtil;
  std::map<int, LTXC::Core::Resource> perBoardFirstSegRsrcMap;
  std::map<int, LTXC::Core::Resource> perBoardRsrcMap;
};

