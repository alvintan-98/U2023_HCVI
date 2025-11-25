/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/*
 *  inv_iu_database.h - The functions which manage the inventory IU database
 *
 *  Revision History:                                                   
 *
 *  96-10-10    gjr     created
 */

#ifndef INV_IU_DATABASE_H
#define INV_IU_DATABASE_H

/*******************************************************************
 * PUBLIC types of the IU database
 ******************************************************************/

/* Define BDB_REF as LWORD, this is used internally, not by the "restricted_board_xxx"
 * calls, where a WORD was used
 *
 * Note: a BDB_REF is defined as CRATE_NUM << 16 | SLOT_INDEX
 * We used SLOT_INDEX instead of SLOT_NUM because by using index, we can directly get the
 * board data.
 */
//typedef LWORD BDB_REF; //moved to tester_board_database.hxx
#include "include/tester_board_database.hxx"
#include "inv_chan_set.h"
#include "inv_generic_list.h"

/* The IU_DATA_BOARD struct holds a single board entry in a given IU */
typedef struct board_list
    {
    BDB_REF            board;       /* The board handle for this node */
    CHAN_SET          *channels;   /* The channels this board is used by*/
    }  IU_DATA_BOARD;


/* The IU_DATA struct constitutes the data portion of an IU entry in the
 * database 
 */
typedef struct iu_data
    {
    const char     *iu_name;        /* The pointer to the IU name */
    CHAN_SET       *complete_chan; /* A bitmask that tells (boolean)
                                    * on which channels the iu is complete.
                                    */
    GENERIC_LIST   *first_board;   /* The first board in a linked list of
                                    * boards.
                                    */
    } IU_DATA;


/* IUDB_HANDLE is a pointer to a specific IU database.  This pointer
 * is returned as a handle, since the data structures managing the database
 * are private.
 */
typedef VOID*  IUDB_HANDLE;


/************************************************************************
 * PUBLIC FUNCTION PROTOTYPES 
 ************************************************************************/

/* For the top-level inventory routine */
BOOL init_head_database  (  );


/* For the configurator */
extern IUDB_HANDLE iudb_create(VOID);
extern VOID iudb_free(IUDB_HANDLE which_db);
extern IUDB_HANDLE get_iu_database (); 
extern BOOL iudb_add_iu( IU_DATA *iu, IUDB_HANDLE which_db );
extern BOOL iudb_append_iu( IU_DATA *iu, IUDB_HANDLE which_db );
extern BOOL iudb_del_iu( TEXT * iu, IUDB_HANDLE which_db );

extern IU_DATA *iudb_get_iu(const char *iu_name,
                                                 IUDB_HANDLE which_db );
extern GENERIC_LIST *iudb_get_iu_list( IUDB_HANDLE which_db );
extern IU_DATA *alloc_new_iu ( VOID );
extern IU_DATA_BOARD *alloc_new_iu_data_bd (VOID);
extern BOOL iu_copy ( IU_DATA *copy_to, IU_DATA *copy_from );
extern
    BOOL bd_copy ( IU_DATA_BOARD *copy_to, IU_DATA_BOARD *copy_from );
extern
    BOOL merge_iu_entries ( IU_DATA *merge_to, IU_DATA *copy_from );
extern BOOL convert_iu_database_to_tc_format ( );
#endif /* INV_IU_DATABASE_H */
