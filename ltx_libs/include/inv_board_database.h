/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/*
 *  inv_board_database.h - The functions which manage the inventory board database
 *
 *  Revision History:                                                   
 *
 *  02-05-22  son       move_to_board_table(BOARD_DBASE_ENTRY *entry, BOOL overwrite ) prototype added
 *  98-09-16  ll        name_filter_in_table() prototype added
 *  98-04-24  ll        move_to_board_table() prototype updated
 *  97-12-08  cheil     Added inv_handle_count.
 *  97-02-24    gjr     Added err_queue argument to add_board_names.
 *  96-11-04  tbuswell  Moved is_in_board_database() to inv_board_database_private.h
 *  96-10-02    gjr     created
 */

#ifndef INV_BOARD_DATABASE_H
#define INV_BOARD_DATABASE_H

#include "include/inv_board_db_structs.h"
#include "include/invfct.h"

/*******************************************************************
 * PUBLIC types of the board database 
 ******************************************************************/

/* These literals are used in the CONFIG_BOARD struct for setting ranges */
#define MAX_INV_WORD         0xFFFF
#define MIN_INV_WORD         0x0000

/* These are used by the hardware prober */
#define DRIVER_FILTER        "driver"
#define DRIVER_PREFIX        "DRIVER_"


/*******************************************************************
 * PUBLIC functions of the board database 
 ******************************************************************/

extern VOID free_board_db ( VOID );

extern VOID sort_board_database ( VOID **err_queue );
extern VOID find_all_crate_indices ( VOID **err_queue );

extern BOOL move_to_board_table ( BOARD_DBASE_ENTRY *entry );
extern BOOL move_to_board_table ( BOARD_DBASE_ENTRY *entry, BOOL overwrite );

extern BOOL inv_get_board_info ( BDHANDLE board, 
                                                        INV_BD_INFO *info, 
                                                        BD_INFO_ID which );

extern BOOL inv_get_bd_entry   ( BDHANDLE bd_handle,
                                                        BOARD_DBASE_ENTRY *entry );

extern BOARD_DBASE_ENTRY *inv_get_bd_entry_ptr( BDHANDLE bd_handle );
extern COUNT inv_get_bd_db_ct();

extern BOOL mark_board_as_deleted ( COUNT crate, COUNT slot, VOID **err_queue );
extern BOOL mark_crate_as_deleted ( COUNT crate, VOID **err_queue );
extern BOOL expunge_deleted_boards ( VOID **err_queue);

extern BOOL inv_get_ee_data ( BDHANDLE board, 
                                                     INV_ARRAY *data );

extern BOOL move_to_name_filter_table 
                                  ( TEXT *name, 
                                    TEXT *filter,
                                    WORD pn_pfx,
                                    WORD id,
                                    WORD var_min,
                                    WORD var_max,
                                    VOID **err_queue );

extern BOOL name_filter_in_table 
                                  ( TEXT *name, 
                                    const char *filter,
                                    WORD pn_pfx,
                                    WORD id,
                                    WORD var_min,
                                    WORD var_max);

extern BOOL extm_name_in_table (TEXT *name);
extern COUNT inv_handle_count ( VOID );
extern BOOL is_crate_in_bd_db ( COUNT crate );
extern BOOL is_board_in_bd_db ( COUNT crate, COUNT slot );
extern BOOL is_board_in_bd_db_unsorted ( COUNT crate, COUNT slot );

extern BDHANDLE cr_slot_to_handle (
                                   COUNT crate, COUNT slot, BOOL *handle_present ); 

#endif /* INV_BOARD_DATABASE_H */
