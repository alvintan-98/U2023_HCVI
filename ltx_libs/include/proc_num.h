/*
 *             Copyright 1986, LTX Corporation, Westwood, MA
 */                 

/*  Proc_num.h  -   header defining MAGIC PROCEDURE NUMBERS for
 *                  ON_START, ON_LOAD, etc.
 */

#define ON_START            1
#define ON_STOP             2
#define ON_LOAD             3
#define ON_UNLOAD           4
#define ON_ABORT            5
#define ON_HALT             6
#define ON_RESTART          7
#define ON_FAULT            8
#define IMMED_EXEC          9
#define ON_END_OF_WAFER    10
#define ON_END_OF_PRODUCT  11
#define MTP_EXEC           12

#define ON_MAX             12      /* maximum on_* routine */
#define FIRST_USER_PROC    20      /* first proc number for user */


/* Special procedure numbers to handle tracebacks, ping-pong context switches,
 * and phantom procedures.  
 */

#define END_OF_TRACEBACK    0xfffd  /* Used in tc_debuglib.c and debugger.cxx */
#define PING_PONG_PROC_NUM  0xfffe  /* Used in tc_debuglib.c and debugger.cxx */
#define PHANTOM_PROC_NUM    0xffff  /* Used in tc_debuglib.c and tc_intp.c    */
