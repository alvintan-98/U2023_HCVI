List each HUT in this directory separately in this file:

HUT's
-----
Gx1PpmuDeviceSetupHUT.ut

   Purpose: Test the VI DeviceSetup support for GX1 PPMU.
   These are implemented in the file gx1_ppmu_device_setup.cpp

   Owner: Kevin Wu
   Created: Aug. 19, 2022

   History:
   Date:        Name          Description of change       
   ================================================
   Aug. 19 2022 Kevin Wu      Initial release.
   Sep. 28 2022 Abby Cheng    Add LoadBoard info.

   Supported Tester Model: DMDx with GX1 instrument.
        Required HW: GX1 board.
        Required Load Board Name: PPMU Fixture (650-6433-00) which has DMDx GX1 PPMU JIG (PN# 974-1718) installed
        Associated Adapter Board: my_lb
        Simulation Supported: Yes

   APIs/Model interface Tested:
     - VI DeviceSetup interface
      
   Instructions: run Gx1PpmuDeviceSetupHUT.ut on tester
     There should be no error messages. All tests must pass.
