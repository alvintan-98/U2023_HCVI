HUT's
-----
1. DCTestMixHUT.ut

   Purpose: Test the DCTEST APIs for the dc_test_mix driver on tester.
            An application program runnable in simulator mode exists for
            testing of the pin type and levels object support as well as all
            permutations of compulsory and mandatory arguments.
            The HUT focuses only on the interaction of the DCTEST driver with 
            the FX ppmu drivers which is what is not covered in other DCTest UTs.
            
   Owner:   Todor Petrov
   Created: 03/10/2011

   History:
   Date:    Name     Description of change
   ================================================
   04/13/11 tpetrov  Added CPMU tests.
   03/10/11 tpetrov  Created

   Supported Tester Models: X series, simulator
   Required Load Board: One instance of the FVLB board.
   Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups, and resistor values:

     Pins        Unison 	
     			 Channels	
     -----------------------
     pin1        0, 1		
     pin2        2, 3		
     pin3        16, 17  
     pin4        18, 19  

     PinGroups   Pins
     -------------------------------
     my_test_pins pin1+pin2
     my_load_pins pin3+pin4

   APIs tested:
     DCTEST.Setup
     DCTEST.Measure
     DCTEST.GetInfo
     DCTEST.GetLowLimits
     DCTEST.GetHighLimits
     
   Other APIs used and somewhat tested:  
     VI.Connect
     VI.Disconnect
     VI.Gate
     VI.ForceV
     VI.ForceI
     VI.SetMeasureIRange
     VI.SetMeasureVRange
     VI.SetClampsI
     VI.SetClampsV
     DIGITAL.Connect
     DIGITAL.Disconnect
     DIGITAL.SetDriveMode
     DIGITAL.SetLoadMode
     DIGITAL.SetVihVil
     
   Limitations:
     None.

   Instructions:
   	 Run DCTestMixHUT.ut on a tester with FX1 in slot 16 and again 
     on a tester with FX2 in slot 16.



