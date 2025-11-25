#ifndef PPMU_DMD_MW_DRIVER_H
#define PPMU_DMD_MW_DRIVER_H
///////////////////////////////////////////////////////
// PPMU driver for MULTIWAVE on Diamond
///////////////////////////////////////////////////////
#include "UTLDriver.h"
// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

class CSCMultiWaveType;

class MWPPMU_DRIVER : public UTL_DRIVER
{
public:
  MWPPMU_DRIVER(char const *driverName, char const *typeName, char const *rsrcTypeName);

  void Initialize (UTL_DRIVER_MODE driver_mode );
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);

  static int GetHardwareType() { return hwType; }
  static CSCMultiWaveType *GetInstrumentPtr();
  static void ClearInstrumentPtr() 
  {
    dmdInstrument = 0; 
  }

private:
  friend class MWPPMU_GDT_Instrument;
  static int hwType;
  static CSCMultiWaveType *dmdInstrument;
  char const *resourceTypeName;
  char const *mwPpmuDriverName;

};
#endif
