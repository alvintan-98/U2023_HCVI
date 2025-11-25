/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//***************************************************************************
//
/// \file     DPS1_CalfileTask.cpp
/// \brief    DPS1 calfile mandatory tasks
//
// History:
//            2015/11/10   Created.
//
//***************************************************************************

#include <ostream>
#include "DPS1_CalfileTask.h"                                   //class definition.
#include "PinSupport.h"
// // These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"
#include "config/phx_dps1/DPS1CalData.h"

#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"                  // LTXC::Core::TesterBus::ThreadInfo
#include "core/testerbus/resource/SlotRsrcIter.h"
    
#include "genericDlog.h"										// for GenericDlog::
   
using namespace LTXC;
using namespace std;

// Load Default Calibration. This is called at the beginning of the Checker flow
LTXC::DCVAPI::DiagStatus DPS1_LoadDefaultCal::Execute(const utl_IPinML& iPins)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  double const loadResistor[7] =  {
        0.1875, 3, 30, 300, 3000, 30000, 300000 };

  double coeffs1D[2] = {0.0, 1.0};
  Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
 
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
    LTXC::DPS1::DPS1CalData *calData = 0;
    
    calData = &DPS1::DPS1CalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL, false);
    calData->writeDefaultsToHw(hwc);//defaults written to HW, calstruct not modified.

	for (int irng = 0; irng < 7; irng++)
	{
		calData->resistor.accessElement()[6 - irng].setD(loadResistor[irng]);
		for (int ch = 0; ch < 16; ch++)
		{
			calData->mi.accessElement()[irng][ch].setDArray(coeffs);
		}
	}

	for (int vrng = 0; vrng < 2; vrng++)
	{
		for (int ch = 0; ch < 16; ch++)
		{
			calData->mv.accessElement()[vrng][ch].setDArray(coeffs);
		}
	}

	DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  //For SMC+ status
  }

  return  DCVAPI::DIAGSTATUS_PASS ;
}


// Load Calibration. This is called at the beginning of the Calibration and the verify flow as a
// mandatory task
LTXC::DCVAPI::DiagStatus DPS1_LoadCal::Execute(const utl_IPinML& iPins)
{

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
    LTXC::DPS1::DPS1CalData *calData = 0;
    
    calData = &DPS1::DPS1CalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL, true);
    calData->writeDataToHw(hwc);//written to HW, calstruct not modified.

	DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  //For SMC+ status
  }

  return  DCVAPI::DIAGSTATUS_PASS ;
}


// Save Calibration. This is called at the end of the Calibration flow
LTXC::DCVAPI::DiagStatus DPS1_SaveCal::Execute(const utl_IPinML& iPins)
{
	bool ignoreFail(false);
	DCVAPI::DiagSupportAPI::GetCharParameter("IgnoreFail", ignoreFail);
	if (ignoreFail)
		return  DCVAPI::DIAGSTATUS_PASS ;

	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	
	for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
		int slot = slotItr.getSlotId();
		LTXC::DPS1::DPS1CalData *calData = 0;
		calData = &DPS1::DPS1CalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL);

		if (DCV::GenericDlog::getSlotResult(slot) == PASS /*tm_rslt*/) {
			calData->save();
			DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "", "");  //For SMC+ status
		}
		else {
			// Ordinarly, diags do not display slot number in the comment text,
			// since it appears in the "slot" column of the datalogger.  In this
			// case, we want to emphasize that only the given slot was not saved.
			DCV::GenericDlog::DLogTestMessage(1, "Slot %d cal data NOT saved.", slot);
		}
	}

	return  DCVAPI::DIAGSTATUS_PASS ;
}
