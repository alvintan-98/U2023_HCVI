/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/* inv_conf_util_config_board.c : utility functions for creating/destroying
 *  CONFIG_BOARD structures.
 *
 * Revision History:
 * 96-10-30  tbuswell  Created.
 *
 */
#include <stdio.h>
#include <stdlib.h>
#include "inv_conf_util_range.h"
#include "inv_conf_bdb.h"

/*-h- static CONFIG_BOARD *allocate_config_board(VOID) 
 * 
 * Allocate the CONFIG_BOARD structure.
 *
 */
static CONFIG_BOARD *allocate_config_board(VOID)
    {
    CONFIG_BOARD *ret;

    ret = (CONFIG_BOARD *) malloc( sizeof( CONFIG_BOARD ) );
    if( ! ret )
        {
        exit(1);
        }
    ret->name = (TEXT *) NULL;
    ret->revision_begin = (WORD *) NULL;
    ret->revision_end = (WORD *) NULL;
    ret->revision_cnt = 0;
    ret->variation_begin = (WORD *) NULL;
    ret->variation_end = (WORD *) NULL;
    ret->variation_cnt = 0;
    return ret;
    }

/*-h- static VOID allocate_config_board_ranges(CONFIG_BOARD *instance) 
 * 
 *       *instance - The instance to modify.
 *
 * Allocate the storage for the revision_{begin,end} and variation_{begin,end}
 * based on {revision,variation}_cnt.  Existing storage is free()-ed, existing
 * values are lost.
 */
static VOID allocate_config_board_ranges(CONFIG_BOARD *instance)
    {
    if( instance )
        {
        /* Free existing memory */
        if( instance->revision_begin ) free( instance->revision_begin );
        if( instance->revision_end ) free( instance->revision_end );
        if( instance->variation_begin ) free( instance->variation_begin );
        if( instance->variation_end ) free( instance->variation_end );

        /* Allocate revision memory */
        if( instance->revision_cnt )
            {
            instance->revision_begin =
                (WORD *) malloc( sizeof(WORD) * instance->revision_cnt );
            if( ! instance->revision_begin )
                {
                exit(1); 
                }

            instance->revision_end =
                (WORD *) malloc( sizeof(WORD) * instance->revision_cnt );
            if( ! instance->revision_end )
                {
                exit(1); 
                }
            
            }
        else
            instance->revision_begin = instance->revision_end = (WORD *) NULL;

        /* Allocate variation memory */
        if( instance->variation_cnt )
            {
            instance->variation_begin =
                (WORD *) malloc( sizeof(WORD) * instance->variation_cnt );
            if( ! instance->variation_begin )
                {
                exit(1); 
                }

            instance->variation_end =
                (WORD *) malloc( sizeof(WORD) * instance->variation_cnt );
            if( ! instance->variation_end )
                {
                exit(1); 
                }
            
            }
        else
            instance->variation_begin = instance->variation_end = (WORD *) NULL;
        }
    }



/*-h- CONFIG_BOARD *config_board_create_query(TEXT * name, GENERIC_LIST *rev, GENERIC_LIST *var) 
 * 
 *       name - The name of the board.
 *       *rev - The list of RANGE's for the revision.
 *       *var - The list of RANGE's for the variation.
 *
 * Create an instance for a piece of hardware that has a variety of acceptable
 * revisions/variations.  Meat of this routine is converting the GENERIC_LISTs
 * of RANGE's into WORD arrays.
 * The lists are destroyed.
 */
CONFIG_BOARD *config_board_create_query(TEXT * name, GENERIC_LIST *rev,
                                        GENERIC_LIST *var)
    {
    CONFIG_BOARD *ret = allocate_config_board();
    GENERIC_LIST *i;
    RANGE *range;

    /* Assign the name */
    ret->name = name;

    /* Determine how many revision ranges there are */
    for( ret->revision_cnt = 0, i = rev; i != NULL; i = list_next( i ) )
        ret->revision_cnt++;
    /* Determine how many variation ranges there are */
    for( ret->variation_cnt = 0, i = var; i != NULL; i = list_next( i ) )
        ret->variation_cnt++;
    allocate_config_board_ranges( ret );

    /* Assign revisions */
    for( ret->revision_cnt = 0, i = rev; i != NULL; i = list_del(i), ret->revision_cnt++)
        {
        range = (RANGE *) list_data( i );
        ret->revision_begin[ ret->revision_cnt ] = range_begin( range );
        ret->revision_end[ ret->revision_cnt ] = range_end( range );
        range_del( range );
        }

    /* Assign variations */
    for( ret->variation_cnt = 0, i = var; i != NULL; i = list_del(i), ret->variation_cnt++)
        {
        range = (RANGE *) list_data( i );
        ret->variation_begin[ ret->variation_cnt ] = range_begin( range );
        ret->variation_end[ ret->variation_cnt ] = range_end( range );
        range_del( range );
        }

    return ret;
    }

/*-h- VOID config_board_destroy( CONFIG_BOARD *instance ) 
 * 
 *       *instance - The instance to destroy.
 *
 * Destroy an instance of the CONFIG_BOARD structure.
 */
VOID config_board_destroy( CONFIG_BOARD *instance )
    {
    if( instance )
        {
        instance->revision_cnt = 0;
        instance->variation_cnt = 0;
        /* Make use of the fact that for _cnt=0, allocate_conf... wont
         * do any allocation, it will just free existing memory.
         */
        allocate_config_board_ranges( instance );
        free( instance );
        }
    }

