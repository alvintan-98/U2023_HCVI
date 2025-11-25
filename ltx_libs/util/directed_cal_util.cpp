/*******************************************************************************
 *             Copyright 2001, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * directed_cal_util.c  --  Data table for directed cal, used only by
 *                          LED and TCIF.
 * 
 *******************************************************************************
 */
#include <string.h>
#include <ctype.h>
#include "include/tm_types.h"
#include "include/streq.h"
#include "directed_cal_util.h"



/*********************** DEFINITIONS **************************************/
#define DC_SZ_PTR(x)  sizeof(x)/sizeof(x[0]),(x)

typedef struct
    {
    TEXT   ltx_caltype[MAX_DIR_CAL_ID_STR];  /* The name of the ltx caltype */
    WORD   port_idx_min;                     /* The minimum port idx in the array of data types */
    WORD   port_idx_max;                     /* The maximum port idx in the array of data types */
    WORD   num_data_typ;                     /* The number of data types    */
    LCOUNT *data_typ;                        /* The array of data types     */
    } DIR_CAL_LTX_CAL_INFO;

typedef struct
    {
    LWORD        max_age;             /* The maximum recommended age in days */
    BOOL         depends_on_scm;      /* Do these calfactors depend upon the scm?    */
    BOOL         is_interpolable;     /* Can you interpolate floats for these calfactors?       */
    const char  *caltype_id_str;      /* The id string for this caltype              */
    WORD         num_params;          /* The number of data-type parameters for this caltype */
    DIR_CAL_DATA_TYPES *param_arr;    /* The array of data-types for this caltype    */
    WORD         num_calstr;          /* The number of ltx calfactor strings for this user caltype */
    DIR_CAL_LTX_CAL_INFO *calstr;      /* The array of ltx calfactor strings */
    } DIR_CAL_USER_INFO_TAB;

typedef struct
    {
    WORD         tmid;                /* The tmid number                     */
    WORD         max_chans;           /* The max channel number for this tm  */
    const char  *filter;             /* The filter used to determine boards that affect the calfactors */
    WORD         num_caltypes;        /* The number of caltypes for this tm  */
    DIR_CAL_USER_INFO_TAB *tab;       /* The table of caltypes for this tm   */
    } DIR_CAL_TM_INFO_TAB;


/***********************  PROTOTYPES **************************************/
static DIR_CAL_TM_INFO_TAB   *dir_cal_get_tm_info_tab(WORD tmid);
static DIR_CAL_USER_INFO_TAB *dir_cal_get_user_info_tab (WORD tmid,
                                                          LWORD user_caltype);

/***********************  GLOBALS  **************************************/

/***************************************************/
/* These are the data types of the user-caltypes.  */
/***************************************************/
DIR_CAL_DATA_TYPES rfp_user_scalar_src[]     = { DIR_CAL_ANY_LCOUNT_TYP,       /* Chans */
                                                 DIR_CAL_ANY_DOUBLE };         /* Frequency */

DIR_CAL_DATA_TYPES rfp_user_scalar_msr[]     = { DIR_CAL_ANY_LCOUNT_TYP,       /* Chans */
                                                 DIR_CAL_ANY_DOUBLE };         /* Frequency */

DIR_CAL_DATA_TYPES rfp_user_scalar_noise[]   = { DIR_CAL_ANY_LCOUNT_TYP,       /* Chans */
                                                 DIR_CAL_ANY_DOUBLE };         /* Frequency */

DIR_CAL_DATA_TYPES rfp_user_vector_oneport[] = { DIR_CAL_ANY_LCOUNT_TYP,       /* Chans */
                                                 DIR_CAL_ANY_DOUBLE };         /* Frequency */

DIR_CAL_DATA_TYPES rfp_user_vector_twoport[] = { DIR_CAL_ANY_SGL_LCOUNT_TYP,   /* Chan 1 */
                                                 DIR_CAL_ANY_SGL_LCOUNT_TYP,   /* Chan 2 */
                                                 DIR_CAL_ANY_DOUBLE };         /* Frequency */


DIR_CAL_DATA_TYPES rfmp_user_scalar_src[]    = { DIR_CAL_ANY_LCOUNT_TYP,       /* Chans */
                                                 DIR_CAL_ANY_DOUBLE };         /* Frequency */

DIR_CAL_DATA_TYPES rfmp_user_scalar_msr[]     = { DIR_CAL_ANY_LCOUNT_TYP,       /* Chans */
                                                  DIR_CAL_ANY_DOUBLE };         /* Frequency */

