
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. MP1MiscTestHUT.ut

   Purpose: Test all digital APIs on Diamondx MP1 DCL, including defaults
   Owner:   mmkhitar
   Created: 01/28/13

   History:
   Date:    Name     Description of change
   ================================================
   08/17/16 tlamson  Updated .una file to use Standard cal
   04/14/15 KG       Updated .una file to use Standard cal
   02/06/15 PNK	     With input from development, removed couple items from API's Tested list.
                     They were not being tested here.
   01/28/13 mmkhitar Created

   Supported Tester: Phoenix
   Required HW: MP1 on any slot but the una must be updated accordingly

   Supported Tester Models: DMDx
   Required Load Board: No Loadboard
     Associated Adapter Board(s): using "my_bd"

   Channels, pins, and pin groups

     Pins                                 Unison Channels
     --------------------------------------------------------------------------------
     pin1                                 0,4,14
     pin2                                 1,5,15
     pin3                                 2,12,16
     pin4                                 3,13,17
     clkp                                 10,22,34
     clkn                                 11,23,35

     PinGroups         Pins
     --------------------------------------------------------------------------------
     pinGroup1         "pin1+pin2+pin3+pin4"
     pinGroup2         "pin1+pin2+pin3"
     allDig            "pin1+pin2+pin3+pin4"
     allClk            "clkp+clkn"
     allPins           "allClk+allDig"

   API's Tested:
     Connect
       DIGITAL.Connect
       DIGITAL.Disconnect
       DIGITAL.GetConnectState
     Levels
       DIGITAL.SetVih
       DIGITAL.SetVil
       DIGITAL.SetVihVil
       DIGITAL.SetVoh
       DIGITAL.SetVol
       DIGITAL.SetVohVol
       DIGITAL.SetVref
       DIGITAL.SetIoh()
       DIGITAL.SetIol()
       DIGITAL.SetIohIol()
       DIGITAL.SetVch()
       DIGITAL.SetVcl()
       DIGITAL.GetVih
       DIGITAL.GetVil
       DIGITAL.GetVoh
       DIGITAL.GetVol
       DIGITAL.GetVref
       DIGITAL.GetIoh
       DIGITAL.GetIol
       DIGITAL.GetVch
       DIGITAL.GetVcl

     Mode
       DIGITAL.SetDriveMode
       DIGITAL.SetCompareMode
       DIGITAL.SetLoadMode
       
     State
       DIGITAL.SetDriveState
       DIGITAL.ReadCompareState
       DIGITAL.TestCompareState
       DIGITAL.TestCompareStateSequential
       DIGITAL.GetDriveState
     Miscellaneous
       DIGITAL.GetConstraints
       DIGITAL.Initialize
       

   Limitations:

   Instructions: run MP1MiscTestHUT.ut on tester
     There should be no error messages. All tests must pass.


AUT's
-----
None
