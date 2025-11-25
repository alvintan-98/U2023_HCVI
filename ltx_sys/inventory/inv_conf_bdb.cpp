/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/* inv_conf_bdb.c : The configurator's interface to the board database.
 *                  Specialized routines just for the configurator.
 *
 * Revision History:
 * 97-02-28  tbuswell  Uses is_a_legal_board() for bounds checking.
 * 96-11-01  tbuswell  Created.
 */
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <signal.h>

#include "include/inv_pseudo_crates.hxx"
#include "include/tmid.h"
#include "inv_conf_bdb.h"
#include "inv_conf_util_iu_data.h"
#include "include/pr_libs.hxx"
#include "include/proc_args.hxx"

//private files only used in by functions in this file

/*-h- static COUNT convert_driver_slot ( COUNT crate, 
 *                                        COUNT slot 
 *                                        CONFIG_BOARD board )
 *
 *  crate - the crate number to check for
 *  slot  - the slot number to check for
 *  board - other board info to check
 *
 * This routine checks if the crate is a driver crate.  If it is, 
 * the slot is converted from the input value to the tmid number.
 * In order to get the tm name, we have to take the prefix 
 * DRIVER_PREFIX out of the name.
 */
static COUNT convert_driver_slot ( COUNT cr, 
                                    COUNT slot,
                                    CONFIG_BOARD board )
    {
    TEXT     altered_name [MAX_BD_NAME_LEN];
    COUNT    prefix_chars;

    CRATE_DATA *crate = get_crate(cr);
	SLOT_DATA* bp_data = bp_brd_slot(crate);
    if ( crate && bp_data && bp_data->data.id == TYPE_DRVR_PSEUDO_CRATE)  /* If there's backplane for this crate */
        { 
        prefix_chars = strlen ( DRIVER_PREFIX );
        strcpy ( altered_name, &(board.name[prefix_chars]) );
        slot = tmname_to_tmid ( altered_name );
        }
    
    return slot;
    }


/**************************************************************************/
/* The Board Database API function to serve the needs of the Configurator */
/**************************************************************************/

/*-h- BOOL is_in_board_database ( COUNT crate, COUNT slot, CONFIG_BOARD board, 
 *                                BDB_REF *handle ) 
 * 
 * crate - the crate number of the board
 * slot  - the slot number of the board
 * board - the structure which holds the board info to check for.
 * handle - the handle of the board sought
 * 
 * This function figures out if the the crate and slot input match any
 * boards in the board database.  If they do, the value of the handle for
 * that board is filled into the dereferenced pointer to the handle. Then,
 * the board in the board database is compared to the id information sent
 * in by the caller.  If they match, TRUE is returned.  If not, FALSE
 * is returned.  If the board is a driver, the slot is converted to the
 * driver tmid number before being tested.
 */
BOOL is_in_board_database( WORD crate, WORD slot, CONFIG_BOARD board, BDB_REF *handle)
    {
    SLOT_DATA         *board_entry = NULL;
    WORD              si = 0; //slot index in this crate
    COUNT             var_elem = 0;
    COUNT             rev_elem = 0;

    if (debug_inventory)
        pr(P_BTUP, "Query board at (%d %d) - ", crate, slot);
    /* Convert the slot if it is a driver board */
    if ( strstr ( board.name, DRIVER_PREFIX ) )
        {
        slot = convert_driver_slot ( crate, slot, board );
        }

    /* Get the handle */
    if ((board_entry = find_slot(crate, slot, &si)) == NULL)
        {
        if (debug_inventory)
            pr(P_BTUP, "not found!\n");
        return FALSE;
        }
       
    /* If the name table is NULL, or if the names don't match, don't go any further */
    if ( (! board_entry->name_filter) ||
         (board_entry->name_filter->name != board.name))//compare pointer address(in hash table)
        {
        if (debug_inventory)
            pr(P_BTUP, "name filter not match!\n");
        return FALSE;
        }

    /* check the status of the board and if it is not BD_STS_INST return FALSE */
    if( get_board_status(crate, board_entry) != BD_INSTALLED)
        {
        if (debug_inventory)
            pr(P_BTUP, "board status is not installed!\n");
        return FALSE;
        }

    /* Check to make sure that the arrays are present */
    if ( ! ( board.variation_begin && 
             board.variation_end   &&
             board.revision_begin  &&
             board.revision_end )     )
        {
        if (debug_inventory)
            pr(P_BTUP, "input board not configed!\n");
        return FALSE; //this is weird
        }
        
    /* Check that the variations are in range.  If they are, check to see
     * that the revisions are within range.  If they both pass, then there
     * is a match.
     */
    for ( var_elem = 0; var_elem < board.variation_cnt; var_elem++ )
        {
        if ( (board.variation_begin [var_elem] <= board_entry->data.variation) &&
             (board.variation_end   [var_elem] >= board_entry->data.variation) )
            {
            for ( rev_elem = 0; rev_elem < board.revision_cnt; rev_elem++ )
                {
                if ( (board.revision_begin [rev_elem] <= board_entry->data.rev_level) &&
                     (board.revision_end   [rev_elem] >= board_entry->data.rev_level) )
                    {
                    if (handle)
                        *handle = crate << 16 | si;
                    if (debug_inventory)
                        pr(P_BTUP, "found, board handle %d\n", *handle);
                    return TRUE;
                    }
                }
            }
        }

    if (debug_inventory)
        pr(P_BTUP, "range not found!\n");
    return FALSE;
    }

/*-h- IU_DATA *bdb_query( INT crate, INT slot, CONFIG_BOARD board) 
 * 
 *       crate - \
 *       slot  - +- Self explanatory.
 *       board - /
 *
 * See if a board that matches the crate, slot, board specification is
 * in the board database.
 * Returns a new IU_DATA instance that contains just the board matched.
 */
IU_DATA *bdb_query( INT crate, INT slot, CONFIG_BOARD board)
    {
    IU_DATA *ret = (IU_DATA *) NULL;
    BDB_REF handle = 0;

    //don't process the crate if it's powered down, when the backplane is the first to check,
    //it returns NULL and it will prevent the entire crate to be checked
    if (crate_powered_down(crate))
        return NULL; 
    
    if( is_in_board_database( crate, slot, board, &handle) )
        {
        ret = iudata_create("BDB Query Result");
        iudata_add_board( ret, iudata_board_create( handle ) );
        }

    return ret;
    }


