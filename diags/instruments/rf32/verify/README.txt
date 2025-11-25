File: /vobs/diags/instruments/rf32/verify/README.txt

File Description:  
	Describes the content in /vobs/diags/instruments/rf32/verify directory

Directory Content:
        This directory contains the task source files that are required for the rf32_vrf.una program. 

        RF32Verify<taskname>.cpp

	RF32Verify<taskname>.h
 
        RF32VerifyTestIDRegistry.h contains the table of Test Titles and Test IDs for the RF32Verify task group.

        RF32Verify.xml file contains all of the task descriptions for the RF32Verify task group. 

        The rf32_vrf.uno file contains OpVars that are externally referenced by the rf32_vrf.una program. 
                     These OpVars will be removed when Characterization Parameters can be edited in the TestTool. 

        Makefile (  /vobs/diags/instruments/rf32/Makefile calls: "cgmake all" and "cgmake install_diags" )

        "cgmake all" compiles the .o files,  builds the RF32Verify.utso file and automatically generates the rf32_vrf.una file locally. 
           . 
	"cgmake install_diags" copies the install files to the target build release directory.
             rf32_vrf.una is copied to the target $CUSTOMER/diagnostics/rf32 directory 
             rf32_vrf.uno is copied to the target $CUSTOMER/diagnostics/rf32 directory 
             RF32Verify.utso is copied to the target $CUSTOMER/unison/dcv/tasklibs/rf32 directory 
             RF32Verify.xml is copied to the target $CUSTOMER/unison/dcv/tasks/rf32 directory 

        "cgmake clean" removes all .o, .una, and .utso files. 

