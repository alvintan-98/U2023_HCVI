
MUT's
-----
1. at1xDigitalTest.ut

   Purpose: Test all functionalities of AT1x Digital on DMDx testers
   Owner: Anatoly Yurtsev  
   Created: 07/28/2017

   History:
   Date:       Name     Description of change
   ================================================
   07/28/2017  dnguyen  Created

   Supported Tester Model: DMDx testers
        Required HW: DMDx tester with one AT1x, one DPIN, and one VIS16 instruments in one of the following configurations:
                     AT1x in slot 16, DPIN in slot 13, and VIS16 in slot 11

        Required Load Board Name: AT1X Jig on Osprey Fixture
        Assotiated adapter board: AT1x_DIGITAL_VI
        Simulation Supported: Yes.
   
   Test plan: pdeng.ltx.com/projects/Chopin_/3-Design/Software/AT1x_digital_mut_test_plan.docx

   Tests:
        CanLoadTest:
        LinDriverTest:
        LinReceiverTest:
   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/diag/DIGITAL.h

     Pin Modes
       DIGITAL.SetDriveMode
       DIGITAL.GetDriveMode
       DIGITAL.GetLoadMode
       DIGITAL.SetLoadMode
     Levels
       DIGITAL.SetVih
       DIGITAL.GetVih
       DIGITAL.SetVil
       DIGITAL.GetVil
       DIGITAL.SetVihVil
       DIGITAL.SetVol
       DIGITAL.GetVol
       DIGITAL.SetClv
       DIGITAL.GetClv
       DIGITAL.SetRlv
       DIGITAL.GetRlv
     Connect
       DIGITAL.Connect
       DIGITAL.Disconnect
     Miscellaneous
       DIGITAL.Initialize

   Instructions: run at1xDigitalTest.ut on DMDx tester
     There should be no error messages. All tests must pass.

   
