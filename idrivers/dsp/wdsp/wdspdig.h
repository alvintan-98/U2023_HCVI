#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// WDSP RF Digitizer physical driver header file

#include "dev/UnisonDriver.h"

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

// ---------------------------------------------------------------------------

class WDSPDIG_DRIVER : public UTL_DRIVER
{
public:
  static int GetHardwareType() { return hwType; }

  WDSPDIG_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);

  bool IsDiag() { return _diag; } // returns true if diag program is loaded

private:
  static int hwType;

  bool _diag; // false:apps program is loaded  true:diag program is loaded

  void InitializeEntirePropertyCache();
  void CheckAndClearStatus();
};

// ---------------------------------------------------------------------------

#ifdef UNUSED_CODE
// Note: If this code is enabled, /vobs/idrivers/dsp/wdsp/wdspdigCap.cpp
// must be recovered from the clearcase history
class DigCapDriver {
public:
    static void DumpChannelSetup();
};

// ---------------------------------------------------------------------------
#endif // UNUSED_CODE
