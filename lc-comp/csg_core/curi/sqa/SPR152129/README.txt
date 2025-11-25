SPR152129
Requires: GPIB
Unison Release: U3.0.0+
Operating System: C4+
64-bit required? (when applicable):  
Configuration File:  
Compile Directory/Makefile: BinChecker5.0/Program/BinChecker.make

==========================================================================================
DO NOT EDIT THE HEADER OF THIS FILE - The information is used by the run.py script
Any additions/modifications should go below this point!!!
==========================================================================================


==== SPR 152129 Regression Test: Verify OnBeginLot flow is called when using faproc ====

Unison: U3.1.X and above
MIN CURI: v113 or above
PHEMU: Loopback two GPIB boards on either the same CPU or on two CPU's with a GPIB cable.

On PHEMU(with 2 GPIB cards) using default_FX1_sim or default_DMD_sim or default_DMDx_sim or on any Tester

==========
Procedure:
==========

On the Simulator CPU or Tester
------------------------------
If using the automatic testing script, you may skip the following set of steps (1-4)

*******************************************************************************************************
1) Copy the SPR152129.tgz file to a local directory (Example ~/unison)
2) Extract the TAR file
   # tar -xvzf SPR152129.tgz 
3) Set the OS and target to the release to test.
   # set_os <release>
        -- To verify, use # ls -l /opt/ltx/ltx_os
   # target <release>
        -- To verify, use # printenv TARGET_NAME
4) Go to test directory:
   cd to <SPR152129 Location> directory
   Example => # cd /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/SPR152129
*******************************************************************************************************

5) rm -rf build x86*
6) For U4 and below:
      MethodCompiler -f BinChecker.una
   Otherwise:
      MethodCompiler -f BinCheckerU5.una
7) Start launcher
8) Using optool load the BinChecker.una program for Unison releases below U5. Load BinCheckerU5.una for U5 and above
9) Open Dataviewer after the program is loaded
10) On optool press Start Prober/Handler.

On PHEMU 
11) run the phemu program
   # set_os U3.1.X or higher 
   cd to <SPR152129 Location>/ph_sim
   Example => # cd /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/SPR152129/ph_sim
   If using a single PHEMU CPU with two GPIB cards. Run:
   # /ltx/apps_support/ph_emulator/phemu -l -o CRLF,port:10 -r seiko_epson_gpib.sim gpib1
   If using two CPU's. Run:
   # /ltx/apps_support/ph_emulator/phemu -l -o CRLF,port:10 -r seiko_epson_gpib.sim gpib0

CONCLUSION:
In the dataviewer you should see "OnBeginLot_message". If that happens the test is a pass.

12) Kill the phemu process using CTRL-C. It may take a few moments before it dies.
13) Unload the test program then exit optool.
14) Repeat the preceding steps using Helgrind. See /user/tools/sqa/CURI/helgrind_run.txt for directions
