TI_SQA
Requires: GPIB
Unison Release: U0.0.0
Operating System: C1
64-bit required? (when applicable):  
Configuration File: curi_conf.xml.ti
Compile Directory/Makefile:   

==========================================================================================
DO NOT EDIT THE HEADER OF THIS FILE - The information is used by the run.py script
Any additions/modifications should go below this point!!!
==========================================================================================


Prerequisites:
Unison: U4.1.3 and above
CURI:   v113 and above

1) Copy the TI_SQA.tgz file to a local directory (example ~/unison)

2) Untar the files

3) Create a link to the local version of stdprogram
   1) cd /u/TI_apps/enVision
   2) rm stdprogram
   3) ln -s ~/unison/TI_SQA/stdprogram_u41 stdprogram

   NOTE: Don't forget to restore the stdprogram link when done:
	    stdprogram -> /opt/ltx/ltx_os/../stdprogram

4) Set the Unison OS and the CURI OS
   1) Make sure that CURI is pointing to THE CURI RELEASE TO BE TESTED
      The link is in /opt/ateTools/curi/unison -> CURI_1.12_2.113
      NOTE: You need to be "root" to install CURI or to change the link.
   2) # set_os U4.1.<release to be tested>
      NOTE: Currentlty this test will only run with a U4.1 branch release. 
	
   
unison --> CURI

5) Compile stdprogram:
   1) cd ~/unison/TI_SQA
   2) cd stdprogram_u41
   3) make -f make_UnisonLoadFusion
   4) CompileUnisonMethods
   5) cd faModule
   6) gmake
   7) cd ../robots/twacComms
   8) gmake
   9) cd ../twacProbe
  10) gmake
  11) cd ../../../PROGRAM/utl_ti_simple_DMDx/
  12) MethodCompiler -f SimpleTI.una -force
  13) cd ../../

6) cp curi_conf.xml.ti to stdprogram_u41/curi_conf.xml

7) Create a DMDx sim from Launcher (example: <new sim name> = jabbate_DMDx_sim
   1) rm -rf ~/synchro_sim/<new sim directory>/pwrup
   2) cp -rp synchro_sim/DMDx_sim/pwrup ~/synchro_sim/jabbate_DMDx_sim
   3) cp -rp synchro_sim/DMDx_sim/TI_apps ~/synchro_sim/jabbate_DMDx_sim

8) Execute the program
   1) cd PROGRAM/utl_ti_simple_DMDx/
   2) ../../stdprogram_u41/tpfusion SimpleTI.una jabbate_DMDx_sim
   3) At the end of program load there will be 2 questions that come up:

        The EEPROM Programmed LoadBoard ID is illegal.
        Please correct the LoadBoardID and try again.
        Do you want to continue testing anyway?
   4) Type Y and return.

        Found duplicate SW bin. evDefaultBin has a SW bin number duplicated in 
        another bin record. Duplicated SW bin num is  -1
        Found at least one incorrect BIN record. Do you want to continue testing (Y/N) -> (Y/N) 
   5) Type Y and return.

The program should execute and you should see data coming out of the terminal.


9) After several runs do a ctl-c in the terminal to shut it down.

Conclusion: If test data for multiple runs come out of the terminal then test passes.

10) Restore the stdprogram link when done
   1) cd /u/TI_apps/enVision
   2) rm stdprogram
   3) ln -s /opt/ltx/ltx_os/../stdprogram stdprogram
