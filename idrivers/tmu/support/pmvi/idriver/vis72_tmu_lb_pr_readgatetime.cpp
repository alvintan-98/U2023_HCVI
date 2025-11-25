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

#include "vis72_tmu_lb_pr_readgatetime.h"
#include "PHX_VIS72.h"

using namespace LTXC::PHX_VIS72::SEG1::HAWK;

void VIS72_TMU_PR_READ_GATE_TIME::Read (const utl_IPinML& pins,   FloatM1D& invalue  )
{
    // no need to read back from the hardware. already stored it in cache
    utl_IPinMLIter pinIter;
    utl_IRWFloatM1DIter resultIter (invalue, pinIter);
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        (*resultIter) = GetCache((*pinIter).GetInstance());
    }
}

