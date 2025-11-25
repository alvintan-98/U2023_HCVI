#pragma once
///////////////////////////////////////////////////////
// CBIT driver for RFDI pamola instrument (used by THOR_HD and RDmmWave)
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

class RFDI_CBIT_DRIVER : public UTL_DRIVER
{
public:
    RFDI_CBIT_DRIVER();

    void Initialize(UTL_DRIVER_MODE mode);
    void ProcessEvent(UTL_DRIVER_EVENT event);

private:
    // We are direct load idriver from the instrument config driver and hence SetBoardIDs() is not called/required.
    // void SetBoardIDs(UTL_DRIVER::UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
};