DIR_CAL_DATA_TYPES rfmp_user_scalar_noise[]   = { DIR_CAL_ANY_LCOUNT_TYP,       /* Chans */
                                                  DIR_CAL_ANY_DOUBLE };         /* Frequency */

DIR_CAL_DATA_TYPES rfmp_user_vector_oneport[] = { DIR_CAL_ANY_LCOUNT_TYP,       /* Chans */
                                                  DIR_CAL_ANY_DOUBLE };         /* Frequency */

DIR_CAL_DATA_TYPES rfmp_user_vector_twoport[] = { DIR_CAL_ANY_SGL_LCOUNT_TYP,   /* Chan 1 */
                                                  DIR_CAL_ANY_SGL_LCOUNT_TYP,   /* Chan 2 */
                                                  DIR_CAL_ANY_DOUBLE };         /* Frequency */

/******************************************************************************/
/*  These are the specific LTX-only information for each specific ltx caltype */
/******************************************************************************/

/*                                  port     path     freq       calfactor */
LCOUNT  rfp_scalar_data_arr[]   = { TM_WORD, TM_WORD, TM_DOUBLE, TM_FLOAT };
LCOUNT  rfmp_scalar_data_arr[]  = { TM_WORD, TM_WORD, TM_DOUBLE, TM_FLOAT };

/*                                   port     measpath srcpath  tone     err_term  freq      cf_real   cf_imag */
LCOUNT  rfp_oneport_data_arr[]   = { TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_DOUBLE, TM_FLOAT, TM_FLOAT };
LCOUNT  rfmp_oneport_data_arr[]  = { TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_DOUBLE, TM_FLOAT, TM_FLOAT };

/*                                   portmeas portsrc  measpath srcpath  tone     err_term  freq      cf_real   cf_imag */
LCOUNT  rfp_twoport_data_arr[]   = { TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_DOUBLE, TM_FLOAT, TM_FLOAT };
LCOUNT  rfmp_twoport_data_arr[]  = { TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_WORD, TM_DOUBLE, TM_FLOAT, TM_FLOAT };

/* This is pretty straightforwad except for the 0,0 and 0,1 lines.  We are trying to tell
 * the directed cal engine which of the above data types represent ports.  Use
 * DC_NOPORT (in header file) if port is not any  of the parameters.
 */
DIR_CAL_LTX_CAL_INFO rfp_str_scalar_src    [] = { { "source_onetone"      , 0, 0, DC_SZ_PTR(rfp_scalar_data_arr ) }    ,
                                                  { "source_twotone"      , 0, 0, DC_SZ_PTR(rfp_scalar_data_arr ) }    ,
                                                  { "gen_mode_level"      , 0, 0, DC_SZ_PTR(rfp_scalar_data_arr ) }    };   
DIR_CAL_LTX_CAL_INFO rfp_str_scalar_msr    [] = { { "measure_rfpath"      , 0, 0, DC_SZ_PTR(rfp_scalar_data_arr ) }    ,
                                                  { "measure_ifpath"      , 0, 0, DC_SZ_PTR(rfp_scalar_data_arr ) }    };   
DIR_CAL_LTX_CAL_INFO rfp_str_scalar_noise  [] = { { "noise_figure"        , 0, 0, DC_SZ_PTR(rfp_scalar_data_arr ) }    ,
                                                  { "gain_bandwidth"      , 0, 0, DC_SZ_PTR(rfp_scalar_data_arr ) }    };   
DIR_CAL_LTX_CAL_INFO rfp_str_vector_oneport[] = { { "oneport_vector"      , 0, 0, DC_SZ_PTR(rfp_oneport_data_arr) }    };   
DIR_CAL_LTX_CAL_INFO rfp_str_vector_twoport[] = { { "twoport_08_vector"   , 0, 1, DC_SZ_PTR(rfp_twoport_data_arr) }    ,
                                                  { "twoport_12_vector"   , 0, 1, DC_SZ_PTR(rfp_twoport_data_arr) }    ,
                                                  { "twoport_16_vector"   , 0, 1, DC_SZ_PTR(rfp_twoport_data_arr) }    };
                                                                                        
