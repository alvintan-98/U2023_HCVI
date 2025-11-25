#ifndef EXEC_IO_HXX
#define EXEC_IO_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: exec_io.hxx 

        Created: Ivy Chow, July 1, 1992 

                 Defines output file pointer for Ghost(Exec)
History:
        08-19-99  rst   Move exec_fp[x] declaration to be a locally within
                        ghost_output.cxx, and add a function wrapper so user
                        doesn't just use without checking for NULL pointer.

 ***************************************************************************/

#include <stdio.h>
#include <tr_typedefs.h>
/* moved EV_IO_* enums to <mtplib/evxio_types.h>, which is included from tr_typedefs.h - jrm*/
#define PRT_MAX 48
    
// Return the exec_fp[ the_io ] if not null, otherwise the default is returned
FILE* get_execfp( int the_io, FILE* the_default = stderr );

 typedef struct out_rec {
     FILE *fp;
     boolean printer;
     struct out_rec *next;
 } OUT_REC;
 
 typedef struct out_list {
     OUT_REC *head;
     OUT_REC *tail;
 } OUT_LIST;
#endif
