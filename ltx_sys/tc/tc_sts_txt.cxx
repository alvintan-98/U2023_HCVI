/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1987, LTX Corporation.
 */

/*
 *  tc_sts_txt.c   --   Utility routines used by the TC to be used in
 *                   the TCOS as well as the Simulator.
 *
 *  Revision History:
 *  
 *  10-21-91    FLB     Converted code to be ANSI compliant.
 *  07-26-89    FLB     Moved file / routine from util to the TC.
 *                      Changed head from type INT to HEAD_ID_TYPE.
 *                      Changed from using send_cmd_dsp with head argument to
 *                          using snd_cmd_dsp with head_set argument.
 *  07-26-89    JFS     Extracted from tc_util.c to remove it from binding with
 *                          objects not needing it.
 */
#include <string.h>



/* Global Imports
extern              DSP_MSG         *get_reply();
extern              VOID            snd_cmd_dsp();
extern           HEAD_ID_TYPE    head;
extern                VOID            strcpy();
 */

 
