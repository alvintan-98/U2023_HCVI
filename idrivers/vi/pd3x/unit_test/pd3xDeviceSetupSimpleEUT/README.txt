List each HUT and EUT in this directory separately in this file:

EUT's
-----
pd3xDeviceSetupSimpleEUT.ut

    Purpose: Tests the VI Device Setup support for PD3x.
	These are implemented in the files /vobs/idrivers/vi/pd3x/pd3xDeviceSetup.cpp

   History:
   Date:        Name               Description of change       
   ================================================
   Jul  20 2023 Anatoly Y.         Initial release.

   Supported Tester Model: DMDx with PD3x instrument
        Required HW: None
        Required Load Board Name: None
        Associated Adapter Board: pd3x
        Simulation Supported: Yes.

   APIs/Model interface Tested:
       - VI DeviceSetup interface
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

   Instructions:  Execute pd3xDeviceSetupSimpleEUT.ut from the command line.
     There should be no error messages. All tests must pass.
