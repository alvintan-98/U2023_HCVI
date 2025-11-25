/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  tmid.h - function prototypes for file ../util/tmid.c
 */
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 */

#ifndef TMID_H 
#define TMID_H

#include "include/ltx_std.h"

/* This is the max number of dimensions in a returned variable
 * from a TM.  It is totally arbitrary.
 */
#define MAX_TM_NUM_DIMS 20

/* These specify the read mode for N-dimensional data */
#define DO_GOBBLE_DATA TRUE
#define DONT_GOBBLE    FALSE

/* This struct is required for passing additional arguments, which depend upon
 * the type of TM read, to the read_data routine.  This way we can alter the
 * struct as we add new read formats.
 */
typedef struct
    {
    LCOUNT elem_size;   /* Bytes per data element */
    LCOUNT num_dims;    /* Number of dimensions in array  */
    LCOUNT *dims;       /* Array of dimensions: A[3][2][1] = { 3,2,1 } */
    } TM_N_DIM_ARRAY;

typedef struct 
    {
    TM_N_DIM_ARRAY  *dim_args;
    LWORD           status;
    BOOL            gobble_data;
    } TM_READ_ADDL_ARGS;

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern    COUNT tmname_to_tmid 
    (
    TEXT    *tmname
    );
extern    const char *tmid_to_tmname 
    (
    INT id
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    COUNT tmname_to_tmid ();
extern    const char *tmid_to_tmname ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* TMID_H */

