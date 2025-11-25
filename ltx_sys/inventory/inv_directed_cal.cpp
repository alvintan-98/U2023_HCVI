/******************************************************************************* 
 *             Copyright 2001, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * inv_directed_cal.c  --  The directed cal database and interfaces
 *
 * Yufeng Xiong 01/01/2002 - moved from tcif and renamed inv_directed_cal to be used
                             by the new process model evtc process
 * 
 *******************************************************************************
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>

#include "include/inventory_sts.h"
#include "include/tkn.h"
#include "include/cadence_set.h"
#include "include/unit_tab.h"
#include "include/inv_bif_funct.h"
#include "include/inv_top_manager.h"
#include "include/bd_utils.hxx"
#include "include/status_msg.h"
#include "include/directed_cal_sts.h"
#include "include/tc_apk.ph"
#include "include/global_opcodes.h"
#include "util/directed_cal_util.h"
#include "include/proc_args.hxx"
#include "include/pr_libs.hxx"

#include "inv_directed_cal.h"
#include "tc/tm_support.hxx"
#include "mtplib/bswap.h"

/*********************************************************************************/
/*****   DEFINITIONS                                    **************************/
/*********************************************************************************/
#define MAX_DIR_CAL_SET_LIST_ITEMS 100

typedef enum
    {
    DIR_CAL_TKN_COMMA         = 100,
    DIR_CAL_TKN_ELIPSES            ,
    DIR_CAL_TKN_LIST_START         ,
    DIR_CAL_TKN_LIST_END           ,
    DIR_CAL_TKN_SET_START          ,
    DIR_CAL_TKN_SET_END            ,
    DIR_CAL_TKN_PART_SEPARATOR     ,
    DIR_CAL_TKN_COMMENT            ,
    DIR_CAL_TKN_COLON              ,
    DIR_CAL_TKN_TYPE_START         ,
    DIR_CAL_TKN_TYPE_END
    } DIR_CAL_TKN_DELIMS;

/* Bitmask, since equal is both a subset and superset, and all 3
 *  intersect each other
 */
typedef enum
    {
    DIR_CAL_NOT_INTERSECTING     = 0x0000,
    DIR_CAL_IS_INTERSECTING      = 0x0001,
    DIR_CAL_IS_SUBSET            = 0x0002,
    DIR_CAL_IS_SUPERSET          = 0x0004,
    DIR_CAL_IS_EQUAL             = 0x0008,
    DIR_CAL_IS_GREATER_THAN      = 0x0010,   /* used for sort */
    DIR_CAL_IS_LESS_THAN         = 0x0020    /* used for sort */
    } DIR_CAL_LOGIC_RELATION;

/*****************************************************************/
/* These used as intermediate structures to capture parsed data  */
/*****************************************************************/
typedef struct  __dir_cal_lcount_list_link
    {
    __dir_cal_lcount_list_link *next;    
    LCOUNT min;
    LCOUNT max;
    } DIR_CAL_LCOUNT_LIST_LINK;
#define NULL_INIT_DIR_CAL_LCOUNT_LIST_LINK {NULL,0,0}

typedef struct  __dir_cal_double_list_link
    {
    __dir_cal_double_list_link *next;    
    DOUBLE min;
    DOUBLE max;
    } DIR_CAL_DOUBLE_LIST_LINK;
#define NULL_INIT_DIR_CAL_DOUBLE_LIST_LINK {NULL,0,0}

typedef union
    {
    DIR_CAL_DOUBLE_LIST_LINK dlist_hd;   
    DIR_CAL_LCOUNT_LIST_LINK ilist_hd;   
    }  DIR_CAL_LIST_LINK_DIM ;
#define NULL_INIT_DIR_CAL_LIST_LINK_DIM {NULL_INIT_DIR_CAL_DOUBLE_LIST_LINK}

/*****************************************************************/
/* These are used for normal linear lists of ranges */
/*****************************************************************/
typedef struct
    {
    DOUBLE min;
    DOUBLE max;
    } DIR_CAL_DOUBLE_RANGE;
#define NULL_INIT_DIR_CAL_DOUBLE_RANGE {0.0,0.0}

typedef struct
    {
    LCOUNT min;
    LCOUNT max;
    } DIR_CAL_LCOUNT_RANGE;
#define NULL_INIT_DIR_CAL_LCOUNT_RANGE {0,0}

typedef union
    {
    DIR_CAL_DOUBLE_RANGE drange;   
    DIR_CAL_LCOUNT_RANGE irange;   
    }  DIR_CAL_RANGE_DIM ;
#define NULL_INIT_DIR_CAL_RANGE_DIM {NULL_INIT_DIR_CAL_DOUBLE_RANGE}

typedef struct __dir_cal_entry_link
    {
    __dir_cal_entry_link *next;                            /* The next array of dimensions  */
    DIR_CAL_RANGE_DIM    dim_arr[MAX_DIR_CAL_PARAMETERS];  /* The array of dimensional data */
    } DIR_CAL_ENTRY_LINK;
#define NULL_INIT_DIR_CAL_ENTRY_LINK {NULL,{\
                                      NULL_INIT_DIR_CAL_RANGE_DIM,\
                                      NULL_INIT_DIR_CAL_RANGE_DIM,\
                                      NULL_INIT_DIR_CAL_RANGE_DIM,\
                                      NULL_INIT_DIR_CAL_RANGE_DIM} }

typedef struct  __dir_cal_caltype_entry
    {
    __dir_cal_caltype_entry *next;            /* The next tmid/caltype */
    WORD                     tmid;            /* The tmid number                        */
    LWORD                    user_caltype;    /* The mapped (simplified) user cal type  */
    DIR_CAL_ENTRY_LINK      *cal_entry_list;  /* The list of user cal entries */
    } DIR_CAL_CALTYPE_ENTRY;
#define NULL_INIT_DIR_CAL_CALTYPE_ENTRY {NULL,0,0,NULL}

typedef struct __dir_cal_scm_list
    {
    __dir_cal_scm_list   *next;
    WORD                  id  ;
    BYTE                  var ;
    WORD                  rev ;
    LWORD                 snum;
    }  DIR_CAL_SCM_LIST;
#define NULL_INIT_DIR_CAL_SCM_LIST {NULL,0,0,0,0}


typedef struct
    {
    LWORD caltype;
    BOOL  is_loaded;   /* Is the caltype loaded                   */
    LWORD age_days ;   /* The ltx-tracked age in days             */
    LWORD load_date;   /* The unix-tracked file modification date */
    DIR_CAL_ENTRY_LINK *cal_inventory;
    }  DIR_CAL_CALTYPE_LOAD_STS;
#define NULL_INIT_DIR_CAL_CALTYPE_LOAD_STS { 0, 0, NO, 0, NULL }
        
typedef struct
    {
    WORD  tmid;
    LWORD num_caltypes;
    DIR_CAL_CALTYPE_LOAD_STS *cal_ld_sts;
    }  DIR_CAL_TMID_LOAD_STS;
#define NULL_INIT_DIR_CAL_TMID_LOAD_STS  { 0, 0, NULL }

typedef struct  __DIR_CAL_CALFACTOR_DATA
    {
    __DIR_CAL_CALFACTOR_DATA  *next; 
    TEXT      ltx_caltype[MAX_DIR_CAL_ID_STR];   /* The ltx-calfactor type   */
    WORD      num_data_typ  ;                    /* The number of data types */
    LWORD     num_data_alloc;                    /* The number of data entries alloc'ed */
    LWORD     num_calfactors;                    /* The number of data entries */
    LCOUNT    *data_typ     ;                    /* The array of data types  */
    DIR_CAL_CALFACTOR_DATA_PT *data[MAX_DIR_CAL_LTX_PARAMS];
    }  DIR_CAL_CALFACTOR_DATA;
#define NULL_INIT_DIR_CAL_CALFACTOR_DATA  \
                        {NULL,"",0,0,0,NULL,\
                        {NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL}}

static TEXT                  glbl_dbg_buf[MAX_LINE_LEN];
static LWORD                 num_tm_entries = 0;
static DIR_CAL_TMID_LOAD_STS *tm_ld_tab = NULL;

/*********************************************************************************/
/*****   PROTOTYPES                                     **************************/
/*********************************************************************************/
static VOID  fix_range_dim_min_max ( DIR_CAL_RANGE_DIM *dim, BOOL is_int );

static LWORD cal_inventory_parse_line(const char *fname, LWORD line_ct, TEXT *lineptr, WORD in_tmid,
                                LWORD in_caltype, DIR_CAL_ENTRY_LINK **cal_entry_link,
                                WORD  num_params, DIR_CAL_DATA_TYPES *param_arr,
                                        BOOL  interpolable, VOID **err_queue );
static LWORD parse_dir_cal_chan_set( TC_STACK_SET *set,  TEXT *fname, LWORD line_ct, VOID **err_queue );
static LWORD dir_cal_get_entry_link_info (DIR_CAL_ENTRY_LINK **cal_entry_link,
                                   WORD num_params, DIR_CAL_DATA_TYPES *param_arr,
                                   const char *fname, LWORD line_ct, BOOL caltype_interpolable,
                                   VOID **err_queue);
static VOID print_dir_cal_int_list(DIR_CAL_LCOUNT_LIST_LINK *hd) ;
static VOID print_dir_cal_dbl_list(DIR_CAL_DOUBLE_LIST_LINK *hd) ;
static DIR_CAL_LCOUNT_LIST_LINK *dir_cal_alloc_fill_lcount_link(DIR_CAL_LCOUNT_LIST_LINK *link) ;
static DIR_CAL_DOUBLE_LIST_LINK *dir_cal_alloc_fill_double_link(DIR_CAL_DOUBLE_LIST_LINK *link) ;
static LWORD conv_dir_cal_arr_list_to_list(DIR_CAL_ENTRY_LINK     **cal_entry_link,
                                    DIR_CAL_LIST_LINK_DIM  *param_list,
                                    DIR_CAL_LIST_LINK_DIM  *cur_params,
                                    DIR_CAL_DATA_TYPES     *param_arr,
                                    WORD                    num_params,
                                    WORD                    this_param);
static LWORD alloc_add_dir_cal_cur_params( DIR_CAL_ENTRY_LINK **cal_entry_link,
                                    DIR_CAL_LIST_LINK_DIM  *cur_params,
                                    DIR_CAL_DATA_TYPES     *param_arr,
                                    WORD                    num_params);
static DOUBLE dir_cal_get_double_from_str(TEXT *str, const char *fname, LWORD line_ct, LWORD *sts);
static VOID delete_dir_cal_dim_list( DIR_CAL_LIST_LINK_DIM *dim_list, BOOL is_int );

static LWORD get_dir_cal_age_days( TEXT *fname, FILE *fp, LWORD *age_days, VOID **err_queue );
static LWORD get_dir_cal_calfile_name( WORD tmid, LWORD caltype, TEXT **alloc_str );

static BOOL  dir_cal_tmid_in_inventory ( WORD tmid, VOID **err_queue );
static LWORD dir_cal_check_inventory   ( WORD tmid,  TC_STACK_SET *set, TEXT *fname, FILE *fp, VOID **err_queue );
static LWORD dir_cal_load_calfactors   ( WORD tmid, LWORD caltype, TC_STACK_SET set, TEXT *fname, FILE *fp, VOID **err_queue );
static LWORD dir_cal_load_cal_inventory( WORD tmid, LWORD caltype, DIR_CAL_ENTRY_LINK **link,
                                  TEXT *fname, FILE *fp, VOID **err_queue );
static LWORD dir_cal_get_file_date( TEXT *fname, VOID **err_queue );

static DIR_CAL_TMID_LOAD_STS *init_tmid_load_sts_tab( LWORD *num_tm_entries, VOID **err_queue );
static VOID free_dir_cal_tm_load_tab( LWORD num_tm_entries, DIR_CAL_TMID_LOAD_STS *ld_tab );
static const char *dc_tm_data_type_str(WORD typ);
static LWORD add_dir_cal_calfactor_to_list( TEXT *fname, LWORD line_ct,
                                     DIR_CAL_CALFACTOR_DATA  **list,
                                     DIR_CAL_CALFACTOR_DATA *data_pt,
                                     VOID **err_queue );
static VOID free_dir_cal_calfactor_list( DIR_CAL_CALFACTOR_DATA  **list );
static VOID print_dir_cal_calfactor_list(  DIR_CAL_CALFACTOR_DATA  *list );
static LWORD parse_dir_cal_calfactors( WORD tmid, LWORD caltype, TC_STACK_SET set, DIR_CAL_CALFACTOR_DATA  **list,
                                TEXT *fname, FILE *fp, VOID **err_queue );
static LWORD move_calfactor_list_to_driver( WORD tmid,
                                     DIR_CAL_CALFACTOR_DATA  *list,
                                     VOID **err_queue );
static LWORD dir_cal_delete_drvr_calfactors( WORD tmid,
                                      LWORD caltype, VOID **err_queue );
static LWORD dc_get_cf_size( DIR_CAL_CALFACTOR_DATA  *ptr );
static VOID free_cal_entry_link_list(  DIR_CAL_ENTRY_LINK **cal_entry_link );
static VOID free_cal_ld_sts( DIR_CAL_CALTYPE_LOAD_STS **cal_ld_sts );

/*-h- VOID remove_serial_no_leading_whitespace(TEXT *serial_no) 
 * 
 *       *serial_no - The serial number string
 *
 *  Removes the leading whitespace from the serial number
 */
