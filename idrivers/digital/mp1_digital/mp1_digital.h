#pragma once
///////////////////////////////////////////////////////
// Digital physical driver for MP1 on Diamondx.
///////////////////////////////////////////////////////

#include "dev/UTLDriver.h"

class MP1_DRIVER : public UTL_DRIVER
{
public:
	MP1_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode );
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);

  static int GetHWTypeMP1() { return hwType; }

  // Return the driver instance.
  static MP1_DRIVER* GetInstance() {return Instance;} 	

private:
  static int hwType;
  int maxChannels;
  static MP1_DRIVER* Instance;

  void InitializeConnect();
  void InitializeLevels();
  void InitializeDiags();
  void InitializePinModes();
  void InitializePinStates();
  void InitializeDefaults();
  void InitializeDSP();
};
