* Programs available for use.
  Programs with "nocal"use Load_from_file for Focus Calibration.
  Programs without "nocal" use Execute_focus_calibration.

* FX1 and FX2 test programs.
   - For Fusion EX Dual Site, 512 Pins, HCOVI9-16, HCOVI73-80, HCOVI137-144 and EXHF pogo adapter.
        F62X31E1_GJL_FX1_Dual_tower.eva
        F62X31E1_GJL_FX1_Dual_tower_nocal.eva

   - For Fusion EX Single Site, 512 Pins, HCOVI73-80, HCOVI137-144 and EXHF pogo adapter.
        F62X31E1_GJL_FX1_tower.eva
        F62X31E1_GJL_FX1_tower_nocal.eva

   - For Fusion EX Single Site, 256 Pins, HCOVI9-16.
        F62X31E1_GJL_FX1_native.eva
        F62X31E1_GJL_FX1_native_nocal.eva

* VX250, VX500, and VX4 test programs.
   - For Fusion HF/HFi Dual Site, 384 Pins, CPS2-8, and DSCM or MSRFSCM.
        F62X31E1_GJL_HF_Dual.eva
        F62X31E1_GJL_HF_Dual_nocal.eva

   - For Fusion HF/HFi Single Site, 256 Pins, CPS2-8, and DSCM or MSRFSCM.
        F62X31E1_GJL_HF.eva
        F62X31E1_GJL_HF_nocal.eva

* To compile patterns for this test program, follow these rules.

  - Ensure the clearcase view and method files are compiled correctly as noted in these instructions.

  - Create a local copy of the entire /vobs/auto_sqa/TI/C6201 directory and subfiles, delete
      the links to the pattern binary files in your local copy, and make new directories to
      contain the pattern binary files you will generate.
        Example:
                adema% mkdir ~ldorr/Customers/TI/C6201
                adema% cd ~ldorr/Customers/TI/C6201
                adema% ln -s /vobs/auto_sqa/TI/C6201/* .
                adema% \rm -rf DNT FX1 VX4 VX500
                adema% mkdir DNT FX1 VX4 VX500
                adema% mkdir DNT/FLEXES FX1/FLEXES VX4/FLEXES VX500/FLEXES

  - Launch an enVision session in your local directory. Then from OpTool, select the
      OpTool-->Tools-->Xterm pulldown to launch an xterm.
        Example:
                ldorr@adema.vu> cd ~ldorr/Customers/TI/C6201
                ldorr@adema.vu> set_os R14.0.0
                ldorr@adema.vu> target !$
                ldorr@adema.vu> tester <choose one of these = DNT:VX4:FX1>
                ldorr@adema.vu> restart_tester <enter simulator or tester name here>
                ldorr@adema.vu> launcher -f

  - In the xterm just launched from OpTool, you will execute the CompilePatterns script.
        Example:
                adema% cd ~ldorr/Customers/TI/C6201
                adema% ./CompilePatterns

                or by using this form of the command you can save the pattern compilation
                output to a text file for reference:

                adema% ./CompilePatterns > Pattern_compile_transcript.txt

  - This pattern compilation script will iterate through all pattern source files and generate
      the corresponding pattern binary files.

  - When the pattern compilation process completes, the program can be loaded and executed
      from your local copy to test that the newly compiled patterns work properly.

* To execute this test program, follow these rules.

* auto_sqa file management
  - First you need to make a view to see these files.
        Example:
                ldorr@adema> ct mkview -tag ldorr_autosqa /net/adema/ldorr/views/ldorr_autosqa.vws
                                Created view.
                                Host-local path: adema:/export/home/ldorr/views/ldorr_autosqa.vws
                                Global path:     /nfs/adema/export/home/ldorr/views/ldorr_autosqa.vws
                                It has the following rights:
                                User : ldorr    : rwx
                                Group: eng1     : rwx
                                Other:          : r-x

  - Now set the view so you can see these files.
        Example:
                ldorr@adema> ct setview ldorr_autosqa

  - Set the ClearCase Config Spec to have the proper attributes.
        Example:
                ldorr@adema.vu> ct setcs ~bquinn/views/bquinn_autosqa/config_spec  

  - The Config Spec attributes can be viewed, but ensure the time stamp line is commented out.
        Example:
                ldorr@adema.vu> ct catcs
                                element * CHECKEDOUT
                                element * /main/LATEST
                      GOTCHA....make sure the timestamp line is commented out in the config spec
                                end ucm
                                #UCMCustomElemBegin - DO NOT REMOVE - ADD CUSTOM ELEMENT RULES AFTER THIS LINE
                      HERE......#time liajdfljdf
                                element /vobs/auto_sqa/... /main/LATEST -nocheckout
                                element /vobs/compilers/... /main/LATEST -nocheckout
                                #UCMCustomElemEnd - DO NOT REMOVE - END CUSTOM ELEMENT RULES

  - Go to the auto_sqa directory where the program source files, specifically the <name>.eva file.
        Example:
                ldorr@adema.vu> cd /vobs/auto_sqa/TI/C6201

  - enVision must be launched in the directory where the program <name>.eva file resides when tp_fusion is not
     not used or an error will occur during the load process.
        Example:
                ldorr@adema.vu> set_os R14.0.0
                ldorr@adema.vu> target !$
                ldorr@adema.vu> tester <choose one of these = DNT:VX4:FX1>
                ldorr@adema.vu> restart_tester <enter simulator or tester name here>
                ldorr@adema.vu> launcher -f

  - Now, the Custom C++ test methods must be recompiled.

  - When the OpTool appears, select the OpTool-->Tools-->Xterm pulldown to launch an xterm.

  - In the xterm just launched from OpTool, change into the Support subdirectory.
        Example:
                adema% cd Support

  - In the Support directory, only four files should appear besides the file system directories.
     Check this with a listing.
        Example:
                adema% ls -al
                        total 101
                        drwxrwxr-x   2 sad      eng1         140 Aug 20 15:35 .
                        drwxrwxr-x   9 sad      eng1        3595 Aug 20 15:12 ..
                        -r--r--r--   1 sad      eng1       19832 Aug 11 15:46 Read_Die_Id.cxx
                        -r--r--r--   1 sad      eng1        2871 Aug 11 15:46 Read_Die_Id.hxx
                        -r--r--r--   1 sad      eng1       23326 Aug 11 15:46 Read_Die_Id.mid
                        -r--r--r--   1 sad      eng1          33 Aug 11 15:46 Read_Die_Id.tmk

  - Any files besides these must be removed before recompiling for the enVision build you are
     planning to use.

        IMPORTANT NOTE
                Deleting these files is not necessary if you have already compiled the files
                for the enVision build you are planning to use.  However, if you are changing
                to a different enVision build you will need to re-compile the Custom Method
                files for the new enVision build.

        WARNING
                Care must be used when deleting the files which are not relevant to your work.
                In other words, delete all of the files except for the *.cxx, *.hxx, *.mid,
                and *.tmk files.  The following command is safe as long as the *.cxx, *.hxx,
                *.mid, and *.tmk files are not checked out in your view.

        Example:
                adema% \rm -rf *

  - Now recompile the Custom C++ test method files for all tester types.
        Example:
                adema% MethodCompiler -f *.tmk

  - The xterm launched from OpTool should be removed at this time. In the xterm used for compiling
      the custom test methods that was launched from OpTool, exit the xterm.
        Example:
                adema% exit

  - Once the test method files have been compiled successfully, load the test program from
     OpTool and commence testing.