DIR_CAL_LTX_CAL_INFO rfmp_str_scalar_src    [] = { { "source_onetone"     , 0, 0, DC_SZ_PTR(rfmp_scalar_data_arr) }    ,
                                                   { "source_twotone"     , 0, 0, DC_SZ_PTR(rfmp_scalar_data_arr ) }    ,
                                                   { "gen_mode_level"     , 0, 0, DC_SZ_PTR(rfmp_scalar_data_arr ) }    ,
                                                   { "quad_port_src_cal"  , 0, 0, DC_SZ_PTR(rfmp_scalar_data_arr ) }    };   
DIR_CAL_LTX_CAL_INFO rfmp_str_scalar_msr    [] = { { "measure_rfpath"     , 0, 0, DC_SZ_PTR(rfmp_scalar_data_arr ) }    ,
                                                   { "measure_ifpath"     , 0, 0, DC_SZ_PTR(rfmp_scalar_data_arr ) }    };   
DIR_CAL_LTX_CAL_INFO rfmp_str_scalar_noise  [] = { { "noise_figure"       , 0, 0, DC_SZ_PTR(rfmp_scalar_data_arr ) }    ,
                                                   { "gain_bandwidth"     , 0, 0, DC_SZ_PTR(rfmp_scalar_data_arr ) }    };   
DIR_CAL_LTX_CAL_INFO rfmp_str_vector_oneport[] = { { "oneport_vector"     , 0, 0, DC_SZ_PTR(rfmp_oneport_data_arr) }    };   
DIR_CAL_LTX_CAL_INFO rfmp_str_vector_twoport[] = { { "twoport_08_vector"  , 0, 1, DC_SZ_PTR(rfmp_twoport_data_arr) }    ,
                                                   { "twoport_12_vector"  , 0, 1, DC_SZ_PTR(rfmp_twoport_data_arr) }    ,
                                                   { "twoport_16_vector"  , 0, 1, DC_SZ_PTR(rfmp_twoport_data_arr) }    };


DIR_CAL_USER_INFO_TAB rfp_cal_info_tab [] =
{
    /* max depends  interp-                                          */
    /* age on_scm,  olable,  caltype_id_str,   MACRO(param_arr_ptr)  */
    {   30  , YES,     YES, "SOURCE"         , DC_SZ_PTR(rfp_user_scalar_src    ), DC_SZ_PTR(rfp_str_scalar_src    ) },
    {   30  , YES,     YES, "MEASURE"        , DC_SZ_PTR(rfp_user_scalar_msr    ), DC_SZ_PTR(rfp_str_scalar_msr    ) },
    {   30  , YES,     YES, "NOISE_FIGURE"   , DC_SZ_PTR(rfp_user_scalar_noise  ), DC_SZ_PTR(rfp_str_scalar_noise  ) },
    {   30  , YES,      NO, "ONEPORT_VECTOR" , DC_SZ_PTR(rfp_user_vector_oneport), DC_SZ_PTR(rfp_str_vector_oneport) },
    {   30  , YES,      NO, "TWOPORT_VECTOR" , DC_SZ_PTR(rfp_user_vector_twoport), DC_SZ_PTR(rfp_str_vector_twoport) },
};

DIR_CAL_USER_INFO_TAB rfmp_cal_info_tab [] =
{
    /* max depends  interp-                                          */
    /* age  on_scm,  olable, caltype_id_str,   MACRO(param_arr_ptr)  */
    {   30  , YES,      YES, "SOURCE"         , DC_SZ_PTR(rfmp_user_scalar_src    ), DC_SZ_PTR(rfmp_str_scalar_src    ) },
    {   30  , YES,      YES, "MEASURE"        , DC_SZ_PTR(rfmp_user_scalar_msr    ), DC_SZ_PTR(rfmp_str_scalar_msr    ) },
    {   30  , YES,      YES, "NOISE_FIGURE"   , DC_SZ_PTR(rfmp_user_scalar_noise  ), DC_SZ_PTR(rfmp_str_scalar_noise  ) },
    {   30  , YES,       NO, "ONEPORT_VECTOR" , DC_SZ_PTR(rfmp_user_vector_oneport), DC_SZ_PTR(rfmp_str_vector_oneport) },
    {   30  , YES,       NO, "TWOPORT_VECTOR" , DC_SZ_PTR(rfmp_user_vector_twoport), DC_SZ_PTR(rfmp_str_vector_twoport) },
};


