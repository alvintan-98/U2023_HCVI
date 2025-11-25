#pragma once

/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// File: Padps1ChkCompensation.h
// Description: PADPS1 Compensation Check
//

#include "dev/DcvTaskBase.h"
#include "common/PADPS1_DiagUtil.h"
#include "include/dev/PinSupport.h"

namespace UTL {
	class PinM;
};

class Padps1ChkCompensation : public LTXC::DCVAPI::DcvTaskBase
{
  // inherited methods
  virtual void InitParams(const utl_IPinML& pins);
  virtual void TaskSetup(const utl_IPinML&);
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void TaskCleanup(const utl_IPinML& iPins);
  virtual void UpdateCharParams(const utl_IPinML& iPins);

  // local methods
  virtual void forceAndMeasure(UTL::PinM testPin,
		LTXC::Core::Resource grouprsrc,
		PADPS1_DiagUtil::PADPS1_COMP_GAIN1 comp_gain1_range,
		PADPS1_DiagUtil::PADPS1_COMP_GAIN2 comp_gain2_range,
		int gain1Index,   // [0..4]
		int gain2Index,   // [0..1]
		int numAverages,
		double samplePeriod,
		double vrange,
		double expect,
		double lolmt,
		double hilmt);

};
