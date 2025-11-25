/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1996, LTX Corporation.
 */

/* inv_configurator.h : The entry point to the configurator.
 *
 * Revision History:
 * 96-11-07  tbuswell  Changed configurator() prototype.
 * 96-11-01  tbuswell  Created.
 */
#ifndef INV_CONFIGURATOR_H
#define INV_CONFIGURATOR_H

#include <stdio.h>
#include "include/ltx_std.h"

extern VOID configurator(TEXT *input);
extern VOID configurator_dump( FILE *output );
#endif
