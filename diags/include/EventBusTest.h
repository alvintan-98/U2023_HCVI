/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Description:
//     Class definition for Event bus test utilities
//
// History:
//        2015-06-01 B. White      Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <string>

namespace LTXC {
  namespace Core {
    class Register;  // forward
  };
};

namespace DCV {

struct TriggerReg_t {
	// Trigger source register
	std::string srcName;
  int         srcAddr;
  int         srcSegNum;
  int         srcXdatOffset;  
  int         srcFrcWe;
  int         srcFrc;
	// Trigger destination register
	std::string desName;
  int         desAddr;
  int         desSegNum;
  int         desXdatOffset;
};

}

class EventBusTest {
	private:

	public:

		EventBusTest(signed int gpibAddr = -1) {} ;
		~EventBusTest() {} ;
		static bool DoTriggerTest(int slot, LTXC::Core::Register &reg, DCV::TriggerReg_t trigReg);

};

