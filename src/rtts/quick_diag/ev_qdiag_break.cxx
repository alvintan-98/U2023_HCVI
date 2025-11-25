/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: 

    Created:  Mark Deome, Date 8/16/91

    Purpose: Debug routine for quick diagnostic.

    Example:
		ev_qdiag_breakpoint(__FILE__, __LINE__);

    Performance:

    Bugs:

	10/05/91 -mpb- Currently cannot do a binary write to bit 31 (i.e. wb PEREL 0x80000000).

    Limitations and Side Effects:

	10/05/91 -mpb- Currently cannot apply .0 after reg name (i.e. PEREL.0, FTWCM.0, etc.),
		       but the pin number defaults to 0 if you supply no pin number. 

    Coding and Maintenance Information:

    History:
	 8/16/91 -mpb- Added write routines.
	 9/21/91 -mpb- Enhanced write routines.
	10/05/91 -mpb- Enhanced output.  Added code for EV/Pascal switch.
	10/11/91 -mpb- Added debug loop.
	06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)

   ***************************************************************************** */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "q_diag_dat.h"


#define EVQ_MAX_BUFF	96


typedef enum {
  EVq_RB,
  EVq_RF,
  EVq_WB,
  EVq_WF,
  EVq_PAS
} evQ_br_modes_t;

typedef enum {
  PINREG,
  VIREG,
  PSREG
} evQ_pmap_modes_t;

