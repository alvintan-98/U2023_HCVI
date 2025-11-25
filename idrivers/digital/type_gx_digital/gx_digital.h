#pragma once

#include "UTLDriver.h"

#define GX_TYPE_NAME     "type_gx_digital"
#define GX_INSTR_NAME    "GX"
#define GX_GENERIC_NAME  "digital"

///////////////////////////////////////////////////////
// Global driver for all GX type digital flavors on Phoenix.
// It has to respond to all corresponding hardware types.
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

class GX_DIGITAL_DRIVER : public UTL_DRIVER
{
    public:
	GX_DIGITAL_DRIVER();
	~GX_DIGITAL_DRIVER();

	void Initialize(UTL_DRIVER_MODE driver_mode);
	void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
	void ProcessEvent(UTL_DRIVER_EVENT event);
	void PreInitialize();
	static int Get_GX1_HWType() { return HWTypeGX1; }
	static int Get_GX1_256_HWType() { return HWTypeGX1_256; }
	static int Get_GX1_SPEARLET_HWType() { return HWTypeGX1_SPEARLET; }
	static GX_DIGITAL_DRIVER *GetDriver() { return driver; }
	static utl_HWAttr &GetGXHWAttrFilter();

private:
	static int	HWTypeGX1;
	static int	HWTypeGX1_256;
	static int	HWTypeGX1_SPEARLET;
        static int      NumGXBoards;
        static GX_DIGITAL_DRIVER *driver;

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
        void SetPostUnload();
};
