/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: tr_main() - dummy procedure for the simulation library.

	Created: Don Organ, January 26, 1990

	Purpose: Regression tests that run in the TPA simulator use the
		entry point tr_main() (as do regression tests that run
		under sur_main). This is a dummy symbol that goes into
		the simulator library to resolve this symbol for the real
		simulator (i.e. tr_main() is called from within tpa_main,
		therefore the loader wants to find one).

 ***************************************************************************/

int
tr_main(){ return 0; }

