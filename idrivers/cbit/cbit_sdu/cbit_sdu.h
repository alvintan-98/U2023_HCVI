#ifndef CBIT_PHX_SDU_DRIVER_H
#define CBIT_PHX_SDU_DRIVER_H
///////////////////////////////////////////////////////
// CBIT driver for SDU on Phoenix
///////////////////////////////////////////////////////
#include "UTLDriver.h"

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

class CBIT_SDU_DRIVER : public UTL_DRIVER
{
public:
  CBIT_SDU_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void SetBoardIDs(UTL_DRIVER::UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);
  void InitializeDeviceSetup();
  //static int GetHardwareType() { return hwType; }
  static bool CapSupport(const std::string& key, const std::string& value);

private:
  static int hwType;
};
#endif
