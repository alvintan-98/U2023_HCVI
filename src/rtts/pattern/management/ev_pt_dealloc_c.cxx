/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File: ev_pt_dealloc_c.cxx

    Created:  Mark Deome,  Date 11-26-90

    Purpose: RTTS routine for ev_PT_dealloc_contig.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:

   ***************************************************************************** */
#include <stdlib.h>
#include "rtts_stubs.h"
#include "reg_exceptions.h"


/* ***************************************************************************** */
/* Micromaster RTTS */
/* ***************************************************************************** */
void 
ev_PT_dealloc_contig (int32 pmid)
{
    RTTS_TRACE1 (EV_PT_DEALLOC_CONTIG, "ev_PT_dealloc_contig(%d)", pmid);

    // Delete the contigous pattern
    GlobalAllocator::DeleteContigPattern (pmid);
    RTTS_TRACE0 (EV_PT_DEALLOC_CONTIG, "ev_PT_dealloc_contig complete");
}
