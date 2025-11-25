/*******************************************************************************
 *             Copyright 2009, LTX/Credence Corporation, Westwood, MA
 *
 * Author: Ken Basque
 * trans_cpmu.h  --  
 * 
 *******************************************************************************
 */

#ifndef TRANS_CBIT_H
#define TRANS_CBIT_H

#include "include/ltx_std.h"  
#include "include/translator.h"
#include "include/translator_defs.h"
#include "include/trans_cpmu.h"

#define CBIT_FIRST_OPCODE 6001
#define CBIT_LAST_OPCODE  6016

extern void  trans_cbit ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp);
extern char *extm_digital_chan_txt;
extern char *extm_digital_chan_txt2;

#endif

