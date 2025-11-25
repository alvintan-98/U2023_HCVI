File: /vobs/diags/instruments/raven/verify/README.txt

File Description:  
	Describes the content in /vobs/diags/instruments/raven/verify directory

Directory Content:
        This directory contains the task source files that are required for the raven_vrf.una program. 

        RAVENVerify<taskname>.cpp

	RAVENVerify<taskname>.h
 
        RAVENVerifyTestIDRegistry.h contains the table of Test Titles and Test IDs for the RAVENVerify task group.

        RAVENVerify.xml file contains all of the task descriptions for the RAVENVerify task group. 

        The raven_vrf.uno file contains OpVars that are externally referenced by the raven_vrf.una program. 
                     These OpVars will be removed when Characterization Parameters can be edited in the TestTool. 

        Makefile (  /vobs/diags/instruments/raven/Makefile calls: "cgmake all" and "cgmake install_diags" )

        "cgmake all" compiles the .o files,  builds the RAVENVerify.utso file and automatically generates the raven_vrf.una file locally. 
           . 
	"cgmake install_diags" copies the install files to the target build release directory.
             raven_vrf.una is copied to the target $CUSTOMER/diagnostics/raven directory 
             raven_vrf.uno is copied to the target $CUSTOMER/diagnostics/raven directory 
             RAVENVerify.utso is copied to the target $CUSTOMER/unison/dcv/tasklibs/raven directory 
             RAVENVerify.xml is copied to the target $CUSTOMER/unison/dcv/tasks/raven directory 

        "cgmake clean" removes all .o, .una, and .utso files. 

