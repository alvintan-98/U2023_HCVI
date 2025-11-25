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

#ifndef TMU_DMD_VIS72_LB_DRIVER_H
#define TMU_DMD_VIS72_LB_DRIVER_H


#pragma once
#include "UTLDriver.h"

///////////////////////////////////////////////////////
// TMU driver for VIS72 on Diamond
///////////////////////////////////////////////////////



// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

namespace VIS72_TMU_LB
{

    class VIS72_TMU_LB_DRIVER : public UTL_DRIVER
    {
    public:
        VIS72_TMU_LB_DRIVER();

        virtual void Initialize (UTL_DRIVER_MODE driver_mode );
        virtual void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
        virtual void ProcessEvent(UTL_DRIVER_EVENT event);

        static int GetHardwareType();

    private:
        static int hwTypePMVIx;

        static const char *GetHardwareTypeName();

        // Disallow copies of any kind.
        VIS72_TMU_LB_DRIVER(const VIS72_TMU_LB_DRIVER&);
        VIS72_TMU_LB_DRIVER &operator=(const VIS72_TMU_LB_DRIVER&);
    };
}
#endif
