#ifndef TM_MACROS_H
#define TM_MACROS_H
/* 
 *  This header file is the property of LTX Corporation.
 *  
 *          Copyright 1987, LTX Corporation
 *
 *
 *  TM_MACROS.H -- debug and misc macros for generic TM's
 *  
 *  Revision: 
 *      11/11/91    yur     Deleted  VOID pr_fct_pkt() in DBX_FP_BEGIN  and
 *                          DBX_FP_BEGIN_LB macro's because of the conflict
 *                          with tm_dbx_lib.ph (ANSIfication).
 *      11/05/91    tga     Deleted IMPORT references - now included in .ph
 *                          files as part of ANSIfication.
 *      02/08/91    pk      convert to Microtec compiler
 *      12/15/89    DST     Fixed DBX_ macros for Microtec compiler, & for redundant coding
 *      09/13/88 	pbr  	Added several new DEBUG_ macros:
 *                            DEBUG_PF   used for showing program flow
 *                            DEBUG_LB_  used for showing library debugs
 *      11/04/87 	DST  	added SGN macro
 *      10/14/87 	DB   	fix TOLOWER, ISXDIGIT
 *      07/20/87 	DAW  	add debug_flag mask definitions.
 *      07/14/87 	DAW  	add contents of MACRO.H to consolidate macro defs.
 *      06/18/87 	DB   	pull "#define"'s to left for Apollo
 *                            'C' compiler
 *      06/17/87 	DAW  	create file
 */


/*-----  Debug MACRO definitions  -----*/

#define VD_ON    -1
#define VD_OFF    0

#ifdef OLD_DEBUG     /* ----------------------------------------- */

#define DBX_BEGIN( string )           TEXT  *dbx_routine_name = (TEXT *)string; \
                                      enter_subr ( dbx_routine_name );

#define DBX_FP_BEGIN( string, fpsize, vd )  TEXT  *dbx_routine_name = (TEXT *)string; \
                                      enter_subr ( dbx_routine_name );\
                                      pr_fct_pkt ( fpsize, vd );

#define DBX_EXIT( string )            exit_subr ( string );

#define DBX_END()                     exit_subr ( dbx_routine_name );

#define DBX_BEGIN_LB( string )        TEXT  *dbx_routine_name = (TEXT *)string; \
                                      DEBUG_LB_( enter_subr( dbx_routine_name ); )

#define DBX_FP_BEGIN_LB( string, fpsize, vd )  TEXT  *dbx_routine_name = (TEXT *)string; \
                                      DEBUG_LB_(enter_subr ( dbx_routine_name );)\
                                      pr_fct_pkt ( fpsize, vd );

#define DBX_EXIT_LB( string )         DEBUG_LB_( exit_subr( string ); ) 

#define DBX_END_LB()                  DEBUG_LB_( exit_subr( dbx_routine_name ); ) 

#else            /* ----------------------------------------- */

#define DBX_BEGIN( string )
#define DBX_FP_BEGIN( string, fpsize, vd )
#define DBX_EXIT( string )
#define DBX_END()
#define DBX_BEGIN_LB( string )
#define DBX_FP_BEGIN_LB( string, fpsize, vd )
#define DBX_EXIT_LB( string )
#define DBX_END_LB()

#endif           /* ----------------------------------------- */


/*---------------  Debug flag mask definitions  ------------------*/
/*-----  The reserved debug bits are for TM specific functions ---*/                           

#define GENERAL         0x0001
#define STACK_PTR       0x0002
#define DBG_EVENTS      0x0004
#define DBG_ALARMS      0x0008
#define ACTION_PKT      0x0010
#define TIMING          0x0020
#define PROG_FLOW       0x0040
#define RES_DBG_BIT1    0x0080
#define RES_DBG_BIT2    0x0100
#define RES_DBG_BIT3    0x0200
#define RES_DBG_BIT4    0x0400
#define RES_DBG_BIT5    0x0800
#define RES_DBG_BIT6    0x1000
#define RES_DBG_BIT7    0x2000
#define RES_DBG_BIT8    0x4000
#define LIB_GENERAL     0x8000

/*-----  Conditionally compiled debug macros  -----*/  

#ifdef OLD_DEBUG

#define DEBUG_(a)        if (debug_flag & GENERAL) \
                             a
#define DEBUG_NF(a)          a

#define DEBUG_SP(a)      if (debug_flag & STACK_PTR) \
                             a
#define DEBUG_EV(a)      if (debug_flag & DBG_EVENTS) \
                             a
#define DEBUG_AL(a)      if (debug_flag & DBG_ALARMS) \
                             a
#define DEBUG_AP(a)      if (debug_flag & ACTION_PKT) \
                             a
#define DEBUG_TI(a)      if (debug_flag & TIMING) \
                             a
#define DEBUG_PF(a)      if (debug_flag & PROG_FLOW) \
                             a
#define DEBUG_LB_(a)     if (debug_flag & LIB_GENERAL) \
                             a

#else

#define DEBUG_(a)      /*(a)*/
#define DEBUG_NF(a)    /*(a)*/
#define DEBUG_SP(a)    /*(a)*/
#define DEBUG_EV(a)    /*(a)*/
#define DEBUG_AL(a)    /*(a)*/
#define DEBUG_AP(a)    /*(a)*/
#define DEBUG_TI(a)    /*(a)*/
#define DEBUG_PF(a)    /*(a)*/
#define DEBUG_LB_(a)   /*(a)*/

#endif

/*-----  Conditionally compiled simulator macros  -----*/  

#ifdef SIM
#define SIM_(a)     a
#else
#define SIM_(a)     /*(a)*/
#endif                                                    
                                         

/*-----  Miscellaneous Macros  -----*/

#define WAIT_10K {WORD n; for (n = 0; n < 10000; n++) ; }

#define WAIT(n, count)  for (n = 0; n < count; n++) \
                            ;
#define ABS(x)          ((x) < 0 ? -(x) : (x))
#define SGN(x)          ( ((x) == 0) ? 0 : (x)/(ABS((x))) )
#define MAX(x, y)       (((x) < (y)) ? (y) : (x))
#define MIN(x, y)       (((x) < (y)) ? (x) : (y))
#define WITHIN(a, b, c) (((a) <= (b)) && ((b) <= (c)))
#define ISDIGIT(c)      ('0' <= (c) && (c) <= '9') 
#define ISLOWER(c)      ('a' <= (c) && (c) <= 'z')
#define ISUPPER(c)      ('A' <= (c) && (c) <= 'Z')
#define ISALPHA(c)      (ISLOWER(c) || ISUPPER(c))
#define TOLOWER(c)      (ISUPPER(c) ? ((c) + ('a' - 'A')) : (c))
#define TOUPPER(c)      (ISLOWER(c) ? ((c) - ('a' - 'A')) : (c))
#define ISSPACE(c)      (((c) == ' ') || ((c) == '\t'))
#define ISWHITE(c)      (((c) == ' ') || ((c) == '\n') || ((c) == '\t') || ((c) == '\r'))
#define ISXDIGIT(c)     (ISDIGIT(c) || (('A' <= (c)) && ((c) <= 'F')) || (('a' <= (c)) && ((c) <= 'f')))



#endif /* TM_MACROS_H */
