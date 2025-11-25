#pragma once
///////////////////////////////////////////////////////
// Digital physical driver for AT1x on Diamondx.
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

// Pin type interpreter property. VI_PIN_TYPE_INTERPRETER is generic base
// class. The name is confuse.

#include "dev/UTLLevelsDriverSupport.h"

enum FIXTURE_CAL_SWITCH_STATE {
    FIXTURE_CAL_SWITCH_STATE_OPEN  = 0,
    FIXTURE_CAL_SWITCH_STATE_CLOSE = 1 
};

enum FIXTURE_CAL_SWITCH_COMMAND {
    FIXTURE_CAL_SWITCH_COMMAND_SAVE    = 1,
    FIXTURE_CAL_SWITCH_COMMAND_OPEN    = 2,
    FIXTURE_CAL_SWITCH_COMMAND_RESTORE = 4
};

class AT1x_DIGITAL_DRIVER: public UTL_DRIVER
{
public:
    AT1x_DIGITAL_DRIVER();

    void Initialize(UTL_DRIVER_MODE mode);
    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
    void ProcessEvent(UTL_DRIVER_EVENT event);

    static int GetHWTypeAT1x() { return hwTypeAT1x; }

    // Return the driver instance.
    static AT1x_DIGITAL_DRIVER* GetInstance();

private:
    static int hwTypeAT1x;
    // map < slot, state >
    typedef std::map < int, FIXTURE_CAL_SWITCH_STATE > FixtureCalSwitchStateMap;
    FixtureCalSwitchStateMap fixtureCalSwitchStateMap;

    void init();
    void InitializeFixtureCal();
    void InitializeProperties();
    void ProccessFixtureCalEvent(int switchCommand);
};
