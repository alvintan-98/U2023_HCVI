/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/*
 *  inv_hw_prober.h - The hardware prober header for the inventory project
 *
 *  Revision History:                                                   
 *
 *  98-05-19    ll      Virtual crate assignment moved here
 *  98-04-29    ll      Added prototypes of inventory_* () functions
 *  97-06-06    gjr     Added the virtual_gpib_read switch
 *  96-09-05    gjr     created
 */


#ifndef INV_HW_PROBER_H
#define INV_HW_PROBER_H

#include "include/head_util.h"
#include "include/tm_types.h"

#define NO_TM_REQD       0    /* Used if the hardware doesn't require a driver     */
#define TMU_PLUS_WORDS   5    /* The number of WORDS in the tmu_plus array         */
                         
/* virtual crate number assignment */
#define CR_NUM_DRVR_1       ( MAX_CRATE_NUM + 1 )
#define CR_NUM_DRVR_2       ( MAX_CRATE_NUM + 2 )

/* in Fusion not used sys_gpib crate number is assigned to SBUS gpib */
#define CR_NUM_SYS_GPIB     ( MAX_CRATE_NUM + 3 )
#define CR_NUM_SBUS_GPIB    ( MAX_CRATE_NUM + 3 )

#define CR_NUM_USER_GPIB    ( MAX_CRATE_NUM + 4 )
#define CR_NUM_NON_EE       ( MAX_CRATE_NUM + 5 )
#define CR_NUM_DEVICES      ( MAX_CRATE_NUM + 6 )
#define CR_NUM_DELTA        ( MAX_CRATE_NUM + 7 )
#define CR_NUM_DELTA_HD1    ( MAX_CRATE_NUM + 8 )
#define CR_NUM_DELTA_HD2    ( MAX_CRATE_NUM + 9 )

/* constants related to variations of pseudo crates */
#define PSEUDO_VAR_NON_EE       0
#define PSEUDO_VAR_DEVICES      1

/* the following MUST be consecutive */
#define PSEUDO_VAR_DELTA        2
#define PSEUDO_VAR_DELTA_HD1    3
#define PSEUDO_VAR_DELTA_HD2    4
#define PSEUDO_VAR_SBUS_GPIB    5
#define PSEUDO_VAR_HSS_BUS      6

#define ANY_DRIVER_HEAD   0    /* This must be zero.  It is used for array indexing */
extern BOOL driver_is_present[MAX_HEAD_NUM + 1][TM_TABLE_SIZE];

extern VOID inventory_permanent_hw ( VOID **err_queue );
extern VOID inventory_extm_hw ( VOID **err_queue );
extern VOID extm_send_user_config ( VOID **err_queue );
extern VOID inventory_GPIB_portable ( VOID **err_queue );
extern VOID inventory_SBUS_GPIB ( VOID **err_queue );
extern VOID mark_portable_GPIB_as_deleted (VOID **err_queue );
extern VOID get_tc_tm_addr_info ();
//this is for compile the old TCIF code
extern BOOL get_tc_tm_addr_info (LWORD *lbif_regs_copy, LWORD *ph_ctrl_base_addr );
extern BOOL add_all_boards_in_crate ( COUNT crate, 
                                                         VOID **err_queue );
extern VOID check_for_mandatory_devices( VOID **err_queue );

extern BOOL virtual_gpib_read;

extern LWORD *lbif_regs_addr;
extern LWORD ph_control_base_addr [];

extern VOID  get_synchro_mainframe_crates( VOID **err_queue );
extern VOID  get_synchro_testhead_crates( VOID **err_queue );
#endif /* INV_HW_PROBER_H */
