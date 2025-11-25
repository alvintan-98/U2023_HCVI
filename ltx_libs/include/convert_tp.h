/* convert_tp.h - header file for convert_tp.c
 */ 
/* 
 *          Copyright 1989, LTX Corporation
 */

/*
 *  Assumes:
 *
#include <util/ltx_trans_path.h>
 *      #include "include/util.h"
 *      #include "include/args.h"
 *      #include "include/debug.h"
 */
        
/* arguments and debug flags */

#define CTP_ARGS_FLAGS  (ARGS_BUILD_INFO | ARGS_HELP | ARGS_INPUT | ARGS_OUTPUT)

#define CTP_DBG_FLAGS   (DFLG_DEBUG | DFLG_MSGS | DFLG_DATA | DFLG_CMDS | \
                        DFLG_RTNS | DFLG_WARNINGS | DFLG_NAMES | DFLG_ARGS | \
                        DFLG_MM | DFLG_INPUT | DFLG_OUTPUT | DFLG_RECS | \
                        DFLG_HELP)
                        
