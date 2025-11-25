List each HUT in this directory separately in this file:

HUT's
-----
viDPS1xDeviceSetupHUT.ut

   Purpose: Test all VI APIs on Diamondx DPS1x, including defaults
   created: 30/08/2022

   History:
   Date:        Name               Description of change       
   ================================================
   Aug  30 2022 YT Huang           Initial release.
   Sep  22 2022 Abby Cheng         Revise loadboard info.
   Oct  06 2022 YT Huang           Add stability test.

   Supported Tester Model: DMDx with DPS1x instrument
        Required HW: DPS1x on slot 7
        Required Load Board Name: ODD/EVEN Fixture (650-6437-00) which has DPS1x FUT JIG (PN# 979-1707-00) installed on slot 7
        Associated Adapter Board: my_lb
        Simulation Supported: Yes.

   APIs/Model interface Tested:
     - Digital Device Setup interface

   Instructions:  Run viDPS1xDeviceSetupHUT.ut on tester
     There should be no error messages. All tests must pass.

   Added stability test to make sure VI.SetMeasureIRange() has enough post delay to get stable measurement results.
   This issue needs HW/FW's investigation to find root cause.
