
List each HUT and EUT in this directory separately in this file:

EUT's
-----
1. cbitSduDeviceSetupEUT.ut

   Purpose: Test the Cbit Device Setup support for SDU.
   These are implemented in the file cbit_sdu_device_setup.cpp

   Owner: Kevin Wu
   Created: 07/22/2022

   History:
   Date:      Name       Description of change
   ================================================
   07/22/2022 Kevin Wu   Initial release.

   Supported Tester Model: DMDx
   Required HW: None
   Required Load Board Name: None
   Associated Adapter Board: my_lb
   Simulation Supported: Yes

   APIs/Model interface Tested:
     - CBit Device Setup interface
     
   Instructions: run cbitSduDeviceSetupEUT.ut from the command line.
     There should be no error messages. All tests must pass.
