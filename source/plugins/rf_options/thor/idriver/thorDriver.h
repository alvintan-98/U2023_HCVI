#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
* This computer program includes Confidential, Proprietary Information    *
* and is a trade secret of Cohu. Unless otherwise agreed to in            *
* writing by Cohu, you have no license to use or exploit this             *
* program, and all use, disclosure, and/or reproduction is prohibited     *
* unless authorized in writing by an officer of Cohu.                     *
* All Rights Reserved.                                                    *
\*************************************************************************/

#include "dev/UnisonDriver.h"
#include "target_name.h"

namespace LTXC {
  namespace Thor{

    class ThorDRIVER : public UTL_DRIVER {
    public:
      ThorDRIVER();
      virtual ~ThorDRIVER();

      // create and register resource and properties
      void Initialize(UTL_DRIVER_MODE driver_mode);
      // Informs driver manager if there are any TUXEDO boards (if so, keeps driver loaded)
      void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
      // handle each event accordingly
      void ProcessEvent(UTL_DRIVER_EVENT event);

      int GetHardwareType() { return hwType; }

      // register apps properties
      void RegisterAppsProperties(int maxChannels);

    private:
      int hwType;
      char const *const hwTypeName;
    };
  }
}

