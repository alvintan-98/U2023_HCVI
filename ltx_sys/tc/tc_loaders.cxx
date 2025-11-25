/* tc_loaders.c -- TC Loader Routine Library 
 * This source file is the property of LTX Corporation.
 * Copyright 1984, LTX Corporation
 *
 * Revision History: 
 *
 *  00-04-26    cheil   Disconnecting dvm test head relays everytime a program is
 *                      unloaded (LTXun09355).
 *  00-01-27    jhj     LTXun07690: Made sure TC_R_DBG_LOAD_TP is being sent to
 *                      the correct destination.
 */

#include <stdio.h>

#include "unistd.h"
#include "stdlib.h"
#include "pthread.h"

#define TC_EVEN(x) (((x)&1)?((x)+1):(x))







/*-h- VOID mem_out_tc ()
 *
 *    This function is called when a memory out error occurs in a
 *    a function that does not use DSP messages.
 */
          