static TEXT * remove_serial_no_leading_whitespace(TEXT *serial_no)
    {
    TEXT *txtptr = NULL;
    TEXT buf[SERIAL_NO_LEN] = "";
    WORD i = 0;

    /* Remove leading spaces */
    for (i = 0; i < SERIAL_NO_LEN-1; i++)
        {
        txtptr = serial_no + i;
        if ( ! isspace(*txtptr) ) break;
        }

    /* Use buf so there are no problems overwriting info */
    strcpy ( buf      , txtptr );
    strcpy ( serial_no, buf );
    serial_no[SERIAL_NO_LEN-1] = '\0';

    return serial_no;
    }


/*-h- VOID fix_range_dim_min_max ( DIR_CAL_RANGE_DIM *dim, BOOL is_int ) 
 * 
 *  Makes sure that min is less than max
 */
static VOID  fix_range_dim_min_max ( DIR_CAL_RANGE_DIM *dim, BOOL is_int )
    {
    LCOUNT lsave;
    DOUBLE dsave;
    if (YES == is_int)
        {
        if (dim->irange.min > dim->irange.max)
            {
            lsave = dim->irange.min;
            dim->irange.min = dim->irange.max;
            dim->irange.max = lsave;
            }
        }
    else
        {
        if (dim->drange.min > dim->drange.max)
            {
            dsave = dim->drange.min;
            dim->drange.min = dim->drange.max;
            dim->drange.max = dsave;
            }
        }
    }


/*-h- LWORD cal_inventory_parse_line( LWORD line_ct, TEXT *lineptr, WORD in_tmid, LWORD in_caltype, DIR_CAL_ENTRY_LINK **cal_entry_link, WORD num_params, DIR_CAL_DATA_TYPES *param_arr, BOOL interpolable, VOID **err_queue ) 
 * 
 *  Parses a cal inventory line, and returns status.
 *  Assumes the following delimiters already set up:
 *    tkn_set_delims ( ", .. <: :> [ ] - -- # \n" ,
 *                     DIR_CAL_TKN_COMMA          , 
 *                     DIR_CAL_TKN_ELIPSES        ,
 *                     DIR_CAL_TKN_LIST_START     ,
 *                     DIR_CAL_TKN_LIST_END       ,
 *                     DIR_CAL_TKN_SET_START      ,
 *                     DIR_CAL_TKN_SET_END        ,
 *                     DIR_CAL_TKN_PART_SEPARATOR ,
 *                     DIR_CAL_TKN_COMMENT        ,
 *                     DIR_CAL_TKN_COMMENT        ,
 *                     TKN_EOL                    ); 
 */
static LWORD cal_inventory_parse_line(const char *fname, LWORD line_ct, TEXT *lineptr, WORD in_tmid,
                                LWORD in_caltype, DIR_CAL_ENTRY_LINK **cal_entry_link,
                                WORD  num_params, DIR_CAL_DATA_TYPES *param_arr,
                                BOOL  interpolable, VOID **err_queue )
    {
    LWORD sts = STS_OK;
    WORD  tmid;
    LWORD user_typ;
    COUNT tkn_typ;
    
    /* If the first token is not a comment line */
    tkn_set_line ( lineptr );
    tkn_typ = tkn_get();
    if (TKN_EOL             == tkn_typ)  return sts;
    if (DIR_CAL_TKN_COMMENT == tkn_typ)  return sts;

    if ( 0 != strcmp( "CALSPEC:", tkn_cur_tok.str) ) return sts;
    tkn_typ = tkn_get();
            
    tmid = tmname_to_tmid (tkn_cur_tok.str);
    if (tmid != in_tmid) return sts;
    if (NO == is_in_dir_cal_tmid_list(tmid))
        {
        if (STS_OK == sts) sts = DIR_CAL_PARSING_ERROR;
        pr_queue_add( err_queue, P_BTUP,
           "Bad TM name '%s' '%s' line %ld\n", tkn_cur_tok.str, fname, line_ct);
        return sts;
        }
            
    /* entries must be comma separated */
    tkn_typ = tkn_get();
    if (DIR_CAL_TKN_COMMA != tkn_typ)
        {
        pr_queue_add( err_queue, P_BTUP,
           "Bad Token '%s' where '%s' expected, '%s' line %ld\n",
           tkn_cur_tok.str, ",", fname, line_ct);
        if (STS_OK == sts) sts = DIR_CAL_PARSING_ERROR;
        return sts;
        }

    /* Get the caltype */
    tkn_get();
    sts = get_caltype_from_id_str ( tmid, tkn_cur_tok.str, &user_typ );
    if (STS_OK != sts)
        {
        pr_queue_add( err_queue, P_BTUP,
           "Bad caltype name '%s' '%s' line %ld\n", tkn_cur_tok.str, fname, line_ct);
        if (STS_OK == sts) sts = DIR_CAL_PARSING_ERROR;
        return sts;
        }

    /* If the caltypes do not match, return */
    if (user_typ != in_caltype) return sts;
    
    /* Parse the rest in called routine */
    if (STS_OK == sts)
        {
        sts = dir_cal_get_entry_link_info (cal_entry_link, num_params,
                                           param_arr,fname, line_ct,
                                           interpolable, err_queue);
        }
    return sts;
    }



/*-h- LWORD dir_cal_get_entry_link_info (DIR_CAL_ENTRY_LINK **cal_entry_link, WORD num_params,
 *                                       DIR_CAL_DATA_TYPES *param_arr, TEXT *fname, LWORD line_ct) 
 * 
 *       **cal_entry_link - The pointer to the list of entry links to build
 *       num_params       - The number of parameters
 *       *param_arr       - The array of data types to expect
 *       *fname           - The file name, for reporting errors
 *       line_ct          - The line count, for reporting errors
 *
 *  This function parses a line of dimensions and builds a list of
 *  cal entry links.  It does this by building an intermediate structure
 *  to store each data type, and then recursively 'empties' this structure
 *  into the simpler cal_entry_link list.
 */
static LWORD dir_cal_get_entry_link_info (DIR_CAL_ENTRY_LINK **cal_entry_link,
                                   WORD num_params, DIR_CAL_DATA_TYPES *param_arr,
                                   const char *fname, LWORD line_ct, BOOL caltype_interpolable,
                                   VOID **err_queue)
    {
    LWORD sts = STS_OK;
    WORD  i,j;
    COUNT tkn_typ,tkn_save;
    DIR_CAL_DATA_TYPES dir_cal_typ;
    LCOUNT intval, intval_max;
    DOUBLE dval, dval_max;
    DIR_CAL_LIST_LINK_DIM param_list[MAX_DIR_CAL_PARAMETERS] =
        { NULL_INIT_DIR_CAL_LIST_LINK_DIM, NULL_INIT_DIR_CAL_LIST_LINK_DIM,
          NULL_INIT_DIR_CAL_LIST_LINK_DIM, NULL_INIT_DIR_CAL_LIST_LINK_DIM };
    DIR_CAL_LCOUNT_LIST_LINK *lcount_link = NULL;
    DIR_CAL_DOUBLE_LIST_LINK *double_link = NULL;
    BOOL break_loop;
    
    /* Make sure our parameters do not get out of hand */
    assert (MAX_DIR_CAL_PARAMETERS > num_params);

    /* For each parameter, figure the directed cal type and values */
    for (i = 0; i < num_params; i++)
        {
        /* entries must be comma separated */
        tkn_typ = tkn_get();
        if (DIR_CAL_TKN_COMMA != tkn_typ)
            {
            pr_queue_add( err_queue, P_BTUP,
                 "Bad Token '%s' where '%s' expected, '%s' line %ld\n",
                 tkn_cur_tok.str, ",", fname, line_ct);
            sts = DIR_CAL_PARSING_ERROR;
            break;
            }

        tkn_typ = tkn_get();
        switch (tkn_typ)
            {
            case TKN_INT:
                intval     = tkn_cur_tok.vals.intval;
                intval_max = intval;
                dir_cal_typ = DIR_CAL_ANY_SGL_LCOUNT_TYP;
                if ( ! (dir_cal_typ & param_arr[i]) )
                    {
                    pr_queue_add( err_queue, P_BTUP,
                         "Illegal data type INT, token '%s' '%s' line %ld\n",
                         tkn_cur_tok.str, fname, line_ct);
                    sts = DIR_CAL_PARSING_ERROR;
                    break;
                    }
                param_list[i].ilist_hd.next = NULL;
                param_list[i].ilist_hd.min  = intval;
                param_list[i].ilist_hd.max  = intval_max;
                break;
            case TKN_REAL:
            case TKN_ID:
                if (TKN_REAL == tkn_typ)  dval = tkn_cur_tok.vals.realval;
                else
                    {
                    dval = dir_cal_get_double_from_str(tkn_cur_tok.str,
                                                       fname,line_ct,&sts);
                    }
                dval_max    = dval;
                dir_cal_typ = DIR_CAL_ANY_SGL_FLT_DBL;
                if ( ! (dir_cal_typ & param_arr[i]) )
                    {
                    pr_queue_add( err_queue, P_BTUP,
                       "Illegal data type FLOAT, token '%s' '%s' line %ld\n",
                         tkn_cur_tok.str, fname, line_ct);
                    sts = DIR_CAL_PARSING_ERROR;
                    break;
                    }
                param_list[i].dlist_hd.next = NULL;
                param_list[i].dlist_hd.min  = dval;
                param_list[i].dlist_hd.max  = dval_max;
                break;
            case DIR_CAL_TKN_LIST_START :   /* Treat lists and sets the same */
            case DIR_CAL_TKN_SET_START  :
                if (DIR_CAL_TKN_LIST_START == tkn_typ) tkn_save = DIR_CAL_TKN_LIST_END;
                else                                   tkn_save = DIR_CAL_TKN_SET_END;
                if (param_arr[i] & DIR_CAL_ANY_LCOUNT_TYP_LIST)
                    {
                    for (j = 0,break_loop = FALSE;
                         ((j < MAX_DIR_CAL_SET_LIST_ITEMS) && (break_loop != TRUE));
                         j++)
                        {
                        tkn_typ  = tkn_get();
                        if ( TKN_INT != tkn_typ )
                            {
                            pr_queue_add( err_queue, P_BTUP,
                                 "Illegal data type INT LIST, token '%s' '%s' line %ld\n",
                                 tkn_cur_tok.str, fname, line_ct);
                            sts = DIR_CAL_PARSING_ERROR;
                            break;
                            }
                        intval      = tkn_cur_tok.vals.intval;
                        tkn_typ     = tkn_get();
                        if (DIR_CAL_TKN_COMMA    == tkn_typ) intval_max = intval;
                        else if ( (DIR_CAL_TKN_LIST_END == tkn_typ) ||
                                  (DIR_CAL_TKN_SET_END  == tkn_typ) )
                            {
                            break_loop = TRUE;
                            intval_max = intval;
                            if (tkn_typ != tkn_save)
                                {
                                pr_queue_add( err_queue, P_BTUP,
                                     "Mismatched set and list delims, token '%s' '%s' line %ld\n",
                                     tkn_cur_tok.str, fname, line_ct);
                                sts = DIR_CAL_PARSING_ERROR;
                                break;
                                }
                            }
                        else if (DIR_CAL_TKN_ELIPSES  == tkn_typ)
                            {
                            tkn_typ = tkn_get();
                            if (TKN_INT == tkn_typ)  intval_max = tkn_cur_tok.vals.intval;
                            else
                                {
                                pr_queue_add( err_queue, P_BTUP,
                                     "Bad Token '%s' where '%s' expected, '%s' line %ld\n",
                                     tkn_cur_tok.str, "INTEGER", fname, line_ct);
                                sts = DIR_CAL_PARSING_ERROR;
                                break;
                                }

                            /* If the elipses are the end of the set/list, break here */
                            tkn_typ = tkn_get();
                            if (tkn_typ == tkn_save) break_loop = TRUE;
                            else if (DIR_CAL_TKN_COMMA == tkn_typ); /* do nothing */
                            else tkn_back ();
                            }
                        
                        if (j == 0) lcount_link = NULL;
                        else
                            {
                            lcount_link = dir_cal_alloc_fill_lcount_link(&param_list[i].ilist_hd);
                            if (NULL == lcount_link)
                                {
                                pr_queue_add( err_queue, P_BTUP,
                                     "Memory failure, '%s' line %ld\n",fname, line_ct);
                                sts = DIR_CAL_MEMORY_ALLOC_ERR;
                                break;
                                }
                            }
                            
                        /* Copy the new info to the list head */
                        param_list[i].ilist_hd.next = lcount_link;
                        param_list[i].ilist_hd.min  = intval;
                        param_list[i].ilist_hd.max  = intval_max;
                        }  /* for ... */
                    }  /* if param_arr == ... */
                else if ( param_arr[i] & DIR_CAL_ANY_FLT_DBL_LIST )
                    {
                    for (j = 0,break_loop = FALSE;
                         ((j < MAX_DIR_CAL_SET_LIST_ITEMS) && (break_loop != TRUE));
                         j++)
                        {
                        tkn_typ  = tkn_get();
                        
                        if      ( TKN_REAL == tkn_typ ) dval  = tkn_cur_tok.vals.realval;
                        else if ( TKN_ID   == tkn_typ )
                            {
                            dval  = dir_cal_get_double_from_str(tkn_cur_tok.str,
                                                                fname,line_ct,&sts);
                            if (STS_OK != sts) break;
                            }
                        else
                            {
                            pr_queue_add( err_queue, P_BTUP,
                                 "Bad Token '%s' where '%s' expected, '%s' line %ld\n",
                                 tkn_cur_tok.str, "FLOAT", fname, line_ct);
                            sts = DIR_CAL_PARSING_ERROR;
                            break;
                            }
                        tkn_typ     = tkn_get();
                        if (DIR_CAL_TKN_COMMA    == tkn_typ) dval_max = dval;
                        else if ( (DIR_CAL_TKN_LIST_END == tkn_typ) ||
                                  (DIR_CAL_TKN_SET_END  == tkn_typ) )
                            {
                            break_loop = TRUE;
                            dval_max   = dval;
                            if (tkn_typ != tkn_save)
                                {
                                pr_queue_add( err_queue, P_BTUP,
                                     "Mismatched set and list delims, token '%s' '%s' line %ld\n",
                                     tkn_cur_tok.str, fname, line_ct);
                                sts = DIR_CAL_PARSING_ERROR;
                                break;
                                }
                            }
                        else if (DIR_CAL_TKN_ELIPSES  == tkn_typ)
                            {
                            if ( NO == caltype_interpolable )
                                {
                                pr_queue_add( err_queue, P_BTUP,
                                     "Interpolation illegal for this caltype, token '%s', '%s' line %ld\n",
                                     tkn_cur_tok.str, fname, line_ct);
                                sts = DIR_CAL_PARSING_ERROR;
                                break;
                                }
                            
                            tkn_typ = tkn_get();
                            if      (TKN_REAL == tkn_typ)  dval_max = tkn_cur_tok.vals.realval;
                            else if (TKN_ID   == tkn_typ)
                                {
                                dval_max = dir_cal_get_double_from_str(tkn_cur_tok.str,
                                                                       fname,line_ct,&sts);
                                if (STS_OK != sts) break;
                                }
                            else
                                {
                                pr_queue_add( err_queue, P_BTUP,
                                     "Bad Token '%s' where '%s' expected, '%s' line %ld\n",
                                     tkn_cur_tok.str, "FLOAT", fname, line_ct);
                                sts = DIR_CAL_PARSING_ERROR;
                                break;
                                }

                            /* If the elipses are the end of the set/list,
                             * break here.  If it is a comma, absorb it */
                            tkn_typ = tkn_get();
                            if (tkn_typ == tkn_save) break_loop = TRUE;
                            else if (DIR_CAL_TKN_COMMA == tkn_typ); /* do nothing */
                            else tkn_back ();
                            }
                        
                        if (j == 0) double_link = NULL;
                        else
                            {
                            double_link = dir_cal_alloc_fill_double_link(&param_list[i].dlist_hd);
                            if (NULL == double_link)
                                {
                                pr_queue_add( err_queue, P_BTUP,
                                     "Memory failure, '%s' line %ld\n",fname, line_ct);
                                sts = DIR_CAL_MEMORY_ALLOC_ERR;
                                break;
                                }
                            }
                            
                        /* Copy the new info to the list head */
                        param_list[i].dlist_hd.next = double_link;
                        param_list[i].dlist_hd.min  = dval;
                        param_list[i].dlist_hd.max  = dval_max;
                        }  /* for ... */
                    } /* if param_arr == ... */
                else
                    {
                    pr_queue_add( err_queue, P_BTUP,
                         "Bad Token '%s', '%s' line %ld\n", 
                         tkn_cur_tok.str, fname, line_ct);
                    sts = DIR_CAL_PARSING_ERROR;
                    }
                break;

            default  :
                pr_queue_add( err_queue, P_BTUP,
                     "Bad Token '%s', '%s' line %ld\n", tkn_cur_tok.str, fname, line_ct);
                sts = DIR_CAL_PARSING_ERROR;
                break;
            } /* end switch */

        if (STS_OK != sts) break;  /* break out of loop over num params */
        }  /* end loop over params */


    /* printout the parameters */
    if ( (debug_dir_cal) & (STS_OK == sts) )
        {
        for (i = 0; i < num_params; i++)
            {
            if (param_arr[i] & DIR_CAL_ANY_LCOUNT_TYP)
                {
                printf( "PARAMETER %d, type INT:\n", i+1 );
                print_dir_cal_int_list(&param_list[i].ilist_hd);
                }
            else if (param_arr[i] & DIR_CAL_ANY_FLT_DBL)
                {
                printf( "PARAMETER %d, type FLOAT:\n", i+1 );
                print_dir_cal_dbl_list(&param_list[i].dlist_hd);
                }
            }
        }

    /* Now convert the array of linked lists into a single linked list */
    DIR_CAL_LIST_LINK_DIM cur_params[MAX_DIR_CAL_PARAMETERS];
    if (STS_OK == sts)
        {
        sts = conv_dir_cal_arr_list_to_list(cal_entry_link, param_list, cur_params,
                                            param_arr, num_params, 1 );
        }

    /* clean up all allocations at the end of this routine */
    for (i = 0; i < num_params; i++)
        {
        if (param_arr[i] & DIR_CAL_ANY_LCOUNT_TYP)
            {
            delete_dir_cal_dim_list( &(param_list[i]), TRUE );
            }
        else delete_dir_cal_dim_list( &(param_list[i]), FALSE );
        }
    return sts;
    }


