List each HUT in this directory separately in this file:

HUT's
-----
viDPS16DeviceSetupHUT.ut

   Purpose: Test all VI APIs on Diamondx DPS16, including defaults
   created: 07/09/2022

   History:
   Date:        Name               Description of change       
   ================================================
   Sep  07 2022 YT Huang           Initial release.
   Sep  22 2022 Abby Cheng         Revise loadboard info.

   Supported Tester Model: DMDx with DPS16 instrument
        Required HW: DPS16 on slot 10 
        Required Load Board Name: PPMU Fixture (650-6433-00) which has VIS16/DPS16 MEASURE JIG (PN# 974-1648-00) installed on slot 10
        Associated Adapter Board: my_lb
        Simulation Supported: Yes.

   APIs/Model interface Tested:
     - Digital Device Setup interface

   Instructions:  Run viDPS16DeviceSetupHUT.ut on tester
     There should be no error messages. All tests must pass.
