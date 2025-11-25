MTO_Validate Test Descriptions

History
------------------------------------------------------------
2009-07-21 tlamson and glmurray. Initial release
2009-07-30 tlamson. Update RPT command in pattern files that 
	   were one shy of reaching the last address.
	   Update README.txt to explain epc warning and errors
	   for Check_Fails_4x4y4z_SVM.evo.	   
2009-08-19 tlamson. Add Subflow OnStart32ChannelApgAddrMode 
	   and Adapterboard FVLB2_32CH_4s_05 to test 32 channel
	   APG address restriction that if channels N and N+512 
	   are both used for APG, then they must be connected 
	   to the same DUT pin across sites."
	   Updated exception notes for spr 126178.
2009-10-22 tlamson. glmurray and hzantman. Replaced MTO_Validatation.eva 
	   with one file with shared statements and separate 
	   eva files for each OnStart flow:
	   - MTO_Common.evo
	   - 32ChannelApgAddrMode.eva
	   - 32ChannelMode.eva
	   - Non32ChannelMode.eva
	   - SingleFailTests.eva
2009-11-20 tlamson. Removed FVLB2_32CH_4s_05 from the 32 Channel Test.

Overview
--------
The intent of the MTO_Validate test program is to provide a DUT-less testcase
that verifies the modes and features of MTO using the tester to test itself,
either through the use of a loop-back board, such as the FVLB, or by using the
comparator on a given pin to test itself. 

The tests included fall into the following groups:
- Tester and interface hardware verification
- APG address generation 
- APG data generation 
- MTO failure logging, capture, and compression
- Microflow event functionality

There are 4 test programs to be run by the user depending on the tests to be executed.
Each one is a combination of the tests listed above.
- 32ChannelApgAddrMode.eva
- 32ChannelMode.eva
- Non32ChannelMode.eva
- SingleFailTests.eva

Note: These tests are not designed to run in simulation mode.

-------------------------------------
INSTRUCTIONS FOR RUNNING THE TESTS
-------------------------------------

-----------------------------
32 Channel APG Address Test 
-----------------------------

Perform this test with the following adapter:

- FVLB2_32CH_4s_05

* Install the FVLB2 load board on the tester.
* cd to the directory containing the test program.
* Run launcher and load the test program 32ChannelApgAddrMode.eva.
* In Optool select Start.
* The program should run to completion and the bintool 
  should show Pass_Memtest for all 4 loaded sites.

-----------------------
32 Channel Test
-----------------------

Perform this test with the following adapters:

- FVLB2_16CH_4s_01
- FVLB2_16CH_4s_02
- FVLB2_32CH_4s_01
- FVLB2_32CH_4s_02
- FVLB2_32CH_4s_03
- FVLB2_32CH_4s_04

* Install the FVLB2 load board on the tester.
* cd to the directory containing the test program (this is required since
  the program uses a relative path to find the GOLDEN_BITMAPS directory)
* Run launcher and load the test program 32ChannelMode.eva.
* Set Datalog on (this is required for the multi-site workaround described below)
* In Optool select Start. The program should run to completion and the bintool 
  should show Pass_Memtest for all 4 loaded sites.
* Work-around for this release to verify that all sites work correctly: 
  - Save the datalog with a name associated with this Adapterboard e.g. 
    datalog_FVLB2_16CH_4s_01.txt
  - At the command line enter UTILS/sitediff <datalogname>.
    This will create 4 files named site1.txt through site4.txt.
  - Use the UNIX diff tool or a text editor to verify that the
    different loaded sites have the same data (no differences other than the 
    site number)
  - In Dataviewer select Edit/Clear text in preparation for the next adapter.
  - This work-around is being addressed in SPR 126087 "Output_bitmap microflow 
    event does not provide format string for unique file name per site."

-----------------------
Non-32 Channel Test
-----------------------

Perform this test with the following adapter:

- FVLB_4S_01

* Install the FVLB load board on the tester.
* cd to the directory containing the test program (this is required since
  the program uses a relative path to find the GOLDEN_BITMAPS directory)
* Run launcher and load the test program Non32ChannelMode.eva.
* Set Datalog on (this is required for the multi-site workaround described below)
* In Optool select Start. The program should run to completion and the bintool 
  should show Pass_Memtest for all 4 loaded sites.