/*-h- LWORD conv_dir_cal_arr_list_to_list(DIR_CAL_ENTRY_LINK **cal_entry_link, DIR_CAL_LIST_LINK_DIM *param_list, DIR_CAL_DATA_TYPES *param_arr, WORD num_params, WORD this_param) 
 * 
 *       **cal_entry_link - The linked list to build
 *       *param_list      - The array of linked lists to pull info from
 *       *param_arr       - The array of parameter data types
 *       num_params       - The number of parameters
 *       this_param       - The current param for recursion
 *
 *  This routine will recursively add entry links
 */
static LWORD conv_dir_cal_arr_list_to_list(DIR_CAL_ENTRY_LINK     **cal_entry_link,
                                    DIR_CAL_LIST_LINK_DIM  *param_list,
                                    DIR_CAL_LIST_LINK_DIM  *cur_params,
                                    DIR_CAL_DATA_TYPES     *param_arr,
                                    WORD                    num_params,
                                    WORD                    this_param)
    {
    LWORD sts = STS_OK;
    DIR_CAL_DOUBLE_LIST_LINK *dbl_link;
    DIR_CAL_LCOUNT_LIST_LINK *lct_link;
    BOOL alloc_link = FALSE;
    WORD this_idx   = this_param - 1;

    /* Is this an integer or double type */
    if (param_arr[this_idx] & DIR_CAL_ANY_LCOUNT_TYP) 
        {
        for (lct_link = &(param_list[this_idx].ilist_hd);
             lct_link != NULL;
             lct_link = lct_link->next )
            {
            if (STS_OK != sts) break;
            cur_params[this_idx].ilist_hd = *lct_link;
            if (this_param == num_params)
                {
                /* This is the lowest level.  Allocate list elem, link, and fill in the info */
                sts = alloc_add_dir_cal_cur_params( cal_entry_link, cur_params,
                                                    param_arr, num_params );
                }
            else
                {
                /* Make recursive call */
                sts = conv_dir_cal_arr_list_to_list(cal_entry_link, param_list, cur_params, 
                                                     param_arr, num_params, this_param+1 );
                }
            }
        }
    else
        {
        for (dbl_link = &(param_list[this_idx].dlist_hd);
             dbl_link != NULL;
             dbl_link = dbl_link->next )
            {
            if (STS_OK != sts) break;
            cur_params[this_idx].dlist_hd = *dbl_link;
            if (this_param == num_params)
                {
                /* This is the lowest level.  Allocate list elem, link, and fill in the info */
                sts = alloc_add_dir_cal_cur_params( cal_entry_link, cur_params,
                                                    param_arr, num_params );
                }
            else
                {
                /* Make recursive call */
                sts = conv_dir_cal_arr_list_to_list(cal_entry_link, param_list, cur_params, 
                                                     param_arr, num_params, this_param+1 );
                }
            }
        }
    

    return sts;
    }

/*-h- LWORD alloc_add_dir_cal_cur_params( DIR_CAL_ENTRY_LINK **cal_entry_link, DIR_CAL_LIST_LINK_DIM *cur_params, DIR_CAL_DATA_TYPES *param_arr, WORD num_params) 
 * 
 *       **cal_entry_link - pointer to list of cal_entries
 *       *cur_params      - The parameters to fill in
 *       *param_arr       - The data types of the params
 *       num_params       - The number of params
 *
 *  this allocates a dim list entry and fills it in.
 */
static LWORD alloc_add_dir_cal_cur_params( DIR_CAL_ENTRY_LINK **cal_entry_link,
                                    DIR_CAL_LIST_LINK_DIM  *cur_params,
                                    DIR_CAL_DATA_TYPES     *param_arr,
                                    WORD                    num_params)
    {
    LWORD sts = STS_OK;
    DIR_CAL_ENTRY_LINK  *new_link;
    WORD i;
    
    /* Allocate the memory and set up the links */
    new_link = (DIR_CAL_ENTRY_LINK *)malloc( sizeof(DIR_CAL_ENTRY_LINK) );
    if (NULL == new_link)
        {
        printf ("Memory error, file '%s' line %d\n", __FILE__, __LINE__);

        /* clean up */
        free_cal_entry_link_list( cal_entry_link );
        return DIR_CAL_MEMORY_ALLOC_ERR;
        }
    
    new_link->next  = *cal_entry_link;
    *cal_entry_link = new_link;

    /* Now fill in the entry link data */
    for (i = 0; i < num_params; i++)
        {
        if (param_arr[i] & DIR_CAL_ANY_LCOUNT_TYP)
            {
            if (debug_dir_cal) printf ("Adding param %d, min = %ld, max = %ld\n",
                    i+1, cur_params[i].ilist_hd.min,  cur_params[i].ilist_hd.max);
            new_link->dim_arr[i].irange.min = cur_params[i].ilist_hd.min;
            new_link->dim_arr[i].irange.max = cur_params[i].ilist_hd.max;
            fix_range_dim_min_max( &new_link->dim_arr[i], YES );
            }
        else
            {
            if (debug_dir_cal) printf ("Adding param %d, min = %f, max = %f\n",
                    i+1, cur_params[i].dlist_hd.min,  cur_params[i].dlist_hd.max);
            new_link->dim_arr[i].drange.min = cur_params[i].dlist_hd.min;
            new_link->dim_arr[i].drange.max = cur_params[i].dlist_hd.max;
            fix_range_dim_min_max( &new_link->dim_arr[i], NO );
            }
        }

    return sts;
    }

/*-h- VOID free_cal_entry_link_list( DIR_CAL_ENTRY_LINK **cal_entry_link ) 
 * 
 *       **cal_entry_link - The head of the list to free
 *
 *  Frees a cal entry link list.
 */
static VOID free_cal_entry_link_list(  DIR_CAL_ENTRY_LINK **cal_entry_link )
    {
    DIR_CAL_ENTRY_LINK  *link;
    DIR_CAL_ENTRY_LINK  *save_link;

    if (NULL == cal_entry_link) return;
    for (link = *cal_entry_link; link != NULL; link = save_link)
        {
        save_link = link->next;
        free( link );
        }
    *cal_entry_link = NULL;
    }
    
/*-h- VOID free_cal_ld_sts( DIR_CAL_CALTYPE_LOAD_STS **ld_sts ) 
 * 
 *  Frees a cal load status struct
 */
static VOID free_cal_ld_sts( DIR_CAL_CALTYPE_LOAD_STS **ld_sts )
    {
    if (NULL ==  ld_sts) return;
    if (NULL == *ld_sts) return;
    free_cal_entry_link_list( &( (*ld_sts)->cal_inventory ) );
    free( *ld_sts );
    *ld_sts = NULL;
    }
    
/*-h- VOID print_dir_cal_int_list(DIR_CAL_LCOUNT_LIST_LINK *hd) 
 * 
 *       *hd - the head of the list
 */
static VOID print_dir_cal_int_list(DIR_CAL_LCOUNT_LIST_LINK *hd)
    {
    DIR_CAL_LCOUNT_LIST_LINK *link;
    WORD ct = 0;
    if (debug_dir_cal)
        {
        for (link = hd; link != NULL; link = link->next)
            {
            ct++;
            printf (
                "  * Link %4d min = %16ld, max = %16ld\n",
                ct, link->min, link->max );
            }
        }
    }

/*-h- VOID print_dir_cal_dbl_list(DIR_CAL_DOUBLE_LIST_LINK *hd) 
 * 
 *       *hd - the head of the list
 */
static VOID print_dir_cal_dbl_list(DIR_CAL_DOUBLE_LIST_LINK *hd)
    {
    DIR_CAL_DOUBLE_LIST_LINK *link;
    WORD ct = 0;
    if (debug_dir_cal)
        {
        for (link = hd; link != NULL; link = link->next)
            {
            ct++;
            printf (
                "  * Link %4d min = %16.6e, max = %16.6e\n",
                ct, link->min, link->max );
            }
        }
    }


/*-h- VOID delete_dir_cal_dim_list( DIR_CAL_LIST_LINK_DIM *dim_list, BOOL is_int ) 
 * 
 *       *dim_list - The dimension list
 *       is_int    - True if it is an int list
 *
 *  Deletes a linked list of dimensions
 */
static VOID delete_dir_cal_dim_list( DIR_CAL_LIST_LINK_DIM *dim_list, BOOL is_int )
    {
    DIR_CAL_LCOUNT_LIST_LINK *int_link, *int_link_save;
    DIR_CAL_DOUBLE_LIST_LINK *dbl_link, *dbl_link_save;

    if (TRUE == is_int)
        {
        int_link = dim_list->ilist_hd.next;
        while (NULL != int_link)
            {
            int_link_save = int_link->next;
            free( int_link );
            int_link = int_link_save;
            }
        }
    else
        {
        dbl_link = dim_list->dlist_hd.next;
        while (NULL != dbl_link)
            {
            dbl_link_save = dbl_link->next;
            free( dbl_link );
            dbl_link = dbl_link_save;
            }
        }
    }


/*-h- DIR_CAL_LCOUNT_LIST_LINK *dir_cal_alloc_fill_lcount_link(DIR_CAL_LCOUNT_LIST_LINK *link) 
 * 
 *       *link - The link to copy to the new memory
 *  Allocates a new list link, and copies the passed in link into it.
 */
