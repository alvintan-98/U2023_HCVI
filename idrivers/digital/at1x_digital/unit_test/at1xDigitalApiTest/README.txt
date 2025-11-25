EUT's
-----

1. at1xDigitalApiTestEUT.ut
   Purpose: Test all supported AT1x Digital APIs on DMDx-AT1x simulator, including defaults
   Owner:   Anatoly Yurtsev, Denise Nguyen
   Created: 07/10/2017

   History:
   Date:       Name     Description of change
   ================================================
   07/29/2017  dnguyen  Created

   Supported Tester Model: DMDx-AT1x simulator
        Required HW: None
        Required Load Board Name: None
        Associated Adapter Board: lb3
        Simulation Supported: Yes.
 
   API's Tests:
     Initialization
       DIGITAL.Initialize   
     Connect
       DIGITAL.Connect
       DIGITAL.Disconnect
       DIGITAL.GetConnectState
     Levels
       DIGITAL.GetClv
       DIGITAL.GetRlv
       DIGITAL.GetVih
       DIGITAL.GetVil
       DIGITAL.GetVol
       DIGITAL.GetVolHysteresis    
       DIGITAL.SetClv
       DIGITAL.SetRlv
       DIGITAL.SetVih
       DIGITAL.SetVil
       DIGITAL.SetVihVil
       DIGITAL.SetVol       
       DIGITAL.SetVohVol
     Modes
       DIGITAL.GetDriveMode
       DIGITAL.GetLoadMode
       DIGITAL.SetDriveMode
       DIGITAL.SetLoadMode                  
     Miscellaneous
       DIGITAL.GetConstraints
       DIGITAL.GetInvalidFloatValue
       DIGITAL.GetInvalidIntegerValue
       DIGITAL.GetTimeout
       DIGITAL.SetInvalidFloatValue
       DIGITAL.SetInvalidIntegerValue
       DIGITAL.SetTimeout
       
   Limitations: None

   Instructions: run at1xDigitalApiTestEUT.ut on simulator
     There should be no error messages. All tests must pass.