* Work-around for this release to verify that all sites work correctly: 
  - Save the datalog with a name associated with this Adapterboard e.g. 
    datalog_FVLB_4s_01.txt.
  - At the command line enter UTILS/sitediff <datalogname>.
    This will create 4 files named site1.txt through site4.txt.
  - Use the UNIX diff tool or a text editor to verify that the
    different loaded sites have the same data (no differences other than the 
    site number)
  - This work-around is being addressed in SPR 126087 "Output_bitmap microflow 
    event does not provide format string for unique file name per site."

-----------------------
Single Fail Tests
-----------------------

Perform this test with either one of the following adapters:

- FVLB_4S_01       (if using FVLB loadboard)
- FVLB2_16CH_4s_01 (if using FVLB2 loadboard)

* Install the FVLB (or FVLB2) load board on the tester.
* cd to the directory containing the test program(this is required since
  the program uses a relative path to find the GOLDEN_BITMAPS directory).
* Run launcher and load the test program SingleFailTests.eva.
* In Optool select Start. The program should run to completion (after ~8 minutes)
  and the bintool should show Pass_Memtest for all 4 loaded sites and dataviewer should 
  display the following:

     Starting Single Fails Tests loop
     Ended loop of 10000 counts
     Ended loop of 10000 counts
     Ended loop of 10000 counts
     Ended loop of 10000 counts

---------------------
ENGINEERING NOTES
---------------------

Detailed Descriptions
---------------------
* Tester and Interface Hardware Verification *
- Test: Continuity  Major ID: 1000000
  - Verifies fundamental functionality of the drivers and comparators, and installation
    of the correct Adapterboard on the test head. 
- Test: QuickCheck  Major ID: 2000000
  - Verifies the functionality of CPM and DPM with simple patterns that exercise each
    of the drivers and comparators, looking for basic functionality and the correct 
    pin-to-pin connections.
    - Subtest: QuickCPM  Test ID: 2000001
    - Subtest: QuickDPM  Test ID: 2010001

* APG Address Generation *
- Test: APGAddrGenSVM  MajorID: 3000000
  - Exercises the address generation capabilities of the APG in SVM mode, using normal 
    digital pattern comparators and expect data to verify that addresses are generated 
    correctly. 
    - Subtest: AddrTest_16x_16y  Test ID: 3000001
      - Verifies address generation for X/Y memory descriptors
    - Subtest: AddrTest_8x_8y_8z  Test ID: 3010001
      - Verifies address generation for X/Y/Z memory descriptors
- Test: APGAddrGenDVM  MajorID: 4000000
  - Exercises the address generation capabilities of the APG in DVM mode, using normal 
    digital pattern comparators and expect data to verify that addresses are generated 
    correctly. 
    - Subtest: AddrTest_16x_16y  Test ID: 4000001
      - Verifies address generation for X/Y memory descriptors
    - Subtest: AddrTest_8x_8y_8z  Test ID: 4010001
      - Verifies address generation for X/Y/Z memory descriptors

* APG Data Generation *
- Test: APGDataGenSVM  Major ID: 5000000
  - Exercised the data generation capabilities of the APG in SVM mode, using normal
    digital pattern comparators and expect data to verify that addresses are generated
    correctly.
    - Subtest: DataTest_8x_8y_16d  Test ID: 5000001
      - Verifies data generation for the D data generator
    - Subtest: DataTest_8x_8y_16e  Test ID: 5010001
      - Verifies data generation for the E data generator
    - Subtest: DataTest_8x_8y_16f  Test ID: 5020001
      - Verifies data generation for the F data generator
    - Subtest: DataTest_8x_8y_16g  Test ID: 5030001
      - Verifies data generation for the G data generator
    - Subtest: DataTest_8x_8y_4d8e4g  Test ID: 5040001
      - Verifies data generation for the D, E, and G data generators
