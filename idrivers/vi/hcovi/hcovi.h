#pragma once
////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2011, kjin
// HCOVI driver.
////////////////////////////////////////////////////////////////////////////////
#include "UTLDriver.h"
////////////////////////////////////////////////////
// Driver class
////////////////////////////////////////////////////
class HCOVI_DRIVER : public UTL_DRIVER
{
    friend class HCOVI_GDT_Instrument;

public:
    int HWTypeHCOVI;

    HCOVI_DRIVER      ( void );

    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);

    void Initialize   ( UTL_DRIVER_MODE  driver_mode);
    void ProcessEvent ( UTL_DRIVER_EVENT driver_event );
private:
    void InitializeEntirePropertyCache (void);
};
