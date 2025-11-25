/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

///////////////////////////////////////////////////////
//
//		EXAMPLE VI DRIVER
//
//	replace "dummy" below with the name of your driver
//
//	resources, hardware type, and properties below are 
//	as samples only and should modified and added to 
//	for the driver being created
//
///////////////////////////////////////////////////////

#pragma once

#include "target_name.h"

namespace dummy_VI{
  
  // dummy_VI properties
  enum dummy_VI_PR
	{
	  dummy_VI_PR_VFORCE_ID,
	  dummy_VI_PR_VRANGE_ID,
	  dummy_VI_PR_IFORCE_ID,
	  dummy_VI_PR_IRANGE_ID,
	  NUM_dummy_VI_PROPS			//	total number of dummy_VI properties
	};
  
  
  class dummy_VI_DRIVER : public UTL_DRIVER
	{
	  static dummy_VI_DRIVER* dummy_VIDriver;
	  static int	HWTypedummy_VI;
	  
	public:
	  
	  
	  // constructor creates single object 
	  dummy_VI_DRIVER( void  );
	  
	  // create and register resource and properties
	  void Initialize( UTL_DRIVER_MODE driver_mode );
	  
	  // handle each event accordingly
	  void ProcessEvent( UTL_DRIVER_EVENT driver_event );
    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
    //static int GetHardwareType() { return HWTypedummy_VI; }
	  
	};
}
