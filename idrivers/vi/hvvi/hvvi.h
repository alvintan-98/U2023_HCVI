#pragma once
////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2012, Anthony Thongkham
// HVVI driver.
////////////////////////////////////////////////////////////////////////////////
#include "UTLDriver.h"
////////////////////////////////////////////////////
// Driver class
////////////////////////////////////////////////////
class HVVI_DRIVER : public UTL_DRIVER
{
    friend class HVVI_GDT_Instrument;

    UTL_RESOURCE_DESCRIPTOR *HVVIResourceDescriptor;

public:
    int HWTypeHVVI;
    int HWType_HVVIMTX;

    HVVI_DRIVER      ( void );

    void SetBoardIDs  (UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload); 

    void Initialize   ( UTL_DRIVER_MODE  driver_mode);
    void ProcessEvent ( UTL_DRIVER_EVENT driver_event );
private:
    void InitializeEntirePropertyCache (void);
};
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Channel mapping
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
inline unsigned int mapToHvviBoardChannel(const utl_IPinMLIter& ipin)
{
    return (*ipin).GetBoardChannel();
}
