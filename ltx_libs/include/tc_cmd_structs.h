/*  
**             Copyright 2000 LTX Corporation, Westwood, MA
**
**  tc_cmd_structs.h  - header file which defines data structures for some tc cmds
**
** Revision History:
**
**  00-12-05   bkd   Changed size limits to use MAX_SD_MODS, MAX_SD_VARS; upped
**                   limit from 150 to 200; added *_OBJ_TYPE defines and obj_type
**                   field in TC_VAR_INFO; removed // coments from
**                   TC_PIN_NAME_LIST (since they break the MRI build).
**  00-11-13   yam   Added TC_PIN_NAME_LIST
**  00-08-11   bkd   Added TC_MOD_NAME_LIST, TC_SMS_SD_MODVARL_STRUCT,
**                   TC_VAR_INFO, TC_VAR_INFO_LIST
**  00-08-03   bkd   Created this file because TC_SMS_SD_VARQ_STRUCT requires
**                   MAX_STR_LEN definition from symbol_defs.h, but including
**                   that header causes problems in some envision-shared code
**                   which redefines some other defintions in that header.  There
**                   was no other appropriate header file to place this struct in,
**                   so I have created this file and moved it here
*/

#ifndef TC_CMD_STRUCTS_H
#define TC_CMD_STRUCTS_H

#include "include/symbol_defs.h"
#include "include/sms.h"


/*
** These are arbitrary limits on the amount of modules/variable
** names we will handle from the status display
*/
#define MAX_SD_MODS  200
#define MAX_SD_VARS  500


typedef struct
    {
    WORD sms_chan;
    WORD data_type;
    LWORD array_len;  /* 0 is used to indicate a scalar */
    TEXT varname[MAX_STR_LEN+1];  /* null-terminated string name of var to retrieve data from*/
    } TC_SMS_SD_VARQ_STRUCT;

typedef struct
    {
    WORD num_mod_names;
    TEXT modnames[MAX_SD_MODS][TAG_SIZE+1];  /* array of null-terminated strings */
    } TC_MOD_NAME_LIST;

typedef struct
    {
    WORD sms_chan;
    TEXT modname[MAX_STR_LEN+1];  /* (null-termed) name of module to retrieve list of vars from */
    } TC_SMS_SD_MODVARL_STRUCT;

typedef struct
    {
    TEXT pinname[MAX_STR_LEN+1];  /* (null-termed) name of module to retrieve list of vars from */
    } TC_PIN_NAME_LIST ;

typedef struct
    {
    LWORD sms [MAX_SITES];   /* from lsb sms1, sms2, sms3 is assigned, if flags is on */
    LWORD dpro[MAX_SITES];  /* from dpro is assigned, if flags is on */
    } TC_PIN_LIST;

typedef struct
    {
    LWORD array_len;  /* how long is the array (0 for scalar) */
    LWORD obj_type;   /* is this variable a var, measure, src, etc? */ 
    WORD data_type;  /* is this var a float, double, etc? */
    TEXT varname[TAG_SIZE+1];  /* name of var (+1 is done to make the length even (34)) */
    } TC_VAR_INFO;

typedef struct
    {
    LWORD num_vars;   /* LWORD to prevent auto-padding between this field and the next */
    TC_VAR_INFO varinf[MAX_SD_VARS]; /* consists of multiple TC_VAR_INFO structs */
    } TC_VAR_INFO_LIST;


#endif  /* TC_CMD_STRUCTS_H */







