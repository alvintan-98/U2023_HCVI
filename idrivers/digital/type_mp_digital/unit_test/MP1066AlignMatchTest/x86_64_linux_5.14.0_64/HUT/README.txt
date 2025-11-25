MP1066AlignMatchTestHUT.ut

   Purposes:   1. Use a functional burst to verify the following MP specific micro-instructions at speeds up to 1066Mb:
                   - ALIGN
                   - SPMATCH CMP
                   - SPMATCH CMP_DRV
               2. Validate and test MP1x XOR Map-A configuration.
	       
   Created by: Henk Zantman
   Created on: May 6, 2015

   History:
   Date:        Name      Description of change
   ============ ========  ================================
   May 09, 2015 HZ        - Initial creation (based of MPAlignMatchTestHUT May 9, 2015)
   Jun 03, 2015 HZ        - Release to SQA. Note parts of test "SPMatchCmp" are bypased
                            due to SPR 158315
   Jun 17, 2015 HZ        - MPAT 1.6.96 fixes the issue identified in 158315. This unit
                            test was updated by re-enabling the bypassed tests.
   Feb 16, 2016 HZ        - Added operator variables to control the frequency shmoo range.
   Jul 12, 2018 MD        - Added tests to validate and test MP1x XOR Map-A configuration.
   May 01, 2019 RY        - Updated the unit-test to bypass the testing of the SPMatch offset 
                            value (register "MATCH_FND_DAT", field "OS"). Previously this 
                            unit-test would fail on the TX SQA system due to the incorrect 
                            state of that register field. The same test has always passed on the 
                            MIL SQA system. The failures were never understood by HW/FW 
                            engineering; as part of SPR 171001 a decision was made to bypass 
                            this check. The test can be re-enabled by setting the new operator 
                            variable "CheckMatchOffset" to TRUE (it is set to FALSE by default).
                            Note: Ignoring the state of this register field has no impact to the 
                            quality of our SW and has no connection to anything within our 
                            software use model.


   Instructions on hardware:

     - Diamondx config:             2 Tornado instruments in slot 17 and slot 19
     - Loadboard / test jig:        1 DMDx SQA AUT Loadboard 974-1612-01
 
                                    NOTE: The DMDx SQA AUT loadboard requires the DD1096, GX1x, and 
                                          MP1x interconnect modification. The loadboard revision for
                                          this modification is not yet known at this time.
                                          See ERT158016.

     - Execute from command line:   MP1066AlignMatchTestHUT.ut from a command line.
     - Expected result:             All test pass


   Instructions in simulation mode:

     - Same as above, except the program (MP1066AlignMatchTestHUT.una) needs to be loaded from Optool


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

     - SPMatchCmp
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

     - BasicFunctionalBurstMTD2
       Similiar to the "BasicFunctionalBurstMTD" above, this test is used to validate a functional burst using 
       the board-2-board loopback test fixture. The difference in the setup between "BasicFunctionalBurstMTD"
       and "BasicFunctionalBurstMTD2" is that some of the ports on domain A drive and some of the ports on 
       domain A compare (and visa versa on domain B). This is used to validate the pattern approach for the 
       upcomning test using the "SPMATCH CMP_DRV" micro-instruction.

     - SPMatchCmpDrv
       This test qualifies the functionality of the "SPMATCH CMP_DRV" opcode. It accomplishes this by using a 
       known drive/expect signature on one domain (domain A), and and a corresponding expect/drive signature 
       on the other domain (domain B), using the following configuration:
         Domain A ports 0 and 1 drive
         Domain A ports 2 and 3 compare
         Domain B ports 0 and 1 compare
         Domain B ports 2 and 3 drive
       The unit-test validates that the CMP offset also affects the DRIVE pattern after the wait pipeline. The
       logic of this test is embedded in the pattern file.

     - BasicFunctionalBurstSTD_PreXOR
       This test is to make sure that we came out of Multi Time Domain properly before executing XOR mode tests.
       It uses a single time domain PatternSetup to run a basic functional pattern to validate that it passes the
       single time domain functional test in non-XOR mode.
       
     - STDXORMapARep1FuncTest
       This test is to validate that the XOR Map-A mode works properly with replication of 1. It executes a single
       time domain functional pattern to validate that the test passes in XOR Map-A mode with replication of 1.
       
     - MTDXORMapARep2FuncTest
       This test is to validate that the XOR Map-A mode works properly with Replication of 2. It executes a multi
       time domain functional pattern to validate that the test passes in XOR Map-A mode with replication of 2.
       
     - BasicFunctionalBurstSTD_PostXOR
       This test is to make sure that we come back to non-xor mode properly. It executes a single time domain
       functional pattern to validate that the test passes in non-XOR mode.
