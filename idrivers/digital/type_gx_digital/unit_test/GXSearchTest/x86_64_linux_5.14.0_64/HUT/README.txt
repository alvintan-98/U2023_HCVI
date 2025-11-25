List each HUT and AUT in this directory separately in this file:

HUT's
-----
 GXSearchTestHUT.ut

   Purpose: Tests the UTL API driver implementations for Stinger GX1 that are listed in the Search section
            of the Digital Syntax Reference.

   Owner: Denise Nguyen

   History:
   Date:       Name           Description of change                   
   ================================================
   06/20/14    Denise Nguyen  Created
   04/14/15    KG             Updated .una file to use Standard cal
   01/21/16    Niraj          Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).

   Supported Tester Model: Stinger GX1 instruments

        Required HW: One GX1 in any slot.  Site 1: pins 0-7.  Site 2: pins8-16.

        Required Load Board Name: Stinger Odd/Even Loopback Adapter

        Simulation Supported: No 

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        DIGITAL SEARCH:
            DIGITAL.SetupSearch(Pins, Parameter, Minimum, Maximum)
            DIGITAL.SetupSearch(Pins, Parameter, Minimum, Maximum, BurstName)
            DIGITAL.ExecuteSearchStep(BurstName, Value)
            DIGITAL.ExecuteSearch(Pins, AxisObject, BurstName, Algorithm)
            DIGITAL.ReadSearchResult(Result, SimulatedValue)
            DIGITAL.ReadSearchAllPass(Result, SimulatedValue)
            DIGITAL.ReadSearchLastPass(Result, SimulatedValue)
            DIGITAL.RestoreSearchParam()

   Instructions: Execute GXSearchTestHUT.ut from command line.

   Connectivity issue check:
       As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
       In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
       If the connection test passes, it will continue to run rest of the HUT tests as normal.
       If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
       The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
       Always report connection issue to hardware engineering and steps taken to resolve them.
