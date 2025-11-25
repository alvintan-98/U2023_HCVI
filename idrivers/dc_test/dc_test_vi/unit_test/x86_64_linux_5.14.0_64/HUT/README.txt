HUT's
-----
1. DCTestVIHUT.ut

   Purpose: Test the DCTEST APIs for the dc_test_vi driver on tester.
   			Note that the test of the defaults, the negative test, and
            the support for all underlying VI drivers are performed in the EUT.
            An application program runnable in simulator mode exists for
            testing of the pin type and levels object support as well as all
            permutations of compulsory and mandatory arguments.
            The HUT focuses only on the interaction of the DCTEST driver with 
            the dpin_ppmu driver which is sufficient to cover the reading of
            actual results which is the only thing that the EUT and the AUT
            cannot cover.
            
   Owner:   Todor Petrov
   Created: 03/31/2010

   History:
   Date:    Name     Description of change
   ================================================
   08/17/16 tlamson  Updated .una file to use Standard cal
   06/19/13 jmosley  Verfified working with new UDIG Syntax.
   03/08/12 tpetrov  Added a 100us settling delay to parallel measurements 
   					 because they were failing intermittently on DMDx through 
                     the adapter. No such thing was observed on DMD.
   10/07/11 stang    Added support for Phoenix tester 
   04/27/10 jabbate  Added QA Framework Automation Support
   03/31/10 tpetrov  Created

   Supported Tester Models: D10, Phoenix, simulator
   Required Load Board: D10:  PPMU jig (389-7148-00) installed on any digital slot.
                        DMDx: PPMU_Fixture (650-6433)
   Associated Adapter Board(s): using "dmd_lb"

   Channels, pins, pin groups, and resistor values:

     Pins        Unison 	  Resistor
     			 Channels	  Values
     ---------------------------------
     pin1        0, 6		 324   to ground
     pin2        1, 7		 750k  to ground
     pin3        2, 34       4.7k  to ground
     pin4        3, 35       56.2k to ground

     PinGroups   Pins
     -------------------------------
     my_pins 	 pin1+pin2+pin3+pin4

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
   	 Run DCTestVIHUT.ut on tester or simulator. All tests must pass.

AUT's
-----
	Will be submitted once a Makefile example becomes available.


