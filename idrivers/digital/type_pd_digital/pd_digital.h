#pragma once

#include "UTLDriver.h"

#define PD_TYPE_NAME     "type_pd_digital"
#define PD_INSTR_NAME    "PD"
#define PD_GENERIC_NAME  "digital"

///////////////////////////////////////////////////////
// Global driver for all PD type digital flavors on Phoenix.
// It has to respond to all corresponding hardware types.
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

class PD_DIGITAL_DRIVER : public UTL_DRIVER
{
    public:
        PD_DIGITAL_DRIVER();
        ~PD_DIGITAL_DRIVER();

        void Initialize(UTL_DRIVER_MODE driver_mode);
        void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
        void ProcessEvent(UTL_DRIVER_EVENT event);
        void PreInitialize();
        static int Get_PD3_HWType() { return HWTypePD3; }
        static PD_DIGITAL_DRIVER *GetDriver() { return driver; }
        static utl_HWAttr &GetPDHWAttrFilter();

    private:
        static int HWTypePD3;
        static int NumPDBoards;
        static PD_DIGITAL_DRIVER *driver;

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

};



