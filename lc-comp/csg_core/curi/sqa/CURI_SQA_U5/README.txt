CURI_SQA_U5
Requires: SIM/GPIB/TTL
Unison Release: U5.0.0+
Operating System: C6+
64-bit required? (when applicable): 64b
Configuration File: curi_conf.xml
Compile Directory/Makefile:  

==========================================================================================
DO NOT EDIT THE HEADER OF THIS FILE - The information is used by the run.py script
Any additions/modifications should go below this point!!!
==========================================================================================


Software Prerequisites 
----------------------
MIN. UNISON: U5 or above
MIN. CURI:   V113 or above
PHEMU: Need a tester or simulator box and phemu box that need to be connect via a GPIB cable.

Hardware Prerequisites 
----------------------
Simulator CPU or Tester
Phemu CPU

The SQA testing package contains the following:

CURI testing status.xlsx - A black template of the tests for CURI SQA.
	This template also includes the command line script to run to complete the specified task
	cells of the same color are covered by the same script option.

3. phemu sims
ns6000_gpib.sim - Used by phemu to test the "fullsites" equipmemt module
sqb_protocol.sim - Used by phemu to test the "sqb_protocol" equipmemt module
sqb_protocol_trans.sim - Used by phemu to test "sqb_protocol translate" equipment module

3 scripts:
curi_sqa_testing.sh - The main script to perform SQA tests
	To see all options: curi_sqa_testing.sh -h

test_curi_tests.sh - The sub script that performs "test_curi" based SQA tests.

faproc_tests.sh - The sub script that performs "BinChecker" based SQA tests.

PROCEDURE:

On the Simulator CPU or Tester
------------------------------
1) Copy the CURI_SQA.tgz file to a local directory (Example ~/unison)
2) untar the test
   # cd ~/unison
   # tar -xvzf CURI_SQA_U5.tgz
3) cd ~/unison/CURI_SQA_U5
   Set the CURI_CONFIGURATION_FILE environment variable to point to the correct curi_conf.xml file.  
   #Example => # setenv CURI_CONFIGURATION_FILE ~/u:nison/CURI_SQA_U5/curi_conf.xml

4) Run all "test_curi" tests without helgrind:
   # ./curi_sqa_testing.sh -c -f
   The script will provide instructions on setup and execution of all SQA tests.
   MAKE SURE TO USE the -sim <sim_name> option if running in simulation mode!!!

  NOTE: If the BinChecker library in this directory is not compiled causing errors to appear in ErrorTool, try using the BinChecker in the current Unison build instead.

  NOTE: Run: ./curi_sqa_testing.sh -h to see all possible options

A logfile sqa[_<curi_version>][_<tester_version>]-<date>.log will be generated each time the script is run
Extra data collected by the script, such as faproc.log data, will be stored
in the sub directory sqa[_<curi_version>][_<tester_version>]-<date>

All non-helgrind runs must complete without errors to be a pass.
helgrind runs may contain data race, lock violations etc in the data, if this is the case, 
then Engineeering should be contacted for review until SQA have the training to complete this phase.

