List each HUT and EUT in this directory separately in this file:

EUT's
-----
GX1DeviceSetupEUT.ut

    Purpose: Tests the DIGITAL Device Setup support for GX1x.
	These are implemented in the files /vobs/idrivers/digital/gx1_digital/gx1_digital_device_setup.cpp

    Owner: Niraj Rangwala
    Created: June 9, 2022

   History:
   Date:        Name               Description of change       
   ================================================
   Jun  9 2022 Niraj Rangwala      Initial release.
   Jun 23 2023 Niraj Rangwala      Added TMU Connect/Disconnect task validation.
   Oct 10 2023 Catrina Nguyen      Removed TMU Connect/Disconnect task validation.
   Oct 23 2023 Gary Tellgren       Removed Digital Connect/Disconnect task validation.

   Supported Tester Model: DMDx with GX1 instrument
        Required HW: None
        Required Load Board Name: None
        Associated Adapter Board: my_bd
        Simulation Supported: Yes.

   APIs/Model interface Tested:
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
     - Global/System DeviceSetup tasks
           Delay

   Instructions: Execute GX1DeviceSetupEUT.ut from the command line.
                 There should be no error messages. All tests must pass.