static DIR_CAL_LCOUNT_LIST_LINK *dir_cal_alloc_fill_lcount_link(DIR_CAL_LCOUNT_LIST_LINK *link)
    {
    DIR_CAL_LCOUNT_LIST_LINK *new_link = NULL;
    new_link = (DIR_CAL_LCOUNT_LIST_LINK *)malloc( sizeof(DIR_CAL_LCOUNT_LIST_LINK) );
    if (NULL != new_link)
        {
        *new_link = *link;
        }
    return new_link;
    }

/*-h- DIR_CAL_DOUBLE_LIST_LINK *dir_cal_alloc_fill_double_link(DIR_CAL_DOUBLE_LIST_LINK *link) 
 * 
 *       *link - The link to copy to the new memory
 *  Allocates a new list link, and copies the passed in link into it.
 */
static DIR_CAL_DOUBLE_LIST_LINK *dir_cal_alloc_fill_double_link(DIR_CAL_DOUBLE_LIST_LINK *link)
    {
    DIR_CAL_DOUBLE_LIST_LINK *new_link = NULL;
    new_link = (DIR_CAL_DOUBLE_LIST_LINK *)malloc(sizeof(DIR_CAL_DOUBLE_LIST_LINK));
    if (NULL != new_link)
        {
        *new_link = *link;
        }
    return new_link;
    }



/*-h- DOUBLE dir_cal_get_double_from_str(TEXT *str, TEXT *fname, LWORD line_ct, LWORD *sts) 
 * 
 *       *str -
 *       *sts -
 */
static DOUBLE dir_cal_get_double_from_str(TEXT *str, const char *fname, LWORD line_ct, LWORD *sts)
    {
    DOUBLE answer;
    TEXT *unit_str;
    COUNT unit_idx = 0;
    static TEXT cpy_str[MAX_LINE_LEN];
    LWORD  maxlen = MAX_LINE_LEN - 1;
    LWORD  lenstr;

    answer = strtod( str, &unit_str );
    if (NULL != unit_str)
        {
        /* turn the units to lowercase, then match */
        lenstr = strlen(unit_str);
        if (lenstr < maxlen) maxlen = lenstr;
        for (int i = 0; i < maxlen; i++) cpy_str[i] = tolower( unit_str[i] );
        cpy_str[maxlen] = '\0';
        unit_idx = tok_search ( unit_tok_tab, nunits, cpy_str );
        if (0 != unit_idx)
            {
            answer *= unit_info_tab[unit_idx-1].scale;
            }
        else
            {
            pr(P_BTUP,
                 "  ** Bad token '%s' where UNIT expected, File '%s', line %ld\n",
                 str, fname, line_ct);
            *sts = DIR_CAL_PARSING_ERROR;
            }
        }
    return answer;
    }


/*-h- LWORD get_dir_cal_age_days( FILE *fp, LWORD *age_days, VOID **err_queue )
 * 
 *       *age_days - The age in days of the cal according to the header.
 * 
 */
static LWORD get_dir_cal_age_days( TEXT *fname, FILE *fp, LWORD *age_days, VOID **err_queue )
    {
    LWORD sts = STS_OK;
    LWORD loop_sts = STS_OK;
    TEXT  *lineptr = NULL;
    LWORD line_ct = 0;
    COUNT tkn_typ;
    LCOUNT seconds_per_day = 60 * 60 * 24;
    LCOUNT age_seconds;
    TEXT  line[MAX_LINE_LEN];
    time_t    now;
    const char *tkn_delims = "-- # \n";

    /* Set the file back to the beginning */
    rewind( fp );

    /* Set the parsing params and start parsing */
    tkn_set_delims ( tkn_delims                 ,
                     DIR_CAL_TKN_COMMENT        ,
                     DIR_CAL_TKN_COMMENT        ,
                     TKN_EOL                    );
    
    line_ct = 0;
    lineptr = fgets (line, MAX_LINE_SIZE, fp);
    for (; lineptr != NULL; lineptr = fgets (line, MAX_LINE_LEN, fp) )
        {
        loop_sts = STS_OK;

        line_ct++;
        tkn_set_line ( lineptr );
        
        /* If the first token is a date line */
        tkn_typ = tkn_get();
        if ( 0 != strcmp( "DATE:", tkn_cur_tok.str) ) continue;
        
        tkn_typ = tkn_get();
        if (TKN_INT == tkn_typ)
            {
            time( &now );
            age_seconds = now - tkn_cur_tok.vals.intval;
            *age_days   = (LWORD) (age_seconds / seconds_per_day);
            break;
            }
        else
            {
            pr_queue_add(err_queue, P_BTUP,
               "  ** Bad Token '%s' where '%s' expected, file '%s' line %ld\n",
               tkn_cur_tok.str, "INTEGER", fname, line_ct);
            if (STS_OK == sts) sts = DIR_CAL_PARSING_ERROR;
            }
        }

    return sts;
    }


/*-h- LWORD get_dir_cal_calfile_name( WORD hd, WORD tmid, LWORD caltype, TEXT **alloc_str ) 
 * 
 *       **alloc_str - The allocated string that must be freed outside this
 *                     function that holds the pathname/filename
 *
 *  Figures out the pathname/filename of the calfile from the incoming info
 */
static LWORD get_dir_cal_calfile_name( WORD tmid, LWORD caltype, TEXT **alloc_str )
    {
    LWORD sts = STS_OK;
    TEXT  buf[MAX_LINE_LEN] = "";
    TEXT  buf2[256];
    LWORD string_len;
    const char *caltype_str;
    BOOL  is_ht;
    BOOL  is_hf;
    BOOL  depends_on_scm;

    *alloc_str = NULL; //just make sure
    

    sts = get_caltype_id_str ( tmid, caltype, &caltype_str );
    if (STS_OK == sts)
        {
        strcpy ( buf, tester_dir  );
        strcat ( buf, "/calfiles/" );
        strcat ( buf, tmid_to_tmname(tmid) );
        strcat ( buf, "_" );
        strcat ( buf, caltype_str );
        strcat ( buf, "_hd" );
        strcat ( buf, "1_" );

        /* If it is an HT head, terminate with "HT".  If it is an HF head and
         * the scm doesn't matter to this TM, terminate with "HF", else terminate
         * with "HF_scmpart_var_rev_serial"
         */
        is_ht = inv_iu_present ( "th_ht", &INV_CHAN1, &sts );
        //we allow INVENTORY_BAD_IU_NAME if the IU name to test does not exist
        if (STS_OK != sts && sts != INVENTORY_BAD_IU_NAME)   return DIR_CAL_INTERNAL_ERROR;
        if (TRUE == is_ht)
            {
            strcat ( buf, "HT" );
            }
        else
            {
            is_hf = inv_iu_present ( "th_hf", &INV_CHAN1, &sts );
            if (STS_OK != sts && sts != INVENTORY_BAD_IU_NAME)   return DIR_CAL_INTERNAL_ERROR;
            if (FALSE == is_hf)  return DIR_CAL_NEED_TESTHEAD_FOR_CF;
            strcat ( buf, "HF" );

            /* If the scm part number matters, go get it, unless it is the
            *  sim and can not have an scm.
            */
            sts = get_caltype_depends_on_scm( tmid, caltype, &depends_on_scm);
            if (STS_OK != sts)   return DIR_CAL_INTERNAL_ERROR;

            if ( (TRUE == depends_on_scm) && (! using_sim) )
                {
                SLOT_DATA *board = find_slot( TH_CC_HEAD_1, SLOT_SA);
                if (!board || !board->data.id)   return DIR_CAL_NEED_SCM_FOR_THESE_CFS;
                sprintf( buf2, "_%d", board->data.id );
                strcat ( buf, buf2 );
                sprintf( buf2, "_%d", board->data.variation );
                strcat ( buf, buf2 );
                char rev[CHARS_IN_REV+1] = "";
                memcpy ( (VOID *)rev, 
                     (VOID *) &(board->data.rev_level), 
                     CHARS_IN_REV );
                rev[CHARS_IN_REV] = (TEXT) '\0';
                sprintf( buf2, "_%s", (char *)rev);
                strcat ( buf, buf2 );
                sprintf( buf2, "_%s", remove_serial_no_leading_whitespace(get_serial_num_text(board->data.snum)) );
                strcat ( buf, buf2 );
                }
            }
        }
        
    string_len = strlen(buf);
    *alloc_str = (TEXT *)calloc( string_len + 1, sizeof(TEXT) );
    strncpy( *alloc_str, buf, string_len );
    (*alloc_str)[string_len] = '\0';
    if ( debug_dir_cal ) printf ( "The calfile name is %s\n", *alloc_str );
    
    return sts;
    }

/*-h- VOID do_dir_cal_load_calfactors( VOID **err_queue ) 
 * 
 *       **err_queue - The error reporting queue
 *
 *  This function loops over the drivers loaded and checks if they are
 *  in the list of drivers supported by directed cal.  If they are, their
 *  corresponding calfactors are searched for and loaded, if found.
 */
VOID do_dir_cal_load_calfactors( BOOL force_reload, VOID **err_queue )
    {
    static TEXT  str_buf [MAX_DIR_CAL_CHAN_CHARS];
    static WORD  chan_buf[SET_NUM_WORDS(MAX_DIR_CAL_CHANS)] = {0};
    TC_STACK_SET calfile_inventory_chans = INIT_NULL_SET;
    LWORD  i,j;
    WORD   tmid;
    LWORD  num_caltypes;
    LWORD  caltype;
    BOOL   is_in_inventory;
    BOOL   is_loaded;
    LWORD  load_date;
    LWORD  file_date;
    WORD   hd = 1; //hard coded
    LWORD  age_days = 0; //need to initialized to be 0 in case of error (e.g empty file)
    LWORD  max_age = 0; //need to initialized to be 0 in case of error (e.g empty file)
    LWORD  sts = STS_OK;
    TEXT   *fname = NULL; //properly init
    FILE   *fp = NULL;

    /* Blow out cache if forced  */
    if (TRUE == force_reload)
        {
        free_dir_cal_tm_load_tab( num_tm_entries, tm_ld_tab );
        tm_ld_tab = NULL;
        num_tm_entries = 0;
        }
    
    /* If this is the first time through, cache the info on TMs and caltypes */
    if (NULL == tm_ld_tab)  tm_ld_tab = init_tmid_load_sts_tab( &num_tm_entries, err_queue );
    if (NULL == tm_ld_tab)  return;

    /* Now loop over the entries looking for TM's that are loaded in inventory,
     * but whose calfactors are not loaded, or are older than the current calfactors date
     */
    for (i = 0; i < num_tm_entries; i++)
        {
        tmid = tm_ld_tab[i].tmid;
        num_caltypes = tm_ld_tab[i].num_caltypes;

            {
            is_in_inventory = dir_cal_tmid_in_inventory( tmid, err_queue );
            if (FALSE == is_in_inventory)  continue;
        
            for (j = 0; j < num_caltypes; j++)
                {
                is_loaded = tm_ld_tab[i].cal_ld_sts[j].is_loaded;
                load_date = tm_ld_tab[i].cal_ld_sts[j].load_date;
                caltype   = tm_ld_tab[i].cal_ld_sts[j].caltype;

                //check fname here instead of all over the places
                if (fname)
                    {
                    free (fname);
                    fname = NULL;
                    }
                sts = get_dir_cal_calfile_name( tmid, caltype, &fname );                
                if( STS_OK != sts || !fname)
                    {
                    pr_queue_add( err_queue, P_BTUP, "%s\n", dsp_status_msg(sts) );
                    continue;
                    }

                file_date = dir_cal_get_file_date( fname, err_queue );
                if (0 == file_date)
                    {
                    continue;
                    }

                if ( (FALSE == is_loaded) || (file_date != load_date) )
                    {
                    pr ( P_BTUP, "Loading '%s' calfactors\n", fname );
                    fp = fopen( fname, "r" );
                    if (NULL == fp)
                        {
                        pr_queue_add( err_queue, P_BTUP,
                           "Could not open calfactors file '%s' for reading\n", fname );
                        continue;
                        }
                    sts = get_dir_cal_age_days(  fname, fp, &age_days, err_queue );
                    if ( STS_OK != sts )
                        {
                        fclose(fp);
                        continue;
                        }
                    sts = get_dir_cal_max_age( tmid, caltype, &max_age );
                    if ( STS_OK != sts )
                        {
                        pr_queue_add( err_queue, P_BTUP, "%s\n", dsp_status_msg(sts) );
                        pr_queue_add( err_queue, P_BTUP,
                                      "Not loading calfile %s\n", fname );
                        fclose(fp);
                        continue;
                        }
                    if ( (!using_sim) && (age_days > max_age) )
                        {
                        pr_queue_add( err_queue, P_BTUP,
                            "Note: File %s:\n      calfactors age( %d days ), is greater than recommended ( %d days )\n",
                            fname , age_days, max_age );
                        }

                     /* Clear the set buffer and assign it to the channel set struct for tmid/caltype */
                    WORD max_chans = get_dir_cal_max_chans(tmid);
                    calfile_inventory_chans.set_size = max_chans;
                    calfile_inventory_chans.set_data = chan_buf;
                    memset(calfile_inventory_chans.set_data, 0, sizeof(WORD) * SET_NUM_WORDS(max_chans));

                    /* Check the inventory in the calfile and bring back the set of channels present */
                    sts = dir_cal_check_inventory( tmid, &calfile_inventory_chans, fname, fp, err_queue );
                    if ( STS_OK != sts )
                        {
                        if (TRUE == ltx_set_is_empty( calfile_inventory_chans ))
                            {
                            pr_queue_add( err_queue, P_BTUP,
                                          "Not loading calfile %s\n", fname );
                            fclose(fp);
                            continue;
                            }
                        else
                            {
                            sts = STS_OK;
                            pr_queue_add( err_queue, P_BTUP,
                                          "Only loading calfactors for channels %s\n",
                                          ltx_settoa ( str_buf, MAX_DIR_CAL_CHAN_CHARS, calfile_inventory_chans));
                            }
                        }
                    sts = dir_cal_delete_drvr_calfactors( tmid, caltype, err_queue );
                    if ( STS_OK != sts )
                        {
                        pr_queue_add( err_queue, P_BTUP,
                                      "Not loading calfile %s\n", fname );
                        fclose(fp);
                        continue;
                        }
                    sts = dir_cal_load_calfactors( tmid, caltype, calfile_inventory_chans, fname, fp, err_queue );
                    if ( STS_OK != sts )
                        {
                        pr_queue_add( err_queue, P_BTUP,
                                      "Not loading calfile %s\n", fname );
                        fclose(fp);
                        continue;
                        }
                    sts = dir_cal_load_cal_inventory( tmid, caltype,
                                                      &(tm_ld_tab[i].cal_ld_sts[j].cal_inventory),
                                                      fname, fp, err_queue );
                    if ( STS_OK != sts )
                        {
                        pr_queue_add( err_queue, P_BTUP,
                                      "Not loading calfile %s\n", fname );
                        fclose(fp);
                        continue;
                        }
                    tm_ld_tab[i].cal_ld_sts[j].is_loaded = TRUE;
                    tm_ld_tab[i].cal_ld_sts[j].load_date = file_date;
                    tm_ld_tab[i].cal_ld_sts[j].age_days  = age_days;
                    
                    fclose(fp); //free fname is done just before the next call
                    }
                }
            }
        }

    //check fname again here
    if (fname)
        free (fname);
    }


