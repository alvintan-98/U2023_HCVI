/*******************************************************************************
 *             Copyright 1997, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * iu_name_list.h  --  header for the util/iu_name_list.blt.c file
 *
 *  I didn't see the point of writing a script to generate this - gjr
 * 
 *******************************************************************************
 */

#ifndef IU_NAME_LIST_H
#define IU_NAME_LIST_H

#include <string.h>
#include "token_search.h"

extern  TOK_TAB iu_name_list[];
extern  INT iu_name_ct;

/* This macro is not a function because the associated 'C' file
 * is a built file.  The following must be included
 * ahead of this:
 *   #include "include/token.h"
 *
 * This function checks if an IU is in the legal iu table, or
 * if it begins with "uth_".  Else, FALSE is returned.
 */
#define IS_LEGAL_IU(iu)                                      \
    ( tok_search ( iu_name_list, iu_name_ct, (iu) )          \
          ? TRUE                                             \
          : ( ! strncmp ( (iu), UTH_PREFIX, strlen(UTH_PREFIX) ) ) )
      

#endif

