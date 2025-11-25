MTO_Validation Test
 
--------
Overview
--------
The intent of the MTO_Validate test program is to provide a DUT-less testcase
that verifies the modes and features of MTO using the tester to test itself,
either through the use of a loop-back board, such as the FVLB or FVLB2, or 
by using the comparator on a given pin to test itself. 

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

------------------------
SQA Running Instructions
------------------------

This program is required for every Pass of SQA and needs to be run on at least two testers. 
One with FX1 hardware (currently FX2 in Norwood or FX-Alpha 1 in Milpitas) and on a tester
with FX2 and FXHS Hardware (currentlty FX2 in Milpitas).

--- On FX2 in Norwood or FX-Alpha1 the following tests should be run:
    --Single Fail Test (w/ FVLB)
    --Non-32 Channel Test 

--- On FX2 in Milpitas the following tests should be run:
    -- Single Fail Test (w/ FVLB2)
    -- 32 Channel Test
    -- 32 Channel APG Address Test
    
note: instructions for running all tests located below    
    
All test on a Particular Tester need to Pass in order for the test to be marked as a Pass
in the SQA Spreadsheet. Datalogs should be checked for any misc. error messages.       

----------------------------------
INSTRUCTIONS FOR RUNNING THE TESTS
----------------------------------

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
