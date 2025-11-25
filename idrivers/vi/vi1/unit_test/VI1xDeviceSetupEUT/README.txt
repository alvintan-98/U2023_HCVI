List each HUT and EUT in this directory separately in this file:

EUT's
-----
1) viVI1xDeviceSetupEUT.ut

    Purpose: Tests the VI Device Setup support for VI1x instrument.
             These are implemented in the files /vobs/idrivers/vi/vi1/vi1_device_setup.cpp

    Owner: Abby Cheng
    Created: Nov 4, 2022

   History:
   Date:        Name               Description of change       
   ================================================
   Nov 4 2022   Abby Cheng         Initial release.

   Supported Tester Model: DMDx with VI1x instrument
        Required HW: None (uses unison_conig which identifies the instrument needed to run this EUT)
        Required Load Board Name: None
        Associated Adapter Board: my_lb
        Simulation Supported: Yes.

   APIs/Model DeviceSetup interface Tested:
     - VI DeviceSetup Levels tasks
           SupplyConnectMode,
           RemoveSupply,
           SetVoltage,
           MaxExpectedVoltage,
           MaxAllowedCurrent,
           MinAllowedCurrent,
           SetCurrent,
           MaxExpectedCurrent,
           MaxAllowedVoltage,
           MinAllowedVoltage

   Instructions: Execute viVI1xDeviceSetupEUT.ut from the command line.
                 There should be no error messages. All tests must pass.

2) VI1xDeviceSetupTransitionEUT.ut

    Purpose: Tests the of VI Device Setup support for VI1x instrument (focused for testing transition).
             These are implemented in the files /vobs/idrivers/vi/vi1/vi1_device_setup.cpp

    Owner: Anatoly Yurtsev
    Created: May 16, 2023

   History:
   Date:        Name               Description of change       
   ================================================
   May 16 2023  Anatoly Yurtsev    Initial release.

   Supported Tester Model: DMDx with VI1x instrument
        Required HW: None (uses unison_conig which identifies the instrument needed to run this EUT)
        Required Load Board Name: None
        Associated Adapter Board: my_lb
        Simulation Supported: Yes.

   APIs/Model DeviceSetup interface Tested:
     - VI DeviceSetup Levels tasks
           SupplyConnectMode,
           RemoveSupply,
           SetVoltage,
           MaxExpectedVoltage,
           MaxAllowedCurrent,
           MinAllowedCurrent,
           SetCurrent,
           MaxExpectedCurrent,
           MaxAllowedVoltage,
           MinAllowedVoltage

   Instructions: Execute VI1xDeviceSetupTransitionEUT.ut from the command line.
                 There should be no error messages. All tests must pass.
