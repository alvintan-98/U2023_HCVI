#pragma once
/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "UnisonDriver.h"

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

// ---------------------------------------------------------------------------

class NAMEDBUFFER_PERPIN_DRIVER : public UTL_DRIVER
{
public:
  NAMEDBUFFER_PERPIN_DRIVER(char const *const drvName, utl_HWAttr const &hwAttr);

  void Initialize(UTL_DRIVER_MODE mode);
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload); // TODO needed?
  void ProcessEvent(UTL_DRIVER_EVENT event);
};

