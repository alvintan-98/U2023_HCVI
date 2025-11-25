/* pif_cmds.h  - header file for pif commands
 */
/*
 *             Copyright 1996, LTX Corporation, Westwood, MA
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~ 
 *
 *  96-08-07    bnk     Added ignore end_ignore delimiters.
 *  96-04-26    bnk     Created
 */
#ifndef PIF_CMDS_H

/* ignore */

#define PIF_CMDS_H

#define PIF_NO_CMD_STRING          0
#define PIF_CMD_PENDING            1
#define PIF_STRING_PENDING         2

/* end_ignore */

/* PIF Commands */

#define PIF_LOAD (PIF_CMDS + 0x0001)
#define PIF_R_LOAD (PIF_CMDS + 0x0002)

#define PIF_CLR_EOPGM (PIF_CMDS + 0x0003 + NO_REPLY_NEEDED)
#define PIF_R_CLR_EOPGM (PIF_CMDS + 0x0004)

#define PIF_SET_EOPGM (PIF_CMDS + 0x0005 + NO_REPLY_NEEDED)
#define PIF_R_SET_EOPGM (PIF_CMDS + 0x0006)

#define PIF_CLR_AUTO (PIF_CMDS + 0x0007 + NO_REPLY_NEEDED)
#define PIF_R_CLR_AUTO (PIF_CMDS + 0x0008)

#define PIF_SET_AUTO (PIF_CMDS + 0x0009 + NO_REPLY_NEEDED)
#define PIF_R_SET_AUTO (PIF_CMDS + 0x000a)

#define PIF_PAUSE_AUTO (PIF_CMDS + 0x000b + NO_REPLY_NEEDED)
#define PIF_R_PAUSE_AUTO (PIF_CMDS + 0x000c)

#define PIF_RESUME_AUTO (PIF_CMDS + 0x000d + NO_REPLY_NEEDED)
#define PIF_R_RESUME_AUTO (PIF_CMDS + 0x000e)

#define PIF_CLR_MULTISITE (PIF_CMDS + 0x000f)
#define PIF_R_CLR_MULTISITE (PIF_CMDS + 0x0010)

#define PIF_SET_MULTISITE (PIF_CMDS + 0x0011)
#define PIF_R_SET_MULTISITE (PIF_CMDS + 0x0012)

#define PIF_CLR_GETPOS (PIF_CMDS + 0x0013)
#define PIF_R_CLR_GETPOS (PIF_CMDS + 0x0014)

#define PIF_SET_GETPOS (PIF_CMDS + 0x0015)
#define PIF_R_SET_GETPOS (PIF_CMDS + 0x0016)

#define PIF_REQ_SITES (PIF_CMDS + 0x0017)
#define PIF_R_REQ_SITES (PIF_CMDS + 0x0018)

#define PIF_REQ_DIE_COORDS (PIF_CMDS + 0x0019)
#define PIF_R_REQ_DIE_COORDS (PIF_CMDS + 0x001a)

#define  PIF_REQ_STS_FLAGS (PIF_CMDS + 0x001b)
#define  PIF_R_REQ_STS_FLAGS (PIF_CMDS + 0x001c)

#define  PIF_PROBER_CMD (PIF_CMDS + 0x001d)
#define  PIF_R_PROBER_CMD (PIF_CMDS + 0x001e)

#define  PIF_STRING_CMD (PIF_CMDS + 0x001f)
#define  PIF_R_STRING_CMD (PIF_CMDS + 0x0020)

#define  PIF_BIN_SINGLE_CMD (PIF_CMDS + 0x0021)
#define  PIF_R_BIN_SINGLE_CMD (PIF_CMDS + 0x0022)

#define  PIF_BIN_MULTI_CMD (PIF_CMDS + 0x0023)
#define  PIF_R_BIN_MULTI_CMD (PIF_CMDS + 0x0024)

#define  PIF_GPIB_SRQ (PIF_CMDS + 0x0025)
#define  PIF_GPIB_R_SRQ (PIF_CMDS + 0x0026)

#define  PIF_DUMP (PIF_CMDS + 0x0027)
#define  PIF_R_DUMP (PIF_CMDS + 0x0028)

#define  PIF_SET_PROTOCOL (PIF_CMDS + 0x0029)
#define  PIF_R_SET_PROTOCOL (PIF_CMDS + 0x002a)

#define  PIF_REINIT (PIF_CMDS + 0x002b)
#define  PIF_R_REINIT (PIF_CMDS + 0x002c)

#define  PIF_LOCK_GPIB (PIF_CMDS + 0x002d)
#define  PIF_R_LOCK_GPIB (PIF_CMDS + 0x002e)

#define  PIF_UNLOCK_GPIB (PIF_CMDS + 0x002f)
#define  PIF_R_UNLOCK_GPIB (PIF_CMDS + 0x0030)

#define  PIF_READY (PIF_CMDS + 0x0031 + NO_REPLY_NEEDED)
#define  PIF_R_READY (PIF_CMDS + 0x0032)

#endif /* PIF_CMDS_H */

