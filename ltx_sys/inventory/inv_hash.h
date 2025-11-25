/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/* hash.h : Prototypes and types for the store-one-copy handling of strings.
 *
 * Revision History:
 * 97-02-06  gjr       Added find_string_in_hash_table()
 * 96-10-16  tbuswell  Created.
 *
 */
#ifndef _HASH_H
#define _HASH_H

#include "include/ltx_std.h"

TEXT *str2inv(const char *name, BOOL *result);
VOID hash_free(VOID);
BOOL is_string_in_hash_table(const char *name);
#endif