DIR_CAL_TM_INFO_TAB dir_cal_tm_info_tab [] =
{
    /* TMID            max_chans  , cal inventory filter , user_table  */
    { TM_RFP            , 16      , "pin"                , DC_SZ_PTR(rfp_cal_info_tab)          },
    { TM_RFMP           , 34      , "pin"                , DC_SZ_PTR(rfmp_cal_info_tab)         },
};


/*-h- WORD get_dir_cal_max_chans(WORD tmid) 
 *  Returns the max channel number for the TM
 */
WORD get_dir_cal_max_chans(WORD tmid)
    {
    LWORD dir_cal_tm_info_tab_ct = sizeof(dir_cal_tm_info_tab)/sizeof(dir_cal_tm_info_tab[0]);
    WORD i;

    for (i = 0; i < dir_cal_tm_info_tab_ct; i++)
        {
        if (tmid == dir_cal_tm_info_tab[i].tmid)
            {
            return dir_cal_tm_info_tab[i].max_chans;
            }
        }
    return 0;
    }

/*-h- static DIR_CAL_TM_INFO_TAB *dir_cal_get_tm_info_tab(WORD tmid) 
 * 
 *       tmid - The tmid table to find.
 *
 *  Returns the pointer to the TM table for the tmid passed in.
 */
static DIR_CAL_TM_INFO_TAB *dir_cal_get_tm_info_tab(WORD tmid)
    {
    LWORD dir_cal_tm_info_tab_ct = sizeof(dir_cal_tm_info_tab)/sizeof(dir_cal_tm_info_tab[0]);
    WORD i;
    DIR_CAL_TM_INFO_TAB *ret_ptr = NULL;

    for (i = 0; i < dir_cal_tm_info_tab_ct; i++)
        {
        if (tmid == dir_cal_tm_info_tab[i].tmid)
            {
            ret_ptr = &(dir_cal_tm_info_tab[i]);
            }
        }
    return ret_ptr;
    }

/*-h- static DIR_CAL_USER_INFO_TAB *dir_cal_get_user_info_tab (WORD tmid, LWORD user_caltype) 
 * 
 *       tmid             - The tmid 
 *       user_caltype     - The user cal type.  Effectively, it is
 *                          the index in the tmid table.
 * 
 *  This function returns the info tab for this tmid/caltype if all is well,
 *  or NULL if the tmid/caltype combo can not be found.
 */
static DIR_CAL_USER_INFO_TAB *dir_cal_get_user_info_tab (WORD tmid, LWORD user_caltype)
    {
    DIR_CAL_TM_INFO_TAB   *tm_tab;
    DIR_CAL_USER_INFO_TAB *entry = NULL;

    if ( NO == is_in_dir_cal_tmid_list ( tmid ) ) return NULL;
    
    tm_tab = dir_cal_get_tm_info_tab( tmid );
    if (NULL != tm_tab)
        {
        /* If it is within the range of caltype indices ... */
        if ( tm_tab->num_caltypes > user_caltype )
            {
            entry = &(tm_tab->tab[user_caltype]);
            }
        /* If not, return nothing */
        else  entry = NULL;
        }
    return entry;
    }

/*-h- LWORD get_dir_cal_max_age ( WORD tmid, LWORD user_caltype, LWORD *max_age ) 
 * 
 *       *max_age     - The recommended maximum age of the calfactors
 */
LWORD  get_dir_cal_max_age ( WORD tmid, LWORD user_caltype, LWORD *max_age )
    {
    DIR_CAL_USER_INFO_TAB *entry;
    LWORD sts = STS_BAD_STS;
    
    if ( NO == is_in_dir_cal_tmid_list ( tmid ) ) return STS_BAD_STS;
    
    entry = dir_cal_get_user_info_tab ( tmid, user_caltype );
    if (NULL == entry) sts = STS_BAD_STS;
    else
        {
        *max_age = entry->max_age;
        sts = STS_OK;
        }
    return sts;
    }

/*-h- LWORD get_caltype_depends_on_scm ( WORD tmid, LWORD user_caltype, BOOL depends_on_scm ) 
 * 
 *       tmid             - The tmid 
 *       user_caltype     - The user cal type. Effectively, it is
 *                          the index in the tmid table.
 *       depends_on_scm   - Returns whether this tmid/caltype depends upon the scm
 *
 *  This function returns STS_OK if all is well, or STS_BAD_STS if the tmid/caltype
 *  combo can not be found.
 */
