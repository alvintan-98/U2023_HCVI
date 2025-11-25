/* inv_top_manager.h  -  Top-level routines for dealing with the IU
 *                       inventory and global constants

 *
 *           Copyright 1985 - 1996, LTX Corporation
 *
 *  Revision History:
 *
 *  98-08-27    ll      adding flags used to control inventory output files (in process_board_table() )
 *                      The declaration of the process_board_table() updated. 
 *  96-11-04  tbuswell  Added debug_inventory symbol
 *  96-10-02    gjr     Created
 */

#ifndef INV_TOP_MANAGER_H
#define INV_TOP_MANAGER_H

//the defines are moved into this file to be used by all subsystems
#include "include/inv_comm_defs.h"
#include "include/invfct.h"
/* SPRs 76749 & 76517 need access to this file */
#define IU_ALL_OUTPUT      "user_data/.utl_iu_all_output" /* <TESTER_DIR>/user_data/utl_iu_data */
#define TESTER_UNIQUE_SN   "user_data/.tester_unique_sn"
/* prototypes */

extern  WORD    INV_CHAN1_SET  ;
extern  INV_SET INV_CHAN1      ;
extern  INV_SET *INV_CHAN1_PTR ;

extern VOID init_inventory_file_names (
                                    TEXT *inventory_rules, TEXT *name_filter_binary,
                                    TEXT *ltx_uth_file,    TEXT *user_uth_file  );

extern BOOL read_inventory_files ( VOID **err_queue );
extern BOOL read_extm_inventory_files ( VOID **err_queue );
extern BOOL process_board_table ( VOID **err_queue, BOOL dump_db = TRUE );

extern WORD get_post_inventory_head_set( VOID **err_queue );
extern VOID check_rf3g_crystal ( VOID );

#endif /* INV_TOP_MANAGER_H */
