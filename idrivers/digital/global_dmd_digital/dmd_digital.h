#ifndef DIGITAL_DMD_DRIVER_H
#define DIGITAL_DMD_DRIVER_H
///////////////////////////////////////////////////////
// Global driver for all digital flavors on Diamond.
// It has to respond to all corresponding hardware types.
///////////////////////////////////////////////////////
#include "UTLDriver.h"
class CSCInstrumentType;

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

class DIGITAL_DMD_DRIVER : public UTL_DRIVER
{
public:
  DIGITAL_DMD_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);
  static CSCInstrumentType *GetInstrumentPtr(); 
  static void ClearInstrumentPtr() { m_instrument = 0; }
  static int Get_DD1096_32_HWType() { return hwTypeDD1096_32; }
  static int Get_DD1096_64_HWType() { return hwTypeDD1096_64; }
private:
  static CSCInstrumentType *m_instrument;
  static int hwTypeDD1096_32;
  static int hwTypeDD1096_64;
  static int Num32MBoards;
  static int Num64MBoards;

  void InitializeBurst();
  void InitializeFlags();
  void InitializeFailLog();
  void InitializeSync();
  void InitializeCapture();
  void InitializeDSPSend();
  void InitializeDSPCapt();
  void InitializeMisc();
};
#endif
