#pragma once

/****************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
*                                                                            *
* DPS1x CBIT Physical driver header file                                     *
\****************************************************************************/

#include "UnisonDriver.h"

namespace LTXC {
    namespace DPS1_CBIT {
        char const DRIVER_NAME[] = "cbit_dps1";
    }
}

//#define ENABLE_CBIT_DPS1_OPEN_ALL_CBITS

class CBIT_DPS1_DRIVER : public UTL_DRIVER
{
    public:
        static int GetHardwareType() { return hwType; }

        // constructor creates single object
        CBIT_DPS1_DRIVER(void);
        virtual ~CBIT_DPS1_DRIVER() {}

        void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);

        // create and register resource and properties
        void Initialize(UTL_DRIVER_MODE driver_mode);

        // handle each event accordingly
        void ProcessEvent(UTL_DRIVER_EVENT driver_event);

    private:
        static int  hwType;

#if defined(ENABLE_CBIT_DPS1_OPEN_ALL_CBITS)
        void OpenAllCBITHardwareRelays();
#endif

        // Disallow copies of any kind.
        CBIT_DPS1_DRIVER(const CBIT_DPS1_DRIVER&) = delete;
        CBIT_DPS1_DRIVER &operator=(const CBIT_DPS1_DRIVER&) = delete;
};
