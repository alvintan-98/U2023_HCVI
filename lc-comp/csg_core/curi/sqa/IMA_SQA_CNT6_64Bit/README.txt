IMA_SQA_CNT6_64Bit
Requires: GPIB
Unison Release: U1709.0.0+
Operating System: C6+
64-bit required? (when applicable): 64b
Configuration File: curi_conf.xml
Compile Directory/Makefile: ima_test/IMA.make

==========================================================================================
DO NOT EDIT THE HEADER OF THIS FILE - The information is used by the run.py script
Any additions/modifications should go below this point!!!
==========================================================================================

Diamond UIMA Testing of CURI (oicu)

MIN UNISON: U4.1.X in CentOS4; U4.2.X in CentOS6 
MIN CURI: v113
TESTER: Diamond UIMA Host and 1 to 3 D10 testers
PHEMU: Need a tester or simulator box and phemu box that need to be connect via a GPIB cable.

==========
Procedure:
==========

On the Simulator CPU or Tester
------------------------------
If using the automatic testing script, you may skip the following set of steps (1-5)

*******************************************************************************************************
1) Copy the IMA_SQA_CNT6_64Bit.tgz file to a local directory (Example ~/unison)
2) Extract the TAR file
   # tar -xvzf IMA_SQA_CNT6_64Bit.tgz 
3) Set the CURI_CONFIGURATION_FILE environment variable to the correct curi_conf.xml file.
    Example => # setenv CURI_CONFIGURATION_FILE /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/IMA_SQA_CNT6_64Bit/curi_conf.xml.orig
        -- To verify, use # printenv CURI_CONFIGURATION_FILE
4) Set the OS and target to the release to test.
   # set_os <release>
        -- To verify, use # ls -l /opt/ltx/ltx_os
   # target <release>
        -- To verify, use # printenv TARGET_NAME
5) Go to test directory:
   cd to <IMA_SQA_CNT6_64Bit Location> directory
   Example => # cd /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/IMA_SQA_CNT6_64Bit
*******************************************************************************************************

On IMA Host
=========================================
6) Build the test program
   # cd ima_test
   # MethodCompiler UIMA_2Sites-1modules.una
7) Start launcher and load one of the programs below depending on how many IMA modules are setup
   UIMA_3Sites-3modules.una for a 3 module ima system.
   UIMA_2Sites-2modules.una for a 2 module ima system.
   UIMA_2Sites-1modules.una for a 1 module ima system.
8) From another terminal on the IMA Host start /usr/local/bin/nispy&

On the Phemu box
=========================================
1) Connect the GPIB cable from the Phemu CPU to the IMA Host
2) cd to <IMA_SQA Location>/phemu_sim
   Example => # cd /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/IMA_SQA_CNT6_U5/phemu_sim
3) set_os the Unision build being tested
4) Start the phemu
   # /ltx/apps_support/ph_emulator/phemu -l -o CRLF,port:10 -r seiko_epson_gpib.sim gpib0
   OR gpib1

On IMA Host
=========================================
1) Once program is loaded fill out the Lot Info Box. Doesn't matter what data is in the Lot dialog box.
   Make sure SeikoEpson robot is selected.
2) Press Start and let the test execute several times.
3) Let the tester execute a few runs and then press Stop. Then exit oicu.  

Helgrind Testing
=========================================
Repeat procedure with Helgrind. See /user/tools/sqa/CURI/helgrind_run.txt for details.

CONCLUSION:
Passes if the test executes and the tester shuts down properly.
