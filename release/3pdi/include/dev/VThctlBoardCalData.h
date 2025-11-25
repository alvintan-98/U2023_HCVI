/*************************************************************************\
* (c) Copyright 2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// 
// The classes declared here provide access to the calibration data
// for one VTHCTL board through the Unison XML infrastructure
// 

#include <list>
#include "dev/ThctlBoardCalData.h"


namespace UTL {
  class VThctlBoardCalData : public UTL::ThctlBoardCalData
{
private:

  // compose file name, based on chan #.  Slot # is more appropriate for
  // VTHCTL.
  virtual std::string FilePath (int slot);


public:
  // Returns a pointer to the cal class instance.  Used (for example) by the
  // Unison system driver, or the THCTL calibration program.
  static VThctlBoardCalData *GetCalObject(int slot, bool isCalibration);
  full_list         *GetFullList(void);

};  // end class ThctlBoardCalData 
};  // end namespace UTL
