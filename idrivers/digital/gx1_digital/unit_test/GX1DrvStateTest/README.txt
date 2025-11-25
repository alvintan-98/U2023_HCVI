List each HUT and AUT in this directory separately in this file:

HUT's
-----
GX1DrvStateHUT.ut

	Purpose: Tested pin states API settings for running with pattern.
	These are implemented in the gx_digital_pin_states.cpp
	Pattern's pins works as DUP input(even pins) - driver mode ON, load mode OFF
	and as DUT output( odd pins) - driver mode OFF, load mode VTT, compare mode PATTERN
	
	Driver is set by SetDriverState API to LOW or HIGH state and pattern is run.
	For state HIGH:  patern vector values are Driver InputPins = 0, Comparator OutPins = H.
	For state LOW :  patern vector values are Driver InputPins = 1, Comparator OutPins = L.
	The driver and comparator pins have opposite values in the pattern, but driver state 
	is set by API to the comparator values.
	Test will be passed, because the driver state is not changed, when the first pattern
	vector is executed.
	
   Owner: Karen Sahakyan
   Created: June 4, 2014

   History:
   Date:        Name           Description of change       
   =================================================
   Jun  4 2014  Karen Sahakyan Initial release.
   Mar 03 2015  vkurkchi       Replace SetupEntryObject with UnitTestSetupObjects
   Apr 14 2015  KG             Updated .una file to use Standard cal
   01-21-2016   Niraj          Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).

   Supported Tester Model: DiamondX with GX1 instrument

        Required HW: 
                                                 
        Required Load Board Name: Stinger Odd/Even Loopback Adapter
        Associated Adapter Board: AutoConfig_SlotNSeg1Site1_48
        Simulation Supported: No
        

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        DIGITAL.SetDriveState
        DIGITAL.ReadCompareState


   Instructions: Execute GX1DrvStateHUT.ut from command line.

   Connectivity issue check:
       As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
       In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
       If the connection test passes, it will continue to run rest of the HUT tests as normal.
       If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
       The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
       Always report connection issue to hardware engineering and steps taken to resolve them.
