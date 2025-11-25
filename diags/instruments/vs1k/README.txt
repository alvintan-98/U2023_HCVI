File: /vobs/diags/instruments/vs1k/README.txt

File Description:  
	Describes the content in the /vobs/diags/instruments/vs1k directory

Directory Content:
	This directory contains a directory for each of the VS1K DCV programs 
	and files for the base VS1K task class common to all VS1K program tasks.

    Directories:
    linked - this contains temporary versions of cal, check, and verify
    programs, that link against a copy of the hardware class from the vs1k
    driver.  This directory exists to meet a short-term commitment for
    vs1k delivery in Unison 4.1.  

    cal, check, verify - These contain the implementations of the vs1k DCV
    suite, implemented as desired in multiple tasks.  The checker tasks
    make use of the VIDIAG directory.  About half of these are working, the
    other half need to be debugged.  The cal and verify directories contain
    only shells at this time (Nov 2012).  The algorithms that belong in these
    tasks are the same as in the linked directory; they need to be ported and
    debugged.

    Files:
    VS1KDiagLib.cpp contains the OnLibraryLoad functions that executes when
    the library gets loaded, and registers all of the tasks.

    vs1k_ck.xml, vs1k_cal.xml, vs1k_vrf.xml - the task descriptions and order
    of execution for cal, check, and verify.  These at the moment contain
    the single-task versions. The "real" versions are in earlier revs in
    ClearCase, and I (Henry) also have a copy in my personal account for
    safekeeping.

	Makefile:
    Builds the dynamic library VS1KDiagTask.so, and installs it and the XML 
    files.


