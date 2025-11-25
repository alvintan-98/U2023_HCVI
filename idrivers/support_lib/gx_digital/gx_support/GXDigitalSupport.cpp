/*************************************************************************\
* (c) Copyright 2013-2014, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : GXDigitalSupport.cpp
// Purpose: GX Digital Support methods.
// History: 04/22/2015 Niraj  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <mutex>
#include "GXDigitalSupport.h"
#include "config/phx_gx1/GX1Globals.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/ResourceManager.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"

using namespace LTXC;
using namespace GX;

namespace {
  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }
};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

GXDigitalSupport::
GXDigitalSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

GXDigitalSupport::
~GXDigitalSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

GXDigitalSupport &GXDigitalSupport::reference() {
  static GXDigitalSupport instance;
  return instance;
}

// ---------------------------------------------------------------------------

utl_HWAttr &GXDigitalSupport::
GetGXHWAttrFilter()
{
    static utl_HWAttr GXFilter;
    if (GXFilter.GetNumHWTypes() == 0) {
      std::lock_guard<std::recursive_mutex> lock(mtx());
      if (GXFilter.GetNumHWTypes() == 0) {
        GXFilter.Add(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(LTXC::UTL_PHX_HWTYPE_GX1));
        GXFilter.Add(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(LTXC::UTL_PHX_HWTYPE_GX1_256));
        GXFilter.Add(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(LTXC::UTL_PHX_HWTYPE_GX1_SPEARLET));
        GXFilter.DisableInvalidPins();
      }
    }
    return GXFilter;
}

// ---------------------------------------------------------------------------

int GXDigitalSupport::
GetGXBoardVariation(int slot)
{
    static std::vector<unsigned int> gx_BoardRevInfo;
    if (gx_BoardRevInfo.empty()) {              // build the database once
      std::lock_guard<std::recursive_mutex> lock(mtx());
      if (gx_BoardRevInfo.empty()) {
        UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
        gx_BoardRevInfo.resize(96, 0);
        Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
        Core::TesterBus::InstrumentTable &instTable = Core::TesterBus::InstrumentTable::getInstrumentTable();
        Core::TesterBus::InstrumentTable::InstrBaseList const &instruments(instTable.getInstruments());
        for (Core::TesterBus::InstrumentTable::InstrBaseList::const_iterator itr(instruments.begin()), iEnd(instruments.end()); itr != iEnd; ++itr) {
            Core::InstrumentBase const *const instBase(*itr);
            Core::InstrumentId const &instID(instBase->getId());
            std::string const &partNumber(instID.partNum());
            if (partNumber == "979-1597") {     // GX1x
                unsigned short const var(atoi(instID.variationId().c_str()));
                int slotId(instBase->getSlotId());
                gx_BoardRevInfo[slotId] = var;
            }
        }
      }
    }
    if ((slot >= 0) && (slot < gx_BoardRevInfo.size())) {
        return gx_BoardRevInfo[slot];
    }
    return 0;
}

// ---------------------------------------------------------------------------

bool GXDigitalSupport::
IsSpearRevABorC(int slot)
{
    unsigned slot_rev = GetGXBoardVariation(slot);
    return (((slot_rev >= 0) && (slot_rev <= 3)) || ((slot_rev >= 10) && (slot_rev <= 13))) ? true : false;
}

// ---------------------------------------------------------------------------

bool GXDigitalSupport::
IsSpearRevD(int slot)
{
    unsigned slot_rev = GetGXBoardVariation(slot);
    return ((slot_rev == 4) || (slot_rev == 14)) ? true : false;
}

// ---------------------------------------------------------------------------

//*****************************************************************************
// This routine is temporarily added here to support new fields for 
// super speed mode. Once the driver can handle this new field, this routine 
// should be removed.
// 
// mode = 0 : HV 
//      = 1 : HS
//      = 3 : SS
//*****************************************************************************
void GXDigitalSupport::
useCalMode(const utl_IPinML &ipins, int mode)
{
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(PHX_GX1::SEG1::STG::DRVR_MODE, PHX_GX1::SEG1::STG::DRVR_MODE_LEV_WE | (mode << PHX_GX1::SEG1::STG::DRVR_MODE_LEV_OFFSET));
	}
}

// ---------------------------------------------------------------------------

//********************************************************************************
// mode = 0 : set cal factors to default values
// mode = 1 : super speed cal for software
// mode = 2 : super speed cal for DCV
//********************************************************************************
bool GXDigitalSupport::
updateCal(const utl_IPinML &ipins, int mode, CalSections item)
{

	int		start;
	int		stop;

	switch (item)
	{
		case ALL_CALS:
        default:
			start = 0; stop = 3; break;
		case VIH_CALS:
			start = 0; stop = 1; break;
		case VIL_CALS:
			start = 1; stop = 2; break;
		case VTT_CALS:
			start = 2; stop = 3; break;
	}

	// Iterate through each board represented in the pin list.
	// Translate utl_IPinML to Core::Resource
	const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	// Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	// Core::Register  &reg(hwc.getRegister());

	for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
	{
		Core::Resource slotRsrc(*slotItr);

    	// Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
    	LTXC::PHX_GX1::GX1BoardCalData &calData = 
    			PHX_GX1::GX1BoardCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL);

		int		slot = slotItr.getSlotId();

		// Define HWContext and register once, before writing to registers.
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::Register &reg(hwc.getRegister());

		// Loop through all selected channels.
		for (Core::RsrcItemIter rItr(slotRsrc); !rItr.atEnd(); ++rItr)
		{
			int	channel	= rItr.getInstrRelativeId();

			Core::HWContext::ResourcePusher pushit(hwc, *rItr);
			reg.setResource(hwc.getResource());

  			struct nodesIArray
			{
    			LTXC::Core::InstrCal::IArray &node;
    			int const index;
  			};
			
			struct nodesIArray SSIArray[] = 
			{
			    {calData.levels.dvhss,     channel},
			    {calData.levels.dvlss,     channel},
			    {calData.levels.vttss,     channel},
  			};
  			struct nodesIArray SSUIArray[] =
			{
			    {calData.levels.dvhssu,    channel},
			    {calData.levels.dvlssu,    channel},
			    {calData.levels.vttssu,    channel},
  			};

			if (mode == 0) 		// default
			{
				for (int cal_index = start; cal_index < stop; cal_index++)
				{
                    reg.write(PHX_GX1::SEG1::STG::LVL_CAL_SS_P, cal_index * 64);
                    unsigned int	data = 0x08000000;
                    for (int idx(0); idx < 64; idx++)
                    {
                        reg.write(PHX_GX1::SEG1::STG::LVL_CAL_SS, data);
                        data = data + 0x0400;
                    }
				}
			}
			else if (mode == 1)	// Super speed software
			{
                for (int cal_index = start; cal_index < stop; cal_index++)
                {
                    LTXC::Core::CalData::Element const &elemR(SSUIArray[cal_index].node.getElement()[channel]);

                    reg.write(PHX_GX1::SEG1::STG::LVL_CAL_SS_P, cal_index * 64);
                    for (int idx(0); idx < 64; idx++)
                    {
                        unsigned int data = elemR.getI(idx);
                        reg.write(PHX_GX1::SEG1::STG::LVL_CAL_SS, data);
                    }
                }
			}
			else		// Super speed DCV
			{
                for (int cal_index = start; cal_index < stop; cal_index++)
                {
                    LTXC::Core::CalData::Element const &elemR(SSIArray[cal_index].node.getElement()[channel]);

                    reg.write(PHX_GX1::SEG1::STG::LVL_CAL_SS_P, cal_index * 64);
                    for (int idx(0); idx < 64; idx++)
                    {
                        unsigned int data = elemR.getI(idx);
                        reg.write(PHX_GX1::SEG1::STG::LVL_CAL_SS, data);
                    }
                }
            }
		}
	}

	return true;
}

// ---------------------------------------------------------------------------

// if slot is less than revD then return true. Otherwize return false.
bool GXDigitalSupport::
isLessThanRevD(int slot)
{
  if (GX::GXDigitalSupport::IsSpearRevABorC(slot))  
    return true;
  else
    return false;
}

// ---------------------------------------------------------------------------

bool GXDigitalSupport::
isLessThanRevD(const utl_IPinML &iPins)
{
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
	{
		int  slot = slotItr.getSlotId();
    if (isLessThanRevD(slot))
      return true;
  }
	return false;
}

// ---------------------------------------------------------------------------

// set SuperSpeed Mode.
void GXDigitalSupport::
setSuperSpeedMode(const utl_IPinML &iPins)
{
	useCalMode(iPins, 3);
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
  Core::HWContext::ResourcePusher push(hwc, rsrc);
  Core::Register &reg(hwc.getRegister());

	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		int  slot = segItr.getSlotId();
    int slewVal(0);
    if (isLessThanRevD(slot))
      slewVal=3;
//    DcvUtils::RegWrite(iPins, PHX_GX1::SEG1::PE::PWRCTL, PHX_GX1::SEG1::PE::PWRCTL_DRVCTRL_WE  | (slewVal << PHX_GX1::SEG1::PE::PWRCTL_SLEW_OFFSET) | (0x3 << PHX_GX1::SEG1::PE::PWRCTL_BIAS_OFFSET), 0);
    reg.setResource(*segItr);
    reg.write(PHX_GX1::SEG1::PE::PWRCTL, PHX_GX1::SEG1::PE::PWRCTL_DRVCTRL_WE  | (slewVal << PHX_GX1::SEG1::PE::PWRCTL_SLEW_OFFSET) | (0x3 << PHX_GX1::SEG1::PE::PWRCTL_BIAS_OFFSET));
  }

}

// ---------------------------------------------------------------------------

  // finds the index that correspond to the count that is close to 50%
void GXDigitalSupport::
FindClosestTo50pct( int samplesArr[], int searchStep, int nCount,  double & foundCenterAdj, bool dbg )
{ 
  // find the closest to 50% mean out of 3 consecutive measurements
  int totalNumOfSteps = searchStep;
  double minMean=99999999.99;
  int foundCenter(0);
  double  mean[totalNumOfSteps];
  int numOfsamples(3); // averaging 3
  int center=0;
  for (int i=0; i<totalNumOfSteps; i++ ){
    
    double sum(0.0);
    for (int idx=i-1; idx < (numOfsamples + (i-1)); idx++){
      if (idx <0)
        sum +=  samplesArr[0];
      else if (idx >= (totalNumOfSteps)) // protect from index out of bound
        sum +=  samplesArr[totalNumOfSteps - 1];
      else
        sum +=  samplesArr[idx];
    }

    mean[i] = sum/numOfsamples;

    if(dbg)
      std::cout  << "\t Find closest to 50% count using average of 3 : "  <<"index = "<<i << " mean ="<<mean[i]<< std::endl;

    //The closest to 50% is when "abs(mean-50%)" is closer to 0.
    if (abs(mean[i]-(nCount / 2)) < minMean){
      minMean= abs(mean[i]-50);
      foundCenter =i; 
    }
  }

  // protect from index out of bound
  if (foundCenter ==0)
    foundCenter=1;
  else if (foundCenter >= (totalNumOfSteps-1))
    foundCenter= (totalNumOfSteps-2);

  double pct(0.0);
  //so now we have collected the mean and the closest mean to 50%..
  //Compute where 50% is. should be between left and center or center and right.
  if(mean[foundCenter] < 50){
    // the 50% is in between left and middle
    //calculate the percentage of the weight.
    double fullRng = (mean[foundCenter-1]) - (mean[foundCenter]);
    if (fullRng>0.0) //preventing divide by 0. This is the case when there are 50%,50%,50.
      pct =  (double)(fullRng + (mean[foundCenter]-( nCount/ 2)))/fullRng;
    foundCenterAdj = (double) (foundCenter-1) + pct;
    if(dbg)
      std::cout<<"To the left  of center In Linear Search  foundCenterAdj = "<<foundCenterAdj
               <<" foundCenter = "<<foundCenter
               <<" pct = "<<pct  <<" fullRng = "<<fullRng<<std::endl;
  }
  else{
    // the 50% is in between middle and right
    //calculate the percentage of the weight.
    double fullRng = (mean[foundCenter]) - (mean[foundCenter+1]);
    if (fullRng>0.0) //preventing divide by 0. This is the case when there are 50%,50%,50.
      pct =  (double)(fullRng + (mean[foundCenter+1]-(nCount / 2.0)))/fullRng;
    foundCenterAdj = (double) (foundCenter) + pct;
    if(dbg)
      std::cout<<"To the right of center In Linear Search. foundCenterAdj = "<<foundCenterAdj
               <<" foundCenter = "<<foundCenter
               <<" pct = "<<pct <<" fullRng = "<<fullRng<<std::endl;
  }
}

// ---------------------------------------------------------------------------


