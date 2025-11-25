List each HUT in this directory separately in this file:

HUT's
-----
pd3xViDeviceSetupHUT.ut

   Purpose: Test the VI DeviceSetup support for PD3x PPMU.
   These are implemented in the file /vobs/idrivers/vi/pd3x/pd3xDeviceSetup.cpp.

   Owner: Catrina Nguyen
   Created: Aug. 1 2023

   History:
   Date:        Name          Description of change       
   ================================================
   Aug. 1 2023 Catrina Nguyen      Initial release.

   Supported Tester Model: DMDx with PD3x instrument.
        Required HW: PD3x board.

        Required Load Board Name: The DMDx 50 OHM Fixture Load Board (part # 650-6436) has the PD3x SQA Finger Board (part # 974-1841).
        This finger board has resistors connected to some channels and cable connections from
        the GX1 or DPIN96 channels to PD3x channels.

        Associated Adapter Board: my_lb
        
        Simulation Supported: Yes

   APIs/Model interface Tested:
       - VI DeviceSetup interface
             RemoveSupply,
             SetVoltage,
             MaxExpectedVoltage,
             MaxAllowedCurrent,
             MinAllowedCurrent,
             SetCurrent,
             MaxExpectedCurrent,
             MaxAllowedVoltage,
             MinAllowedVoltage
      
   Instructions: Run pd3xViDeviceSetupHUT.ut on tester.
                 There should be no error messages. All tests must pass.
