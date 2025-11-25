CURI_DRIVERS_SQA_GPIB
Requires: GPIB
Unison Release: U5.0.0+
Operating System: C6+
64-bit required? (when applicable):   
Configuration File: curi_conf.xml
Compile Directory/Makefile:  

==========================================================================================
DO NOT EDIT THE HEADER OF THIS FILE - The information is used by the run.py script
Any additions/modifications should go below this point!!!
==========================================================================================


Software Prerequisites 
----------------------
MIN. CURI:   V120 or above built for unison
PHEMU: Need a tester or simulator box and phemu box that need to be connect via a GPIB cable.
Use UTL.SJ20170223 or later unison build for phemu and the phemu sims.


Hardware Prerequisites 
----------------------
Simulator CPU or Tester
Phemu CPU

ca-sqa-curi2 is setup with 2 gpib cards in loopback configuration for gpib testing on one workstation.
ca-sqa-curi3 is setup with 2 gpib cards in loopback configuration for gpib testing on one workstation.
ca-sqa-curi2 is connected to ca-sqa-curi3 with a serial NULL Modem cable for rs232 testing.
Use ca-sqa-curi3 to run test_curi and ca-sqa-curi2 to run phemu for rs232 testing.

The SQA testing package contains the following:

2 scripts:
curi_sqa_driver_testing.sh - The main script to perform SQA equipment driver tests.
	To see all options: curi_sqa_gpib_testing.sh -h
	This script calls test_curi_tests_gpib.sh - The sub script that performs "test_curi" based SQA tests for gpib equipment drivers.
	This script calls test_curi_tests_rs232.sh - The sub script that performs "test_curi" based SQA tests for serial equipment drivers.

compare_files.sh - The script that compares the generated log file against a gold file and determines PASS/FAIL status.

gold_files directory - contains a gold file for gpib logs and rs232 logs.

curi_conf.xml - The curi_conf.xml file to be used when testing CURI.
The environment variable CURI_CONFIGURATION_FILE is set by the scripts so this curi_conf.xml file is automatically used.

PROCEDURE:

On the phemu CPU 
------------------------------
1) set_os to  UTL.SJ20170222 or later.
2) cd /ltx/apps_support/ph_emulator


On the Simulator CPU or Tester
------------------------------
1) Copy the CURI_SQA_DRIVERS.tgz file to a local directory (Example ~/unison)
2) untar the test
   # cd ~/unison
   # tar -xvzf CURI_SQA.tgz
3) cd ~/unison/CURI_SQA_DRIVERS
4) Run all "test_curi" tests for GPIB:
   #./curi_sqa_driver_testing.sh -g
5) Run compare_files.sh against the generated log file:
   #./compare_files qa_gpib_gold.log sqa_gpib_jpanopul_CURI_166474_unison-20170217_120729.log
   
   
   The script will provide instructions on setup and execution of all SQA tests.

A logfile sqa[_<curi_version>]-<date>.log will be generated each time the script is run.


NOTES FOR RUNNING GPIB TESTS

1) Sometimes the aetrium_55v8 test will not complete. If it runs for a abnormally long time then
kill phemu and restart it.  This should allow the test to complete. 

2) Sometimes the tel_P8 test will fail comparison due a site missing and the coordinates being off.
If this occurs then rerun the tel_P8 manually by using the test_curi command and phemu command 
given in the log file.
Manually compare the tel_P8 output with what is in the gold file.
