//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// proc_pwrup_config.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef PROC_PWRUP_CONFIG_HXX
#define PROC_PWRUP_CONFIG_HXX

#include "include/pwrup_structs.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>


//this is the only function that needs to export
extern BOOL read_user_config       (const char *config_file, VOID **err_queue);
extern BOOL post_process_user_config(void );
extern CRATE_INFO *crate_table     (COUNT type, COUNT rev);
extern CRATE_DATA *InitNewCrate	   ( void );
//IMPORT (tcif_pwrup_config) VOID crate_entry            ( void );
//IMPORT (tcif_pwrup_config) VOID slot_entry             ( void );
//IMPORT (tcif_pwrup_config) CRATE_DATA *alloc_new_crate ( void );
//IMPORT (tcif_pwrup_config) VOID init_crate             (CRATE_DATA *crate);
//IMPORT (tcif_pwrup_config) VOID init_extm_crate        (CRATE_DATA *crate);
//IMPORT (tcif_pwrup_config) CRATE_INFO *crate_table     (COUNT type, COUNT rev);
//IMPORT (tcif_pwrup_config) SLOT_DATA *find_slot        (CRATE_DATA *crate, COUNT slot);
//IMPORT (tcif_pwrup_config) VOID assign_tmid            (SLOT_DATA *board);
//IMPORT (tcif_pwrup_config) TEXT *error_message         (COUNT errnum);

#define USER_CONF_DEV_TBL_INIT_SIZE     10              /* the number of records in the initial user_conf_dev_tbl.tbl table */
#define USER_CONF_DEV_TBL_INC_SIZE       5              /* increment size in case increase is needed */

/* user_config's DEVICES' entries flags */
#define DEV_FLAG_FORCE_IN_BD_DB         0x1             /* artificially add 'board' to the board DB */
#define DEV_FLAG_MANDATORY              0x2             /* signal powerup error if the device not in the board DB after inventory */

typedef struct
    {
    COUNT                  tag;                         /* device tag */
    COUNT                  type;                        /* device type */
    COUNT                  pn_pfx;                      /* part number prefix */
    COUNT                  pn_id;                       /* id of the device */
    WORD                   var;                         /* variation */
    WORD                   rev;                         /* revision */
    LWORD                  snum;                        /* serial number */
    LWORD                  flags;                       /* flags */
    } USER_CONF_DEV;

typedef struct
    {
    WORD                   cnt;                         /* current number of records in the table */
    WORD                   max_cnt;                     /* max number of records in the table */
    USER_CONF_DEV          *tbl;                        /* the table */
    } USER_CONF_DEV_TBL;

typedef struct
{
    COUNT                   tag;                        /* mandatory device tag (e.g. CTMU) */
    TEXT                    tag_name[32];               /* string associated with the tag */
    COUNT                   crate;                      /* device's crate number */
    COUNT                   slot;                       /* device's slot number */
} USER_CONF_MANDATORY_DEV;

extern USER_CONF_DEV_TBL   user_conf_dev_tbl;
extern const USER_CONF_MANDATORY_DEV    user_conf_mandatory_dev_tbl[];
extern const WORD user_conf_mandatory_dev_tbl_sz;

/* HFi Head types  */
struct EVX_HFi_HEAD_TYPE
{
BOOL needed;
COUNT type;
};
//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

