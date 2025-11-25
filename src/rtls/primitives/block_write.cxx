/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: block_write.cxx

    Created:  Mark Deome, 3-27-90

    Purpose: Implementation of the block_write() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	5-1-90  .MED.	Added rtls_id class interface to for id, trace, semaphore, and datalog calling.
	4-6-94   vas    Added call of tr_block_write_tpa()
       11-22-96  vas    Added special callback routines to reg_limits.cxx (SPR LTXtr08856)
       01-08-98  vas    Compiler warning cleanup (SPR LTXtr14591)

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 

/* ***************************************************************************** */
/* RTLS */
/* ***************************************************************************** */


/* ***************************************************************************** */
