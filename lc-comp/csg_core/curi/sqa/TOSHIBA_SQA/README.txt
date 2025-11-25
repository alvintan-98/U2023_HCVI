TOSHIBA_SQA
Requires: GPIB
Unison Release: U4.0.0-
Operating System: C4
64-bit required? (when applicable):  
Configuration File: curi_module/curi_conf/curi_conf.xml.toshiba
Compile Directory/Makefile:  

==========================================================================================
DO NOT EDIT THE HEADER OF THIS FILE - The information is used by the run.py script
Any additions/modifications should go below this point!!!
==========================================================================================


Unison: U3.1.X build 
MIN CURI: v113 or above
PHEMU: Loopback two GPIB boards on either the same CPU or on two non-tester CPU's with a GPIB cable.

1) Prepare for testing
   Copy the TOSHIBA_SQA.tgz to a local directory. For example ~/unison
   Untar the test case: # tar -xvzf TOSHIBA_SQA.tgz
1) Set user environment variables
   setenv CURI_CONFIGURATION_FILE ~/unison/TOSHIBA_SQA/curi_module/curi_conf/curi_conf.xml.toshiba
   setenv TOSH_SQA ~/unison/TOSHIBA_SQA
2) # set_os U3.1.X build 
3a) Recompile faModule:
   # cd ~/unison/TOSHIBA_SQA/curi_module
   # gmake
3b) Recompile the test program
   # cd ~/unison/TOSHIBA_SQA/prg_t4scn20130321
   # make -f t4_20130319_d26_w_sramvmin_2.make
4) Create a DMDx sim from laumcher 
   Copy the files in the ~/unison/TOSHIBA_SQA/toshiba_sim_pwrup directory the the pwrup directory of the sim just created
5) From another xterm start the PHEMU
   # set_os U3.1.X build 
   # cd ~/unison/TOSHIBA_SQA/phemu_sim
   If using a single CPU with two GPIB cards. Run:
   # /ltx/apps_support/ph_emulator/phemu -c -l -o CRLF,port:5 -w uf_tel_gpib.wmap -r uf_tel_gpib.sim gpib1
   If using two CPU's. Run:
   # /ltx/apps_support/ph_emulator/phemu -c -l -o CRLF,port:5 -w uf_tel_gpib.wmap -r uf_tel_gpib.sim gpib0
6) start the tester and load t4_20130319_d26_w_sramvmin_2.una
   # cd ~/unison/TOSHIBA_SQA/prg_t4scn20130321
   # launch using the simulator created in step 4)

Once the program loads it will start running automatically.  No need to press Start Prober/Handler.
If running on a simulator, errors will appear in errorTool during load and for each execution. That is ok.

7) Let it run for several tests, until serial numbers in binTool get to 25
   Then press Pause Prober/Handler button on optool.

8) Unload the test program then exit optool.

CONCLUSION:
If the program runs and then unloads and unison exits then this test is considered a PASS.
