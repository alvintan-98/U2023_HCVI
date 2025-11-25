#pragma once
/*************************************************************************\
* (c) Copyright 2021-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "UnisonDriver.h"

class VI100_TMU_DRIVER : public UTL_DRIVER
{
public:

    static int GetHardwareType16() { return hwType16; }
    static int GetHardwareType32() { return hwType32; }

    VI100_TMU_DRIVER();
    virtual ~VI100_TMU_DRIVER();

    // create and register resource and properties
    void Initialize(const UTL_DRIVER_MODE driver_mode) override;

    // handle each event accordingly
    void ProcessEvent(const UTL_DRIVER_EVENT driver_event) override;
    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload) override;

private:
    static int hwType16; // for UTL_PHX_HWTYPE_VI100_16
    static int hwType32; // for UTL_PHX_HWTYPE_VI100_32

    void InitializeEntirePropertyCache();
    void CheckAndClearStatus();
};



