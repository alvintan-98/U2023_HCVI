/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: Bogus_malloc - defines trivial version of malloc_verify()
			and malloc_debug(). These are special routines
			available under SunOS that due integrety checks
			on the heap. The Sun versions are used under ART;
			these versions are used elsewhere (they are
			are necessary only to make the linker happy -
			they should never be called).

	Created: Don Organ - April 7, 1990

        History: Modified to build under C++  09/16/93 -Neela

 ***************************************************************************/

