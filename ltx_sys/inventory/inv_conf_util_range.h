/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/* inv_conf_util_range.h : Prototypes and definitions for the RANGE struct.
 *
 * These integer RANGE's are passed around in lists inside the parser.
 *
 * Revision History:
 * 96-10-16  tbuswell  Created.
 *
 */
#ifndef _INV_CONF_UTIL_RANGE_H
#define _INV_CONF_UTIL_RANGE_H

#include "include/ltx_std.h"

#define RANGE_MAX (WORD) -1 /* Since they are unsigned instead of quoting the
                      * maximum value as defined by sys/types.h */

typedef struct
    {
    WORD begin;
    WORD end;
    } RANGE;

/*-h- RANGE *range_new(WORD begin, WORD end); 
 * 
 *       begin - The new begin
 *       end   - The new end
 *
 * Create an instance of the RANGE structure using the provided values.
 */
RANGE *range_new(WORD begin, WORD end);

/* Convenience macros */
#define range_del(a) free(a)
#define range_begin(a) a->begin
#define range_end(a) a->end

#endif
