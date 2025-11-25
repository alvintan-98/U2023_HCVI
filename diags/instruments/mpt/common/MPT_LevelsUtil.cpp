/*************************************************************************
* (c) Copyright 2012-2014, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPTDiagUtil.cpp
//
// Purpose: Utility functions for use by MP1 diags.
//
// History:
//   12/13/2012 B. White     Created
//
//////////////////////////////////////////////////////////////////////////


// Linux system header files
#include <math.h>
#include <ostream>
#include <map>

// Unison & LTXC header files
#include "UnisonDiag.h"                                         // For FloatS, etc.
#include "common/MPT_LevelsUtil.h"
#include "dev/PinSupport.h"                                     // for utl_IPinML
#include "libdiags/DcvUtils/DcvUtils.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"              // Register address definitions
#include "phx_mp1/MP1Globals.h"

using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;
using namespace std;

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------

MPTLevelsUtil *MPTLevelsUtil::getInstance()
{
	static MPTLevelsUtil *instance = 0;

	if (instance == 0) {
		instance = new MPTLevelsUtil();
	}

	return instance;
}

MPTLevelsUtil::~MPTLevelsUtil()
{
	// Do not delete the singleton instance in the destructor (nor from anywhere
	// else).  As a singleton, it is not a significant memory leak.  More
	// importantly, I suspect that deleting it is not thread-safe.

}
bool MPTLevelsUtil :: SetDriverLevels(const utl_IPinML& iPins,LevelType LT,double value)
{
		
	if (Core::TesterBusIf::isSimMode()) {
		return true;
	}

	bool status;
	// Convert an IPinML to PinML.
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	switch( LT )
	{ 
		case (VIH):
			DIGITAL.SetVih(pins, value);
		break;
		case (VIL):
			DIGITAL.SetVil(pins, value);
		break;
		case (AN_IN):
			SetDAC(iPins,value);
		break;
		case (VTT):
			DIGITAL.SetVref(pins,value);
		break;
		case ( CV):
		DIGITAL.SetVoh(pins,value);
		break;
		default:
		break;

	} 

		return status;	
	
}

//*************************************************************************
// Enable Comparator:
//*************************************************************************
void MPTLevelsUtil::ComparatorEnable(const utl_IPinML& iPins)
{
  int regFmt  = 1;
	int verbose = 0;
  int regAddr = PE_CH_PWR_DN3;
  int wrData  = PE_CH_PWR_DN3_COMP_A_ON_WE |
                PE_CH_PWR_DN3_COMP_A_ON;

  DcvUtils::RegWrite(iPins, regAddr, wrData,verbose,regFmt);
}

//*************************************************************************
// void MPTLevelsUtil::SetDAC(const utl_IPinML& iPins, double forceVal)
//set analog in DAC
 
//*************************************************************************

void MPTLevelsUtil::SetDAC(const utl_IPinML iPins, double forceVal) 
{
    int  /*slot,*/ regAddr, wrData;

    // Get HW context
  	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   	Core::Register  &reg(hwc.getRegister());

    // Get resources
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    // Program force level for all channels
    for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr) 
    {
      	Core::HWContext::ResourcePusher pushit(hwc,*rItr );
      reg.setResource(hwc.getResource());
      //slot = rItr.getSlotId();

      // Program DAC
      int dacVal = int(forceVal / 62.5e-6);
      regAddr = LTXC::PHX_MP1::SEG1::PAT::EXT_DAC_REF;
      wrData  = LTXC::PHX_MP1::SEG1::PAT::EXT_DAC_REF_VAL & dacVal;
      reg.write(regAddr, wrData);
    }
}

/***********************************************************************
Method :			void set_pinConfiguration(const utl_IPinML& pins,int wrData)
Description:  set the direction for the levels pin for driver
***************************************************************************/

void MPTLevelsUtil::set_pinConfiguration(const utl_IPinML& pins,int wrData)
{
	int regAddr = DUT_PIN_CFG;

	// Translate utl_IPinML to Core::Resource
        Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// The INT_EF / ES switches are one per pin.  No pin list filtering is
	// necessary.

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());
		reg.write(regAddr, wrData);
  }
	
}