- Test: APGDataGenDVM  Major ID: 6000000
  - Exercised the data generation capabilities of the APG in DVM mode, using normal
    digital pattern comparators and expect data to verify that addresses are generated
    correctly.
    - Subtest: DataTest_8x_8y_16d  Test ID: 6000001
      - Verifies data generation for the D data generator
    - Subtest: DataTest_8x_8y_16e  Test ID: 6010001
      - Verifies data generation for the E data generator
    - Subtest: DataTest_8x_8y_16f  Test ID: 6020001
      - Verifies data generation for the F data generator
    - Subtest: DataTest_8x_8y_16g  Test ID: 6030001
      - Verifies data generation for the G data generator
    - Subtest: DataTest_8x_8y_4d8e4g  Test ID: 6040001
      - Verifies data generation for the D, E, and G data generators

* MTO Failure Logging, Capture, and Compression *
  - These tests use a selection of patterns and memory descriptors to induce failures
    at the extremes of the APG address space to test the row/column logging capabilities
    and a variety of sparse failures through the address space to verify the sparse
    logging capabilities. Because of the potentially large sizes of maximum sized
    address spaces and the associated large data structures to store the fail data,
    the maximum sized address space is limited to a single axis at a time through
    the use of different patterns and memory descriptors.

  - There is one test SingleFailTests.eva that is designed to run a memory test thousands
    of times in order to see if a pattern with a single failure is ever missed. The tests
    for this flow are described at the end of this section. An Opvar "Single_fail_loop_count"
    is provided to control the number of executed tests.

  - In order to exercise the different compression capabilities of the failure 
    collection routines, the same patterns are compiled with a range of different 
    memory descriptors, each choosing a different set of 'Q' pins. These patterns are
    executed in different pattern sequences and test objects to segregate the tests,
    based on the number of Q pins, and the use of SVM and DVM. The resultant bitmaps
    are saved to files in /tmp and then compared against 'golden' copies of the bitmaps
    stored in GOLDEN_BITMAPS subdirectory in the test program directory. This save and
    comparison of the files is done in the Check_* tests.
    
  - To facilitate the initial generation of the golden bitmap files, an OpVar is provided
    to bypass the differences comparison of the generated bitmaps with those in the golden
    directory. The OpVar provided for this feature is Bypass_bitmap_diff. In order to 
    ensure that test system validation is not attempted with the bitmap validation 
    bypassed, a failure is induced at the end of the test program, if this OpVar is 
    enabled.
    In order to create this set of golden bitmap files, set theBypass_bitmap_diff OpVar
    to TRUE and execute the test program. Upon completion of this execution, the Bin
    should be to Bypass_Diff_OpVar_Set and all of the bitmap files should have been
    created in the /tmp directory. In the test program working directory, create a
    subdirectory named GOLDEN_BITMAPS and copy /tmp/*.bitmap to this new subdirectory.
    Notes: 
      1) The bitmap objects and files are shared between the SVM and DVM versions of 
         the tests. Since the creation of 'golden' bitmaps is performed from the latest
         test execution, the content of the bitmap files will represent the DVM pattern
         execution. Since the output from the SVM and DVM versions of the test are 
         expected to be identical, this should not cause a problem.
      2) The created bitmap files are only as good as the ability of the software to 
         capture failures, and should be manually checked before release to SQA.

    - Test: SVM_4x4y4z_Fails  Major ID: 7000000
      - The 4X/4Y/4Z patterns use a small memory descriptor to test the cases described
        above. The intent of these patterns is to provide a managable testcase for use
        when debugging problems. Another difference between the 4X/4Y/4Z patterns is that
        the patterns exercise the entire address space encompasses by the memory descriptor
        in the generation of passing and failing data.
      - Subtest: AllPass  Test ID: 7000001  Expect: PASS
        - Verifies the all pass case of executing the patterns.
      - Subtest: RowYMinZMin  Test ID: 7010001  Expect: FAIL
        - Generates a row (X) failure with the Y and Z addresses set to minimum (0).
      - Subtest: RowYMaxZMax  Test ID: 7020001  Expect: FAIL
        - Generates a row (X) failure with the Y and Z addresses set to maximum (15).
      - Subtest: ColXMinZMin  Test ID: 7030001  Expect: FAIL
        - Generates a column (Y) failure with the X and Z addresses set to minimum (0).
      - Subtest: ColXMaxZMax  Test ID: 7040001  Expect: FAIL
        - Generates a column (Y) failure with the X and Z addresses set to maximum (15).
      - Subtest: PageXMinYMin  Test ID: 7050001  Expect: FAIL
        - Generates a page (Z) failure with the X and Y addresses set to minimum (0).
      - Subtest: PageXMaxYMax  Test ID: 7060001  Expect: FAIL
        - Generates a page (Z) failure with the X and Y addresses set to maximum (15).
      - Subtest: Catastrophic  Test ID: 7070001  Expect: FAIL
        - Generates an all-cell failure across the entire address space.

    - Test: Check_4x4y4z_Bitmaps  Major ID: 8000000
      - This test saves the generated bitmaps to the /tmp directory and then compares
        these saved files with a 'golden' copy of the same bitmap in the GOLDEN_BITMAPS
        subdirectory using the unix 'diff' command. Because of the use of the diff 
        command to perform the bitmap comparison, identified differences in bitmap files
        will appear in the Dataviewer, however, they will not be in a standard datalog
        output format. Failing results will cause premature termination of the test 
        program and will result in binning failures into the Fail_BitmapValidation bin.
      - Subtest: SaveBitmaps Test ID: 8000001  Expect: PASS
        - Saves bitmap files to /tmp directory
      - Subtest: DiffBitmaps  Test ID: 8010001  Expect: PASS
        - Compares bitmap files to golden versions in GOLDEN_BITMAPS directory

    - Test: DVM_4x4y4z_Fails  Major ID: 9000000
      - The subtests, test IDs, and expected result used in the DVM version of the 
        test are identical to those used in the SVM_4x4y4z_Fails version of the test, 
        with the exception that the Major ID is 9000000 rather than 7000000. As a 
        result, the Test IDs for the subtests all begin with '9' instead of '7'.
        Note: All of the columns in this test are disabled in FX2 32 channel mode.

    - Test: Check_4x4y4z_Bitmaps  Major ID: 10000000
      - The subtests, test IDs, and expected result in this test are identical to those
        in the Check_4x4y4z_Bitmaps test following the SVM_4x4y4z_Fails test, with the
        exception that the Major ID is 10000000 rather than 8000000. As a result, the 
        Test IDs for the subtests all begin with '10' instead of '8'.

    - Test: SVM_1Q_Fails  Major ID: 11000000
      - The 1Q patterns use five different memory descriptors to exercise the addresses
        and induce failures at the extremes of the address spaces. The memory descriptors
        include 16X/4Y/2Z, 4X/16Y,2Z, 4X/4Y/4Z, 16X/4Y, and 4X/16Y.

      - Subtest: RowYMinZMin  Test ID: 11010001  Expect: FAIL  MemDesc: 16X/4Y/2Z
        - Generates a row (X) failure with the Y and Z addresses set to minimum (0).
      - Subtest: RowYMaxZMax  Test ID: 11020001  Expect: FAIL  MemDesc: 16X/4Y/2Z
        - Generates a row (X) failure with the Y and Z addresses set to maximum (15,3).
      - Subtest: ColXMinZMin  Test ID: 11030001  Expect: FAIL  MemDesc: 4X/16Y/2Z
        - Generates a column (Y) failure with the X and Z addresses set to minimum (0).
      - Subtest: ColXMaxZMax  Test ID: 11040001  Expect: FAIL  MemDesc: 4X/16Y/2Z
        - Generates a column (Y) failure with the X and Z addresses set to maximum (15,3).
      - Subtest: PageXMinYMin  Test ID: 11050001  Expect: FAIL  MemDesc: 4X/4Y/8Z
        - Generates a page (Z) failure with the X and Y addresses set to minimum (0).
      - Subtest: PageXMaxYMax  Test ID: 11060001  Expect: FAIL  MemDesc: 4X/4Y/8Z
        - Generates a page (Z) failure with the X and Y addresses set to maximum (15,15).
      - Subtest: SparseFails  Test ID: 11070001  Expect: FAIL  MemDesc: 4X/4Y/8Z
        - Generates a variety of sparse failures.
      - Subtest: RowYMin  Test ID: 11080001  Expect: FAIL  MemDesc: 16X/4Y
        - Generates a row (X) failure with the Y addresses set to minimum (0).
      - Subtest: RowYMax  Test ID: 11090001  Expect: FAIL  MemDesc: 16X/4Y
        - Generates a row (X) failure with the Y addresses set to maximum (15).
      - Subtest: ColXMin  Test ID: 11100001  Expect: FAIL  MemDesc: 4X/16Y
        - Generates a column (Y) failure with the X addresses set to minimum (0).
      - Subtest: ColXMax  Test ID: 11110001  Expect: FAIL  MemDesc: 4X/16Y
        - Generates a column (Y) failure with the X addresses set to maximum (15).
      - Subtest: SparseXY  Test ID: 11120001  Expect: FAIL  MemDesc: 16X/4Y
        - Generates a variety of sparse failures.

    - Test: Check_1Q_Bitmaps  Major ID: 12000000
      - This test saves the generated bitmaps to the /tmp directory and then compares
        these saved files with a 'golden' copy of the same bitmap in the GOLDEN_BITMAPS
        subdirectory using the unix 'diff' command. Because of the use of the diff 
        command to perform the bitmap comparison, identified differences in bitmap files
        will appear in the Dataviewer, however, they will not be in a standard datalog
        output format. Failing results will cause premature termination of the test 
        program and will result in binning failures into the Fail_BitmapValidation bin.
      - Subtest: SaveBitmaps Test ID: 12000001  Expect: PASS
        - Saves bitmap files to /tmp directory
      - Subtest: DiffBitmaps  Test ID: 12010001  Expect: PASS
        - Compares bitmap files to golden versions in GOLDEN_BITMAPS directory

    - Test: DVM_1Q_Fails  Major ID: 13000000
      - The subtests, test IDs, and expected result used in the DVM version of the 
        test are identical to those used in the SVM_1Q_Fails version of the test, 
        with the exception that the Major ID is 13000000 rather than 11000000. As a 
        result, the Test IDs for the subtests all begin with '13' instead of '11'.

    - Test: Check_1Q_Bitmaps  Major ID: 14000000
      - The subtests, test IDs, and expected result in this test are identical to those
        in the Check_4x4y4z_Bitmaps test following the SVM_1Q_Fails test, with the
        exception that the Major ID is 14000000 rather than 12000000. As a result, the 
        Test IDs for the subtests all begin with '14' instead of '12'.

    - The SVM, DVM,and Check tests for the 2Q, 8Q, 9Q, 16Q, 17Q, and 32Q versions of 
      the patterns are identical to their 1Q counterparts, except for the test numbering.
      In all cases, the only change to the Test IDs are in the Major ID component. The
      Major IDs for these tests are as follows:
 
      Test Name           Major ID
      ------------------  --------
      SVM_2Q_Fails        15000000
      Check_2Q_Bitmaps    16000000
      DVM_2Q_Fails        17000000
      Check_2Q_Bitmaps    18000000
      SVM_8Q_Fails        19000000
      Check_8Q_Bitmaps    20000000
      DVM_8Q_Fails        21000000
      Check_8Q_Bitmaps    22000000
      SVM_9Q_Fails        23000000
      Check_9Q_Bitmaps    24000000
      DVM_9Q_Fails        25000000
      Check_9Q_Bitmaps    26000000
      SVM_16Q_Fails       27000000
      Check_16Q_Bitmaps   28000000
      DVM_16Q_Fails       29000000
      Check_16Q_Bitmaps   30000000
      SVM_17Q_Fails       31000000
      Check_17Q_Bitmaps   32000000
      DVM_1Q_Fails        33000000
      Check_17Q_Bitmaps   34000000
      SVM_32Q_Fails       35000000
      Check_32Q_Bitmaps   36000000
      DVM_32Q_Fails       37000000
      Check_32Q_Bitmaps   38000000

* MTO Single Failure Logging, Capture *

    The following tests are part of the OnStartSingleFail subflow
    and use the 4X/4Y/4Z pattern.

    Note: The DVM tests are identical to the SVM tests except that 
          they are by-passed when running in 32 channel mode since the 
	  Z address is only supported in SVM in 32 channel mode.

    - Test: InitLoop Major ID: 39000000
      - Initialize the loop counter to 0 and display entry 
	message "Starting Single Fails Tests loop"
    
    - Test: SVM_SingleFail Major ID: 40000000
      - Subtest: AllPass  Test ID: 40000001  Expect: PASS
	- Verifies the all pass case of executing the 4X/4Y/4Z pattern.
      - Subtest: SingleFail  Test ID: 40010001  Expect: FAIL
	- Generates a single failure at X=5,Y=11,Z=3 in the 4X/4Y/4Z pattern.

    - Test: PrintFailsSVM Major ID: 45000000
      - Checks the SingleFail_4x4y4z_BM bitmap and prints the loop count 
	and number of fails if the number of fails is not exactly 1.

    - Test: DVM_SingleFail Major ID: 43000000    
      - Subtest: AllPass  Test ID: 43000001  Expect: PASS
	- Verifies the all pass case of executing the 4X/4Y/4Z pattern.
      - Subtest: SingleFail  Test ID: 43010001  Expect: FAIL
	- Generates a single failure at X=5,Y=11,Z=3 in the 4X/4Y/4Z pattern.

    - Test: PrintFailsDVM Major ID: 46000000
      - Checks the SingleFail_4x4y4z_BM bitmap and prints the loop count 
	and number of fails if the number of fails is not exactly 1.

    - Test: CheckLoop Major ID: 44000000
      - Increments the loop counter and exits with message 
	"Ended loop of <Single_fail_loop_count> counts" when done.

* Microflow Event Functionality *
  - Test: VerifyMicroflowEvents  Major ID: 39000000
    - This test exercises the Bitmap_inject_fails, Bitmap_clear_fails, and 
      Bitmap_accumulate_fails Microflow events. Since these events are simply interfaces
      to services in the underlying Bitmap objects, and those objects and services are
      verified using the ART tests for the object, the tests included here do a simple 
      verification of functionality for each of the events.
      - Subtest: CheckAccumulate  Test ID: 3905011
        - Checks the number of failures in the source bitmap
      - Subtest: CheckAccumulate  Test ID: 3905012
        - Checks the number of failures in the target bitmap  
      - Subtest: CheckAccumulate  Test ID: 3905013
        - Checks the number of failures in the source bitmap
      - Subtest: CheckAccumulate  Test ID: 3905014
        - Checks the number of failures in the target bitmap

Test Program Subflows
-------------------------------
* 32ChannelApgAddrMode.eva
  - HardwareChecks
  - APGAddrTests

* 32ChannelMode.eva
  - HardwareChecks
  - SimpleBitmaptests
  - FailCompressionTests
  - Misctests

* Non32ChannelMode.eva
  - HardwareChecks
  - APGAddrTests
  - APGDataTests
  - SimpleBitmaptests
  - FailCompressionTests
  - Misctests

* SingleFailTests.eva
  - HardwareChecks
  - InitLoop
  - SVM_SingleFail
  - PrintFailsSVM
  - DVM_SingleFail
  - PrintFailsDVM

---------------------------
Adapter Boards

Note: The test program parses the Adapter board name for the string "32CH" (case sensitive)
to bypass tests that are not supported in 32 channel mode. Be sure to add these characters
to any new adapter board that uses pins 512 or greater.

------------
FVLB ADAPTER
------------

Note: Pin APG_A_<i> is routed to pin APG_B_<i+16>

Adapter             Description: FVLB with simple ordering
----------------    ---------------------------------------------------------------------------------------
FVLB_4S_01	    Site 1 APG 0-15: Channels   0 -  31 APG 16:31: Channels  32 -  62 (pecs  0 -  3)
		    Site 2 APG 0-15: Channels  64 -  95 APG 16:31: Channels  96 - 126 (pecs  4 -  7)
		    Site 3 APG 0-15: Channels 128 - 159 APG 16:31: Channels 160 - 190 (pecs  8 - 11)
		    Site 4 APG 0-15: Channels 192 - 223 APG 16:31: Channels 224 - 254 (pecs 12 - 15)
		    MemLog Channel 63

--------------
FVLB2 ADAPTERS
--------------

Note: Pin APG_A_<i> is routed to pin APG_B_<i+8>

Adapter             Description: FVLB2 16 channel with FX pins and simple ordering
----------------    ---------------------------------------------------------------------------------------
FVLB2_16CH_4s_01    Site 1 APG 0-15: Channels    0 -   31 APG 16:31: Channels    32 -   62 (pecs  0 -  3)
		    Site 2 APG 0-15: Channels   64 -   95 APG 16:31: Channels    96 -  126 (pecs  4 -  7)
		    Site 3 APG 0-15: Channels  128 -  159 APG 16:31: Channels   160 -  190 (pecs  8 - 11)
		    Site 4 APG 0-15: Channels  192 -  223 APG 16:31: Channels   224 -  254 (pecs 12 - 15)
		    MemLog Channel 63

Adapter             Description: FVLB2 16 channel with FX and HS pins
----------------    ---------------------------------------------------------------------------------------
FVLB2_16CH_4s_02    Site 1 APG 0-15: Channels    0 -   31 APG 16:31: Channels    32 -    62 (pecs  0 -  3)
		    Site 2 APG 0-15: Channels HS64 - HS95 APG 16:31: Channels  HS96 - HS126 (pecs  4 -  7)
		    Site 3 APG 0-15: Channels  128 -  159 APG 16:31: Channels   160 -   190 (pecs  8 - 11)
		    Site 4 APG 0-15: Channels  192 -  223 APG 16:31: Channels   224 -   254 (pecs 12 - 15)
		    MemLog Channel 63

Adapter             Description: FVLB2 32 channel with FX pins and simple ordering
----------------    ---------------------------------------------------------------------------------------
FVLB2_32CH_4s_01    Site 1 APG 0-15: Channels    0 -   31 APG 16:31: Channels   512 -  542 (pecs  0, 1)
		    Site 2 APG 0-15: Channels   32 -   63 APG 16:31: Channels   544 -  574 (pecs  2, 3)
		    Site 3 APG 0-15: Channels   64 -   95 APG 16:31: Channels   576 -  606 (pecs  4, 5)
		    Site 4 APG 0-15: Channels   96 -  127 APG 16:31: Channels   608 -  638 (pecs  6, 7)
		    MemLog Channel 543

Adapter             Description: FVLB2 32 channel. Skips some patgen pins and reverses some pin orders.
----------------    ---------------------------------------------------------------------------------------
FVLB2_32CH_4s_02    Site 1 APG 0-15: Channels    0 -   63 APG 16:31: Channels   544 -  542 (pecs  0 -  3 ) 
		    Site 2 APG 0-15: Channels   64 -  127 APG 16:31: Channels   608 -  574 (pecs  4 -  7 )
		    Site 3 APG 0-15: Channels  128 -  191 APG 16:31: Channels   672 -  606 (pecs  8 - 11 )
		    Site 4 APG 0-15: Channels  192 -  255 APG 16:31: Channels   736 -  638 (pecs 12 - 15 )
		    MemLog Channel 543

Adapter             Description: FVLB2 A Mix of 16 channel, 32 channel, and HS pins
----------------    ---------------------------------------------------------------------------------------
FVLB2_32CH_4s_03    Site 1 APG 0-15: Channels    0 -    31 APG 16:31: Channels  512 -   542 (pecs 0, 1)
		    Site 2 APG 0-15: Channels   32 -    63 APG 16:31: Channels  544 -   574 (pecs 2, 3)
		    Site 3 APG 0-15: Channels   64 -    95 APG 16:31: Channels   96 -   126 (pecs 4 - 7)
		    Site 4 APG 0-15: Channels HS64 -  HS95 APG 16:31: Channels HS96 - HS126 (pecs 4 - 7 HS)
		    MemLog Channel 543

Adapter             Description: FVLB2 A Mix of 16 channel, 32 channel, HS pins that uses HS MemLog pin
----------------    ---------------------------------------------------------------------------------------
FVLB2_32CH_4s_04    Site 1 APG 0-15: Channels    0 -    31 APG 16:31: Channels  512 -  542 (pecs 0, 1)
		    Site 2 APG 0-15: Channels   32 -    63 APG 16:31: Channels  544 -  574 (pecs 2, 3)
		    Site 3 APG 0-15: Channels  128 -   159 APG 16:31: Channels  576 -  606 (pecs 8, 9)
		    Site 4 APG 0-15: Channels HS64 - HS126 APG 16:31: Channels  608 -  638 (pecs 4 - 7 HS)
		    MemLog Channel HS127

Adapter             Description: FVLB2 32 channel w/ chans N and N+512 connected to same DUT pin across sites (default)
----------------    ---------------------------------------------------------------------------------------
FVLB2_32CH_4s_05    Site 1 APG 0-15: Channels    0 -   31 APG 16:31: Channels    32 -   62 (pecs  0 - 3)
		    Site 2 APG 0-15: Channels  512 -  543 APG 16:31: Channels   544 -  575 (pecs  0 - 3)
		    Site 3 APG 0-15: Channels   64 -   95 APG 16:31: Channels    96 -  126 (pecs  4 - 7)
		    Site 4 APG 0-15: Channels  576 -  599 APG 16:31: Channels   608 -  638 (pecs  4 - 7)
		    MemLog Channel 127

---------------------------------------
Notes for 32 Channel APG Address Test
---------------------------------------

- If an adapterboard is selected that does not conform to the 32 channel 
  APG Address restrictions then an error message simlar to the following will appear:

     << __ERROR 1:_____________________________________

     Flow_: MTOFlow, SubFlowInstance: OnStart32ChannelApgAddrMode_0,
     SubFlowInstance: APGAddrTests_0, FlowNodeInstance ID: 4000000,
     Test: APGAddrGenSVM, Test Method: Ftest, Column: AddrTest_16x_16y (0),
     Thread: AddrCheck_16x_16y_SVM, MemoryDescriptor: Mem_16x16y

     Unable to resolve Memory Descriptor Mem_16x16y. 
     The channel assignments for this Memory Descriptor have violated the 
     APG pattern execution rules for FX2 in 32 channel mode. 
     In this mode, if channels N and N+512 are used for APG then those 
     channels must be assigned to the same DUT pin across sites.
     See transcript for additional details.

  The datalog log will display additional details similar to the following:

    Unable to resolve Memory Descriptor Mem_16x16y for channel pair(s) N and N+512.

    The following pins are in error: 

      Lower Channel Pin           Site  Channel   Upper Channel Pin           Site  Channel 
      --------------------------  ----  -------   --------------------------  ----  ------- 
      APG_A_00                       1        0   APG_A_16                       1      512
      APG_A_01                       1        1   APG_A_17                       1      513

---------------------------------------
Notes for Single Fail Tests
---------------------------------------

- This test was designed specifically for problems similar to 
  those described in SPR 125940 "FX1 REGCAP MTO is inconsistent" 
  The goal is to see if we ever miss a single failure.

- If the test fails then dataviewer will display something similar to
    the following:

     Starting Single Fails Tests loop
     Index: 0 SVM Fails: 12
     Index: 0 DVM Fails: 0
     Index: 1 SVM Fails: 99
     Index: 1 DVM Fails: 3
     Index: 2 SVM Fails: 0
     Index: 2 DVM Fails: 7
     Ended loop of 10000 counts
     Ended loop of 10000 counts
     Ended loop of 10000 counts
     Ended loop of 10000 counts

- An Operator Variable Single_fail_loop_count is provided to control the number
  of executions.

- The execution time in minutes is approximately 0.0007 * Single_fail_loop_count
  e.g. Single_fail_loop_count = 50000 will result in an execution time = 35 minutes

-----------------------
Misc. Notes
-----------------------

- If using a target prior to R15.4.X.-20090720 then care must be taken to avoid using 
  adapter boards that skip a site due to un-available resources as described 
  in SPR 126178 "P6: Skipped site -> glibc detected corrupted double-linked list."

- Note: If the values in the generated bitmap do not match those in the 
  GOLDEN_BITMAPS directory then Dataviewer will display the output of the 
  UNIX diff command similar to the following:

    1d0
    < Y0:X0-X15:Z0:D0 
    \ No newline at end of file
    1d0
    < Y0:X0-X15:Z0:D1 
    \ No newline at end of file

- Note: If re-compiling the patterns using the epc command then be aware
  that compression errors and warnings are expected for pattern
  Check_Fails_4x4y4z_SVM. This pattern was designed to be used for
  SVM only and corrections to make it work for DVM were left out
  intentionally. All other patterns should compile without warnings 
  or errors.
