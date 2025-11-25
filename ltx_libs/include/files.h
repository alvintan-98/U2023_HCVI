/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  files.h - function prototypes for file ../util/files.c
 */                                 
/*  Revision History:
 *  
 *  01-07-93    judd    ifdef-ing apolloisms.
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functions otherwise.
 *                      Added include of util.h since that is where FLIST is defined.
 */
#ifndef FILES_H 
#define FILES_H 

#include <stdio.h>
#include "include/util.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern    BOOL copy_file 
    (
    TEXT    *src_name,
    TEXT    *dst_name, 
    ASTAT   *status
    );
extern    BOOL create_dir 
    (
    TEXT    *path,
    ASTAT   *status
    );
extern    BOOL delete_dir 
    (
    TEXT    *path,
    ASTAT   *status
    );
extern    BOOL file_exist 
    (
    TEXT *pathname 
    );
extern    BOOL files_diff 
    (
    TEXT    *f1_name,
    TEXT    *f2_name
    );
extern    TEXT *find_file 
    (
    TEXT    *dst,
    COUNT   len,
    const char *filename,
    TEXT    *dirs,
    ...
    );
extern    TEXT *frdln 
    (
    FILE *fv, 
    TEXT *buffer 
    );
extern    TEXT *get_pathname 
    (
    TEXT *rel_name 
    );
extern    TEXT *get_pathname_stat 
    (
    TEXT   *rel_name, 
    ASTAT  *rstat
    );
extern    TEXT *get_unique_filename ( void );
extern    BOOL is_directory 
    (
    TEXT    *pathname
    );
extern    BOOL is_link 
    (
    TEXT *fname 
    );
extern    BOOL is_leafname 
    (
    TEXT    *pname
    );
extern    BOOL is_pathname 
    (
    const char *name
    );
extern    TEXT *link_text 
    (
    TEXT *buffer, 
    TEXT *fname 
    );
extern    VOID set_wd 
    (
    TEXT *dir, 
    ASTAT *status 
    );
extern    TEXT *wd_name ( void );

#else
        /* _LTX_PROTOTYPES not defined */
#ifdef UTIL_LIB
extern    BOOL copy_file ();
extern    BOOL create_dir ();
extern    BOOL delete_dir ();
extern    BOOL file_exist ();
extern    BOOL files_diff ();
extern    TEXT *find_file ();
extern    TEXT *frdln ();
extern    TEXT *get_pathname ();
extern    TEXT *get_pathname_stat ();
extern    TEXT *get_unique_filename ();
extern    BOOL is_directory ();
extern    BOOL is_link ();
extern    BOOL is_leafname ();
extern    BOOL is_pathname ();
extern    TEXT *link_text ();
extern    VOID set_wd ();
extern    TEXT *wd_name ();
extern    uid_$t  get_type_uid ();
extern    TEXT    *type_uid_text ();
#endif

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* files_h */

