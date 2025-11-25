/* Copyright (c) 1996, Credence Memory Systems -*- C -*-
 * 
 * kconfig.h -- kalos system configuration
 */


#ifndef _KCONFIG_H
#define _KCONFIG_H

#include <kspec.h>

#ifdef __cplusplus
extern "C" {
#endif

/* system limits */
#define MAX_INSTANCE 4		/* max number of TPE instances supported */
#define NAME_SIZE 80		/* max size of name fields */
#define DESCR_SIZE 80		/* max size of description fields */
#define ELEC_VALS 9			/* number of electronic group values */
#define TSET_WIDTH 2		/* width of a TSET entry */
#define MAX_TEST_ID 64		/* number of characters in test ID string */
#define MAX_TEST_NAME_WIDTH 6	/* max width of names used in test ID string */
#define MAX_NAME_LEN 32		/* max number of chars in var name */
#define MAX_TEST_BLOCKS 256	/* max number of test blocks */
#define MAX_TEST_CARDS 256	/* max number of test cards */
#define MAX_STRUCTDB 2000000    /* max size of struct datalog buffer */
#define MAX_TEXTDB 200000	/* max size of text datalog buffer */
#define MAX_HARDBINS 32         /* max number of hardware bins */
#define MAX_SOFTBINS 1024       /* max number of software bins */

/* test plan limits - internal */
#define SYMBOL_LEN 32           /* test object symbol name length */
#define TESTDESC_LEN 1024       /* test description string length */
#define MAX_COUNTERS 1024       /* pass/fail counters, number available */
#define DLOG_STRING_LEN 512     /* max length of a datalog printf string */

/* test plan limits - user */
#define MAX_CHOOKS_IN_FILE 64

#ifdef __cplusplus
}
#endif

#endif /* _KCONFIG_H */
/* DO NOT ADD ANYTHING BELOW THIS LINE */
