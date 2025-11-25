List each HUT in this directory separately in this file:

HUT's
-----
cbitSduDeviceSetupHUT.ut

    Purpose: Tests the CBit Device Setup support for SDU.
	These are implemented in the files cbit_sdu_device_setup.cpp

    Owner: Kevin Wu
    Created: July 22, 2022

   History:
   Date:        Name               Description of change       
   ================================================
   Jul 22 2022  Kevin Wu           Initial release.

   Supported Tester Model: DMDx with SDU instrument
        Required HW: SDU board
        Required Load Board Name: None
        Associated Adapter Board: my_bd
        Simulation Supported: No.

   APIs/Model interface Tested:
     - CBit Device Setup interface

   Instructions:  Execute cbitSduDeviceSetupHUT.ut on tester.
     There should be no error messages. All tests must pass.
