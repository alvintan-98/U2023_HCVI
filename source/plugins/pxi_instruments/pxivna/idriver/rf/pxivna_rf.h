#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "UTLDriver.h"

namespace LTXC {
namespace PXIVNA {

    class PXIVNA_RF_DRIVER : public UTL_DRIVER
    {
        static int  HWTypePXIVNA_RF;

    public:
        // constructor creates single object
        PXIVNA_RF_DRIVER( void  );
        virtual ~PXIVNA_RF_DRIVER( void  );

        static UTL_DRIVER *getDriver();

        // create and register resource and properties
        virtual void Initialize( const UTL_DRIVER_MODE driver_mode );

        // handle each event accordingly
        virtual void ProcessEvent( const UTL_DRIVER_EVENT driver_event );
        virtual void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
        static int GetHardwareType() { return HWTypePXIVNA_RF; }

    private:
        // Disallow copies of any kind.
        PXIVNA_RF_DRIVER(const PXIVNA_RF_DRIVER&);
        PXIVNA_RF_DRIVER &operator=(const PXIVNA_RF_DRIVER&);
    };

}  // PXIVNA
}  // LTXC
