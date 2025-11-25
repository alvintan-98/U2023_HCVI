/*******************************************************************************
 *             Copyright 1996, LTX Corporation, Westwood, MA
 *
 * ltx_defaults.cxx  --  Routines to read the ltx defaults file
 * 
 *******************************************************************************
 */

/* Revision History
 *
 *  96-07-19    sherryl created for SPR 9020
 */

#include <setjmp.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>


#include "include/mem_strm.hxx"


// global area to keep the contents of the file
MEM_STRM *file_contents = NULL;
TEXT *alt_file_name = NULL;
TEXT file_name_used[MAX_PNAME] = "";

// global environment variable for longjmp used with tkn package
jmp_buf     environment;
