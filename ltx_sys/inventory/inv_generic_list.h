/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/* generic_list.h : A generic linked list used by the inventory subsystem.
 *
 * Revision History:
 * 96-10-14  tbuswell  Created.
 *
 */
#ifndef _GENERIC_LIST_H
#define _GENERIC_LIST_H

#include "include/ltx_std.h"

/* This is a linked list for storing data of unknown meaning.
 * What the data means is up to the user of the structure.
 */
typedef struct _GENERIC_LIST 
    {
        VOID *data;
        struct _GENERIC_LIST *next;
    } GENERIC_LIST;

/* list_add() and list_del() should be used in the following context:
 *
 * GENERIC_LIST *mylist;
 * FOO *mydata;
 * .....
 * mylist = list_add( mylist, mydata );
 * mylist = list_del( mylist );
 *
 */
GENERIC_LIST *list_add(GENERIC_LIST *list, VOID *data );
GENERIC_LIST *list_del(GENERIC_LIST *list);

GENERIC_LIST *list_next(GENERIC_LIST *node);
VOID *list_data(GENERIC_LIST *node);
GENERIC_LIST *create_reversed_list(GENERIC_LIST *list);
    
#endif
