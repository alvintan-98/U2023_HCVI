List each HUT in this directory separately in this file:

HUT's
-----
GX1DeviceSetupHUT.ut

    Purpose: Tests the DIGITAL Device Setup support for GX1x.
	These are implemented in the files gx1_digital_device_setup.cpp

    Owner: Kevin Wu
    Created: June 12, 2022

   History:
   Date:        Name               Description of change       
   ================================================
   Jun  12 2022 Kevin Wu           Initial release.
   Jul  31 2022 Abby Cheng         Add DeviceSetup PinMode&State HUT.
   Aug  15 2022 Abby Cheng         Add DeviceSetup Pattern HUT.
   Jul  26 2023 Niraj Rangwala     Added TEST(MeasureFrequencyByCount) for ConnectToTMU, DisconnectFromTMU tasks.
   Oct  10 2023 Catrina Nguyen     Removed TEST(MeasureFrequencyByCount) for ConnectToTMU, DisconnectFromTMU tasks.
   Oct  23 2023 Gary Tellgren      Removed DeviceSetup Connect/Disconnect tests.

   Supported Tester Model: DMDx with GX1 instrument
        Required HW: GX1 board.
        Required Load Board Name: Stinger Odd/Even Loopback Adapter
        Associated Adapter Board: my_bd
        Simulation Supported: Yes.

   APIs/Model interface Tested:
     - Digital DeviceSetup Levels tasks
           Vol, Voh
           Vil, Vih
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

   Instructions: Execute GX1DeviceSetupHUT.ut on tester.
                 There should be no error messages. All tests must pass.
