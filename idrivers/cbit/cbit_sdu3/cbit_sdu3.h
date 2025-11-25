#pragma once
///////////////////////////////////////////////////////
// CBIT driver for SDU3 on Phoenix
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

class CBIT_SDU3_DRIVER : public UTL_DRIVER
{
public:
  CBIT_SDU3_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void SetBoardIDs(UTL_DRIVER::UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);
  //static int GetHardwareType() { return hwType; }

private:
  static int hwType;
};
