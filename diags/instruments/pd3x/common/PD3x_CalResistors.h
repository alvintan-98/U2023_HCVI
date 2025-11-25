#pragma once

/**************************************************************************
 * (c) Copyright 2020, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_CalResistors.h
//
// Purpose: 
//
// History:
//          02/25/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "DcvMeter.h"


class utl_IPinML;
class DcvMeter;

class PD3x_CalResistors : public LTXC::DCVAPI::DcvTaskBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
		virtual void SaveCalDataToFile(int slot,int channel, double value) {};
		virtual void TaskSetup(const utl_IPinML&) {};
		virtual void TaskCleanup(const utl_IPinML&);
		bool init(const utl_IPinML& iPins) { return true; };
		PD3x_CalResistors();
		virtual ~PD3x_CalResistors() {};

	private:
		bool runtest(const utl_IPinML& iPins, int dcvMode);

		struct ResInfo {
			int resNum;
			int regVal;
			double resVal;
			DcvMeter::Measure_Range dmmMeasRange;
			double dmmMeasResolution;
			double irange;

			ResInfo() {}
			ResInfo(int num, int reg, double res, DcvMeter::Measure_Range range, double resolution, double irng) :
				resNum(num), regVal(reg), resVal(res), dmmMeasRange(range), dmmMeasResolution(resolution), irange(irng)
			{
			}
			ResInfo & operator=(const ResInfo & other)
			{
				if (&other != this) {
					resNum = other.resNum;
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