/*-h- BOOL dir_cal_tmid_in_inventory( WORD tmid, VOID **err_queue ) 
 * 
 *       tmid        - The tmid number
 *       **err_queue - The error queue
 *
 * This function checks to see if the specified tmid/head are present in
 * inventory.
 */
static BOOL  dir_cal_tmid_in_inventory( WORD tmid, VOID **err_queue )
    {
    LWORD         sts = STS_OK;
    const char   *tm_str;
    const char   *filter = "driver";
    INV_SET       iu_chan_all = { 0, NULL };  /* The empty set implies all chans */
    WORD          set_data = 0;
    BOOL          tmid_present;
    BDB_REF       *bd_refs = NULL;
    WORD          count = 0;
    BOOL          newmem = TRUE;
    
    iu_chan_all.set_data = &set_data;
    tm_str = tmid_to_tmname( tmid );
    bd_refs = inv_get_iu_board_refs( tm_str, &iu_chan_all, filter, &count, &newmem, &sts );
    if (STS_OK != sts)
        {
        pr_queue_add( err_queue, P_BTUP, "%s\n", dsp_status_msg (sts) );
        return FALSE;
        }
    
    if (bd_refs)
        {
        tmid_present = TRUE;
        if (newmem)
            free(bd_refs);
        }
    else tmid_present = FALSE;      
    
    return tmid_present;
    }


typedef struct stat DIR_CAL_STAT;
/*-h- LWORD dir_cal_get_file_date( TEXT *fname, VOID **err_queue ) 
 * 
 *       *fname      - file name
 *       **err_queue - The error queue
 * 
 *  This function gets the file date in seconds.  It returns 0 if the file is
 *  not present.
 */
static LWORD dir_cal_get_file_date( TEXT *fname, VOID **/*err_queue */)
    {
    LWORD file_date = 0;
    LWORD sts = STS_OK;
    DIR_CAL_STAT buf;
    int   err_num;

    err_num = stat(fname, &buf);
    if ( 0 != err_num )
        {
        // Too much unwanted output !
        //pr_queue_add( err_queue, P_BTUP, "Note: File %s not found\n", fname );
        return 0;
        }

    file_date = (LWORD)buf.st_ctime;
    return file_date;
    }

/*-h- DIR_CAL_TMID_LOAD_STS *init_tmid_load_sts_tab( LWORD *num_tm_entries, VOID **err_queue ) 
 * 
 *       *num_tm_entries - The variable that holds the number of tm entries
 *       **err_queue     - The output pad error logger
 *
 *  Does all the allocations and initializations to create a tmid load status table.
 */
static DIR_CAL_TMID_LOAD_STS *init_tmid_load_sts_tab( LWORD *num_entries, VOID **err_queue )
    {
    DIR_CAL_CALTYPE_LOAD_STS   null_caltyp_sts = NULL_INIT_DIR_CAL_CALTYPE_LOAD_STS;
    DIR_CAL_TMID_LOAD_STS     *ld_tab_local = NULL;
    WORD   i,j,k;
    WORD  *tmid_data;
    LWORD *caltype_data;
    
    *num_entries = dir_cal_num_tmids();
    if (0 == *num_entries)     return NULL;  /* Nothing to do if no TMs */
    tmid_data = (WORD *)calloc( *num_entries, sizeof(WORD) );
    if (NULL == tmid_data)
        {
        pr_queue_add( err_queue, P_BTUP,
                      "EVTC out of memory failure while loading calfactors\n" );
        return NULL;
        }
    get_dir_cal_tmid_list( *num_entries, tmid_data );

        /* Now that we have the tmid list, get the caltype data */
    ld_tab_local = (DIR_CAL_TMID_LOAD_STS *)calloc( *num_entries, sizeof(DIR_CAL_TMID_LOAD_STS) );
    if (NULL == ld_tab_local)
        {
        pr_queue_add( err_queue, P_BTUP,
                      "EVTC out of memory failure while loading calfactors\n" );
        free( tmid_data );
        return NULL;
        }

    for (i = 0; i < *num_entries; i++)
        {
        ld_tab_local[i].tmid = tmid_data[i];
        ld_tab_local[i].num_caltypes = dir_cal_num_caltypes_in_tm( tmid_data[i] );
        ld_tab_local[i].cal_ld_sts = (DIR_CAL_CALTYPE_LOAD_STS *)calloc(
            ld_tab_local[i].num_caltypes, sizeof(DIR_CAL_CALTYPE_LOAD_STS) );
        caltype_data        = (LWORD *)calloc(ld_tab_local[i].num_caltypes, sizeof(LWORD) );
        if ( (NULL == ld_tab_local[i].cal_ld_sts) ||
             (NULL == caltype_data )            )
            {
            pr_queue_add( err_queue, P_BTUP,
                          "EVTC out of memory failure while loading calfactors\n" );
            for (k = 0; k < i; k++)
                {
                if (NULL != ld_tab_local[k].cal_ld_sts) free_cal_ld_sts (&(ld_tab_local[k].cal_ld_sts));
                ld_tab_local[k].cal_ld_sts = NULL;
                }
            if (NULL != caltype_data) free( caltype_data );
            free( tmid_data );
            free( ld_tab_local );
            ld_tab_local = NULL;
            return NULL;
            }
            
        get_dir_cal_caltype_list( ld_tab_local[i].tmid, ld_tab_local[i].num_caltypes, caltype_data );
        for (j = 0; j < ld_tab_local[i].num_caltypes; j++)
            {
            ld_tab_local[i].cal_ld_sts[j] = null_caltyp_sts;
            ld_tab_local[i].cal_ld_sts[j].caltype = caltype_data[j];
            }
        free( caltype_data );
        caltype_data = NULL;
        }  /* end for i = 0 to num_entries ... */
        
    free( tmid_data );
    tmid_data = NULL;
    return ld_tab_local;
    }

/*-h- VOID free_dir_cal_tm_load_tab( LWORD num_entries, DIR_CAL_TMID_LOAD_STS *ld_tab ) 
 * 
 *       num_entries - Number of tmid entries
 *       *tm_ld_tab     - The tmid table
 *
 *  Frees up all memory associated with the passed in tmid calfactors load table
 */
static VOID free_dir_cal_tm_load_tab( LWORD num_entries, DIR_CAL_TMID_LOAD_STS *ld_tab )
    {
    LWORD  i;

    if (NULL == ld_tab  ) return;
    if (0 == num_entries) return;

    for (i = 0; i < num_entries; i++)
        {
        if (NULL != ld_tab[i].cal_ld_sts)
            {
            free( ld_tab[i].cal_ld_sts );
            ld_tab[i].num_caltypes = 0;
            }
        }
    free( tm_ld_tab );
    }

/*-h- LWORD dir_cal_check_inventory ( WORD tmid, TEXT *fname, FILE *fp, VOID **err_queue ) 
 * 
 *  This function reads in the calfile and parses out inventory statements.
 *  It checks the tm inventory to see if each of these boards is present.
 *  Each line has the format:
 *                      Board Name         Crate     Slot  pfx-part-var-rev-serial
 *    INVENTORY_BOARD: RF_PM_GPIB_INTFC  ,     1 ,     2 , 865-2579-00-BB- 11145807
 */
