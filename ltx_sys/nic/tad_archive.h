/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad_archive.h - Tester Archive - archive routines header file
 *
 *  Revision History:                                                   
 *
 *  98-07-28    ll      created
 */
#ifndef TAD_ARCHIVE_H
#define TAD_ARCHIVE_H

#include "tad_dir_list.hxx"

extern   VOID    archive_files( DirList &lst);
extern   BOOL    files_to_archive( DirList &lst);
extern   VOID    check_scripts();

#define MAX_SCRIPTS_TO_RUN 50

#endif /* ifndef TAD_ARCHIVE_H */
