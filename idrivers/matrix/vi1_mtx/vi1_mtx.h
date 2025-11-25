#ifndef VI1_MTX_DRIVER_H
#define VI1_MTX_DRIVER_H
///////////////////////////////////////////////////////
// MATRIX driver for VI1 on Phoenix
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

class VI1_MTX_DRIVER : public UTL_DRIVER
{
public:
	VI1_MTX_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void SetBoardIDs(UTL_DRIVER::UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);
  static int GetHardwareType() { return hwType; }

private:
  static int hwType;
};
#endif
