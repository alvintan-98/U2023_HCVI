#ifndef VI1_TMU_H
#define VI1_TMU_H
///////////////////////////////////////////////////////
// TMU driver for VI1 on Diamondx
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

class TMU_VI1_DRIVER : public UTL_DRIVER
{
public:
  TMU_VI1_DRIVER();

  void Initialize (UTL_DRIVER_MODE driver_mode );
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);

  static int GetHardwareType();
  static CSCInstrumentType * GetInstrumentPtr();

private:
  static int hwType;
  static CSCInstrumentType * m_instrument;
};
#endif
