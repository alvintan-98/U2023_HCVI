List each HUT and EUT in this directory separately in this file:

EUT's
-----
viDPS1xDeviceSetupEUT.ut

    Purpose: Tests the VI Device Setup support for DPS1x.
	These are implemented in the files dps1_vi_device_setup.cpp

   History:
   Date:        Name               Description of change       
   ================================================
   Aug  19 2022 YT Huang           Initial release.

   Supported Tester Model: DMDx with DPS1x instrument
        Required HW: None
        Required Load Board Name: None
        Associated Adapter Board: my_lb
        Simulation Supported: Yes.

   APIs/Model interface Tested:
     - VI Device Setup interface

   Instructions:  Execute viDPS1xDeviceSetupEUT.ut from the command line.
     There should be no error messages. All tests must pass.
