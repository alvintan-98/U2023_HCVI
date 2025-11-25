#pragma once
////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2011, Todor Petrov
// QFVI driver.
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
#include "UTLDriver.h"
#include "MSVSDefs.h"
class UTL_RESOURCE_DESCRIPTOR;
// Driver class:
class QFVI_DRIVER: public UTL_DRIVER
{
	friend class QFVI_GDT_Instrument;
	
    UTL_RESOURCE_DESCRIPTOR *QFVIResDes;

public:

    QFVI_DRIVER 		(void);

    void SetBoardIDs	(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
    void Initialize 	(UTL_DRIVER_MODE driver_mode);
    void ProcessEvent 	(UTL_DRIVER_EVENT driver_event);
};
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Channel mapping
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
inline int mapToQfviInstance(const utl_IPinMLIter& ipin)
{
    return (*ipin).GetInstance();
}

inline UINT mapToQfviBoardChannel(const utl_IPinMLIter& ipin)
{
    return (*ipin).GetBoardChannel();
}

