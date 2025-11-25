List each HUT and EUT in this directory separately in this file:

EUT's
-----
1) viVis16DeviceSetupEUT.ut

    Purpose: Tests the VI Device Setup support for VIS16 instrument.
             These are implemented in the files /vobs/idrivers/vi/vis16/vis16_device_setup.cpp

    Owner: YT Huang
    Created: Nov 18, 2022

   History:
   Date:        Name               Description of change       
   ================================================
   Nov 18 2022  YT Huang           Initial release.

   Supported Tester Model: DMDx with VIS16 instrument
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

   Instructions: Execute viVis16DeviceSetupEUT.ut from the command line.
                 There should be no error messages. All tests must pass.

2) Vis16DeviceSetupTransitionEUT.ut

    Purpose: Tests the of VI Device Setup support for VIS16 instrument (focused for testing transition).
             These are implemented in the files /vobs/idrivers/vi/vis16/vis16_device_setup.cpp

    Owner: Anatoly Yurtsev
    Created: May 16, 2023

   History:
   Date:        Name               Description of change       
   ================================================
   May 16 2023  Anatoly Yurtsev    Initial release.

   Supported Tester Model: DMDx with VIS16 instrument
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

   Instructions: Execute Vis16DeviceSetupTransitionEUT.ut from the command line.
                 There should be no error messages. All tests must pass.
