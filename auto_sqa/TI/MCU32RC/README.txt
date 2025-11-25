* On 1/31/2007, the TIPIRomCodes and micro_flows.evo files were
  updated to use a new rom code for devices recently received from TI.
  This means that the original parts will no longer pass with this
  change. If you wish to use the old parts, you can load the program
  and then manually change the string to the original rom code and then
  re-execute the microflow to update the parameter. You may also have to
  force a reload of all patterns.

      Original Rom Code = C122B021 (in micro_flows.evo)
      New Rom Code      = C122B089 (in micro_flows.evo)

* Programs available for use.
  Programs with "nocal"use Load_from_file for Focus Calibration.
  Programs without "nocal" use Execute_focus_calibration.

* FX1 test programs.
   - For Fusion EX Quad Site, 512 Pins, HCOVI9-16, HCOVI73-80, HCOVI137-144 and EXHF pogo adapter.
        FX1_Demo_HCOVI2_QUADSITE.eva
        FX1_Demo_HCOVI2_QUADSITE_nocal.eva

   - For Fusion EX Single Site, 64 Pins, HCOVI9-16.
        FX1_Demo_HCOVI.eva
        FX1_Demo_HCOVI_nocal.eva

   - For Fusion EX Single Site, 64 Pins, OVI9-16.
        FX1_Demo_OVI.eva
        FX1_Demo_OVI_nocal.eva

* VX250, VX500, and VX4 test programs.
   - For Fusion HF/HFi Quad Site, 384 Pins, CPS1-16, and DSCM or MSRFSCM.
        HF_Demo_CPS_QUADSITE.eva
        HF_Demo_CPS_QUADSITE_nocal.eva

* To compile patterns for this test program, follow these rules.

  - Create a local copy of the entire /vobs/auto_sqa/TI/MCU32RC directory and subfiles, delete
      the links to the pattern binary files in your local copy, and make new directories to
      contain the pattern binary files you will generate.
        Example:
                adema% mkdir ~ldorr/Customers/TI/MCU32RC
                adema% cd ~ldorr/Customers/TI/MCU32RC
                adema% ln -s /vobs/auto_sqa/TI/MCU32RC/* .
                adema% cd Evos
                adema% \rm -rf DNT FX1 VX4 VX500
                adema% mkdir DNT FX1 VX4 VX500

  - Launch an enVision session in your local directory. Then from OpTool, select the
      OpTool-->Tools-->Xterm pulldown to launch an xterm.
        Example:
                ldorr@adema.vu> cd ~ldorr/Customers/TI/MCU32RC
                ldorr@adema.vu> set_os R14.0.0
                ldorr@adema.vu> target !$
                ldorr@adema.vu> tester <choose one of these = DNT:VX4:FX1>
                ldorr@adema.vu> restart_tester <enter simulator or tester name here>
                ldorr@adema.vu> launcher -f

  - In the xterm just launched from OpTool, you will execute the CompilePatterns script.
        Example:
                adema% cd ~ldorr/Customers/TI/MCU32RC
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
                ldorr@adema.vu> cd /vobs/auto_sqa/TI/MCU32RC

  - enVision must be launched in the directory where the program <name>.eva file resides when tp_fusion is not
     not used or an error will occur during the load process.
        Example:
                ldorr@adema.vu> set_os R14.0.0
                ldorr@adema.vu> target !$
                ldorr@adema.vu> tester <choose one of these = DNT:VX4:FX1>
                ldorr@adema.vu> restart_tester <enter simulator or tester name here>
                ldorr@adema.vu> launcher -f

  - Now, load the test program from OpTool and commence testing.
