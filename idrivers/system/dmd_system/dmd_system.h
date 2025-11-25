#ifndef SYSTEM_DMD_DRVR_H
#define SYSTEM_DMD_DRVR_H
///////////////////////////////////////////////////////
// SYSTEM driver on Diamond
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

#include "UTLDriver.h"

class SYSTEM_DMD_DRIVER : public UTL_DRIVER
{
public:
  SYSTEM_DMD_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void InitializeModels();
  void InitializeDiags();
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  UTL_BOARD_ENTRY_LIST &GetBoardIDs(bool &OkayToUnload) const;
  void ProcessEvent(UTL_DRIVER_EVENT event);
  static void SyncActiveSites();
  
  static int GetHWTypeP5V()  { return hwTypeP5V; }
  static int GetHWTypeN5V()  { return hwTypeN5V; }
  static int GetHWTypeR5V()  { return hwTypeR5V; }
  static int GetHWTypeP12V() { return hwTypeP12V; }
  static int GetHWTypeF24V() { return hwTypeF24V; }
  static int GetHWTypeI2C()  { return hwTypeI2C; }
  //static int GetHWTypeSPI()  { return hwTypeSPI; }
  static int GetHWTypeCAL()  { return hwTypeCAL; }
  static int GetHWTypeDMM34401A()  { return hwTypeDMM34401A; }
  static int GetHWTypeDMM34461A()  { return hwTypeDMM34461A; }
  static int GetHWTypeDMM3458A()   { return hwTypeDMM3458A; }
  static int GetHWTypeSYSTRIGIn()  { return hwTypeSYSTRIGIn; }
  static int GetHWTypeSYSTRIGOut() { return hwTypeSYSTRIGOut; }

  static int GetDPIN96_32HWType()  {return DPIN96_32HWType;}
  static int GetDPIN96_64HWType()  {return DPIN96_64HWType;}

  void setSyncLine(int instance, int syncline);
  int  getSyncLine(int instance) const;
  void eraseSyncLine(int instance);

private:
  static int hwTypeP5V;
  static int hwTypeN5V;
  static int hwTypeR5V;
  static int hwTypeP12V;
  static int hwTypeF24V;
  static int hwTypeI2C;
  //static int hwTypeSPI;
  static int hwTypeCAL;
  static int hwTypeDMM34401A;
  static int hwTypeDMM34461A;
  static int hwTypeDMM3458A;
  static int hwTypeSYSTRIGIn;
  static int hwTypeSYSTRIGOut;
  static int DPIN96_32HWType;
  static int DPIN96_64HWType;

  typedef std::map<int, int> SyncLinesByInstance;
  SyncLinesByInstance syncLines;
};
#endif

