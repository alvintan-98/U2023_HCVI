Nighthawk Clock HUT ReadMe
-----
Test Name: TestNHClockHUT.ut

   Purpose: Test Clock APIs on X-series DIGHR
   Owner:   Brian Joss
   Created: May 6, 2013

   History:
   Date:    Name     Description of change
   ================================================
   05/16/13 kbasque  Created
   05/20/14 bjoss    Updated to use Clock driver API

Supported Testers:
            Diamond with Nighthawk
            DiamondX with Nighthawk
            Nighthawk single brick standalone configuration

Required HW: 
            Nighthawk

Required Loadboard:
    Diamond:  Nighthawk Interconnect Loadboard 974-1553-00
    DiamondX: Nighthawk Interconnect Loadboard 974-1554-00
    
    Nighthawk Standalone (bench test):
    Nighthawk I/O connections must be made as follows:
        LCRF_CLK : DIGNH_1
        AWGNH_1  : DIGNH_2
        AWGNH_2  : DIGNH_4
        RFNH_1   : RFNH_2
        RFNH_3   : RFNH_4

Simulator Supported:  No

   API's Tested:

    CLOCK.Connect(nhclkPinML);
    CLOCK.Set (nhclkPinML, setfreqM1D, setmodeM1D, setlevelM1D);
    CLOCK.Disconnect(nhclkPinML);
    CLOCK.GetFrequency(nhclkPinML);
    CLOCK.GetLevel(nhclkPinML);

Instructions: run TestNHClockHUT.ut on tester
    Install specified loadboard, or connect Nighthawk I/O as decribed in Loadboard section.
    Excecute the test program. At the command line prompt enter: TestNHClockHUT.ut
    All tests should pass and no errors should be reported.

