This directory is intended to be the single -I path
to locate all DCV-specific include files.
It should be on the -I path for all UTL-based diagnostics.

The source code for UTL Diags are under directory:
  /vobs/diags/instruments


The following files are deprecated:
	GenericDatalogger.h
	DataloggerAdapter.h

Current Data log header files are:
	genericDLog.h
	UnisonDlog.h

Many of the "diag*" and "Dcv*" files are soft links to the original elements,
in the "/vobs/src" VOB, (formerly in /vobs/src/include).
The soft link allows clearcase to preserve the version history
(and facilitate branch-to-branch merges)
until the Unison VOB's (UOP, UOD, UOX, UTL, etc) are eventually combined.

Note that the original files are "missing" from /vobs/src/include.
Removing them is done intentionally to force Unison Makefiles
to use -I/vobs/diags/include instead of -I/vobs/src/include

