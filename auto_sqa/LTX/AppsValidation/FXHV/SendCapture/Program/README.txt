* Program available for use require the wirediag board.

  - FX1 PEC-HV with FVLB WireDiag.

* System requirements

  FX1 digital with one PEC-FX and one PEC-HV tied together with the FVLB loadboard.

    Program was written for MX4 in Norwood. This sytem had 256 pins with the PEC-HV
    in pins 224-239 and a PEC-FX in pins 240-255.

* FX1 PEC-HV test program.

        sendcapture.eva

* To compile patterns, limit compilation to SVM only.

  - Go to the auto_sqa directory with the program source files, specifically the sendcapture.eva file.
        Example:
                /view/cook_autosqa> cd /vobs/auto_sqa/LTX/AppsValidation/FXHV/SendCapture/Program
   - The DDas command is issued in Xterm launched from the OperatorTool-->Tools-->Xterm pulldown.
        Example:
                /view/cook_autosqa> source /vobs/auto_sqa/LTX/AppsValidation/FXHV/SendCapture/Patterns/CompilePats

* To execute this test program, follow these rules.

* auto_sqa file management

  - First you need to make a view to see these files.
        Example:
                /view/cook_autosqa> ct mkview -tag cook_autosqa /net/rattler/cook/views/cook_autosqa.vws
                                Created view.
                                Host-local path: rattler:/export/home/cook/views/cook_autosqa.vws
                                Global path:     /nfs/rattler/export/home/cook/views/cook_autosqa.vws
                                It has the following rights:
                                User : cook    : rwx
                                Group: eng1    : rwx
                                Other:         : r-x

  - Now set the view so you can see these files.
        Example:
                /view/cook_autosqa> ct setview cook_autosqa

  - Set the ClearCase Config Spec to have the proper attributes.
        Example:
                /view/cook_autosqa> ct setcs ~bquinn/views/bquinn_autosqa/config_spec  

  - The Config Spec attributes can be viewed, but ensure the time stamp line is commented out.
        Example:
                /view/cook_autosqa> ct catcs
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
                /view/cook_autosqa> cd /vobs/auto_sqa/LTX/AppsValidation/FXHV/SendCapture/Program

  - enVision must be launched in the directory where the program <name>.eva file resides.
        Example:
                /view/cook_autosqa> set_os FX2.X
                /view/cook_autosqa> target !$
                /view/cook_autosqa> tester <choose FX1>
                /view/cook_autosqa> restart_tester <enter simulator or tester name here>
                /view/cook_autosqa> launcher -f

  - Now, load the test program from OpTool and commence testing.

 
