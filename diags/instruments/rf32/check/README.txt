File: /vobs/diags/instruments/rf32/check/README.txt

File Description:  
	Describes the content in /vobs/diags/instruments/rf32/check directory

Directory Content: 
        This directory contains the task source files that are required for the rf32_ck.una program. 

        RF32Check<taskname>.cpp

	RF32Check<taskname>.h
 
        RF32CheckTestIDRegistry.h contains the table of Test Titles and Test IDs for the RF32Cal task group.

        RF32Check.xml file contains all of the task descriptions for the RF32Cal task group. 

        The rf32_ck.uno file contains OpVars that are externally referenced by the rf32_ck.una program. 
                     These OpVars will be removed when Characterization Parameters can be edited in the TestTool. 

        Makefile (  /vobs/diags/instruments/rf32/Makefile calls: "cgmake all" and "cgmake install_diags" )

        "cgmake all" compiles the .o files,  builds the RF32Check.utso file and automatically generates the rf32_cal.una file locally. 
           . 
	"cgmake install_diags" copies the install files to the target build release directory.
             rf32_ck.una is copied to the target $CUSTOMER/diagnostics/rf32 directory 
             rf32_ck.uno is copied to the target $CUSTOMER/diagnostics/rf32 directory 
             RF32Check.utso is copied to the target $CUSTOMER/unison/dcv/tasklibs/rf32 directory 
             RF32Check.xml is copied to the target $CUSTOMER/unison/dcv/tasks/rf32 directory 

        "cgmake clean" removes all .o, .una, and .utso files. 

	******************************************************************************************
	Hummingbird tests:
        Since there will be no diagnostics specifically for the Hummingbird Phase 1, 
        the tests below are added to the RF32 checker tests. 
        The tests will only run if DragonRF is configured with a DIGHB.
        
        DIGHBCheckFpgaRev      
        DIGHBCheckTemperature  
        DIGHBCheckPowerMonitors
        DIGHBCheckRegisters    
        DIGHBCheckMemory       
        DIGHBCheckAdc          
        DIGHBCheckSamples      
        DIGHBCheckRelayCount       
        DIGHBCheckSyncBus      
        
        The files below are diag library support files that exist in U5.0 but not in U4.2.
        They have been ported here and are used in the registers, memory, and power monitors tests.
         
        PinGroupFilter.h
        PinGroupFilter.cpp
        DcvReg.h
        DcvReg.cpp
        DcvMemory.h
        DcvMemory.cpp
        DcvPowerMonitor.cpp
        DcvPowerMonitor.h

