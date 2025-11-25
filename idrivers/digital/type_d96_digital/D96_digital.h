#ifndef DIGITAL_D96_DRIVER_H
#define DIGITAL_D96_DRIVER_H
///////////////////////////////////////////////////////
// Global driver for all digital flavors on Phoenix.
// It has to respond to all corresponding hardware types.
///////////////////////////////////////////////////////
#include "UTLDriver.h"
class CSCInstrumentType;

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

class DIGITAL_D96_DRIVER : public UTL_DRIVER
{
public:
  DIGITAL_D96_DRIVER();
  ~DIGITAL_D96_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);
  void PreInitialize();
  static CSCInstrumentType *GetInstrumentPtr();
  static void ClearInstrumentPtr() { m_instrument = 0; }
  static int Get_DD1096_32_HWType() { return hwTypeDD1096_32; }
  static int Get_DD1096_64_HWType() { return hwTypeDD1096_64; }
  static bool Has_DD1096_32M_Board() { return Num32MBoards > 0; }
  static bool Has_DD1096_64M_Board() { return Num64MBoards > 0; }
  static utl_HWAttr &GetHwAttrFilter();

  static DIGITAL_D96_DRIVER *GetDriver()	{ return driver; }
  static void SetupBurstRestart();

private:
  static CSCInstrumentType *m_instrument;
  static int hwTypeDD1096_32;
  static int hwTypeDD1096_64;
  static int Num32MBoards;
  static int Num64MBoards;
  static DIGITAL_D96_DRIVER *driver;


  void InitializeBurst();
  void InitializeMisc();
  void InitializeFlags();
  void InitializeFailLog();
  void InitializeDSPSend();
  void InitializeDSPCapt();
  void InitializeSync();
  void InitializeCapture();
  void InitializeUtilities();
  void InitializeDiags();
};
#endif //DIGITAL_D96_DRIVER
