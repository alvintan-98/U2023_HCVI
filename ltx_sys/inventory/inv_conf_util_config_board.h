/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/* inv_conf_util_config_board.h : utility functions for creating/destroying
 *  CONFIG_BOARD structures.
 *
 * Revision History:
 * 96-10-30  tbuswell  Created.
 *
 */
#ifndef _INV_CONF_UTIL_CONFIG_BOARD_H
#define _INV_CONF_UTIL_CONFIG_BOARD_H

#include "inv_conf_bdb.h"

CONFIG_BOARD *config_board_create_query(TEXT * name, GENERIC_LIST *rev,
                                        GENERIC_LIST *var);
VOID config_board_destroy( CONFIG_BOARD *instance );
#endif
