/******************************************************************************

	    COPYRIGHT (c) 1990 by Globetrotter Software Inc.
	This software has been provided pursuant to a License Agreement
	containing restrictions on its use.  This software contains
	valuable trade secrets and proprietary information of 
	Globetrotter Software Inc and is protected by law.  It may 
	not be copied or distributed in any form or medium, disclosed 
	to third parties, reverse engineered or used in any manner not 
	provided for in said License Agreement except with the prior 
	written authorization from Globetrotter Software Inc.

/*****************************************************************************/
/*
 *	Module:	ls_log.h v3.2
 *
 *	Description: Local definitions for log file functions
 *
 *	J. McBeath
 *	5/31/90
 *
 *	Last changed:  28 Feb 1994
 *
 */

/* Log function constants */
/* where to output info */
#define LL_LOGTO_ASCII (1<<0)
#define LL_LOGTO_REPORT (1<<1)
#define LL_LOGTO_BOTH (LL_LOGTO_ASCII|LL_LOGTO_REPORT)

/* usage classes */
#define LL_USAGE_OUT 11
#define LL_USAGE_IN 12
#define LL_USAGE_QUEUED 13
#define LL_USAGE_DEQUEUED 14
#define LL_USAGE_DENIED 15
#define LL_USAGE_UNSUPPORTED 16
#define LL_USAGE_UPGRADE 17
#define LL_USAGE_INUSE 18
#define LL_USAGE_INQUEUE 19
#define LL_USAGE_METERON 20
#define LL_USAGE_USED 21
#define LL_USAGE_METERFAIL 22		/* Meter failure (see LL_REASON) */
#define LL_USAGE_METEROFF 23

/* reason classes */
#define LL_REASON_INACTIVE 41
#define LL_REASON_CLIENT_CRASH 42
#define LL_REASON_CLIENT_REQUEST 43
#define LL_REASON_SHUTDOWN 44
#define LL_REASON_USER_REMOVED 45
#define LL_REASON_SERVER_CRASH 46
#define LL_REASON_REQUEST_SERVICED 47
#define LL_REASON_INITIAL_DEC 48
#define LL_REASON_PERIODIC_DEC 49
#define LL_REASON_NO_COUNT 50		/* No count left in meter */
#define LL_REASON_CANT_READ 51		/* Can't read from meter */

/* error classes */
#define LL_SYSTEM_ERROR 61
#define LL_INTERNAL_ERROR 62
#define LL_CLIENT_ERROR 63
#define LL_FILE_ERROR 64
#define LL_METER_ERROR 65


/* end */
