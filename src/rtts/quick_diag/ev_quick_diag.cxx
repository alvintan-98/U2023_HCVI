
/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: 

    Created:  Todd Kemmerling, Date 7/16/91

    Purpose: RTTS routine for quick diagnostic.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	8-6-91	.MED.	Converted from ev_Quick_Diag.c
    9/04/91 -mpb-   Changed to use new q_diag_rstruct format.
    9/09/91 -mpb-   Added pin level tests.

   ***************************************************************************** */
#include <stdio.h>
#include "q_diag_dat.h"

extern void tr_quick_analog(q_diag_rstruct *values );
extern void tr_quick_levels(q_diag_l_rstruct *values , int32 ttype);


