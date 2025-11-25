List each HUT and EUT in this directory separately in this file:

EUT's
-----
PD3xDeviceSetupEUT.ut

    Purpose: Tests the Device Setup support for PD3x instrument.
             These are implemented in the files /vobs/idrivers/digital/pd3x_digital/pd3x_digital_device_setup.cpp

    Owner: Catrina Nguyen
    Created: June 14, 2023

   History:
   Date:        Name               Description of change       
   ================================================
   Jun 14 2022  Catrina Nguyen     Initial release.
   Oct 10 2023  Catrina Nguyen     Removed TMU Connect/Disconnect task validation.
   Oct 23 2023  Gary Tellgren      Removed digital Connect/Disconnect task validation.

   Supported Tester Model: DMDx with PD3x instrument
        Required HW: None
        Required Load Board Name: None
        Associated Adapter Board: my_bd
        Simulation Supported: Yes.

   APIs/Model DeviceSetup interface Tested:
     - Digital DeviceSetup Levels tasks
           Vol, Voh
           Vil, Vih
           Iol, Ioh
           Rlv
           Vref
     - Digital DeviceSetup PinModes and PinState tasks
           DriveMode,
           LoadMode,
           CompareMode,
           DriveState
     - Digital DeviceSetup Pattern tasks
           KeepAlivePattern,
           ExecutePattern,
           HaltPattern

   Instructions: Execute PD3xDeviceSetupEUT.ut from the command line.
                 There should be no error messages. All tests must pass.
