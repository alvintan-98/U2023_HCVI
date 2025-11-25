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
#include "vis72_tmu_lb_pr_readfreqcnt.h"
#include "vis72_tmu_lb_pr_misc.h"
#include "PHX_VIS72.h"

namespace VIS72_TMU_LB
{
    extern UTL_PROPERTY_MANAGER* ThePropertyManager;
}

using namespace VIS72_TMU_LB;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;


void VIS72_TMU_PR_DIGITAL_FREQ_COUNT::Read (const utl_IPinML& pins,   UnsignedM1D& invalue  )
{
    std::map <int, unsigned int> registerValues;
    HardwareReader::ReadDMA(pins, TMU_LB_FREQ_CTR, registerValues);

    utl_IPinMLIter pinIter;
    utl_IRWUnsignedM1DIter resultIter (invalue, pinIter);
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        int mapKey = (*pinIter).GetTesterBusResourceItem().getRsrcNum();
        unsigned int hexval = registerValues[mapKey];
        *resultIter = hexval & TMU_LB_FREQ_CTR_CTR;
        
        if(TMU_LB_FREQ_CTR_OVF == (hexval & TMU_LB_FREQ_CTR_OVF))
        {
            std::stringstream s;
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": FSU Timer overflow, Gate was open too long";
            UTL_ReportError(
                    UTL_ERR_INSUFFICIENT_DATA,
                    s.str().c_str(),
                    *ThePropertyManager->GetCurrentPins(),
                    NO_SITES,
                    UTL_VOID,
                    __FILE__,
                    __LINE__);
        }
    }
}

