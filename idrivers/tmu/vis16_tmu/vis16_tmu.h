#pragma once
#ifndef TMU_DMD_VIS16_DRIVER_H
#define TMU_DMD_VIS16_DRIVER_H
///////////////////////////////////////////////////////
// TMU driver for VIS16 on Diamond
///////////////////////////////////////////////////////

#include "UTLDriver.h"

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.
class CSCInstrumentType;
class TMU_VIS16_DRIVER : public UTL_DRIVER
{
public:
	TMU_VIS16_DRIVER();

    void Initialize (UTL_DRIVER_MODE driver_mode );
	void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
	void ProcessEvent(UTL_DRIVER_EVENT event);

	static int GetHardwareType();
	static CSCInstrumentType * GetInstrumentPtr();

private:
	static int hwType;
    static CSCInstrumentType * m_instrument;
};
#endif
