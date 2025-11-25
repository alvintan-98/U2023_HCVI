///////////////////////////////////////////////////////
// Digital virtual test driver
///////////////////////////////////////////////////////
#pragma once

#include "dev/UTLDigitalSupport.h"

class VIRTUAL_TEST_DIGITAL_DRIVER : public UTL_DRIVER
{
public:
  VIRTUAL_TEST_DIGITAL_DRIVER();

  void Initialize(UTL_DRIVER_MODE driver_mode);
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);
  void ReceiveMessage(const UTL_DRIVER_MESSAGE *message);

  // Return the driver instance.
  static VIRTUAL_TEST_DIGITAL_DRIVER* GetInstance() {return Instance;} 		

private:
  int maxChannels;
  static VIRTUAL_TEST_DIGITAL_DRIVER* Instance;

  void InitializeVtProperties();
};
