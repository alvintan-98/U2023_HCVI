#pragma once
///////////////////////////////////////////////////////
// SYSTEM driver on Phoenix
///////////////////////////////////////////////////////

#include "UTLDriver.h"

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

class SYSTEM_PHX_DRIVER : public UTL_DRIVER
{
public:
  SYSTEM_PHX_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void InitializeDiags( void );
  void InitializeDiagsThctl( void );
  void InitializeDiagsVTap( void );
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);

  static int GetHWTypeP5V()  { return hwTypeP5V; }
  static int GetHWTypeN5V()  { return hwTypeN5V; }
  static int GetHWTypeR5V()  { return hwTypeR5V; }
  static int GetHWTypeP12V() { return hwTypeP12V; }
  static int GetHWTypeP15V() { return hwTypeP15V; }
  static int GetHWTypeN15V() { return hwTypeN15V; }
  static int GetHWTypeP48V() { return hwTypeP48V; }
  static int GetHWTypeIO()   { return hwTypeIO;  }
  static int GetHWTypeI2C()  { return hwTypeI2C; }
  static int GetHWTypeSPI()  { return hwTypeSPI; }
  static int GetHWTypeCAL()  { return hwTypeCAL; }
  static int GetHWTypeDMM34401A()  { return hwTypeDMM34401A; }
  static int GetHWTypeDMM34461A()  { return hwTypeDMM34461A; }
  static int GetHWTypeDMM3458A()   { return hwTypeDMM3458A; }
  static int GetHWTypeSYSTRIGIn()  { return hwTypeSYSTRIGIn; }
  static int GetHWTypeSYSTRIGOut() { return hwTypeSYSTRIGOut; }
  static int GetHWTypeSYSPXISYNC() { return hwTypeSYSPXISYNC; }
  static int GetHWTypeABUS()  { return hwTypeABUS; }
  static int GetHWTypeSYNC()  { return hwTypeSYNC; }
  static int GetHWTypeVTAPP5V()  { return hwTypeVTAPP5V; }
  static int GetHWTypeVTAPP15V() { return hwTypeVTAPP15V; }
  static int GetHWTypeVTAPN15V() { return hwTypeVTAPN15V; }
  static int GetHWTypeVTAPI2C()  { return hwTypeVTAPI2C; }
  static int GetHWTypeVTAPSPI()  { return hwTypeVTAPSPI; }
  static int GetHWTypeVTAPCAL()  { return hwTypeVTAPCAL; }
  static int GetHWTypeVTAPSYNC()  { return hwTypeVTAPSYNC; }
  static int GetHWTypeTHCTL()  { return hwTypeTHCTL; }
  static int GetHWTypeVBP()  { return hwTypeVBP; }
  static int GetHWTypeVTREF()  { return hwTypeVTREF; }

private:
  static int hwTypeP5V;
  static int hwTypeN5V;
  static int hwTypeR5V;
  static int hwTypeP12V;
  static int hwTypeP15V;
  static int hwTypeN15V;
  static int hwTypeP48V;
  static int hwTypeI2C;
  static int hwTypeSPI;
  static int hwTypeCAL;
  static int hwTypeDMM34401A;
  static int hwTypeDMM34461A;
  static int hwTypeDMM3458A;
  static int hwTypeSYSTRIGIn;
  static int hwTypeSYSTRIGOut;
  static int hwTypeSYSPXISYNC;
  static int hwTypeABUS;
  static int hwTypeIO;
  static int hwTypeSYNC;
  static int hwTypeTHCTL;
  static int hwTypeVBP;
  static int hwTypeVTREF;
  static int hwTypeVTAPP5V;
  static int hwTypeVTAPP15V;
  static int hwTypeVTAPN15V;
  static int hwTypeVTAPI2C;
  static int hwTypeVTAPSPI;
  static int hwTypeVTAPCAL;
  static int hwTypeVTAPSYNC;
  bool isVTAP;
};