static LWORD dir_cal_check_inventory   ( WORD tmid, TC_STACK_SET *set, TEXT *fname, FILE *fp, VOID **err_queue )
    {
    static WORD  lcl_buf[SET_NUM_WORDS(MAX_DIR_CAL_CHANS)] = {0};
    TC_STACK_SET board_chans = INIT_NULL_SET;
    static WORD  lcl_buf2[SET_NUM_WORDS(MAX_DIR_CAL_CHANS)] = {0};
    TC_STACK_SET all_chans = INIT_NULL_SET;
    LWORD sts = STS_OK;
    LWORD test_sts = STS_OK;
    SLOT_DATA   *board = NULL;
    WORD  crate;
    WORD  slot;
    WORD  pn_pfx[2]                 ;
    WORD  part[2]                   ;
    WORD  var[2]                    ;
    TEXT  serial[2][SERIAL_NO_LEN]  ;
    TEXT  rev[2][REV_STRING_LEN]    ;
    TEXT  *lineptr = NULL;
    LWORD line_ct = 0;
    TEXT  line[MAX_LINE_LEN];
    COUNT tkn_typ;
    TEXT  buf[MAX_DIR_CAL_CHAN_CHARS];
    WORD  max_chans = 0;
    
    max_chans = get_dir_cal_max_chans(tmid);
    
    /* Back to the start of the file */
    rewind( fp );  

    /* Set the parsing params and start parsing.  */
    tkn_set_delims ( ",  .. [ ] - -- # \n"      ,
                     DIR_CAL_TKN_COMMA          ,
                     DIR_CAL_TKN_ELIPSES        ,
                     DIR_CAL_TKN_SET_START      ,
                     DIR_CAL_TKN_SET_END        ,
                     DIR_CAL_TKN_PART_SEPARATOR ,
                     DIR_CAL_TKN_COMMENT        ,
                     DIR_CAL_TKN_COMMENT        ,
                     TKN_EOL                    );    
    
    line_ct = 0;
    lineptr = fgets (line, MAX_LINE_SIZE, fp);
    for (; lineptr != NULL; lineptr = fgets (line, MAX_LINE_LEN, fp) )
        {
        if (STS_OK == sts) sts = test_sts;
        test_sts = STS_OK;
        
        line_ct++;
        tkn_set_line ( lineptr );
        
        /* If the first token is not a comment line */
        tkn_typ = tkn_get();
        if (TKN_EOL             == tkn_typ)  continue;
        if (DIR_CAL_TKN_COMMENT == tkn_typ)  continue;

        if ( 0 == strcmp("INVENTORY_BOARD:", tkn_cur_tok.str) )
            {
            tkn_get();   /* Board name - insignificant */
            if (DIR_CAL_TKN_COMMA != tkn_get())
                {
                pr_queue_add(err_queue, P_BTUP,
                   "  ** Bad Token '%s' where '%s' expected, file '%s' line %ld\n",
                   tkn_cur_tok.str, ",", fname, line_ct);
                test_sts = DIR_CAL_PARSING_ERROR;
                continue;
                }
            /* crate number */
            if (TKN_INT == tkn_get())  crate = tkn_cur_tok.vals.intval;
            else
                {
                pr_queue_add(err_queue,P_BTUP,
                    "Integer needed where '%s' found, file '%s' line %ld\n", tkn_cur_tok.str, fname, line_ct);
                test_sts = DIR_CAL_PARSING_ERROR;
                continue;
                }
            if (DIR_CAL_TKN_COMMA != tkn_get())
                {
                pr_queue_add(err_queue,P_BTUP,
                   "Bad Token '%s' where '%s' expected, file '%s' line %ld\n",
                   tkn_cur_tok.str, ",", fname, line_ct);
                test_sts = DIR_CAL_PARSING_ERROR;
                continue;
                }
            /* slot number */
            if (TKN_INT == tkn_get())  slot = tkn_cur_tok.vals.intval;
            else
                {
                pr_queue_add(err_queue,P_BTUP,
                    "Integer needed where '%s' found, file '%s' line %ld\n", tkn_cur_tok.str, fname, line_ct);
                test_sts = DIR_CAL_PARSING_ERROR;
                continue;
                }
            if (DIR_CAL_TKN_COMMA != tkn_get())
                {
                pr_queue_add(err_queue,P_BTUP,
                   "Bad Token '%s' where '%s' expected, file '%s' line %ld\n",
                   tkn_cur_tok.str, ",", fname, line_ct);
                test_sts = DIR_CAL_PARSING_ERROR;
                continue;
                }

            /* Part prefix */
            if (TKN_INT == tkn_get())  pn_pfx[0] = tkn_cur_tok.vals.intval;
            else
                {
                pr_queue_add(err_queue,P_BTUP,
                    "Integer needed where '%s' found, file '%s' line %ld\n", tkn_cur_tok.str, fname, line_ct);
                test_sts = DIR_CAL_PARSING_ERROR;
                continue;
                }

            /* part number */
            if (DIR_CAL_TKN_PART_SEPARATOR != tkn_get())
                {
                pr_queue_add(err_queue,P_BTUP,
                    "'-' needed where '%s' found, file '%s' line %ld\n", tkn_cur_tok.str, fname, line_ct);
                test_sts = DIR_CAL_PARSING_ERROR;
                continue;
                }
            if (TKN_INT == tkn_get())  part[0] = tkn_cur_tok.vals.intval;
            else
                {
                pr_queue_add(err_queue,P_BTUP,
                    "Integer needed where '%s' found, file '%s' line %ld\n", tkn_cur_tok.str, fname, line_ct);
                test_sts = DIR_CAL_PARSING_ERROR;
                continue;
                }

            /* var number */
            if (DIR_CAL_TKN_PART_SEPARATOR != tkn_get())
                {
                pr_queue_add(err_queue,P_BTUP,
                    "'-' needed where '%s' found, file '%s' line %ld\n", tkn_cur_tok.str, fname, line_ct);
                test_sts = DIR_CAL_PARSING_ERROR;
                continue;
                }
            if (TKN_INT == tkn_get())  var[0] = tkn_cur_tok.vals.intval;
            else
                {
                pr_queue_add(err_queue,P_BTUP,
                    "Variation needed where '%s' found, file '%s' line %ld\n", tkn_cur_tok.str, fname, line_ct);
                test_sts = DIR_CAL_PARSING_ERROR;
                break;
                }

            /* Revision */
            if (DIR_CAL_TKN_PART_SEPARATOR != tkn_get())
                {
                pr_queue_add(err_queue,P_BTUP,
                    "'-' needed where '%s' found, file '%s' line %ld\n", tkn_cur_tok.str, fname, line_ct);
                test_sts = DIR_CAL_PARSING_ERROR;
                continue;
                }
            tkn_typ = tkn_get();
            strncpy (rev[0], tkn_cur_tok.str, REV_STRING_LEN-1);
            rev[0][REV_STRING_LEN-1] = '\0';

            /* Serial */
            if (DIR_CAL_TKN_PART_SEPARATOR != tkn_get())
                {
                pr_queue_add(err_queue,P_BTUP,
                    "'-' needed where '%s' found, file '%s' line %ld\n", tkn_cur_tok.str, fname, line_ct);
                test_sts = DIR_CAL_PARSING_ERROR;
                continue;
                }
            tkn_typ = tkn_get();
            strncpy (serial[0], tkn_cur_tok.str, SERIAL_NO_LEN-1);
            serial[0][SERIAL_NO_LEN-1] = '\0';

            /* Comma before channel set */
            if (DIR_CAL_TKN_COMMA != tkn_get())
                {
                pr_queue_add(err_queue,P_BTUP,
                   "Bad Token '%s' where '%s' expected, file '%s' line %ld\n",
                   tkn_cur_tok.str, ",", fname, line_ct);
                test_sts = DIR_CAL_PARSING_ERROR;
                continue;
                }

            /* Now that we have the file information, we get the information
             * that is currently in inventory for that crate and slot.
             */
            board = find_slot(crate, slot);
            if (!board || !board->data.id)
                {
                pr_queue_add(err_queue,P_BTUP,
                             "Note: Crate %d Slot %d board %d-%d-%d-%s-%s in file %s not in tester.\n",
                             crate, slot, pn_pfx[0], part[0], var[0], rev[0], serial[0], fname );
                test_sts = DIR_CAL_INVENTORY_BOARD_GONE;
                continue;
                }

            pn_pfx[1] = board->data.pn_pfx;
            
            part[1] = board->data.id;
            
            var[1] = board->data.variation;
            
            strncpy ( rev[1], (char *)&board->data.rev_level, REV_STRING_LEN-1 );
            rev[1][REV_STRING_LEN-1] = '\0';
            
            TEXT *serial_t = get_serial_num_text(board->data.snum);
            TEXT *txtptr = serial_t;
            WORD i;
            /* Remove leading spaces */
            for (i = 0; i < SERIAL_NO_LEN-1; i++, txtptr++)
                {
                if ( ! isspace(*txtptr) ) break;
                }
            strcpy ( serial[1], txtptr );
            serial[1][SERIAL_NO_LEN-1] = '\0';

            /* Compare the calfile board with the inventory board */
            if ( (pn_pfx[0] != pn_pfx[1]) ||
                 (part[0]   != part[1]  ) ||
                 (var[0]    != var[1]   ) ||
                 (0 != strncmp( rev[0], rev[1], REV_STRING_LEN-1 ) ) ||
                 (0 != strncmp( serial[0], serial[1], SERIAL_NO_LEN-1 ) ) )
                {
                sprintf( buf,
                         "Note: Crate %d Slot %d board %d-%d-%d-%s-%s in tester\n      differs from board  %d-%d-%d-%s-%s\n      in calfile %s",
                         crate, slot,
                         pn_pfx[0], part[1], var[1], rev[1], serial[1],
                         pn_pfx[0], part[0], var[0], rev[0], serial[0], fname );
                pr_queue_add(err_queue,P_BTUP, "%s\n", buf);
                test_sts = DIR_CAL_INVENTORY_BOARD_WRONG;
                continue;
                }
            else
                /* If the board is the same, parse out the channel numbers and
                 * add these channels to the channel set.
                 */
                {
                /* First make a copy of the global incoming set */
                all_chans.set_data = lcl_buf;
                all_chans.set_size = max_chans;
                ltx_set_assign(SET_NUM_WORDS(max_chans), &all_chans, *set);

                /* Now init and setup the set to capture the parsed data */
                board_chans.set_size = max_chans;
                board_chans.set_data = lcl_buf2;
                memset(board_chans.set_data, 0, sizeof(WORD) * SET_NUM_WORDS(max_chans));
                test_sts = parse_dir_cal_chan_set(&board_chans,fname,line_ct, err_queue);
                if (STS_OK != test_sts)  continue;

                /* Take the union of the parsed and the incoming set */
                ltx_set_union( SET_NUM_WORDS(MAX_DIR_CAL_CHANS), set,
                               board_chans, all_chans );
                
                if (debug_dir_cal)
                    {
                    ltx_settoa( glbl_dbg_buf, MAX_DIR_CAL_CHAN_CHARS, board_chans );
                    printf( "The parsed set is %s\n"  , glbl_dbg_buf );
                    ltx_settoa( glbl_dbg_buf, MAX_DIR_CAL_CHAN_CHARS, all_chans   );
                    printf( "The original set is %s\n", glbl_dbg_buf );
                    ltx_settoa( glbl_dbg_buf, MAX_DIR_CAL_CHAN_CHARS, *set        );
                    printf( "The union is %s\n"       , glbl_dbg_buf );
                    }
                }
            }  /* end if INVENTORY_BOARD ... */
        }  /* end for each line  in file */
    
    if (STS_OK == sts) sts = test_sts;
    return sts;
    }

/*-h- LWORD parse_dir_cal_chan_set( TC_STACK_SET *set, TEXT *fname, LWORD line_ct ) 
 * 
 *       *set - The set to hold the data that is parsed
 *       *fname  - filename
 *       line_ct - line count
 *
 *  This function parses out a WORD set and returns status
 */
static LWORD parse_dir_cal_chan_set( TC_STACK_SET *set,  TEXT *fname, LWORD line_ct, VOID **err_queue )
    {
    LWORD sts = STS_OK;
    COUNT tkn_typ;
    LCOUNT intval, intval_max;
    WORD  i,j;
    BOOL  break_loop;
    WORD  max_element = 0;

    tkn_typ     = tkn_get();
    if (tkn_typ != DIR_CAL_TKN_SET_START)
        {
        pr_queue_add( err_queue, P_BTUP,
                      "Illegal token '%s' where '[' expected: '%s' line %ld\n",
                      tkn_cur_tok.str, fname, line_ct);
        sts = DIR_CAL_PARSING_ERROR;
        return sts;
        }
    
    for (j = 0,break_loop = FALSE; break_loop != TRUE; j++)
        {
        tkn_typ  = tkn_get();
        if ( TKN_INT != tkn_typ )
            {
            pr_queue_add( err_queue, P_BTUP,
                 "Illegal data type INT LIST, token '%s' '%s' line %ld\n",
                 tkn_cur_tok.str, fname, line_ct);
            sts = DIR_CAL_PARSING_ERROR;
            break;
            }

        intval      = tkn_cur_tok.vals.intval;
        tkn_typ     = tkn_get();
        if      ( DIR_CAL_TKN_COMMA   == tkn_typ ) intval_max = intval;
        else if ( DIR_CAL_TKN_SET_END == tkn_typ )
            {
            break_loop = TRUE;
            intval_max = intval;
            }
        else if (DIR_CAL_TKN_ELIPSES  == tkn_typ)
            {
            tkn_typ = tkn_get();
            if (TKN_INT == tkn_typ)  intval_max = tkn_cur_tok.vals.intval;
            else
                {
                pr_queue_add( err_queue, P_BTUP,
                     "Bad Token '%s' where '%s' expected, '%s' line %ld\n",
                     tkn_cur_tok.str, "INTEGER", fname, line_ct);
                sts = DIR_CAL_PARSING_ERROR;
                break;
                }
    
            /* If the elipses are the end of the set/list, break here */
            tkn_typ = tkn_get();
            if (tkn_typ == DIR_CAL_TKN_SET_END) break_loop = TRUE;
            else if (DIR_CAL_TKN_COMMA == tkn_typ); /* do nothing */
            else tkn_back ();
            }
        else  /* who knows what we got */
            {
            pr_queue_add( err_queue, P_BTUP,
                          "Bad Token '%s', '%s' line %ld\n",
                          tkn_cur_tok.str, "INTEGER", fname, line_ct);
            sts = DIR_CAL_PARSING_ERROR;
            break;
            }
            
        /* For each intval..intval_max, add an element to the set */
        for (i = intval; i <= intval_max; i++)
            {
            ltx_set_element(i, set);
            }
        
        }  /* for ... */
    
    return sts;
    }

/*-h- LWORD dir_cal_load_cal_inventory( WORD tmid, LWORD caltype, DIR_CAL_ENTRY_LINK **link, TEXT *fname, FILE *fp, VOID **err_queue ) 
 * 
 *  This loads the cal inventory into the global table
 */
static LWORD dir_cal_load_cal_inventory( WORD tmid, LWORD caltype,
                                  DIR_CAL_ENTRY_LINK **link,
                                  TEXT *fname, FILE *fp, VOID **err_queue )
    {
    LWORD sts = STS_OK;
    LWORD loop_sts = STS_OK;
    TEXT  *lineptr = NULL;
    LWORD line_ct = 0;
    TEXT  line[MAX_LINE_LEN];
    BOOL  interpolable;
    WORD  num_params;
    DIR_CAL_DATA_TYPES *param_arr = NULL;

    /* First make sure the current cal inventory is deleted */
    if (NULL != *link) free_cal_entry_link_list( link );
    
    /* Get the parameter array and other attributes of the tmid/caltype pair */
    if (STS_OK == sts) sts = get_caltype_num_params (     tmid, caltype, &num_params  );
    if (STS_OK == sts) sts = get_caltype_param_arr(       tmid, caltype, &param_arr   );
    if (STS_OK == sts) sts = get_caltype_is_interpolable( tmid, caltype, &interpolable);
    if (STS_OK != sts) return sts;

    /* Setup the delimiters to work with the cal inventory format */
    tkn_set_delims ( ", .. <: :> [ ] - -- # \n" ,
                     DIR_CAL_TKN_COMMA          , 
                     DIR_CAL_TKN_ELIPSES        ,
                     DIR_CAL_TKN_LIST_START     ,
                     DIR_CAL_TKN_LIST_END       ,
                     DIR_CAL_TKN_SET_START      ,
                     DIR_CAL_TKN_SET_END        ,
                     DIR_CAL_TKN_PART_SEPARATOR ,
                     DIR_CAL_TKN_COMMENT        ,
                     DIR_CAL_TKN_COMMENT        ,
                     TKN_EOL                    );

    rewind( fp );
    lineptr = fgets (line, MAX_LINE_SIZE, fp);
    for (; lineptr != NULL; lineptr = fgets (line, MAX_LINE_LEN, fp) )
        {
        line_ct++;
        loop_sts = cal_inventory_parse_line( fname, line_ct, lineptr, tmid, caltype,
                                             link, num_params, param_arr,
                                             interpolable, err_queue );
    
        if (STS_OK == sts) sts = loop_sts;
        }     /* For each line in file ... */
   
    return sts;
    }

/*-h- LWORD dir_cal_load_calfactors ( WORD tmid, TEXT *fname, FILE *fp, VOID **err_queue ) 
 * 
 *  This loads the calfactors from the calfile to the tmid.
 */
static LWORD dir_cal_load_calfactors( WORD tmid, LWORD caltype, TC_STACK_SET set,
                               TEXT *fname, FILE *fp, VOID **err_queue )
    {
    LWORD  sts      = STS_OK;
    DIR_CAL_CALFACTOR_DATA  *calfactor_list = NULL;
    
    sts = parse_dir_cal_calfactors( tmid, caltype, set, &calfactor_list, fname, fp, err_queue );

    if ( STS_OK == sts )
        {
        if ( debug_dir_cal ) print_dir_cal_calfactor_list( calfactor_list );
        sts = move_calfactor_list_to_driver( tmid, calfactor_list, err_queue );
        }
    
    free_dir_cal_calfactor_list( &calfactor_list );
    return sts;
    }

