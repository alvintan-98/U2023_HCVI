#pragma once
///////////////////////////////////////////////////////
// Digital physical driver for PD3x on Diamondx.
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

#include "dev/UTLLevelsDriverSupport.h"
#include "dev/UTLDigitalSupport.h"

class PD3x_DRIVER : public UTL_DRIVER
{
public:
    static const char * getDriverName() { return "pd3x_digital"; }    
    static int GetHWTypePD3x() { return _hwTypePD3x; }
    static utl_HWAttr &GetPD3xHWAttrFilter();
    static bool CapSupport(const std::string& key, const std::string& value);

    PD3x_DRIVER();
    void Initialize(UTL_DRIVER_MODE mode );
    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
    void ProcessEvent(UTL_DRIVER_EVENT event);

private:
    void InitializeConnect();
    void InitializeLevels();
    void InitializeDiags();
    void InitializePinModes();
    void InitializePinStates();
    void InitializeDefaults();
    void InitializeDSP();
    void InitializeModesCache();
    void InitializeFixtureCal();
    void InitializeDeviceSetup();

    static int _hwTypePD3x;

    int _maxChannels;
};
