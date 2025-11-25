#pragma once

/*************************************************************************\
* (c) Copyright 2016-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: AT1x_MeasureCurrent.h
//
// Purpose: 
//
// History:
//          10/28/2016 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "common/AT1x_DiagUtil.h"


class utl_IPinML;
class DcvMeter;

class AT1x_MeasureCurrent : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void SaveCalDataToFile(int slot,int channel, double value) {};
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  bool init(const utl_IPinML& iPins) { return true; };
  AT1x_MeasureCurrent();
  virtual ~AT1x_MeasureCurrent() {};

private:
  bool runtest(const utl_IPinML& iPins, DcvMode dcvMode);

  std::map<int, LTXC::Core::Resource> perBoardFirstSegRsrcMap;
};