/*-h- LWORD parse_dir_cal_calfactors( DIR_CAL_CALFACTOR_DATA **list, TEXT *fname, FILE *fp, VOID **err_queue ) 
 * 
 *  Parses out each line of the file and captures any calfactor lines.
 *  The format of the lines are:
 * 
 *       CF: <ltx_caltype> data data ...
 *
 *  Example
 *       CF: source_onetone  5.5000 10.20
 */
static LWORD parse_dir_cal_calfactors( WORD tmid, LWORD caltype, TC_STACK_SET set, DIR_CAL_CALFACTOR_DATA  **list,
                                TEXT *fname, FILE *fp, VOID **err_queue )
    {
    LWORD  sts      = STS_OK;
    LWORD  loop_sts = STS_OK;
    TEXT  *lineptr = NULL;
    LWORD  line_ct = 0;
    TEXT   line[MAX_LINE_LEN];
    COUNT  tkn_typ;
    DIR_CAL_CALFACTOR_DATA null_data = NULL_INIT_DIR_CAL_CALFACTOR_DATA;
    DIR_CAL_CALFACTOR_DATA data_pt;
    DIR_CAL_CALFACTOR_DATA_PT data[MAX_DIR_CAL_LTX_PARAMS];
    LWORD  i;
    WORD   num_errors = 0;
    WORD   max_errors = 10;
    WORD   port_idx_min;
    WORD   port_idx_max;
    BOOL   is_port_param;
    BOOL   skip_entry;
    WORD   port;
   
    rewind( fp );
    tkn_set_delims ( ", -- # < > \n"            ,
                     DIR_CAL_TKN_COMMA          ,
                     DIR_CAL_TKN_COMMENT        ,
                     DIR_CAL_TKN_COMMENT        ,
                     DIR_CAL_TKN_TYPE_START     ,
                     DIR_CAL_TKN_TYPE_END       ,
                     TKN_EOL                    );    

    lineptr = fgets (line, MAX_LINE_SIZE, fp);
    for (; lineptr != NULL; lineptr = fgets (line, MAX_LINE_LEN, fp) )
        {
        skip_entry = FALSE;
        loop_sts = STS_OK;
        line_ct++;
    
        /* If the first token is not a comment line */
        tkn_set_line ( lineptr );
        tkn_typ = tkn_get();
        if (TKN_EOL             == tkn_typ)  continue;
        if (DIR_CAL_TKN_COMMENT == tkn_typ)  continue;

        if ( 0 == strcmp( "CF:", tkn_cur_tok.str) )
            {
            tkn_typ = tkn_get();
            if (TKN_ID != tkn_typ)
                {
                if (STS_OK == loop_sts)
                    {
                    pr_queue_add( err_queue, P_BTUP,
                                  "Bad Token '%s' where calfactor type expected, file %s line %ld\n",
                                  tkn_cur_tok.str, fname, line_ct);
                    loop_sts = DIR_CAL_PARSING_ERROR;
                    num_errors++;
                    }
                continue;
                }

            /* Set up a capture variable */
            data_pt = null_data;
            strcpy( data_pt.ltx_caltype, tkn_cur_tok.str );
            for( i = 0; i < MAX_DIR_CAL_LTX_PARAMS;i++ )   data_pt.data[i] = &data[i];

            /* Make sure it is a viable ltx calfactor type */
            data_pt.num_data_typ = get_dir_cal_ltx_data_typ( tmid, caltype,
                                                             data_pt.ltx_caltype,
                                                             &data_pt.data_typ );
            if (0 == data_pt.num_data_typ)
                {
                if (STS_OK == loop_sts)
                    {
                    pr_queue_add( err_queue, P_BTUP,
                                  "Bad Token '%s' where calfactor type expected, file %s line %ld\n",
                                  data_pt.ltx_caltype, fname, line_ct);
                    loop_sts = DIR_CAL_PARSING_ERROR;
                    num_errors++;
                    }
                continue;
                }

            loop_sts = get_ltx_caltype_port_idx( tmid, caltype, data_pt.ltx_caltype,
                                                 &port_idx_min, &port_idx_max  );
            if (STS_OK != loop_sts)
                {
                num_errors++;
                continue;
                }
            
            /* Now parse out the rest of the line */
            for( i = 0; i < data_pt.num_data_typ;i++ )
                {
                /* Lets see if we are a port param or some other */
                if ( DC_NOPORT == i )                                  is_port_param = FALSE;
                else if ( (i >= port_idx_min) && (i <= port_idx_max) ) is_port_param = TRUE;
                else                                                   is_port_param = FALSE;
                
                /* Calfactor here */
                tkn_typ = tkn_get();
                if (TKN_EOL             == tkn_typ)  break;
                if (DIR_CAL_TKN_COMMENT == tkn_typ)  break;
                if (TKN_INT == tkn_typ) 
                    {
                    switch( data_pt.data_typ[i] )
                        {
                        case TM_WORD :
                            (data_pt.data[i])->wd = (WORD)tkn_cur_tok.vals.intval;
                            if (TRUE == is_port_param)  port = (WORD)(data_pt.data[i])->wd;
                            break;
                        case TM_LWORD :
                            (data_pt.data[i])->lwd = (LWORD)tkn_cur_tok.vals.intval;
                            if (TRUE == is_port_param)  port = (WORD)(data_pt.data[i])->lwd;
                            break;
                        case TM_INTEGER :
                            (data_pt.data[i])->intgr = (INT)tkn_cur_tok.vals.intval;
                            if (TRUE == is_port_param)  port = (WORD)(data_pt.data[i])->intgr;
                            break;
                        default :
                            if (STS_OK == loop_sts)
                                {
                                pr_queue_add( err_queue, P_BTUP,
                                              "Mismatched data type '%s' where '%s' expected, '%s' line %ld\n",
                                              tkn_cur_tok.str,
                                              dc_tm_data_type_str(data_pt.data_typ[i]), fname, line_ct);
                                loop_sts = DIR_CAL_PARSING_ERROR;
                                num_errors++;
                                }
                            break;
                        }
                    
                    /* Test here if the port is in the allowable set.  If not, do next line */
                    if ( (TRUE == is_port_param) && (FALSE == ltx_isset_element( &set, (INT)port)) )
                        {
                        skip_entry = TRUE;
                        break;
                        }
                    }
                else if (TKN_REAL  == tkn_typ)
                    {
                    switch( data_pt.data_typ[i] )
                        {
                        case TM_FLOAT :
                            (data_pt.data[i])->flt = (FLOAT)tkn_cur_tok.vals.realval;
                            break;
                        case TM_DOUBLE :
                            (data_pt.data[i])->dbl = (DOUBLE)tkn_cur_tok.vals.realval;
                            break;
                       default :
                            if (STS_OK == loop_sts)
                                {
                                pr_queue_add( err_queue, P_BTUP,
                                              "Mismatched data type '%s' where '%s' expected, '%s' line %ld\n",
                                              tkn_cur_tok.str,
                                              dc_tm_data_type_str(data_pt.data_typ[i]), fname, line_ct);
                                loop_sts = DIR_CAL_PARSING_ERROR;
                                num_errors++;
                                }
                            break;
                        }
                    }
                else
                    {
                    if (STS_OK == loop_sts)
                        {
                        pr_queue_add( err_queue, P_BTUP,
                                      "Mismatched data type '%s' where '%s' expected, '%s' line %ld\n",
                                      tkn_cur_tok.str,
                                      dc_tm_data_type_str(data_pt.data_typ[i]), fname, line_ct);
                        loop_sts = DIR_CAL_PARSING_ERROR;
                        num_errors++;
                        }
                    break;
                    }

                }  /* end for (i ... */

            /* If we successfully captured a calfactor add it to the list */
            if ( (STS_OK == loop_sts)  && (FALSE == skip_entry) )
                {
                loop_sts = add_dir_cal_calfactor_to_list( fname, line_ct,
                                                          list, &data_pt, err_queue );
                }
            } /* end if CF: ... */            
        
        if (STS_OK == sts) sts = loop_sts;
        if (num_errors > max_errors) break;
        }     /* For each line in file ... */
   
    return sts;
    }

/*-h- LWORD add_dir_cal_calfactor_to_list( DIR_CAL_CALFACTOR_DATA **list, DIR_CAL_CALFACTOR_DATA *data_pt, VOID **err_queue ) 
 * 
 *       **list      - The list of caltypes to add to
 *       *data_pt    - The single data point to add
 *       **err_queue - The error queue
 *
 *   This function adds a data point to a list of calfactor data
 */
static LWORD add_dir_cal_calfactor_to_list( TEXT *fname, LWORD line_ct,
                                     DIR_CAL_CALFACTOR_DATA  **list,
                                     DIR_CAL_CALFACTOR_DATA *data_pt,
                                     VOID **err_queue )
    {
    LWORD sts = STS_OK;
    DIR_CAL_CALFACTOR_DATA_PT *save;
    DIR_CAL_CALFACTOR_DATA *caltype_data;
    DIR_CAL_CALFACTOR_DATA  null_data = NULL_INIT_DIR_CAL_CALFACTOR_DATA;
    LWORD alloc_pts = 100;   /* allocate 'alloc_pts' calfactors at a time */
    LWORD i;

    /* See if the caltype of the data point is already present in the list.
     * If it is not in the list, then create a new calfactor entry and link it
     * in to the linked list.  Else, check the parameters for a match.
     */
    for (caltype_data = *list;
         caltype_data != NULL;
         caltype_data = caltype_data->next)
        {
        if ( 0 == strcmp( caltype_data->ltx_caltype, data_pt->ltx_caltype ) ) break;
        }
    
    if (NULL == caltype_data)  /* Did not find a corresponding caltype */
        {
        caltype_data = (DIR_CAL_CALFACTOR_DATA *) malloc( sizeof(DIR_CAL_CALFACTOR_DATA) );
        if (NULL == caltype_data)
            {
            pr_queue_add( err_queue, P_BTUP,
                          "Memory failure, '%s' line %ld\n",fname, line_ct);
            sts = DIR_CAL_MEMORY_ALLOC_ERR;
            return sts;
            }
        *caltype_data = null_data;
        strcpy( caltype_data->ltx_caltype, data_pt->ltx_caltype );
        caltype_data->num_data_typ = data_pt->num_data_typ;
        caltype_data->data_typ = data_pt->data_typ;
        caltype_data->next = *list;
        *list = caltype_data;
        }

    /* See if there is enough memory allocated to hold another data point.
     * If there is not, then realloc some more data points.
     */
    if (caltype_data->num_data_alloc <= caltype_data->num_calfactors)
        {
        for( i = 0; i < caltype_data->num_data_typ; i++ )
            {
            save = (DIR_CAL_CALFACTOR_DATA_PT *) realloc( caltype_data->data[i],
                            (caltype_data->num_data_alloc + alloc_pts) * sizeof(DIR_CAL_CALFACTOR_DATA_PT) );
            if (NULL != save)
                {
                caltype_data->data[i] = save;
                }
            else
                {
                pr_queue_add( err_queue, P_BTUP,
                              "Memory failure, '%s' line %ld\n",fname, line_ct);
                sts = DIR_CAL_MEMORY_ALLOC_ERR;
                return sts;
                }
            }
        caltype_data->num_data_alloc += alloc_pts;
        }
    
    /* Add the data point to the array. */
    for( i = 0; i < caltype_data->num_data_typ; i++ )
        {
        caltype_data->data[i][caltype_data->num_calfactors] = *(data_pt->data[i]);
        }
    caltype_data->num_calfactors++;
    
    return sts;
    }

/*-h- VOID free_dir_cal_calfactor_list( DIR_CAL_CALFACTOR_DATA **list ) 
 * 
 *       **list - The list to be freed
 *
 *  Frees a dynamically allocated calfactor data list
 */
static VOID free_dir_cal_calfactor_list( DIR_CAL_CALFACTOR_DATA  **list )
    {
    DIR_CAL_CALFACTOR_DATA  *ptr;
    DIR_CAL_CALFACTOR_DATA  *saveptr;
    LWORD i;
    
    if ( (NULL == list) || (NULL == *list) ) return;

    for (ptr = *list; ptr != NULL; )
        {
        for (i = 0; i < ptr->num_data_typ; i++)
            {
            if (NULL != ptr->data[i]) free( ptr->data[i] );
            }
        saveptr = ptr;
        ptr = ptr->next;
        free( saveptr );
        }
    *list = NULL;
    }

/*-h- LWORD move_calfactor_list_to_driver( WORD tmid, DIR_CAL_CALFACTOR_DATA *list, VOID **err_queue ) 
 * 
 *  Sends a list of calfactors to the driver specified.
 */
