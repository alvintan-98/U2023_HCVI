MTD_MP1_GX1_MatchLoopKapHUT.ut

   Purpose: Tests Diamondx Match, Loops and KeepAlive functions.

   Owner:   Kalai Karuppaiyan
   Created: 05-07-2015

   History:
   Date:        Name                 Description of change                   
   ==========================================================================
   05-07-2015   Kalai Karuppaiyan    Initial release.

   Supported Tester         : DiamondX
   Required Hardware        : One GX1 in Slot_12, Two MP1 in Slot_17, Slot_19
   Required Load Board Name : DMDx Native AUT (974-1612-01)
   Associated Adapter Board : AB_MTD_MP1_GX1_InterConnect
   Simulation Supported     : Yes

   Instructions: 
        Install above mentioned adapter board.
        Execute *.ut from command line.
        If loading from OperatorTool (or for simulator testing), pre-compile the pattern by executing $ upc -c *.una

        Note:  The patterns in the test programs meet Loop/Match Pipeline requirements for 800MHz.  
               The default Shmoo period range is 1.875nS(533MHz) to 1.25nS(800MHz).  
               Changing range to any faster period will need recalculation, otherwise user will get "Frame/Match Length violation" errors.

               The default setup runs all tests only once with relaxed period of 533MHz.  When this HUT is used for FW Qualification,
               it is recommended to update following Operator Variables
               RUN_Shmoo_TESTS = FALSE <---> TRUE
               NUM_RUNS = 1 <---> user preference
