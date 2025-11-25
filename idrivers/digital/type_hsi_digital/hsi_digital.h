#pragma once

#include "UTLDriver.h"

#define HSI_TYPE_NAME     "type_hsi_digital"
#define HSI_INSTR_NAME    "HSI2X"
#define HSI_GENERIC_NAME  "digital"

///////////////////////////////////////////////////////
// Global driver for all HSI type digital flavors on Phoenix.
// It has to respond to all corresponding hardware types.
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

class HSI_DIGITAL_DRIVER : public UTL_DRIVER
{
    public:
	HSI_DIGITAL_DRIVER();
	~HSI_DIGITAL_DRIVER();

	void Initialize(UTL_DRIVER_MODE driver_mode);
	void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
	void ProcessEvent(UTL_DRIVER_EVENT event);
	void PreInitialize();
	static int Get_HSI_HWType() { return HWTypeHSI; }
	static HSI_DIGITAL_DRIVER *GetDriver() { return driver; }
	static utl_HWAttr &GetHSIHWAttrFilter();

private:
	static int	HWTypeHSI;
        static int      NumHSIBoards;
        static HSI_DIGITAL_DRIVER *driver;

	void InitializeMisc();
	void InitializeFailLog();
        void InitializeBurst();
        void InitializeFlags();
        void InitializeUtilities();
        void InitializeDSPCapt();
        void InitializeDSPSend();
	void InitializeCapture();
	void InitializeSync();
	void InitializeDiags();
	void SetDUTSafeMode(bool val);
};











