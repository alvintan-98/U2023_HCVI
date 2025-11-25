/*******************************************************************************
 *             Copyright 2009, LTX/Credence Corporation, Westwood, MA
 *
 * Author: Ken Basque
 * trans_extm.h  --  
 * 
 *******************************************************************************
 */

#ifndef TRANS_EXTM_H
#define TRANS_EXTM_H

#include "include/cmanag.h" 
#include "include/sock_ipc.hxx" 
#include "include/ltx_std.h"  
#include "include/filename.hxx"
#include "include/translator.h"
#include "include/translator_defs.h"

extern char *extm_chan_txt;
extern char *extm_chan_txt2;

extern char *trans_extm_sys ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp, LWORD &status);
extern char *trans_extm ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp);


#endif

