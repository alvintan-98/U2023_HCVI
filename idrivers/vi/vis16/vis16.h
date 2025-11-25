#ifndef VI_DMD_VIS16_DRIVER_H
#define VI_DMD_VIS16_DRIVER_H
///////////////////////////////////////////////////////
// VI driver for VIS16 on Diamond
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.
#include "UTLDriver.h"
class CSCInstrumentType;
class VI_VIS16_DRIVER : public UTL_DRIVER
{
public:
  VI_VIS16_DRIVER();
  ~VI_VIS16_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);

  static int GetHardwareType() { return hwType; }

  static CSCInstrumentType * GetInstrumentPtr() ;
  static void ClearInstrumentPtr() 
  {
    m_instrument = 0; 
  }
  static bool CapSupport(const std::string& key, const std::string& value);

private:
  void initPropertyCachesForGang();
  void initDeviceSetup(int MaxResources);

private:
  static int hwType;
  static CSCInstrumentType * m_instrument;
};

#endif
