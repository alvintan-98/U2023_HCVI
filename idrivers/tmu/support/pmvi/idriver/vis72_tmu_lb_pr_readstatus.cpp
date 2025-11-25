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

#include "PHX_VIS72.h"
#include "vis72_tmu_lb_pr_readstatus.h"
#include "vis72_tmu_lb_hwreader.h"
#include "vis72_tmu_lb_pr_measure.h"
#include "vis72_tmu_lb_pr_misc.h"

namespace VIS72_TMU_LB
{
    extern UTL_PROPERTY_MANAGER* ThePropertyManager;
}

using namespace VIS72_TMU_LB;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

VIS72_TMU_PR_READ_STATUS::VIS72_TMU_PR_READ_STATUS (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_STATUS> (propertyId , usageFlags , maxChannels, VIS72::TMU_LB::READ_STATUS_DFLT),
    PrVis72TmuMeasureType(nullptr)
{
    AddConstraint(UTL::TMU_STATUS_BUSY);
    AddConstraint(UTL::TMU_STATUS_MEASURING);
    AddConstraint(UTL::TMU_STATUS_OVERFLOW );
    AddConstraint(UTL::TMU_STATUS_IDLE );
}

void VIS72_TMU_PR_READ_STATUS::setProperties(VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType)
{
    PrVis72TmuMeasureType = prVis72TmuMeasureType;
}

void VIS72_TMU_PR_READ_STATUS::Read (const utl_IPinML& pins,   TMUStatusM1D& invalue  )
{
    std::map<int,unsigned int> resultmap_TMU_CSR;
    std::map<int,unsigned int> resultmap_TMU_GATE;
    std::map<int,unsigned int> resultmap_TSU_CSR;
    std::map<int,unsigned int> resultmap_TSU_MODE;
    
    HardwareReader::ReadDMA(pins, TMU_LB_FREQ_CSR, resultmap_TMU_CSR);
    HardwareReader::ReadDMA(pins, TMU_LB_GATE_DLY, resultmap_TMU_GATE);
    HardwareReader::ReadDMA(pins, TSU_LB_CSR, resultmap_TSU_CSR);
    HardwareReader::ReadDMA(pins, TSU_LB_MODE, resultmap_TSU_MODE);
    
    if(pins.GetNumPins() > invalue.GetSize(0))
    {
        // unreachable: always pass TMUStatusM1D SimulatedValuesM1D (pins.GetNumPins(), SimulatedValues) in UTL_TMU::ReadStatus
        std::stringstream s;
        s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Results array is not large enough to hold all the results from the pin selection.";
        UTL_ReportError(
                UTL_ERR_GENERIC_CRITICAL,
                s.str().c_str(),
                *ThePropertyManager->GetCurrentPins(),
                NO_SITES,
                IntS(invalue.GetSize(0)),
                __FILE__,
                __LINE__);
        return;
    }
        
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter viter(invalue, piter);

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        const int instance      = (*piter).GetInstance();
        const int tmu_csr       = resultmap_TMU_CSR[(*piter).GetTesterBusResourceItem().getRsrcNum()];
        const int tmu_gate      = resultmap_TMU_GATE[(*piter).GetTesterBusResourceItem().getRsrcNum()];
        const int tsu_csr       = resultmap_TSU_CSR[(*piter).GetTesterBusResourceItem().getRsrcNum()];
        const int tsu_mode      = resultmap_TSU_MODE[(*piter).GetTesterBusResourceItem().getRsrcNum()];
       
        if(TMU_MEASURE_FREQUENCY_COUNTER == PrVis72TmuMeasureType->GetCache(instance))
        {
            const bool armed = (TMU_LB_FREQ_CSR_ARMD == (tmu_csr & TMU_LB_FREQ_CSR_ARMD));
            const bool busy = (TMU_LB_FREQ_CSR_BSY == (tmu_csr & TMU_LB_FREQ_CSR_BSY));
            const bool enabled = (TMU_LB_GATE_DLY_EN == (tmu_gate & TMU_LB_GATE_DLY_EN));
            
            if(busy)
            {
                if(!armed && enabled)
                {
                    (*viter) = TMU_STATUS_MEASURING;
                }
                else
                {
                    (*viter) = TMU_STATUS_BUSY;
                }
            }
            else
            {
                if(armed && enabled)
                {
                    (*viter) = TMU_STATUS_BUSY;
                }
                else
                {
                    (*viter) = TMU_STATUS_IDLE;
                }                
            }
        }
        else
        {
            const bool armed = (TSU_LB_CSR_WT == (tsu_csr & TSU_LB_CSR_WT));
            const bool busy_chan = (TSU_LB_MODE_BUSY == (tsu_mode & TSU_LB_MODE_BUSY));
           
            if(busy_chan)
            {
                (*viter) = TMU_STATUS_MEASURING;
            }
            else if(armed)
            {
                (*viter) = TMU_STATUS_BUSY;
            }
            else
            {
                (*viter) = TMU_STATUS_IDLE;
            }
        }
    }
}


