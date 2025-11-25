#pragma once
/*************************************************************************\
* (c) Copyright 2021-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "UnisonDriver.h"

class VI100_DRIVER : public UTL_DRIVER
{
public:
    // FIXME: Confirm these two are not needed.
    static int GetHardwareType16() { return hwType16; }
    static int GetHardwareType32() { return hwType32; }

    VI100_DRIVER(void);
    virtual ~VI100_DRIVER();

    // create and register resource and properties
    void Initialize(UTL_DRIVER_MODE driver_mode) override;

    // handle each event accordingly
    void ProcessEvent(UTL_DRIVER_EVENT driver_event) override;
    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload) override;

    //helper functions for GDT
    static LTXC::Core::Resource getSlotUnisonPinMasterRsrcs(const LTXC::Core::ResourceItem& rsrcItem);
    static LTXC::Core::Resource getTriggerRsrcs(const LTXC::Core::ResourceItem& userMeasPin);
    static bool                 getUserRefPinInfo(const LTXC::Core::ResourceItem& userMeasPin, LTXC::Core::Resource& userRefPin_Out, LTXC::Core::Resource& actualRefRsrc_Out);

private:
    static int hwType16; // for UTL_PHX_HWTYPE_VI100_16
    static int hwType32; // for UTL_PHX_HWTYPE_VI100_32

    void InitializeEntirePropertyCache();
    void CheckAndClearStatus(UTL_DRIVER_EVENT driver_event);
};
