File: /vobs/diags/instruments/reddragon/verify/README.txt

File Description:  
	Describes the content in /vobs/diags/instruments/reddragon/verify directory

Directory Content:
        This directory contains the task source files that are required for the reddragon_vrf.una program. 

        REDDRAGONVerify<taskname>.cpp

	REDDRAGONVerify<taskname>.h
 
        REDDRAGONVerifyTestIDRegistry.h contains the table of Test Titles and Test IDs for the REDDRAGONVerify task group.

        REDDRAGONVerify.xml file contains all of the task descriptions for the REDDRAGONVerify task group. 

        The reddragon_vrf.uno file contains OpVars that are externally referenced by the reddragon_vrf.una program. 
                     These OpVars will be removed when Characterization Parameters can be edited in the TestTool. 

        Makefile (  /vobs/diags/instruments/reddragon/Makefile calls: "cgmake all" and "cgmake install_diags" )

        "cgmake all" compiles the .o files,  builds the REDDRAGONVerify.utso file and automatically generates the reddragon_vrf.una file locally. 
           . 
	"cgmake install_diags" copies the install files to the target build release directory.
             reddragon_vrf.una is copied to the target $CUSTOMER/diagnostics/reddragon directory 
             reddragon_vrf.uno is copied to the target $CUSTOMER/diagnostics/reddragon directory 
             REDDRAGONVerify.utso is copied to the target $CUSTOMER/unison/dcv/tasklibs/reddragon directory 
             REDDRAGONVerify.xml is copied to the target $CUSTOMER/unison/dcv/tasks/reddragon directory 

        "cgmake clean" removes all .o, .una, and .utso files. 

