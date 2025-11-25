MPPatternLoadTestHUT.ut

   Purpose: Verify the MP Pattern Loader, VectorData, IOS Data and Micro-instructions.
   Owner:   Kui Gong
   Created: 3-2-2015

   History:
   Date:        Name    Description of change                   
   ================================================
   03-02-2015   KG      Initial release.

   Supported Tester Model: DMDx

        Required HW: Two MP1's in any slot
                                                 
        Required Load Board Name: Tornado Loopback Adapter
        Associated Adapter Board: AdapterBoard_MP1_slot0_slot1
        Simulation Supported: No

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs.  It also requires other header files to probe for
             the board type.)

        DIGITAL BURST CONTROL:
            DIGITAL.TestPattern();

   Instructions: Execute MPPatternLoadTestHUT.ut from command line.


