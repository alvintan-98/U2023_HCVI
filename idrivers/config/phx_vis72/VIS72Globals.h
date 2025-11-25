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

#pragma once
#include <string>

namespace LTXC 
{
    namespace PHX_VIS72 
    {
        enum
        {
            Num_Lo_Channels = 40,
            Num_Hi_Channels = 32,
            MAX_CHANNELS_PER_BOARD_PMVI = Num_Lo_Channels + Num_Hi_Channels,
        };
        char const *const UTL_PHX_INSTRUMENT_FAC_PMVIx = "LTXC_PHX_PMVIx";
        const std::string UTL_PHX_BOARD_NAME_PMVIx     = "PHX_PMVIx";
        const std::string UTL_PHX_HWTYPE_PMVIx         = "PMVIx";
        const std::string UTL_PHX_HWTYPE_PMVIxCBIT     = "PMVIxCBIT";
    }
}
