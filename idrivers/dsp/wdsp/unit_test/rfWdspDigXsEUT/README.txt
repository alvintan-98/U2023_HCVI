
EUT's
-----
1. rfWdspDigXsEUT.ut

   Purpose: Test all supported WDSPx RF supported APIs on Pax testers, including defaults
   Owner:   Denise Nguyen
   Created: 08/07/2019

   History:
   Date:    Name       Description of change
   ================================================
   08/07/19 dnguyen  Created

   Supported Tester Model: provided unison_config file with Pax simulator
        Required HW: None
        Required Load Board Name: None
        Associated Adapter Board: my_lb
        Simulation Supported: Yes.

   Resolver Test:
     To verify the the RF API can talk to WDSP instrument
     APIs: 
        RF.DefineSetup()
        RF.ResolveSetup()
        RF.SelectSetup()
        RF.DeleteSetup()
        setupManager.displaySetup()
        setupManager.GetDIGPins()
   Positive Tests
   Limitations: None

   Instructions: run rfWdspDigXsEUT.ut on simulator
     There should be no error messages. All tests must pass including the negative tests