LWORD  get_caltype_depends_on_scm ( WORD tmid, LWORD user_caltype, BOOL *depends_on_scm )
    {
    DIR_CAL_USER_INFO_TAB *entry;
    LWORD sts = STS_BAD_STS;
    
    if ( NO == is_in_dir_cal_tmid_list ( tmid ) ) return STS_BAD_STS;
    
    entry = dir_cal_get_user_info_tab ( tmid, user_caltype );
    if (NULL == entry) sts = STS_BAD_STS;
    else
        {
        *depends_on_scm = entry->depends_on_scm;
        sts = STS_OK;
        }
    return sts;
    }

/*-h- LWORD get_caltype_id_str ( WORD tmid, LWORD user_caltype, TEXT **caltype_id_str ) 
 * 
 *       tmid             - The tmid 
 *       user_caltype     - The user cal type. Effectively, it is
 *                          the index in the tmid table.
 *       **caltype_id_str - Returns the calfile suffix string for this tmid/caltype
 *
 *  This function returns STS_OK if all is well, or STS_BAD_STS if the tmid/caltype
 *  combo can not be found.
 */
LWORD  get_caltype_id_str ( WORD tmid, LWORD user_caltype, const char **caltype_id_str )
    {
    DIR_CAL_USER_INFO_TAB *entry;
    LWORD sts;
    
    if ( NO == is_in_dir_cal_tmid_list ( tmid ) ) return STS_BAD_STS;
    
    entry = dir_cal_get_user_info_tab ( tmid, user_caltype );
    if (NULL == entry) sts = STS_BAD_STS;
    else
        {
        *caltype_id_str = entry->caltype_id_str;
        sts = STS_OK;
        }
    return sts;
    }


/*-h- LWORD get_caltype_num_params ( WORD tmid, LWORD user_caltype, WORD *num_params ) 
 * 
 *       tmid             - The tmid 
 *       user_caltype     - The user cal type. Effectively, it is
 *                          the index in the tmid table.
 *       *num_params      - Returns the number of parameters for this tmid/caltype
 *
 *  This function returns STS_OK if all is well, or STS_BAD_STS if the tmid/caltype
 *  combo can not be found.
 */
LWORD  get_caltype_num_params ( WORD tmid, LWORD user_caltype, WORD *num_params )
    {
    DIR_CAL_USER_INFO_TAB *entry;
    LWORD sts;
    
    if ( NO == is_in_dir_cal_tmid_list ( tmid ) ) return STS_BAD_STS;
    
    entry = dir_cal_get_user_info_tab ( tmid, user_caltype );
    if (NULL == entry) sts = STS_BAD_STS;
    else
        {
        *num_params = entry->num_params;
        sts = STS_OK;
        }
    return sts;
    }

/*-h- LWORD get_caltype_param_arr ( WORD tmid, LWORD user_caltype, DIR_CAL_DATA_TYPES **param_arr ) 
 * 
 *       tmid             - The tmid 
 *       user_caltype     - The user cal type. Effectively, it is
 *                          the index in the tmid table.
 *       **param_arr      - Returns the paramter array for this tmid/caltype
 *
 *  This function returns STS_OK if all is well, or STS_BAD_STS if the tmid/caltype
 *  combo can not be found.
 */
LWORD  get_caltype_param_arr ( WORD tmid, LWORD user_caltype, DIR_CAL_DATA_TYPES **param_arr )
    {
    DIR_CAL_USER_INFO_TAB *entry;
    LWORD sts = STS_OK;
    
    if ( NO == is_in_dir_cal_tmid_list ( tmid ) ) return STS_BAD_STS;
    
    entry = dir_cal_get_user_info_tab ( tmid, user_caltype );
    if (NULL == entry) sts = STS_BAD_STS;
    else
        {
        *param_arr = entry->param_arr;
        sts = STS_OK;
        }
    return sts;
    }

/*-h- LWORD get_caltype_from_id_str ( WORD tmid, TEXT *str, LWORD *user_typ ) 
 * 
 *       tmid      - The tmid to get the caltype for
 *       *str      - The string id of the caltype
 *       *user_typ - The returned caltype
 *
 *  This routine takes a tmid and string, and figures out the caltype.
 */