static LWORD move_calfactor_list_to_driver( WORD tmid,
                                     DIR_CAL_CALFACTOR_DATA  *list,
                                     VOID **err_queue )
    {
    static BYTE   apk_buf[MAX_MBUF];
    WORD         *apk;
    LWORD         sts      = STS_OK;
    LWORD         apk_size_bytes   = 0;
    LWORD         non_data_size_bytes   = 0;
    LWORD         apk_data_margin = MAX_DIR_CAL_LTX_PARAMS * sizeof(DIR_CAL_CALFACTOR_DATA_PT);
    WORD          pkt = 1; //the first one is left for the length WORD
    BOOL          all_ok = TRUE;
    WORD          opcode    = TM_DIRECTED_CAL_FUNCTIONS;
    WORD          subopcode = DIR_CAL_OP_ADD_CALFACTOR;
    WORD          max_word = MAX_WORD;
    DIR_CAL_CALFACTOR_DATA  *ptr;
    LWORD  i;

    BOOL endian_swap = FALSE;
    if(need_swap(tmid))
        endian_swap = TRUE;

    if (NULL == list) return sts;
    apk = (WORD *)apk_buf;

    /* First figure out the largest buffer size required
     * and allocate it .  Also, get the max size of the apk before the
     * calfactors are added.  This will be used to figure out the maximum data
     * index that can be placed in an action packet.
     */
    for (ptr = list; ptr != NULL; ptr = ptr->next)
        {
        apk_size_bytes = sizeof(WORD);                             /* the length WORD itself */
        apk_size_bytes += sizeof(WORD);                            /* opcode          */
        apk_size_bytes += sizeof(WORD);                            /* subopcode       */
        apk_size_bytes += sizeof(WORD);                            /* hd              */
        apk_size_bytes += sizeof(WORD);                            /* end of apk      */
        apk_size_bytes += sizeof(WORD);                            /* cal name length */
        apk_size_bytes += sizeof(WORD);                            /* null + extra to make even */
        apk_size_bytes += sizeof(BYTE) * strlen(ptr->ltx_caltype); /* calfactor name  */
        apk_size_bytes += sizeof(LWORD);                           /* num data types  */
        apk_size_bytes += sizeof(LWORD);                           /* num calfactors  */
        apk_size_bytes += sizeof(LCOUNT) * ptr->num_data_typ;      /* data type array */

        /* Get the greatest size for the non-data portion */
        if (apk_size_bytes > non_data_size_bytes) non_data_size_bytes = apk_size_bytes;
        }

    /* For each calfactor type, fill an action packet and send it */
    LWORD data_arr_idx, loop_data_idx, max_idx, data_left, data_in_apk, cf_size;
    WORD  words_in_str;
    for (ptr = list; ptr != NULL; ptr = ptr->next)
        {
        /* for each group of MAX_MBUF for these calfactors send off an action
        *  packet for every max_idx chunk of data.  Repeat the header portion each
        *  time.  Note that max_idx is the maximum number of calfactor array
        *  entries that can be safely placed into an action packet.
        */
        data_arr_idx = 0;
        words_in_str = (sizeof(WORD)+strlen(ptr->ltx_caltype))/sizeof(WORD);
        cf_size      = dc_get_cf_size( ptr );
        if (0 == cf_size)
            {
            pr_queue_add( err_queue, P_BTUP,
                          "LTX internal Error: Zero size calfactor for TM %s\n",
                          tmid_to_tmname(tmid));
            return DIR_CAL_INTERNAL_ERROR;
            }
        max_idx      = ((LWORD)MAX_MBUF - non_data_size_bytes) / cf_size;
        max_idx--;  /* Just to be safe */
        data_left = ptr->num_calfactors;

        while (0 != data_left)
            {
            /* Header stuff */
            pkt = 1; //the first one is left for the length WORD

            if(endian_swap)
                {
                apk[pkt++] = SWAPS(opcode);
                apk[pkt++] = SWAPS(subopcode);
                apk[pkt++] = SWAPS(1); //hard coded head 1

                /* Calfactor name */
                apk[pkt++] = SWAPS(words_in_str);
                }
            else
                {
                apk[pkt++] = opcode;
                apk[pkt++] = subopcode;
                apk[pkt++] = 1; //hard coded head 1

                /* Calfactor name */
                apk[pkt++] = words_in_str;
                }
            /* ENDIAN_ISSUE: no swap for string?? */
            strcpy( (char *)&(apk[pkt]), ptr->ltx_caltype );
            pkt += words_in_str;

            /* Data type array */
            if(endian_swap)
                {
                apk[pkt++] = SWAPS(ptr->num_data_typ);
                }
            else
                {
                apk[pkt++] = ptr->num_data_typ;
                }
            
            for (i = 0; i < ptr->num_data_typ; i++)
                {
                if(endian_swap)
                    {
                    *(LCOUNT *) &(apk[pkt]) = SWAPL(ptr->data_typ[i]);
                    }
                else
                    {
                    *(LCOUNT *) &(apk[pkt]) = ptr->data_typ[i];
                    }
                pkt += sizeof(LCOUNT)/sizeof(WORD);
                }
                
            /* Actual calfactors */
            if (data_left < max_idx)  data_in_apk = data_left;
            else                      data_in_apk = max_idx;
            data_left = data_left - data_in_apk;

            if(endian_swap)
                apk[pkt++] = SWAPS( (WORD)data_in_apk );
            else
                apk[pkt++] = (WORD)data_in_apk;
            for (loop_data_idx = 0; loop_data_idx < data_in_apk; loop_data_idx++ )
                {
                for (i = 0; i < ptr->num_data_typ; i++)
                    {
                    switch ( ptr->data_typ[i] )
                        {
                        case TM_WORD :
                            if(endian_swap)
                                *(WORD *) &(apk[pkt]) = SWAPS( ptr->data[i][data_arr_idx].wd ) ;
                            else
                                *(WORD *) &(apk[pkt]) = ptr->data[i][data_arr_idx].wd ;
                            pkt += sizeof(WORD)/sizeof(WORD);
                            break;
                        case TM_LWORD :
                            if(endian_swap)
                                *(LWORD *) &(apk[pkt]) = SWAPL( ptr->data[i][data_arr_idx].lwd ) ;
                            else
                                *(LWORD *) &(apk[pkt]) = ptr->data[i][data_arr_idx].lwd ;
                            pkt += sizeof(LWORD)/sizeof(WORD);
                            break;
                        case TM_INTEGER :
                            if(endian_swap)
                                *(INT *) &(apk[pkt]) = SWAPI( ptr->data[i][data_arr_idx].intgr ) ;
                            else
                                *(INT *) &(apk[pkt]) = ptr->data[i][data_arr_idx].intgr ;
                            pkt += sizeof(INT)/sizeof(WORD);
                            break;
                        case TM_FLOAT :
                            if(endian_swap)
                                *(FLOAT *) &(apk[pkt]) = SWAPF( ptr->data[i][data_arr_idx].flt ) ;
                            else
                                *(FLOAT *) &(apk[pkt]) = ptr->data[i][data_arr_idx].flt ;
                            pkt += sizeof(FLOAT)/sizeof(WORD);
                            break;
                        case TM_DOUBLE :
                            if(endian_swap)
                                *(DOUBLE *) &(apk[pkt]) = SWAPD( ptr->data[i][data_arr_idx].dbl ) ;
                            else
                                *(DOUBLE *) &(apk[pkt]) = ptr->data[i][data_arr_idx].dbl ;
                            pkt += sizeof(DOUBLE)/sizeof(WORD);
                            break;
                        default :
                            return STS_BAD_STS;
                            //break;
                        }
                    }
                
                data_arr_idx++;
                } /* for loop data index ... */

            if(endian_swap)
                {
                apk[pkt++]   = SWAPS( TM_EOAP );
                apk[0] = SWAPS( pkt ); //the length
                }
            else
                {
                apk[pkt++]   = TM_EOAP;
                apk[0] = pkt; //the length
                }

            
            all_ok = tc_send_apk ( tmid, apk );
            }  /* while ... */
        }  /* for ptr ... */

    return sts;
    }



/*-h- VOID print_dir_cal_calfactor_list( DIR_CAL_CALFACTOR_DATA *list ) 
 * 
 *  Prints out a calfactor list to the output pad
 */
static VOID print_dir_cal_calfactor_list(  DIR_CAL_CALFACTOR_DATA  *list )
    {
    DIR_CAL_CALFACTOR_DATA  *ptr;
    LWORD i, j;
    
    if (NULL == list) return;

    for (ptr = list; ptr != NULL; ptr = ptr->next)
        {
        pr( P_BTUP, "\n");
        pr( P_BTUP, "Calfactor type            : %s\n", ptr->ltx_caltype);
        pr( P_BTUP, "          next            : %x\n", ptr->next);
        pr( P_BTUP, "          data types      : %d\n", ptr->num_data_typ);
        pr( P_BTUP, "          allocated cf    : %d\n", ptr->num_data_alloc);
        pr( P_BTUP, "          num calfactors  : %d\n", ptr->num_calfactors);
        for (i = 0; i < ptr->num_data_typ; i++)
            {
            pr( P_BTUP, "          data type %d: %s\n",
                i+1, dc_tm_data_type_str( (WORD)ptr->data_typ[i] ) );
            }
        pr( P_BTUP, "              CALFACTORS      :   \n" );
        for (j = 0; j < ptr->num_calfactors; j++)
            {
            pr( P_BTUP, "              %5d", j+1);
            for (i = 0; i < ptr->num_data_typ; i++)
                {
                switch (ptr->data_typ[i])
                    {
                    case TM_WORD :
                        pr( P_BTUP, ", %15d", ptr->data[i][j].wd );
                        break;
                    case TM_LWORD :
                        pr( P_BTUP, ", %15ld", ptr->data[i][j].lwd );
                        break;
                    case TM_INTEGER :
                        pr( P_BTUP, ", %15ld", ptr->data[i][j].intgr );
                        break;
                    case TM_FLOAT :
                        pr( P_BTUP, ", %15f", ptr->data[i][j].flt );
                        break;
                    case TM_DOUBLE :
                        pr( P_BTUP, ", %15f", ptr->data[i][j].dbl );
                        break;
                    default :
                        return;
                    }
                }
            pr( P_BTUP, "\n");
            }
        }
    }

/*-h- LWORD dir_cal_delete_drvr_calfactors( WORD tmid, LWORD caltype, VOID **err_queue ) 
 * 
 *  Tells the driver to clear the calfactors listed
 */
static LWORD dir_cal_delete_drvr_calfactors( WORD tmid,
                                      LWORD caltype, VOID **/*err_queue*/ )
    {
#define MAX_DC_DEL_APK_WORDS  ( 6 + (MAX_DIR_CAL_ID_STR/2) )
    /*  6 (above define)  = opcode + subopcode + hd + words_in_str + TM_EOAP + MARGIN */
    LWORD         sts      = STS_OK;
    LWORD         num_ltx_caltyp;
    WORD          apk[MAX_DC_DEL_APK_WORDS];
    WORD          pkt = 0;
    BOOL          all_ok = TRUE;
    WORD          opcode    = TM_DIRECTED_CAL_FUNCTIONS;
    WORD          subopcode = DIR_CAL_OP_DELETE_CALFACTORS;
    TEXT         *cal_str;
    WORD          words_in_str;
    LWORD  i;

    BOOL endian_swap = FALSE;
    if(need_swap(tmid))
        endian_swap = TRUE;

    sts = get_dir_cal_num_ltx_caltypes( tmid, caltype, &num_ltx_caltyp );
    if (STS_OK != sts) return sts;

    /* For each ltx-caltype, send a delete calfactor action packet */
    for ( i = 0; i < num_ltx_caltyp; i++)
        {
        /* Header stuff */
        pkt = 1; //leave space for the length WORD itself

        /* endian swap */
        if( endian_swap )
            {
            apk[pkt++] = SWAPS(opcode);
            apk[pkt++] = SWAPS(subopcode);
            apk[pkt++] = SWAPS(1); //hard coded head 1
            }
        else
            {
            apk[pkt++] = opcode;
            apk[pkt++] = subopcode;
            apk[pkt++] = 1; //hard coded head 1
            }

        /* Calfactor name */
        sts = get_dir_cal_ltx_caltype(tmid, caltype, i, &cal_str);
        if (STS_OK != sts) return sts;
        if ( debug_dir_cal )
            {
            printf ( "Deleting TMID %s caltype %s\n", tmid_to_tmname(tmid), cal_str);
            }
        
        words_in_str = (sizeof(WORD)+strlen(cal_str))/sizeof(WORD);
        if( endian_swap )
            apk[pkt++] = SWAPS(words_in_str);
        else
            apk[pkt++] = words_in_str;
        /* ENDIAN_ISSUE: no byte swapping needed for string */
        strcpy( (char *)&(apk[pkt]), cal_str );
        pkt += words_in_str;    

        if( endian_swap )
            {
            apk[pkt++]   = SWAPS(TM_EOAP);
            apk[0] = SWAPS(pkt); //fill in the length
            }
        else
            {
            apk[pkt++]   = TM_EOAP;
            apk[0] = pkt; //fill in the length
            }

        all_ok = tc_send_apk ( tmid, apk );
        }  /* for caltyp ... */

    return sts;
    }

/*-h- LWORD dc_get_cf_size( DIR_CAL_CALFACTOR_DATA *ptr ) 
 * 
 *       *ptr - The pointer to the compound calfactor
 *
 *   This function returns the size of a compound calfactor
 */
static LWORD dc_get_cf_size( DIR_CAL_CALFACTOR_DATA  *ptr )
    {
    LWORD cf_size = 0;
    LWORD i;
    
    if (NULL == ptr) return 0;

    for (i = 0; i < ptr->num_data_typ; i++)
        {
        switch ( ptr->data_typ[i] )
            {
            case TM_WORD :
                cf_size += sizeof(WORD);
                break;
            case TM_LWORD :
                cf_size += sizeof(LWORD);
                break;
            case TM_INTEGER :
                cf_size += sizeof(INT);
                break;
            case TM_FLOAT :
                cf_size += sizeof(FLOAT);
                break;
            case TM_DOUBLE :
                cf_size += sizeof(DOUBLE);
                break;
            default :
                return 0;
                //break;
            }
        }
    
    return cf_size;
    }

/*-h- TEXT *dc_tm_data_type_str(WORD typ) 
 * 
 *       typ - The tm data type 
 *  Returns the string name of the data type.
 */
static const char *dc_tm_data_type_str(WORD typ)
    {
    switch (typ)
        {
        case TM_WORD    : return "WORD";
        case TM_LWORD   : return "LWORD";
        case TM_INTEGER : return "INTEGER";
        case TM_FLOAT   : return "FLOAT";
        case TM_DOUBLE  : return "DOUBLE";
        default :
            break;
        }
    return "UNKNOWN";
    }



