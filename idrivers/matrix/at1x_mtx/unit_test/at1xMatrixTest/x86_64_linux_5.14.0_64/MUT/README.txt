
MUT's
-----
1. at1xMatrixTest.ut

   Purpose: Test functionality of AT1x MATRIX driver on DMDx testers
   Owner: Anatoly Yurtsev  
   Created: 07/29/2017

   History:
   Date:       Name      Description of change
   ================================================
   07/29/2017  ayurtsev  Created

   Supported Tester Model: DMDx testers
        Required HW: DMDx tester with one AT1x, one DPIN, and one VIS16 instruments in one of the following configurations:
                     AT1x in slot 16, DPIN in slot 13, and VIS16 in slot 11 
        
        Required Load Board Name: AT1X Jig on Osprey Fixture
        Assotiated adapter board: AT1x_DIGITAL_VI
        Simulation Supported: Yes.

   Test plan: pdeng.ltx.com/projects/Chopin_/3-Design/Software/AT1x_matrix_mut_test_plan.docx
   
   Tests:
        SwitchControlTest
        DcPassThroughTest           
        DigitalPassThroughTest
        
   AT1x API's used:
        MATRIX.Connect()
        MATRIX.Disconnect()
        TMU.Connect()
        TMU.Disconnect()
        VI.Connect()
        VI.Disconnect()
        DIGITAL.Connect()
        DIGITAL.Disconnect()
        DIGITAL.SetLoadMode()
        DIGITAL.SetDriveMode()
        DIGITAL.SetRlv()
        DIGITAL.SetClv()

   Instructions: run at1xMatrixTest.ut on DMDx tester
     There should be no error messages. All tests must pass.

