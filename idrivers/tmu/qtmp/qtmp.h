#pragma once
////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2011, Seyran Mardiyan
// QTMP driver.
////////////////////////////////////////////////////////////////////////////////

#include "xseries_qtmp/QTMPGlobals.h"
// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "UTLDriver.h"
#include "MSVSDefs.h"
class QTMP_DRIVER : public UTL_DRIVER
{
	friend class QTMP_GDT_Instrument;
public:
	QTMP_DRIVER();

	void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
	void Initialize(UTL_DRIVER_MODE driver_mode);
	void ProcessEvent(UTL_DRIVER_EVENT driver_event);

private:
    void InitializeEntirePropertyCache(void);

    int maxResources;     
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Channel mapping
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
inline int mapToQtmpInstance(const utl_IPinMLIter& ipin)
{
    return (*ipin).GetInstance();
}

inline UINT mapToQtmpBoardChannel(const utl_IPinMLIter& ipin)
{
    return (*ipin).GetBoardChannel();
}
