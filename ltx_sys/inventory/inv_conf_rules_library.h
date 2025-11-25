/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1996, LTX Corporation.
 */

/* inv_conf_rules_library.h : The struct and routines for storing lexical
 *                            tokens in a binary file.
 *
 * Revision History:
 * 96-11-15  tbuswell  Changed DATA_PRESENT_FLAG to 0x8000
 * 96-11-08  tbuswell  Shrunk data types, added DATA_PRESENT_FLAG
 * 96-11-07  tbuswell  Created.
 */
#ifndef _INV_CONF_RULES_LIBRARY_H
#define _INV_CONF_RULES_LIBRARY_H

#include "include/ltx_std.h"

#define TOKEN_DATA_PRESENT_FLAG 0x8000

typedef struct _rules_record
    {
    COUNT token_type;     /* The token ID used by YACC */
    COUNT data_size;      /* How much data is there? */
    VOID *data;         /* Optional data */
    } RULES_RECORD;

BOOL inv_conf_rules_get_record(RULES_RECORD *record);
BOOL inv_conf_rules_put_record(RULES_RECORD *record);
BOOL inv_conf_rules_initialize(TEXT *fname, BOOL open_write);
VOID inv_conf_rules_end();
VOID inv_conf_rules_display_record( RULES_RECORD *rec );
#endif
