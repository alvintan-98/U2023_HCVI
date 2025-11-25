/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/* generic_list.c : A generic linked list used by the inventory subsystem.
 *
 * See the documentation in generic_list.h for more information.
 *
 * Revision History:
 * 96-10-21  tbuswell  Fixed to work with g++ (Added casts)
 * 96-10-14  tbuswell  Created.
 *
 */
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include "inv_generic_list.h"

/*-h- static GENERIC_LIST *list_new(VOID) 
 * 
 * This routine allocates the memory for a new GENERIC_LIST node
 */
static GENERIC_LIST *list_new(VOID)
    {
    GENERIC_LIST *ret = (GENERIC_LIST *) malloc( sizeof( GENERIC_LIST ) );

    if( ret )
        {
        ret->next = (GENERIC_LIST *) NULL;
        ret->data = (VOID *) NULL;
        }
    
    return ret;
    }

/*-h- GENERIC_LIST *list_add(GENERIC_LIST *next, VOID *data) 
 * 
 *       *next - The node to follow this new node.
 *       *data - The data to add to the list.
 *
 * This creates a new node in a linked list whose 'next' member is 'next'.
 * In other words, if you constantly call this function on the head of
 * the list, you will get stack behavior.
 *
 * NULL for 'data' is not valid. (Garbage input).
 */
GENERIC_LIST *list_add(GENERIC_LIST *list, VOID *data)
    {
    GENERIC_LIST *ret;
    
    ret = list_new();

    if( ret )
        {
        ret->data = data;
        ret->next = list;
        }

    return ret;
    }

/*-h- GENERIC_LIST *list_del(GENERIC_LIST *list) 
 * 
 *       *list - The list to remove an element from.
 *
 * Delete the first node in 'list' and return the 'next' item in the
 * list. (Stack behavior).
 * 
 */
GENERIC_LIST *list_del(GENERIC_LIST *list)
    {
    GENERIC_LIST *ret = list;

    if( list )
        {
        ret = list->next;
        list->data = (VOID *) NULL; /* Bother with this since even after
                                     * we free it, the memory might be
                                     * hanging around */
        free( list );
        }

    return ret;
    }

/*-h- GENERIC_LIST *list_next(GENERIC_LIST *node); 
 * 
 *       node - The node to get the next of kin for
 *
 * This routine returns the next node in the GENERIC_LIST *after
 * the node 'node'.
 */
GENERIC_LIST *list_next(GENERIC_LIST *node)
    {
    return node->next;
    }

/*-h- VOID *list_data(GENERIC_LIST *node); 
 * 
 *       node - The node to get the data for
 *
 * This routine returns the data contained in 'node'.
 */
VOID *list_data(GENERIC_LIST *node)
    {
    return node->data;
    }

/*-h- GENERIC_LIST *create_reversed_list(GENERIC_LIST *list) 
 * 
 *       *list - The input list
 *
 * This function creates a new list in reverse order such that
 * the first input list item ends up at the bottom of the list.
 * Note that this mallocs a new list, but does not malloc new data.
 */
GENERIC_LIST *create_reversed_list(GENERIC_LIST *list)
    {
    GENERIC_LIST *ret = (GENERIC_LIST *)NULL;

    for (; list != NULL; list = list_next(list))
        {
        ret = list_add( ret, list_data( list ) );
        }
    return ret;
    }
