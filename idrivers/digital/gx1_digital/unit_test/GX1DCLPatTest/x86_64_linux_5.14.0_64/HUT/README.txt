List each HUT and AUT in this directory separately in this file:

HUT's
-----
1  GX1DCLPatTestHUT.ut

        Purpose: Tested pin modes API settings for running with pattern.
        These are implemented in the gx_digital_pin_modes.cpp
        Pattern's pins works as DUP input(even pins) - driver mode ON, load mode OFF
        and as DUT output( odd pins) - driver mode OFF, load mode VTT, compare mode PATTERN,MASK

   Owner: Karen Sahakyan
   Created: June 4, 2014

   History:
   Date:         Name           Description of change
   ==================================================
   June  4, 2014 Karen Sahakyan Initial release.
   Mar  03, 2015 vkurkchi       Replace SetupEntryObject with UnitTestSetupObjects
   Apr  14, 2015 KG             Updated .una file to use Standard cal

   Supported Tester Model: DiamondX with GX1 instrument

        Required HW:

        Required Load Board Name: Stinger Odd/Even Loopback Adapter
        Associated Adapter Board: AutoConfig_SlotNSeg1Site1_48
        Simulation Supported: No

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        DIGITAL.SetDriveMode(inPins1, DIGITAL_DRV_MODE_ON);
        DIGITAL.SetLoadMode(inPins1, DIGITAL_LD_MODE_OFF);
        DIGITAL.SetDriveMode(outPins1, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode(outPins1, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetCompareMode(outPins1, DIGITAL_CMP_MODE_PATTERN);
        DIGITAL.SetCompareMode(outPins1, DIGITAL_CMP_MODE_MASK);

   Instructions: Execute GX1DCLPatTestHUT.ut from command line.

   Connectivity issue check:
       As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
       In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
       If the connection test passes, it will continue to run rest of the HUT tests as normal.
       If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
       The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
       Always report connection issue to hardware engineering and steps taken to resolve them.
