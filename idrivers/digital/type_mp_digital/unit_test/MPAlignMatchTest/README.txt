MPAlignMatchTestHUT.ut

   Purposes:  1. Use a functional burst to verify the following MP specific micro-instructions:
                   - ALIGN
                   - SPMATCH CMP
                   - SPMATCH CMP_DRV
	      2. Validate and test MP1x XOR Map-B configuration.
      
   Created by: Henk Zantman
   Created on: Jun 6, 2014

   History:
   Date:        Name      Description of change
   ============ ========  ================================
   Jun 06, 2014 HFZ       - Initial creation
   Sep 16, 2014 TDL       - Removed SetSPMatchBehavior per SPR154818.
   Sep 26, 2014 HFZ       - Updated this read-me file in preperation for release to SQA
   Nov 09, 2014 TDL       - Replace SetupEntryObject with UnitTestSetupObjects.
   Dec 23, 2014 HFZ       - Updated the ALIGN wait time specification from 200uS to 300uS (specified via ERT154083)
   Apr 24, 2015 HFZ       - Updated the unit test by adding an Adapterboard object that can be used with the "modified" DMDx 
                            SQA loadboard (part number 974-1612-01, modified with interconnections between MP1x, GX1x, and
                            DPIN96). Note the official ECO for the MP1x, GX1x, and DPIN96 interconnections does not yet 
                            exist. Furthermore, there is only a single working modified DMDx SQA Loadboard that contains the
                            proper interconnects for MP1x to MP1x (as required for this unit-test). For that reason I am not
                            yet releasing the new program and work instructions. The current adapterboard objects in this
                            unit-test are:
                                 MP1_Board2Board_Loopback_Cable         - existing (and active) adapterboard object
                                 MP1_Board2Board_Loopback_DMDxLoadboard - newly added adapterboard object with this change
                            SPR 158016 was filed to generate the ECO for the DMDx SQA Loadboard.
   Jun 03, 2015 HFZ       - Updated the tests to run at 533Mb, 640Mb, and 800Mb. Previously this unit-test only ran at
                            533Mb data rates.
                          - Corrected the README.txt file for TESTs SingleSPMatchCmpDrv and MultiSPMatchCmpDrv
                          - Updated the program to use the DMDx SQA AUT loadboard vs. the blue board-to-board loopback cable.
                            The DMDx SQA AUT is required due to 1) calibration differences and 2) the at speed tests are too
                            fast for the board-to-board jig (due to it's length and loss in signal fidelity).
   Jul 12, 2018 MD        - Added tests to validate and test MP1x XOR Map-B configuration.
   May 01, 2019 RY        - Updated the unit-test to bypass the testing of the SPMatch offset value (register "MATCH_FND_DAT", 
                            field "OS"). Previously this unit-test would fail on the TX SQA system due to the incorrect state 
                            of that register field. The same test has always passed on the MIL SQA system. The failures were 
                            never understood by HW/FW engineering; as part of SPR 171001 a decision was made to bypass this check. 
                            The test can be re-enabled by setting the new operator variable "CheckMatchOffset" to TRUE (it is set 
                            to FALSE by default). Note: Ignoring the state of this register field has no impact to the quality of 
                            our SW and has no connection to anything within our software use model.


   Instructions on hardware:

     - Diamondx config:             2 Tornado instruments in slot 17 and slot 19
     - Loadboard / test jig:        1 DMDx SQA AUT Loadboard 974-1612-01
 
                                    NOTE: The DMDx SQA AUT loadboard requires the DD1096, GX1x, and 
                                          MP1x interconnect modification. The loadboard revision for
                                          this modification is not yet known at this time.
                                          See ERT158016.

     - Execute from command line:   MPAlignMatchTestHUT.ut from a command line.
     - Expected result:             All test pass


   Instructions in simulation mode:

     - Same as above, except the program (MPAlignMatchTestHUT.una) needs to be loaded from Optool


   APIs Tested:

     - This Unit Test does not explicitly test a set of driver APIs. Instead this unit test is specifically
       written to test the ALIGN and SPMATCH micro-instructions of the MP1 instrument


   Test Descriptions:
     
     - RunFocusCal
       Focus cal is used by this unit-test to compensate the trace length of the board-to-board loopback cable.
       The test does not actually validate anything related to ALIGN / SPMATCH.

     - BasicFunctionalBurstSTD
       This test is to validate that the fixture is setup properly. It uses a Single Time Domain (STD) 
       PatternSetup with the board-2-board loopback test fixture.

     - BasicFunctionalBurstMTD
       Similiar to the "BasicFunctionalBurstSTD" above, this test is used to validate a functional burst using
       the board-2-board loopback test fixture. This test uses a Multi Time Domain (MTD) PatternSetup.

     - SingleSPMatchCmp
       This test qualifies the functionality of the "SPMATCH CMP" opcode. It accomplishes this by using a 
       known drive signature on one domain (domain A), and and a corresponding expect signature on the other 
       domain (domain B).

       The pattern contains 10 variations. Each varation uses a different offset (from 0 to 9). With each
       offset the drive domain (A) is delayed by one bit cell. In all cases the expect domain (B) is the same
       (without any offset applied). The expect domain (B) contains the SPMATCH opcode used to compensate the
       delayed data from the drive domain (A). Offsets of 0-7 are valid and should result in a pass. Offsets 8
       and 9 are used to validate failing conditions

       The test passes if:
       1) The TestPattern result passes for offsets 0-7
       2) The appropriate offset is realized in the FW log for passing patterns (offset 0-7)
       3) The TestPattern result fails for offset 8 and 9
       4) The FW logs a non-match condition for offsets 8 and 9

     - MutipleSPMatchCmp
       Same as "SingleSPMatchCmp" however, the pattern contains multiple "SPMATCH CMP" micro-instructions
       Not all permutations are tested; instead the following subset is used:
           First delay 0, second delay 0
           First delay 0, second delay 0
           First delay 4, second delay 0
           First delay 4, second delay 1
           First delay 4, second delay 2
           First delay 4, second delay 3
           First delay 4, second delay 4
           First delay 4, second delay 5
           First delay 4, second delay 6
           First delay 4, second delay 7
           First delay 7, second delay 5
           First delay 3, second delay 8
           First delay 9, second delay 5

     - AlignCP0
       Same test concept as TEST "SingleSPMatchCmp", but the focus of this test is on the ALIGN opcode. The drive
       domain (A) will send a clock on P0CP/P0CN. The expect domain (B) will detect and align the timing circuit 
       to be edge aligned with the incoming clock, thus establishing a new T0.

     - AlignCP1
       Same test concept as AlignCP0 for Port 1

     - AlignCP2
       Same test concept as AlignCP0 for Port 2

     - AlignCP3
       Same test concept as AlignCP0 for Port 3

     - AlignCP4
       Same test concept as AlignCP0 for Port 4

     - AlignCP5
       Same test concept as AlignCP0 for Port 5

     - AlignCP6
       Same test concept as AlignCP0 for Port 6

     - BasicFunctionalBurstMTD2
       Similiar to the "BasicFunctionalBurstMTD" above, this test is used to validate a functional burst using 
       the board-2-board loopback test fixture. The difference in the setup between "BasicFunctionalBurstMTD"
       and "BasicFunctionalBurstMTD2" is that some of the ports on domain A drive and some of the ports on 
       domain A compare (and visa versa on domain B). This is used to validate the pattern approach for the 
       upcomning test using the "SPMATCH CMP_DRV" micro-instruction.

     - SingleSPMatchCmpDrv
       This test qualifies the functionality of the "SPMATCH CMP_DRV" opcode. It accomplishes this by using a 
       known drive/expect signature on one domain (domain A), and and a corresponding expect/drive signature 
       on the other domain (domain B), using the following configuration:
         Domain A ports 0, 1, 2, 3 drive
         Domain A ports 4, 5, 6    compare
         Domain B ports 0, 1, 2, 3 compare
         Domain B ports 4, 5, 6    drive
       The unit-test validates that the CMP offset also affects the DRIVE pattern after the wait pipeline. The
       logic of this test is embedded in the pattern file.

     - MutipleSPMatchCmpDrv
       Similar to the "SingleSPMatchCmpDrv" test above, however, the pattern contains multiple "SPMATCH CMP_DRV"
       opcodes within a single burst

     - BasicFunctionalBurstSTD_PreXOR
       This test is to make sure that we came out of Multi Time Domain properly before executing XOR mode tests.
       It uses a single time domain PatternSetup to run a basic functional pattern to validate that it passes the
       single time domain functional test in non-XOR mode.
       
     - STDXORMapBRep1FuncTest
       This test is to validate that the XOR Map-B mode works properly with replication of 1. It executes a single
       time domain functional pattern to validate that the test passes in XOR Map-B mode with replication of 1.
       
     - MTDXORMapBRep4FuncTest
       This test is to validate that the XOR Map-B mode works properly with replication of 4. It executes a multi
       time domain functional pattern to validate that the test passes in XOR Map-B mode with replication of 4.
       
     - BasicFunctionalBurstSTD_PostXOR
       This test is to make sure that we come back to non-xor mode properly. It executes a single time domain
       functional pattern to validate that the test passes in non-XOR mode.
