* Programs available for use require the WireDiag board.
  - VX250, VX500, VX4, VX5, and FX1 with the EX-to-HF Pogo Adapter use the Fusion-HF style WireDiag.
  - FX1 native EX connector uses the FVLB (Fusion-EX style native connector WireDiag with TCH0-TCH16 connection).
  - FX2 native EX connector uses the FVLB2 (Fusion-EX style native connector WireDiag with TCH0-TCH8 connection).

* VX250, VX500, VX4, VX5, and FX1 test program.
        DIG_CCTEST.eva

* To compile patterns, limit compilation to SVM only.
  - Go to the auto_sqa directory with the program source files, specifically the <name>.eva file.
        Example:
                ldorr@adema.vu> cd /vobs/auto_sqa/LTX/ConcurrentTest/DIG_CCTEST/PROG
   - The epc command is issued in Xterm launched from the OperatorTool-->Tools-->Xterm pulldown.
        Example:
                ldorr@adema> epc -t DNT VX500 VX4 FX1 -svm -c DIG_CCTEST.eva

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
                ldorr@adema.vu> cd /vobs/auto_sqa/LTX/ConcurrentTest/DIG_CCTEST/PROG

  - enVision must be launched in the directory where the program <name>.eva file resides.
        Example:
                ldorr@adema.vu> set_os R14.4.0
                ldorr@adema.vu> target !$
                ldorr@adema.vu> tester <choose one of these = DNT:VX500:VX4:FX1>
                ldorr@adema.vu> restart_tester <enter simulator or tester name here>
                ldorr@adema.vu> launcher -f

  - Now, load the test program from OpTool and commence testing.

  - After testing with the default AdapterBoard selected during the program load process, the remaining
        AdapterBoard selections for a given configuration must also be tested.

  - This is accomplished by changing the active AdapterBoard object from the OpTool->Setup->ActiveObject
    pulldown and choosing a different AdapterBoard object and then executing the test program again. This
    should be done while the test program is still loaded, and executed for each of the respective AdapterBoard
    objects. ALL MUST BE CHECKED!!!
        Example:
                For DNT, VX500, VX4, and VX5 use {HF_WireDiag:HF_WireDiag_MTO_1:HF_WireDiag_MTO_2}
                For FX1 with EX-to-HF Pogo Adapter use {EX_to_HF_WireDiag:EX_to_HF_WireDiag_MTO_1:EX_to_HF_WireDiag_MTO_2}
                For FX1 with native EX use {EX_WireDiag:EX_WireDiag_MTO_1:EX_WireDiag_MTO_2}
                For FX2 with native EX use { Single_EX_FX2_FVLB2 : Single_EX_FX2_FVLB2_MTO_1 : Single_EX_FX2_FVLB2_MTO_2 }
                                           { Dual_EX_FX2_FVLB2   : Dual_EX_FX2_FVLB2_MTO_1   : Dual_EX_FX2_FVLB2_MTO_2   }
                                           { Triple_EX_FX2_FVLB2 : Triple_EX_FX2_FVLB2_MTO_1 : Triple_EX_FX2_FVLB2_MTO_2 }
                                           { Hex_EX_FX2_FVLB2    : Hex_EX_FX2_FVLB2_MTO_1    : Hex_EX_FX2_FVLB2_MTO_2    }

