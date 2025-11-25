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
#include "vis72_tmu_lb_pr_readresolution.h"
#include "vis72_tmu_lb_pr_misc.h"
#include "vis72_tmu_lb_pr_readgatetime.h"

//using namespace VIS72_TMU_LB;
using namespace VIS72::TMU_LB;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

VIS72_TMU_PR_READ_RESOLUTION::VIS72_TMU_PR_READ_RESOLUTION (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VIS72::TMU_LB::READ_RESOLUTION_DFLT ), PrVis72TmuGateTime(nullptr)
{
}

void VIS72_TMU_PR_READ_RESOLUTION::setProperties(VIS72_TMU_PR_READ_GATE_TIME* prVis72TmuGateTime)
{
    PrVis72TmuGateTime = prVis72TmuGateTime;
}

void VIS72_TMU_PR_READ_RESOLUTION::Read (const utl_IPinML& pins,   FloatM1D& invalue  )
{
    utl_IPinMLIter pinIter;
    utl_IRWFloatM1DIter resultIter (invalue, pinIter);
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        double gateTime = PrVis72TmuGateTime->GetCache((*pinIter).GetInstance());
        if (gateTime > 0.0)
        {
            *resultIter = 1/gateTime;
        }
        else
        {
            *resultIter = READ_RESOLUTION_MAX;
        }
    }
}
