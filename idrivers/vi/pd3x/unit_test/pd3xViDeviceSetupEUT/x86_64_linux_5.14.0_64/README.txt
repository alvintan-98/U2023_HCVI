List each HUT and EUT in this directory separately in this file:

EUT's
-----
pd3xViDeviceSetupEUT.ut

    Purpose: Tests the VI Device Setup support tasks for PD3x instrument.
             These are implemented in the files /vobs/idrivers/vi/pd3x/pd3xDeviceSetup.cpp

    Owner: Catrina Nguyen
    Created: Aug 2, 2023

   History:
   Date:        Name               Description of change       
   ================================================
   Aug 2 2023   Catrina Nguyen     Initial release.

   Supported Tester Model: DMDx with PD3x instrument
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

   Instructions:  Execute pd3xViDeviceSetupEUT.ut from the command line.
                  There should be no error messages. All tests must pass.
