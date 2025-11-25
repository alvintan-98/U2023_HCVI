/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  io_subs.h - function prototype for file ../util/io_subs.c
 */
/* 
 *  Revision History:
 *  
 *  96-03-20    sherryl Removed ltx2_list_str, ltx2_str_str and ltx2_set_str since
 *                          they are buggy and no one uses them anymore.
 *                      Also removed obsolete ANSI and _LTX_PROTOTYPES ifdefs.
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 *  02/06/91    Ruth    Created
 */

#ifndef IO_SUBS_H 
#define IO_SUBS_H 


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

/* Made private, undo private if necessary.
extern DOUBLE  _dtens[];
extern COUNT   _dzero[];
extern COUNT   _ntens;
 */

#ifdef  _LTX_CXX
    }
#endif          

#endif

