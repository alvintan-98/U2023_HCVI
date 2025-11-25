#pragma once
///////////////////////////////////////////////////////
// Dmm HP34401a physical driver.
///////////////////////////////////////////////////////
#include "UTLDriver.h"

class DMM_34401A_DRIVER : public UTL_DRIVER
{
	public:
		// constructor creates single object 
		DMM_34401A_DRIVER();
		virtual ~DMM_34401A_DRIVER();

		// create and register resource and properties
		void Initialize (UTL_DRIVER_MODE driver_mode );
		// Informs driver manager if there are any DMM34401A boards (if so, keeps driver loaded)
		void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);

		static int GetHardwareType() { return hwType; }

	private:
		static int hwType;

		void InitializeProperties();
		// handle each event accordingly
		void ProcessEvent(UTL_DRIVER_EVENT driver_event);
};
