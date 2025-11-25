AMS_EG4080_GPIB_CENTOS6_SQA
Requires: GPIB
Unison Release: U4.2.0+
Operating System: C6
64-bit required? (when applicable): 64b
Configuration File: curi_conf.xml.eg
Compile Directory/Makefile: BinChecker/Program/BinChecker.make

==========================================================================================
DO NOT EDIT THE HEADER OF THIS FILE - The information is used by the run.py script
Any additions/modifications should go below this point!!!
==========================================================================================

Software Prerequisites 
----------------------
U4.2.B2 or above
CURI V113 or above
Hardware Prerequisites 
----------------------
DMDx Simulator CPU or Tester
Phemu CPU

==========
Procedure:
==========

On the Simulator CPU or Tester
------------------------------
If using the automatic testing script, you may skip the following set of steps (1-5)

*******************************************************************************************************
1) Copy the AMS_EG4080_GPIB_CENTOS6_SQA.tgz file to a local directory (Example ~/unison)
2) Extract the TAR file
   # tar -xvzf AMS_EG4080_GPIB_CENTOS6_SQA.tgz 
3) Set the CURI_CONFIGURATION_FILE environment variable to the full path of the curi_conf.xml.eg file:
   Example => # setenv CURI_CONFIGURATION_FILE /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/AMS_EG4080_GPIB_CENTOS6_SQA/curi_conf.xml.eg
	-- To verify, use # printenv CURI_CONFIGURATION_FILE
4) Set the OS and Target to the release to be tested
   Example:
   #set_os U1703
   #target U1703
	-- To verify, use # ls -l /opt/ltx/ltx_os
	-- To verify, use # printenv TARGET_NAME
5) Go to test directory:
   cd to <AMS EG4080 Location> directory
   Example => # cd /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/AMS_EG4080_GPIB_CENTOS6_SQA/
*******************************************************************************************************

5) Start launcher 
   a) On simulator select the default_DMDx_sim
   b) On tester just start launcher

On the Phemu box
----------------
6) Connect the GPIB cable from the Phemu CPU to the Simulator CPU or Tester CPU
7) cd to <AMS EG4080 Location>/phemu_sim
   Example => # cd /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/AMS_EG4080_GPIB_CENTOS6_SQA/phemu_sim
8) set_os the unison build being tested
9) Start the phemu
   # /ltx/apps_support/ph_emulator/phemu -l -c -o CRLF,port:1 -w eg4080_gpib.wmap -r eg4080_gpib.sim gpib0
   OR if using loopback mode:
   # /ltx/apps_support/ph_emulator/phemu -l -c -o CRLF,port:1 -w eg4080_gpib.wmap -r eg4080_gpib.sim gpib1


On the Simulator or Tester CPU
------------------------------
11) Load Binchecker.una
12) Once the program completes loading press the Start Prober Handler button
13) Testing should begin. 
   After 80 devices are tested, testing should stop.
14) Repeat the preceding steps using Helgrind. See /user/tools/sqa/CURI/helgrind_run.txt for directions.

Conclusion
----------
The test passes if testing continues through all 80 devices and then stops.
====> testing is no longer stops when passing 80 devices, it will stop when manually interrupt its testing process.
To make sure: the results from BinTool, Dataviewer and WaferTool consistent.
