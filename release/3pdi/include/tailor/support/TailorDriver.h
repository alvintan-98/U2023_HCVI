#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
///////////////////////////////////////////////////////
// Tailor physical idriver for TAILOR family on Diamondx.
///////////////////////////////////////////////////////

#include <list>
#include "dev/UnisonDriver.h"

namespace LTXC {
  namespace Tailor {
    typedef std::list<UTL_RESOURCE_BOARD_INFO> UTL_RESOURCE_BOARD_INFO_LIST;

class TAILOR_DRIVER : public UTL_DRIVER
{
public:
  // constructor creates single object
  // and register the resource descriptor rsrcDesc if it's not null
  // boardInfo.HardwareType is filled in Initialize
  TAILOR_DRIVER(char const *driverName, char const *typeName, UTL_RESOURCE_BOARD_INFO_LIST &boardInfos, UTL_RESOURCE_DESCRIPTOR *const rsrcDesc = 0);
  virtual ~TAILOR_DRIVER();

  // create and register resource and properties
  void Initialize(UTL_DRIVER_MODE driver_mode);
  // Informs driver manager if there are any TUXEDO boards (if so, keeps driver loaded)
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  // handle each event accordingly
  void ProcessEvent(UTL_DRIVER_EVENT event);

  int GetHardwareType() { return hwType; }

private:
  int hwType;
  char const *const typeName;
  UTL_RESOURCE_DESCRIPTOR *const rsrcDesc;
  UTL_RESOURCE_BOARD_INFO_LIST &boardInfos;
  UTL_PROPERTY_MANAGER *propMgr;
};
  }
}
