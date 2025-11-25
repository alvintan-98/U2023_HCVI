/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
// Module:  DPS1_CalSupport.cpp
//
// Purpose: support functions for DPS1 cal
//
// History:
//          11/25/2015   Created.
//
//////////////////////////////////////////////////////////////////////////

#include "DPS1_CalSupport.h"
#include "DPS1TestSupport.h"
#include "PinSupport.h"
#include "map"
#include "vector"
#include "config/phx_dps1/DPS1CalData.h"
#include "libdiags/polyFitCal/polyFitCal.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                                        // for GenericDlog::

using namespace LTXC;

namespace DCV{

typedef std::vector<LTXC::DPS1::DPS1CalData *> CalDataList;

DPS1CalfactorBase::DPS1CalfactorBase(){
   slotFlag.assign(MAX_NUM_DPS1, false);
   passSlot.assign(MAX_NUM_DPS1, true);
}


 
void
DPS1IClampCalfactors::DPS1InitCal(utl_IPinML iPins){
   DPS1InitCalfactors(iPins, DPS1_IClamp_Cal);
}

//----------------------------------------------------   
//----------------------------------------------------
int
DPS1IClampCalfactors::DPS1CalcAndStoreCal(int test_id, int range)
{
   std::vector<double> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  //bool	check = false;
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
	     if (DCV::CalculateGainAndOffset((*it).expect1D,(*it).meas1D, coeffs1D) ) return 1; // two point calibration

		 // coeffs1D[0] += EXTRA_OFFSET;		// Add 80 mA adjustment

		 coeffs1D[0] = -1.0 * coeffs1D[0] + 0.049826 + EXTRA_OFFSET;		// Add 80 mA adjustment
		 coeffs1D[1] = 1.0 / coeffs1D[1];									// reverse -- CWLEE
		 coeffs1D[1] *= 0.966220;											// Factor to covert I_REF to I_COR
  																			// Factor = (DAC_I_REF LSB)/(DAC_I_COR LSB)

		 /*check =*/ GenericDlog::DLog(test_id, slot, chan+1, 
											coeffs1D[0], 
											0.0,
											-0.05,
											0.21,
   				 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, "Offset");
		 /*check =*/ GenericDlog::DLog(test_id + 100, slot, chan+1, 
											coeffs1D[1], 
											1.0,
											0.8, 
											1.03,
   				 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_NONE, "Gain");

	     //store coefficients to SW cal struct
	     Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	     Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	     DPS1::DPS1CalData &caldata(DPS1::DPS1CalData::reference(instr->getInstrInfo()));

	     caldata.ilimit.accessElement()[(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel

	     if(slotFlag[slot] == false)
		 {
             slotFlag[slot] = true;
             caldatas.push_back(&caldata);
   	     }
      }
	  else
	  {
             passSlot[slot] = false;
	  }
   }

   return 0;
}

//----------------------------------------------------   
//--------- Calibration Structure Initialization -----

void
DPS1InitCalfactors(utl_IPinML iPins, DPS1_CalSelect cal_select, int iRange)
{

   Cosmos::ConstArrayOfDouble valDefaultArrD;
   Cosmos::ConstArrayOfInt    valDefaultArrI;
   Core::HWContext hwc;
   const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
   bool gotDefault = false;

   for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) // this will loop on all slots
   {
      DPS1::DPS1CalData &calData(DPS1::DPS1CalData::reference(*(slotItr.currInstrInfo()),
	  										Core::InstrCal::FIELD_CAL));
      if(!gotDefault)
	  {
	     switch (cal_select) //get default calfactors
	     {
	        case DPS1_IClamp_Cal:
               valDefaultArrD = calData.ilimit.getDefault(); //get default calfactor value
               break;
         }  //switch(cal_select)
         gotDefault = true;
      }
      for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
         int channel = rItr.getInstrRelativeId();
         switch (cal_select) { //per pin
         case DPS1_IClamp_Cal:
            calData.ilimit.accessElement()[channel].setDArray(valDefaultArrD); //write default calfactor to SW cal struct per channel
            break;
	     default:
	        break;
         }//end switch    
      } //end for(rItr)

      Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
      switch (cal_select) //write SW cal struct to HW(per slot)
      {
         case DPS1_IClamp_Cal:
	        calData.ilimit.writeDataToHw(hwc);
	        break;
      }//end switch

   } //slotItr
   // **************************** END Calibration Structure Initialization *****************************
}  //DPS1InitCalfactors
}//end DCV namespace