LWORD get_caltype_from_id_str ( WORD tmid, TEXT *str, LWORD *user_typ )
    {
    LWORD sts = STS_BAD_STS;
    TEXT  up_str[MAX_DIR_CAL_ID_STR+1];
    LWORD i, j, stringlen;
    DIR_CAL_TM_INFO_TAB   *tm_tab;
    DIR_CAL_USER_INFO_TAB *entry = NULL;

    if ( NO == is_in_dir_cal_tmid_list ( tmid ) ) return STS_BAD_STS;
    
    stringlen = strlen (str);
    if (stringlen > MAX_DIR_CAL_ID_STR) return STS_BAD_STS;

    /* Turn the string to uppercase first */
    for (i = 0; i < stringlen; i++) up_str[i] = toupper( str[i] );
    up_str[stringlen] = '\0';

    /* Loop through the DIR_CAL_USER_INFO_TAB until the id string is found */
    tm_tab = dir_cal_get_tm_info_tab( tmid );
    if (NULL == tm_tab)  return  STS_BAD_STS;

    for (j = 0; j < tm_tab->num_caltypes; j++)
        {
        entry = &(tm_tab->tab[j]);
        if ( 0 == strcmp( up_str, entry->caltype_id_str ) )
             {
             *user_typ = j;
             sts = STS_OK;
             break;
             }
        }
    return sts;
    }

LWORD get_caltype_is_interpolable( WORD tmid, LWORD user_caltype,
                                   BOOL *is_interp)
    {
    DIR_CAL_USER_INFO_TAB *entry;
    LWORD sts = STS_OK;
    
    if ( NO == is_in_dir_cal_tmid_list ( tmid ) ) return STS_BAD_STS;
    
    entry = dir_cal_get_user_info_tab ( tmid, user_caltype );
    if (NULL == entry) sts = STS_BAD_STS;
    else
        {
        *is_interp = entry->is_interpolable;
        sts = STS_OK;
        }
    return sts;
    }

/*-h- BOOL is_in_dir_cal_tmid_list ( WORD tmid ) 
 * 
 *       tmid - The tmid to check
 * Returns YES if the tmid is in the tmid list
 */
BOOL  is_in_dir_cal_tmid_list ( WORD tmid )
    {
    BOOL is_in_list;

    if (dir_cal_get_tm_info_tab(tmid)) is_in_list = YES;
    else                               is_in_list = NO;

    return is_in_list;
    }

/*-h- LWORD dir_cal_num_caltypes_in_tm ( WORD tmid ) 
 * 
 *  Returns the number of caltypes in a tmid so the user can allocate
 *  a list to capture them.
 */
LWORD dir_cal_num_caltypes_in_tm ( WORD tmid )
    {
    LWORD num_caltypes = 0;
    DIR_CAL_TM_INFO_TAB   *tm_tab;

    tm_tab = dir_cal_get_tm_info_tab( tmid );
    if (NULL != tm_tab)
        {
        num_caltypes = tm_tab->num_caltypes;
        }
    return num_caltypes;
    }
VOID get_dir_cal_caltype_list( WORD tmid, LWORD max_elem, LWORD *list )
    {
    LWORD j;
    DIR_CAL_TM_INFO_TAB   *tm_tab;
    LWORD num_caltypes;

    tm_tab = dir_cal_get_tm_info_tab( tmid );
    if (NULL != tm_tab)
        {
        if (tm_tab->num_caltypes > max_elem) num_caltypes = max_elem;
        else                                 num_caltypes = tm_tab->num_caltypes;

        for (j = 0; j < num_caltypes; j++)
            {
            list[j] = j;
            }
        }
    }


LWORD dir_cal_num_tmids( VOID )
    {
    return ( sizeof(dir_cal_tm_info_tab) / sizeof(dir_cal_tm_info_tab[0]) );
    }
VOID get_dir_cal_tmid_list( WORD max_elem, WORD *list )
    {
    LWORD num_tmid;
    LWORD i;
    
    num_tmid = dir_cal_num_tmids();
    if (num_tmid > max_elem) num_tmid = max_elem;
    
    for (i = 0; i < num_tmid; i++)
        {
        list[i] =  dir_cal_tm_info_tab[i].tmid;
        }
    }


/*-h- LWORD get_ltx_caltype_port_idx ( WORD tmid, LWORD user_caltype, TEXT *str, WORD *port_idx_min, WORD *port_idx_max) 
 * 
 *       tmid             - The tmid 
 *       user_caltype     - The user cal type. Effectively, it is
 *                          the index in the tmid table.
 *       *str             - The ltx-caltype string  
 *       *port_idx_min    - The minimum port idx in the array of data types
 *       *port_idx_max    - The maximum port idx in the array of data types
 *
 *  This function returns STS_OK if all is well, or STS_BAD_STS if the tmid/caltype
 *  combo can not be found. 
 */
