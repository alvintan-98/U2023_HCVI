List each MUT and AUT in this directory separately in this file:

MUT's
-----
1. UcstMUT.ut

   Purpose: Test all UCST APIs on Diamondx UCST, including defaults
   Owner:   David Lam
   Created: 06/09/2015

   History:
   Date:    Name     Description of change
   ================================================
   07/01/2018 dnguyen  Separate MUT and EUT

   Supported Tester Model: provided unison_config file with DMDx-UCST simulator
        Required HW: None
        Required Load Board Name: None
        Associated Adapter Board: None
        Simulation Supported: Yes.

   Notes: To optimize the SQA MUT testing time, some API's that are not
     required to test on hardware are tested in EUT (UcstEUTLib.cpp)
     in the following tests:
     - NegativeTests

   API's Tested:
     Initialization
       UCST.Initialize
     HvMode
       UCST.SetHvMode
       UCST.DisableHvMode
       UCST.GetHvMode
       UCST.ReadHvState
     Level
       UCST.SetHvLevel
       UCST.GetHvLevel
     Trigger
       UCST.ConnectTrigger
       UCST.DisconnectTrigger
       UCST.GetTrigger

   Instructions:
     upc -c UcstEUT.una
     run UcstEUT.ut
     There will be errors generated and compare with golden file UcstEUT.err. All tests must pass.
