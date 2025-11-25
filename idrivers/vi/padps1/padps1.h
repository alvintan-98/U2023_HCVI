#pragma once
/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* PA-DSPS1 VI Physical driver header file                                 *
\*************************************************************************/

#include "dev/UnisonDriver.h"

class PADPS1_DRIVER : public UTL_DRIVER
{
public:
  static int GetHardwareType() { return hwType; }

  PADPS1_DRIVER();
  virtual ~PADPS1_DRIVER();

  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  // create and register resource and properties
  void Initialize(UTL_DRIVER_MODE driver_mode);
  void ProcessEvent(UTL_DRIVER_EVENT driver_event);

private:
  static int hwType;

  void InitializeEntirePropertyCache();
};
