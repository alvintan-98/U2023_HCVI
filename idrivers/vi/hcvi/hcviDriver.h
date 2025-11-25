#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "dev/UnisonDriver.h"

class HCVI_DRIVER : public UTL_DRIVER
{
public:
  static int GetHardwareType() { return hwType; }

  HCVI_DRIVER();
  virtual ~HCVI_DRIVER();

  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crateBoardInfo, bool &okayToUnload);
  void Initialize(UTL_DRIVER_MODE mode);
  void ProcessEvent(UTL_DRIVER_EVENT event);

private:
  static int hwType;
  std::vector<UTL_PROPERTY*> needResetLocalProperties;
};
