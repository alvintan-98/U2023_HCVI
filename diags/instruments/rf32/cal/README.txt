File: /vobs/diags/instruments/rf32/cal/README.txt 

File Description: 
        Describes the content in /vobs/diags/instruments/rf32/cal directory 

Directory Content: 
        This directory contains the task source files that are required for the rf32_cal.una program. 

        RF32Cal<taskname>.cpp

	RF32Cal<taskname>.h
 
        RF32CalTestIDRegistry.h contains the table of Test Titles and Test IDs for the RF32Cal task group.

        RF32Cal.xml file contains all of the task descriptions for the RF32Cal task group. 

        The rf32_cal.uno file contains OpVars that are externally referenced by the rf32_cal.una program. 
                     These OpVars will be removed when Characterization Parameters can be edited in the TestTool. 

        Makefile (  /vobs/diags/instruments/rf32/Makefile calls: "cgmake all" and "cgmake install_diags" )

        "cgmake all" compiles the .o files,  builds the RF32Cal.utso file and automatically generates the rf32_cal.una file locally. 
           . 
	"cgmake install_diags" copies the install files to the target build release directory.
             rf32_cal.una is copied to the target $CUSTOMER/diagnostics/rf32 directory 
             rf32_cal.uno is copied to the target $CUSTOMER/diagnostics/rf32 directory 
             RF32Cal.utso is copied to the target $CUSTOMER/unison/dcv/tasklibs/rf32 directory 
             RF32Cal.xml is copied to the target $CUSTOMER/unison/dcv/tasks/rf32 directory 

        "cgmake clean" removes all .o, .una, and .utso files. 

