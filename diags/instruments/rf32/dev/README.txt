File: /vobs/diags/instruments/rf32/dev/README.txt

File Description:  
	Describes the content in /vobs/diags/instruments/rf32/dev directory

Directory Content:
	This directory contains the task source files that are required for the RF32_Dev.una program.

	There is one xml file that contains all of the task descriptions for the RF32Dev task group.
	There is one utso file which contains all of the task classes in the RF32Dev group.

	"cgmake" compiles the .o files and builds the RF32Dev.utso file locally.
	     It will also create the RF32_Dev.uno file by parsing the RF32Dev.xml file for the tasks. 
	"cgmake clean" removes all .o and .utso files.

	During nightly build:
	     RF32Dev.una and RF32Dev.uno are copied to the target $CUSTOMER/diagnostics/rf32 directory
	     RF32Dev.utso is copied to the target $CUSTOMER/unison/dcv/tasklibs/rf32 directory
	     RF32Dev.xml is copied to the target $CUSTOMER/unison/dcv/tasks/rf32 directory

