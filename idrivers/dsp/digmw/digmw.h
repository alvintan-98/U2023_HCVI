#pragma once
///////////////////////////////////////////////////////
// Digitizer physical driver for MULTIWAVE on Diamond
///////////////////////////////////////////////////////

#include "UTLDriver.h"

class CSCInstrumentType;

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

class DIGMW_DRIVER : public UTL_DRIVER
{
public:
  DIGMW_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);

  static int GetHardwareType() { return hwType; }
  static CSCInstrumentType *GetInstrumentPtr();
  static void ClearInstrumentPtr() 
  {
    dmdInstrument = 0; 
  }

private:
  static int hwType;
  static CSCInstrumentType *dmdInstrument;
};
