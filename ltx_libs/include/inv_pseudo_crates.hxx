//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// inv_pseudo_crates.hxx  --  
//
// Copied from inv_hw_prober.h
//////////////////////////////////////////////////////////////////////
#ifndef INV_PSEUDO_CRATES_HXX
#define INV_PSEUDO_CRATES_HXX

#include "include/ltx_std.h"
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

/* constants related to variations of pseudo crates */
//note: these numbers must be unique and match those in all_configurator_rules
#define PSEUDO_VAR_NON_EE       0
#define PSEUDO_VAR_DEVICES      1

#define PSEUDO_VAR_DIG_CRATE0   2     //dig crate 0
#define PSEUDO_VAR_DIG_CRATE1   3     //dig crate 1
#define PSEUDO_VAR_DIG_CRATE2   4     //dig crate 2
#define PSEUDO_VAR_DIG_CRATE3   5     //dig crate 3

#define PSEUDO_VAR_SBUS_GPIB    6

#define PSEUDO_VAR_HSS_BUS      7


/* These are used by the driver pseudo crate*/
#define DRIVER_FILTER        "driver"
#define DRIVER_PREFIX        "DRIVER_"

//define the pseudo crate structure
typedef struct
    {
    WORD    bp_part;
    BYTE    bp_var;
    WORD    bp_rev;
    WORD    head_number;
    COUNT   crate_number;
} INV_PSEUDO_CRATE;



extern BOOL driver_is_present[TM_TABLE_SIZE];
extern BOOL virtual_gpib_read;

extern BOOL inv_synchro_pseudo_crates ( VOID **err_queue );
extern VOID check_for_mandatory_devices( VOID **err_queue );
extern VOID  inventory_GPIB_portable ( VOID **err_queue );


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

