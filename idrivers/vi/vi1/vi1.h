#pragma once
/*************************************************************************\
* (c) Copyright 2017-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* VI driver for VI1 on Diamondx (this code is based on VIS16)             *
\*************************************************************************/

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.
class VI_VI1_DRIVER : public UTL_DRIVER
{
public:
  VI_VI1_DRIVER();
  ~VI_VI1_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);

  static int GetHardwareType() { return hwType; }

  static CSCInstrumentType *GetInstrumentPtr();
  // for dcv (needed in apps too because of tailor dcv written with user code)
  static void ClearInstrumentPtr() { m_instrument = 0; }
  static bool CapSupport(const std::string& key, const std::string& value);

private:
  void initPropertyCachesForGang();
  void initDeviceSetup(int MaxResources);

  static int hwType;
  static CSCInstrumentType *m_instrument;
};
