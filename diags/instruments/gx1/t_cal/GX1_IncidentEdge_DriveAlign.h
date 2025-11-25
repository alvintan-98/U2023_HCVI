#pragma once

/*************************************************************************\
* (c) Copyright 2015, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "dev/DcvTaskBase.h"
#include "core/testerbus/hwaccess/HWContext.h"	  // for HWContext and Register

class GX1_IncidentEdge_DriveAlign : public LTXC::DCVAPI::DcvTaskBase
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  virtual void setupMode(const utl_IPinML& iPins, int mode, int pwrMode, int point, std::ostringstream &logMsg);
  struct rawMeasLimitsStruct{ 
    double exp;
    double lo; 
    double hi; 
  };

  virtual bool doRawMeas(const utl_IPinML&, std::ostringstream &logMsg, LTXC::Core::HWContext &hwc, rawMeasLimitsStruct& lim);
};
