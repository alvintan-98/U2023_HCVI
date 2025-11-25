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

#include "vis72_tmu_lb_pr_misc.h"
#include "vis72_tmu_lb_pr_connect.h"


bool VIS72_TMU_PR_CONNECT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const utl_HWAttr hwAttr = pins.GetHWTypes();
    return ValidateImpl(hwAttr, value);
}

bool VIS72_TMU_PR_CONNECT_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    // unreachable: no access from tmu.cpp
    const utl_HWAttr hwAttr(hw_type);
    return ValidateImpl(hwAttr, value);
}

void VIS72_TMU_PR_CONNECT_SETUP::Write(const utl_IPinML&, const UTL_GENERIC_STRUCT&)
{
}

bool VIS72_TMU_PR_CONNECT_SETUP::ValidateImpl (const utl_HWAttr& pinHwAttr, const UTL_GENERIC_STRUCT& value) const
{
    bool validationResult = false;

    const UTL_TMU_CONNECT_STRUCT& st = static_cast<const UTL_TMU_CONNECT_STRUCT&>(value);

    std::stringstream s;
    switch (st.Task)
    {
        case UTL_TMU_DISCONNECT_TASK:
            validationResult = true;
            break;

        case UTL_TMU_CONNECT_TASK:
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pinHwAttr) << ": UTL_TMU_CONNECT_TASK not supported (PMVI TMU CONNECT_SETUP Validate)";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        s.str().c_str(),
                        NO_SITES,
                        IntS(st.Task),
                        __FILE__, __LINE__);
            break;

        default:
            // unreachable: no access from tmu.cpp
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pinHwAttr) << ": Unsupported API (PMVI TMU CONNECT_SETUP Validate)";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        s.str().c_str(),
                        NO_SITES,
                        IntS(st.Task),
                        __FILE__, __LINE__);
            break;
    }

    return validationResult;
}
