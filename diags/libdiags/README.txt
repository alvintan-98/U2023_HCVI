File: /vobs/diags/libdiags/README.txt
	Talk to Lew before adding anything to this library.

Directory Content:
	The /vobs/diags/libdiags directory, and its subdirectories, contains
	the source code for the libdiags.so (-ldiags) library.

Purpose:
    Sun May 19 22:00:41 PDT 2013 - Lew Mullen
	Libdiags is intended to contain tester-independent functions,
	which are used by many diagnostics.

	Tester-independence is important to void linking it to libraries from "other" testers.

	Unfortunately it has grown to contain tester-specific and even instrument-specific code,
	which do not belong here, and which Lew will eventually move elsewhere.

	To prevent further violations, talk to Lew before adding anything to this library.

