Sun Jun  5 02:01:38 PDT 2011 - Lew Mullen
Sat Oct 19 16:48:14 PDT 2013 - Updated

File: /vobs/src/diags/DCVDatalog/README.txt

File Description:  
	Describes the content in the DCVDatalog directory.

Directory Content:
	This directory contains legacy source code for the DCV Datalogger.
	which was moved here from directories:
		/vobs/src/diags/reporting
		/vobs/src/diags/allLib

	The code was in originally compiled into libexec.so, however,
	as of Jun 2011 in the UOP branch,
	libDCVDatalog.so is built in its own directory.
	See /vobs/diags/DCVDatalog/README.txt
	The other (non-DCVDatalog) files are built into libexec.so
		/vobs/src/phase_exec_lib

	This directory (and its content) remains in /vobs/src
	because moving elements from vob to vob is the same as rmelem (deadly).

	This directory protects the version history,
	and the ability to merge file contents to/from other branches.

Builds:
	None of the files in this directory are compiled here.
	The "ST_Makefile" contains no files, and does not use a wildcard.

These files are compiled in /vobs/diags/DCVDatalog:
	DCVDatalog.h
	DcvDlogControl.cxx
	DcvDlogControl.h
	DCV_generate_STDFV4_records.cxx
	DCV_generate_STDFV4_records.hxx
	DcvSTDF.cxx
	DcvSTDF.h
	DCV_STDFV4_formatter_classes.cxx
	DCV_STDFV4_formatter_classes.hxx
	diagCriteria.cxx
	diagCriteria.hxx
	diagDlogFuncs.cxx
	diagDlogFuncs.hxx
	diagFailFilter.cxx
	diagFailFilter.hxx
	diagMaxFailFilter.cxx
	diagMaxFailFilter.hxx
	diagMaxLineFilter.cxx
	diagMaxLineFilter.hxx
	diagNotation.cxx
	diagPassFilter.cxx
	diagPassFilter.hxx
	diagRegistryClass.hxx
	diagRegistry.hxx
	diagSummary.cxx
	diagSummary.hxx
	diagTestSummary.cxx
	diagTestSummary.hxx
	diagViewPort.cxx
	diagViewPort.hxx
	genericDlog.cxx

These files are compiled in /vobs/src/phase_exec_lib/diags/reporting,
as part of lib_exec.so
	checker_dlog.cxx
	checker_dlog.hxx
		checker_dlog is used only by diags which are also in that library.
		checker_dlog could be phased out by converting the code to genericDlog.
	diagTestOpt.cxx
	diagTestOpt.hxx
		diagTestOpt may be obsolete.
	UnisonDlog.cxx
		UnisonDlog requires Structured variables which are also in libexec.so

