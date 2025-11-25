//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTXC Corporation,
//
// Author: Jim Panopulos
// pr_libs.hxx  --  
//
// header file for pr_xxx functions
//////////////////////////////////////////////////////////////////////
#pragma once

/* These defines are used for pr statements.*/
/* Taken from pr_libs.hxx */

/* pr() & pr_queue() flags */

#define P_NO_OVERRIDE   0x0000
#define P_OCS           0x0000  /* 0x0001 */ /*redefine it as 0 because we don't support OCS now */
#define P_STD           0x0002  /* STDOUT */
#define P_FILE          0x0004
#define P_PRT           0x0008  /* printf */
#define P_BOOT          0x0010  /* BOOTUP_MSG */
#define P_ERROR         0x0040  /* STDERR */

/* Removed P_PRT from P_LOG and P_LTX_ALL, P_PRT  messages now go to console in
PMOS and it is hiding usefull error messages */

#define P_BTUP      (P_BOOT | P_FILE)
#define P_IO        (P_OCS | P_STD)
#define P_MSG       (P_PRT | P_STD)
#define P_LOG       (P_FILE)
#define P_LTX_ALL   (P_OCS | P_FILE | P_STD)
#define P_DBG       (P_OCS | P_STD | P_PRT) /* till we get monit */
#define P_DBG_M     (P_OCS | P_STD)         /* till we get monit */
#define P_FOUT      (P_STD | P_FILE)        /* head dependant and file. */
