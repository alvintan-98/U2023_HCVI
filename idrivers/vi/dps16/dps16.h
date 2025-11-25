#pragma once
#ifndef VI_DMD_DPS16_DRIVER_H
#define VI_DMD_DPS16_DRIVER_H
///////////////////////////////////////////////////////
// VI driver for DPS16 on Diamond
///////////////////////////////////////////////////////
#include "UTLDriver.h"
// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

namespace LTXC {
    namespace DPS16_VI {
        char const DRIVER_NAME[] = "DSP16";
    }
}

class CSCInstrumentType;
class VI_DPS16_DRIVER : public UTL_DRIVER
{
public:
  VI_DPS16_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);
  static CSCInstrumentType *GetInstrumentPtr();
  static void ClearInstrumentPtr() 
  {
    m_instrument = 0; 
  }
  static int GetHardwareType() { return hwType;}
  static bool CapSupport(const std::string& key, const std::string& value);
  void initDeviceSetup(int MaxResources);

private:
  static int hwType;
  static CSCInstrumentType * m_instrument;

  void initPropertyCachesForGang();
};

#endif
