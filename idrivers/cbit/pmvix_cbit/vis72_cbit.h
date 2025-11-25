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


// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#pragma once
#include "UTLDriver.h"

namespace VIS72_CBIT
{
    class VIS72_CBIT_DRIVER : public UTL_DRIVER
    {
        static VIS72_CBIT_DRIVER* VIS72_CBITDriver;
        static int  HWTypePMVIx_CBIT;

    public:
        // constructor creates single object
        VIS72_CBIT_DRIVER( void  );

        // create and register resource and properties
        virtual void Initialize( UTL_DRIVER_MODE driver_mode );

        // handle each event accordingly
        virtual void ProcessEvent( UTL_DRIVER_EVENT driver_event );

        virtual void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);

        static int GetHardwareTypePMVIx()
        {
            return HWTypePMVIx_CBIT;
        }

    private:
        void OpenAllCBITHardwareRelays();
        
        // Disallow copies of any kind.
        VIS72_CBIT_DRIVER(const VIS72_CBIT_DRIVER&);
        VIS72_CBIT_DRIVER &operator=(const VIS72_CBIT_DRIVER&);
    };
}
