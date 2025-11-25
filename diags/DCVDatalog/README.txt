Mon May 20 01:20:12 PDT 2013 - Lew Mullen

File: /vobs/diags/DCVDatalog/README.txt

File Description:  
	Describes the content in the DCVDatalog directory

Directory Content:
	This directory contains source code and Makefiles to build libDCVDatalog.so
	
	Most of the files are soft links to DCV generic Datalogger files.
	Soft links are used to preserve the version history,
	and allow branch-to-branch merges,
	  /vobs/src/diags/allLib

    Note: Some of the soft links end in ".cpp"
	but actually point to ".cxx" files at the other end.

	New elements (if any) should be created here, not in /vobs/src.

	Even though the files are compiled here,
	the original elements remain in /vobs/src:
	  /vobs/src/diags/reporting
	  
