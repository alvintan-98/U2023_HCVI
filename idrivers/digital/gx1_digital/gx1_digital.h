#pragma once
///////////////////////////////////////////////////////
// Digital physical driver for GX1(Stinger) on Diamondx.
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

// Pin type interpreter property. VI_PIN_TYPE_INTERPRETER is generic base
// class. The name is confuse.

#include "dev/UTLLevelsDriverSupport.h"
#include "dev/UTLDigitalSupport.h"

class GX1_PIN_TYPE_INTERPRETER : public VI_PIN_TYPE_INTERPRETER
{
public:
  GX1_PIN_TYPE_INTERPRETER(UTL_DRIVER *parent_driver, int hw_type):
    VI_PIN_TYPE_INTERPRETER(parent_driver, hw_type, DIGITAL_PR_PT_INTR, true)
  {}

  virtual void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

};


class GX1_DRIVER : public UTL_DRIVER
{
public:
  GX1_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode );
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);

  static int GetHWTypeGX1() { return hwTypeGX1; }
  static int GetHWTypeGX1_256() { return hwTypeGX1_256; }
  static int GetHWTypeGX1_SPEARLET()  { return hwTypeGX1_SPEARLET; }
    
  // Return the driver instance.
  static GX1_DRIVER* GetInstance();
  static bool CapSupport(const std::string& key, const std::string& value);

private:
  static int hwTypeGX1;
  static int hwTypeGX1_256;
  static int hwTypeGX1_SPEARLET;
  int maxChannels;

  void InitializeConnect();
  void InitializeLevels();
  void InitializeDiags();
  void InitializePinModes();
  void InitializePinStates();
  void InitializeDefaults();
  void InitializeDSP();
  void InitializeModesCache();
  void InitializeFixtureCal();
  void InitializeDeviceSetup();

};
