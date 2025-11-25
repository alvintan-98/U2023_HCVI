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
   08/17/16 tlamson  Updated .una file to use Standard cal
   04/13/11 tpetrov  Added CPMU tests.
   03/10/11 tpetrov  Created
   08/04/16 ayurtsev Udated to use the FVLB2 loadbaord instead of the FVLB loadbaord(ERT 163079)
   03/15/17 tlamson  Moved required instruments from "Instructions" to "Required HW" 
                     Changed required instruments from "FX1, FX2, or FXHV in slot 16" to "FX1 or FX2 in slot 16"
                     Removed comment "Note: This test never passed on FXHV"

   Supported Tester Models: X series, simulator
   Required HW: FX1 or FX2 in slot 16
   Required Load Board: One instance of the FVLB2 board.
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
     Run DCTestMixHUT.ut from command line and verify no error messages

-----

2. DCTestMixHSHUT.ut

   Purpose: Test the DCTEST APIs for the dc_test_mix driver using FXHS instrument on tester.
            An application program runnable in simulator mode exists for
            testing of the pin type and levels object support as well as all
            permutations of compulsory and mandatory arguments.
            The HUT focuses only on the interaction of the DCTEST driver with 
            the FXHS ppmu driver which is what is not covered in other DCTest UTs.
            
   Owner:   Jim Mosley
   Created: 10/24/2012

   History:
   Date:    Name     Description of change
   ================================================
   08/17/16 tlamson   Updated .una file to use Standard cal
   10/24/12 jimosley  Created
   03/15/17 tlamson   Moved required instruments from "Instructions" to "Required HW" 
                      Changed required instruments from "FXHS in slot 14" to "FXHS in any slot"

   Supported Tester Models: X series, simulator
   Required HW: FXHS in any slot
   Required Load Board: One instance of the FVLB2 board
   Associated Adapter Board(s): using "my_lb_slot16"

   Channels, pins, pin groups, and resistor values:

     Pins        Unison
                 Channels
     -----------------------
     pin1        HS64, HS65
     pin2        HS66, HS67
     pin3        HS72, HS73
     pin4        HS74, HS75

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
    Run DCTestMixHSHUT.ut from command line and verify no error messages



