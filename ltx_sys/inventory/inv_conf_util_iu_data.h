/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/* inv_conf_util_iu_data.h : Prototypes and typedefs for IU_DATA and
 *                           IU_DATA_BOARD structs
 *
 * Revision History:
 * 96-10-15  tbuswell  Created.
 *
 */
#ifndef _INV_CONF_UTIL_IU_DATA_H
#define _INV_CONF_UTIL_IU_DATA_H

#include "inv_iu_database.h"

/* These are the operations supported by the iudata_op() routine */
typedef enum { UNION, INTERSECT, EITHER_OR } IU_DATA_OP;

/****************************************
 * IU_DATA Routines
 ****************************************/
/* Constructor */
IU_DATA *iudata_create(const char * name);
/* Destructor */
VOID iudata_destroy(IU_DATA *iu);
/* Member accessors -- get methods return the actual data, not copies */
CHAN_SET *iudata_get_channels(IU_DATA *iu);
GENERIC_LIST *iudata_get_boards(IU_DATA *iu);
const char *iudata_get_name(IU_DATA *iu);
COUNT iudata_next_channel(IU_DATA *iu);

VOID iudata_set_channels(IU_DATA *iu, CHAN_SET *newset);
/* Operations */
BOOL iudata_op(IU_DATA *op_a, IU_DATA_OP operation, IU_DATA *op_b,
               IU_DATA *result);
/* Utility routines */
VOID iudata_add_board(IU_DATA *iu, IU_DATA_BOARD *board);
VOID iudata_add_single_channel( IU_DATA *iu, WORD chan );
VOID iudata_display( FILE *output, IU_DATA *iu);
IU_DATA *iudata_copy(IU_DATA *iu);


/****************************************
 * IU_DATA_BOARD Routines
 ****************************************/
/* Constructor */
IU_DATA_BOARD *iudata_board_create(BDB_REF brd);
/* Destructor */
VOID iudata_board_destroy(IU_DATA_BOARD *brd);
/* Member accessors -- get methods return the actual data, not copies */
BDB_REF iudata_board_get_board(IU_DATA_BOARD *brd);
CHAN_SET *iudata_board_get_channels(IU_DATA_BOARD *brd);
VOID iudata_board_set_channels(IU_DATA_BOARD *brd, CHAN_SET *chans);

/****************************************
 * Utility routines *
 ****************************************/
IU_DATA_BOARD *iudata_board_copy(IU_DATA_BOARD *brd);
VOID iudb_dump(FILE *output, IUDB_HANDLE db);
VOID iudb_summary(FILE *output);
#endif
