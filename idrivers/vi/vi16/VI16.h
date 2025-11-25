#pragma once
////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2010, Todor Petrov
// VI16 driver.
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
#include "UTLDriver.h"
// Driver class:
class VI16_DRIVER: public UTL_DRIVER
{
	friend class VI16_GDT_Instrument;

public:

    VI16_DRIVER 		(void);
    virtual ~VI16_DRIVER();

	void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
    void Initialize 	(UTL_DRIVER_MODE driver_mode);
    void ProcessEvent 	(UTL_DRIVER_EVENT driver_event);
};
