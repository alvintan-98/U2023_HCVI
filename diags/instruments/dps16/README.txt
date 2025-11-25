

File: /vobs/diags/instruments/dps16/README.txt

File Description:
        Describes the content in /vobs/diags/instruments/dps16
        directory

Directory Content:
        This directory contains the task source file that are required
        for the dps16 program.
           DMDDps16Task.cpp

        dps16_ck.xml, dps16_cal.xml and dps16_vrf.xml files contain all 
        of the task descriptions for corresponding DPS16 task groups.

        The dps16_ck.uno, dps16_cal.uno and dps16_vrf.uno 
        files contain OpVars that are externally
        referenced by the *.una programs.  These OpVars will be
        removed when Characterization Parameters can be edited in the
        TestTool.

        Makefile (  /vobs/diags/instruments/dps16/Makefile calls: "cgmake
        all" and "cgmake install_diags" )

        "cgmake all" compiles the *.o files,  builds the DMDDps16Task.utso
        file and automatically generates the *.una files locally.
              
         "cgmake install_diags" copies the install files to the target
         build release directory.
                *.una are copied to the target $CUSTOMER/diagnostics/dps16 directory
                *.uno are copied to the target $CUSTOMER/diagnostics/dps16 directory
                DMDDps16Task.utso is copied to the target $CUSTOMER/unison/dcv/tasklibs/dps16 directory
                *.xml are copied to the target $CUSTOMER/unison/dcv/tasks/dps16 directory

           "cgmake clean" removes all .o, .una, and .utso files.


Debugging Notes:
   If any special debugging techniques are required, note them here.

Known bugs and work-arounds:
   DPS16.CAL.Measure_Dps16_Ref_Voltages_and_Resistors task is commented out because crash at DMM open port. 
   Same crash exists in Diamond build. Most likely it is simulation mode problem.

   It is needed to manually copy /vobs/dmd/system/lib/libSmcDps16Cal_d.so to $CUSTOMER_DIR/lib/DMD/.



