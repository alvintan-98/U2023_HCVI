/*******************************************************************************
 *             Copyright 2001, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * directed_calibration.h  --  
 * 
 * 2003-05-07 jvf   SPR 74551 - added extern "C" for tm_dir_cal routines
 *******************************************************************************
 */

#ifndef DIRECTED_CALIBRATION_H
#define DIRECTED_CALIBRATION_H

#include "include/ltx_std.h"

/* Opcodes that go to all drivers */
typedef enum 
    {
    DIR_CAL_OP_ADD_CALFACTOR     = 0,
    DIR_CAL_OP_DELETE_CALFACTORS
    }  DIR_CAL_GBL_OPCODES;

/*these constants are copied from tcif_cmds.h, they were defined as commands*/
/*before and now since TC does it all, they are defined as constants here*/
/* Tells the tcif to bring back directed cal stuff 0x371 - 0x38f */
enum DIR_CAL_SPEC_TYPE
{
    DIR_CAL_CALSPECS = 0,
    DIR_CAL_CF_SPECS,
    DIR_CAL_AP_SPECS,
    DIR_CAL_LD_SPECS
};

#define MAX_DIR_CAL_ID_STR     24
#define MAX_DIR_CAL_PARAMETERS  4  /* Number of user-specifiable params for calspecs */
#define MAX_DIR_CAL_LTX_PARAMS 10  /* Number of ltx-specifiable params for calfactors*/

typedef  union
    {
    WORD     wd;
    LWORD    lwd;
    INT      intgr;
    FLOAT    flt;
    DOUBLE   dbl;
    }  DIR_CAL_CALFACTOR_DATA_PT;

typedef enum
    {
    /* Basic Types */
    DIR_CAL_SINGLE_WORD   = 1 << 0,
    DIR_CAL_SINGLE_LWORD  = 1 << 1,
    DIR_CAL_SINGLE_LCOUNT = 1 << 2,
    DIR_CAL_SINGLE_FLOAT  = 1 << 3,
    DIR_CAL_SINGLE_DOUBLE = 1 << 4,
    DIR_CAL_WORD_LIST     = 1 << 5,  
    DIR_CAL_LWORD_LIST    = 1 << 6,  
    DIR_CAL_LCOUNT_LIST   = 1 << 7,  
    DIR_CAL_FLOAT_LIST    = 1 << 8,  
    DIR_CAL_DOUBLE_LIST   = 1 << 9,

    /* Derived Word/Lword/Int Types */ 
    DIR_CAL_ANY_WORD            = DIR_CAL_SINGLE_WORD  | DIR_CAL_WORD_LIST    ,
    DIR_CAL_ANY_LWORD           = DIR_CAL_SINGLE_LWORD | DIR_CAL_LWORD_LIST   ,
    DIR_CAL_ANY_LCOUNT          = DIR_CAL_SINGLE_LCOUNT| DIR_CAL_LCOUNT_LIST  ,
    DIR_CAL_ANY_SGL_LCOUNT_TYP  = DIR_CAL_SINGLE_WORD  | DIR_CAL_SINGLE_LWORD | DIR_CAL_SINGLE_LCOUNT,
    DIR_CAL_ANY_LCOUNT_TYP_LIST = DIR_CAL_WORD_LIST    | DIR_CAL_LWORD_LIST   | DIR_CAL_LCOUNT_LIST  ,
    DIR_CAL_ANY_LCOUNT_TYP      = DIR_CAL_ANY_WORD     | DIR_CAL_ANY_LWORD    | DIR_CAL_ANY_LCOUNT   ,

    /* Derived Float/Double types */
    DIR_CAL_ANY_FLOAT        = DIR_CAL_SINGLE_FLOAT  | DIR_CAL_FLOAT_LIST   ,
    DIR_CAL_ANY_DOUBLE       = DIR_CAL_SINGLE_DOUBLE | DIR_CAL_DOUBLE_LIST  ,
    DIR_CAL_ANY_SGL_FLT_DBL  = DIR_CAL_SINGLE_FLOAT  | DIR_CAL_SINGLE_DOUBLE,
    DIR_CAL_ANY_FLT_DBL_LIST = DIR_CAL_FLOAT_LIST    | DIR_CAL_DOUBLE_LIST  ,
    DIR_CAL_ANY_FLT_DBL      = DIR_CAL_ANY_FLOAT     | DIR_CAL_ANY_DOUBLE
    }  DIR_CAL_DATA_TYPES;


/* Driver-only functions, in tm_tbox/tbox.dir */
#ifdef _LTX_CXX
extern "C"
{
#endif
LWORD tm_dir_cal_del_calfactor( WORD hd, TEXT *cal_name );
LWORD tm_dir_cal_add_calfactor( WORD hd, TEXT *cal_name, WORD num_data_typ,
                                LCOUNT *data_type,
                                DIR_CAL_CALFACTOR_DATA_PT *calfactor );
#ifdef _LTX_CXX
}
#endif

#endif