LWORD  get_ltx_caltype_port_idx ( WORD tmid, LWORD user_caltype, TEXT *str,
                                  WORD *port_idx_min, WORD *port_idx_max)
    {
    LWORD sts = STS_OK;
    DIR_CAL_USER_INFO_TAB *entry;
    LWORD num_data_typ = 0;
    LWORD i;
    LWORD len;
    TEXT  *tabstr;
    
    if ( NO == is_in_dir_cal_tmid_list ( tmid ) ) return STS_BAD_STS;
    
    entry = dir_cal_get_user_info_tab ( tmid, user_caltype );
    if (NULL == entry)                            return  STS_BAD_STS;

    len = strlen( str );
    for (i = 0; i < entry->num_calstr; i++)
        {
        tabstr = entry->calstr[i].ltx_caltype;
        if ( TRUE == streq_nc_n( tabstr, str, len ) )
            {
            *port_idx_min = entry->calstr[i].port_idx_min;
            *port_idx_max = entry->calstr[i].port_idx_max;
            break;
            }
        }

    return sts;
    }

/*-h- LWORD get_dir_cal_num_ltx_caltypes( WORD tmid, LWORD user_caltype, LWORD *num_elem ) 
 * 
 *  Brings back the number of ltx caltypes in the tmid/caltype combo
 */
LWORD get_dir_cal_num_ltx_caltypes( WORD tmid, LWORD user_caltype, LWORD *num_elem )
    {
    LWORD sts = STS_OK;
    DIR_CAL_USER_INFO_TAB *entry;

    *num_elem = 0;
    if ( NO == is_in_dir_cal_tmid_list ( tmid ) ) return STS_BAD_STS;
    
    entry = dir_cal_get_user_info_tab ( tmid, user_caltype );
    if (NULL == entry) sts = STS_BAD_STS;
    else               *num_elem = entry->num_calstr;
    
    return sts;
    }

/*-h- WORD get_dir_cal_ltx_data_typ( WORD tmid, LWORD user_caltype,  TEXT *str, LCOUNT **data_arr )
 * 
 *  Takes in a tmid, user caltype, and an ltx_caltype string.
 *  Locates the table of data types and sends it back to the caller.
 *  Returns the number of entries in the data type table.
 */
WORD get_dir_cal_ltx_data_typ( WORD tmid, LWORD user_caltype,
                                TEXT *str, LCOUNT **data_arr )
    {
    DIR_CAL_USER_INFO_TAB *entry;
    LWORD num_data_typ = 0;
    LWORD i;
    LWORD len;
    TEXT  *tabstr;
    
    *data_arr = NULL;
    if ( NO == is_in_dir_cal_tmid_list ( tmid ) ) return 0;
    
    entry = dir_cal_get_user_info_tab ( tmid, user_caltype );
    if (NULL == entry)                            return 0;

    len = strlen( str );
    for (i = 0; i < entry->num_calstr; i++)
        {
        tabstr = entry->calstr[i].ltx_caltype;
        if ( TRUE == streq_nc_n( tabstr, str, len ) )
            {
            num_data_typ = entry->calstr[i].num_data_typ;
            *data_arr    = entry->calstr[i].data_typ;
            break;
            }
        }

    return num_data_typ;
    }

/*-h- LWORD get_dir_cal_ltx_caltype( WORD tmid, LWORD user_caltype, LWORD str_idx, TEXT **str ) 
 * 
 *  Brings back the ltx internal calstring of index 'str_idx' for the tmid/caltype combo
 */
LWORD get_dir_cal_ltx_caltype( WORD tmid, LWORD user_caltype,
                               LWORD str_idx, TEXT **str )
    {
    LWORD sts = STS_OK;
    DIR_CAL_USER_INFO_TAB *entry;
    LWORD num_elem = 0;

    *str = NULL;
    if ( NO == is_in_dir_cal_tmid_list ( tmid ) ) return STS_BAD_STS;
    
    entry = dir_cal_get_user_info_tab ( tmid, user_caltype );
    if (NULL == entry) sts = STS_BAD_STS;
    else
        {
        num_elem = entry->num_calstr;
        if (str_idx >= num_elem) return STS_BAD_STS;
        else                     *str = entry->calstr[str_idx].ltx_caltype;
        }

    return sts;
    }





