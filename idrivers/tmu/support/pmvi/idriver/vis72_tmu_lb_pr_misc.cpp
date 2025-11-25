/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

#include "vis72_tmu_lb_hwreader.h"
#include "vis72_tmu_lb_pr_misc.h"

namespace VIS72_TMU_LB
{
    UTL_PROPERTY_MANAGER* ThePropertyManager = NULL;
}

using namespace VIS72_TMU_LB;

//--------------------------------------------------------------------------------------------------
// VIS72_TMU_PR_TIMEOUT_BOOL
//--------------------------------------------------------------------------------------------------
VIS72_TMU_PR_TIMEOUT_BOOL::VIS72_TMU_PR_TIMEOUT_BOOL (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxChannels, VIS72::TMU_LB::TIMEOUT_BOOL_DFLT ), PrVis72TmuTimeout(nullptr)
{
}

void VIS72_TMU_PR_TIMEOUT_BOOL::setProperties(VIS72_TMU_PR_TIMEOUT* prVis72TmuTimeout)
{
    PrVis72TmuTimeout = prVis72TmuTimeout;
}

void VIS72_TMU_PR_TIMEOUT_BOOL::Read (const utl_IPinML& pins, BoolM1D& value)
{
    bool timedOut = Read(pins.GetFilteredTesterBusResource()); 
    
    utl_IPinMLIter piter;
    utl_IRWBoolM1DIter viter (value, piter);
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        *viter = timedOut;
    }
}

bool VIS72_TMU_PR_TIMEOUT_BOOL::Read (const LTXC::Core::Resource& resources)
{
    bool timedOut = false;
    
    LTXC::Core::HWContext hwc;
    
    // Timeout cache is in seconds, convert to microseconds
    double timeout_us = 1.0e6 * PrVis72TmuTimeout->GetCache();
    
    LTXC::Cosmos::MicroSecDelay delay(timeout_us); 

    for (LTXC::Core::SegmentRsrcIter segItr(resources); !segItr.atEnd() && (timedOut==false); ++segItr)
    {
        // Push resource into the context for access. 
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, *segItr); 
        LTXC::Core::Register &reg(hwc.getRegister()); 
        reg.setResource(*segItr); // Assure HWC references our instrument. 
        LTXC::Core::RegisterBus &regBus((*segItr).getRegisterBus()); 
        
        // Get tag and add Busy == 0, with timeout. 
        LTXC::Core::HwStatus::TagPtr waitTag(reg.getTag(0)); 
        // a work around a bug in simulator, check for simMode
        if (!hwc.isSimMode())
        {
            waitTag->append(
                LTXC::Core::HwStatus::Event(
                    regBus.getStatusItem("HAWK_TMU_BUSY").get(), LTXC::Core::HwStatus::IsClear), 
                    delay.remaining());
        }
        reg.waitForTag(waitTag);
        if (delay.isDone())
        {
            timedOut = true;
        }
    }
    
    // force timeout to be false in simulation
    if (HardwareReader::IsSim())
    {
        timedOut = false; 
    }
    
    delay.clear();
    return timedOut;
}

namespace
{
    std::map<int, const char*> hwtypes;
}

void VIS72_TMU_SUPPORT::ReportHardwareType(int hwType, const char* hwTypeName)
{
    hwtypes[hwType] = hwTypeName;
    if (!ThePropertyManager)
    {
        ThePropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(VIS72::TMU_LB::GENERIC_DRIVERNAME)->GetPropertyManager();
    }    
}

const std::string VIS72_TMU_SUPPORT::GetHardwareTypeName(const utl_IPinML& pins)
{
    const utl_HWAttr pinHwAttr = pins.GetHWTypes();
    return (VIS72_TMU_SUPPORT::GetHardwareTypeName(pinHwAttr));
}

const std::string VIS72_TMU_SUPPORT::GetHardwareTypeName(const utl_HWAttr& pinHwAttr)
{
    std::string hwtypeName;
    for (std::map<int, const char*>::iterator itype(hwtypes.begin()); itype != hwtypes.end(); ++ itype)
    {
        if (pinHwAttr.Contains(itype->first))
        {
            if (hwtypeName.length() > 0) {
                hwtypeName += ", ";
            }
            
            hwtypeName += itype->second;
        }
    }

    if (hwtypeName.length() ==  0) {
        return "Unknown";
    }
    return hwtypeName.c_str();
}
