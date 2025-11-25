#pragma once
///////////////////////////////////////////////////////
// Digital physical driver for GX1 on Diamondx.
///////////////////////////////////////////////////////
#include "UTLDriver.h"
// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.


class GX1_PPMU_DRIVER : public UTL_DRIVER
{
public:
  GX1_PPMU_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode );
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);
  void InitializeDeviceSetup();

  static int GetHWTypeGX1() { return hwTypeGX1; }
  static int GetHWTypeGX1_256() { return hwTypeGX1_256; }
  static int GetHWTypeGX1_SPEARLET() { return hwTypeGX1_SPEARLET; }
  static bool CapSupport(const std::string& key, const std::string& value);

private:
  static int hwTypeGX1;
  static int hwTypeGX1_256;
  static int hwTypeGX1_SPEARLET;
  int maxChannels;

};
