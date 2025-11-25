HUT's
-----
1. TetsDighrClockHUT.ut

   Purpose: Test Clock APIs on X-series DIGHR
   Owner:   
   Created: 

   History:
   Date:    Name     Description of change
   ================================================
   05/16/13 kbasque  Created

   Supported Tester: X-series  LX/MX/EX, and Phoenix
   Required HW: AWGHR[1..2], DIGHR[1..2] and OVI[1..2]
   Simulator Supported:  No
   Supported Tester Models: 
   Required Load Board:  None


   API's Tested:

       DSP.Connect
       DSP.GetConnectState
       DSP.Disconnect
       DSP.SetOutputClock
       DSP.GetOutputClockMode
       DSP.GetOutputClockFrequency

    Negative Tests SW only

Instructions: run TetsDighrClockHUT.ut on tester
    There should be no error messages. All tests must pass.
    HUT mainly tests functionality of output clock.  Most of validation and other verification
    of clock syntaxes and their overridden methods are (to be) tested in the EUT.

