* Programs available for use.
  Programs with "nocal"use Load_from_file for Focus Calibration.
  Programs without "nocal" use Execute_focus_calibration.

* FX1 test programs.
   - For Fusion EX Quad Site, 512 Pins, HCOVI9-16, HCOVI73-80, HCOVI137-144 and EXHF pogo adapter.
        F47F68XC01_FX1_tower.eva
        F47F68XC01_FX1_tower_nocal.eva

* VX250, VX500, and VX4 test programs.
   - For Fusion HF/HFi Quad Site, 384 Pins, CPS1-16, and DSCM or MSRFSCM.
        F47F68XC01_HF.eva
        F47F68XC01_HF_nocal.eva

* To compile patterns, limit compilation to SVM only.
  - Go to the auto_sqa directory where the program source files, specifically the <name>.eva file.
        Example:
                ldorr@adema.vu> cd /vobs/auto_sqa/TI/MMI
   - The epc command is issued in Xterm launched from the OperatorTool-->Tools-->Xterm pulldown.
        Example:
                ldorr@adema> epc -t DNT VX500 VX4 FX1 -svm -c F47F68XC01_HF.eva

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
                ldorr@adema.vu> cd /vobs/auto_sqa/TI/MMI

  - enVision must be launched in the directory where the program <name>.eva file resides when tp_fusion is not
     not used or an error will occur during the load process.
        Example:
                ldorr@adema.vu> set_os R14.0.0
                ldorr@adema.vu> target !$
                ldorr@adema.vu> tester <choose one of these = DNT:VX4:FX1>
                ldorr@adema.vu> restart_tester <enter simulator or tester name here>
                ldorr@adema.vu> launcher -f

  - Now, load the test program from OpTool and commence testing.
