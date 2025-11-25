/*M*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1995 Intel Corporation. All Rights Reserved.
//
//  PVCS: 
//      $Workfile:    $
//      $Revision:    $
//      $ModTime:     $
//
//  Purpose: Lite Test System Program Interface
//  Author: Smirnov I.
//  Modification Log:
//      95/8/22: Smirnov I. Creation
//  96/12/16: Vyskubenko N.
//                         - CPU identifications added (author B.Sabanin);
//                         - (insertions with ***).
//  98/01/20 : Pluzhnikov A. - excluding <<char *units1>> field("us") from
//                             CSV-output.
*M*/

#if !defined _TSTAPI_H
# define _TSTAPI_H
#include <malloc.h> /* for size_t */
#include <stdio.h>  /* for printf used in C files */

#include "nsp.h"    /* for SCplx */
/*---------------------------------------------------------------*/
/* --- Global defintions ----------------------------------------*/
/*---------------------------------------------------------------*/

#define TSTAPI(ftype) extern ftype __CDECL

/*---------------------------------------------------------------*/
/* --- Test registration functions ------------------------------*/
/*---------------------------------------------------------------*/
typedef int (*tstProc) (void);          /* Test's body() ptr                 */
typedef int (*tstProcArg) (void*);      /* Test's body(arg) ptr              */

TSTAPI(int) tstReg(char    FuncName[],  /* nsp Function name                 */
                   char    FuncVer[],   /* Version of function               */
                   char    TestName[],  /* Brief test explanation            */
                   char    TestClass[], /* Name of test class                */
                   tstProc Test);       /* Function test body                */

TSTAPI(int) tstRegArg(char       FuncName[], /* nsp Function name            */
                      char       FuncVer[],  /* Version of function          */
                      char       TestName[], /* Brief test explanation       */
                      char       TestClass[],/* Name of test class           */
                      tstProcArg Test,       /* Function test body           */
                      void      *Arg);       /* Pointer to any needed data   */
                                             /* Flexible,but dangerous method*/

TSTAPI(int) tstRun(int  argC, char *argV[]);

/* Test Result Status */
#define TST_OK     TRUE   /* Test is OK, ->.sum file: "OK"     */
#define TST_FAIL   FALSE  /* Test failed,->.sum file: "FAIL"   */
#define TST_UNDEF  -1     /* Result undefine, no write to .sum */

/*---------------------------------------------------------------*/
/* --- Miscellenous functions -----------------------------------*/
/*---------------------------------------------------------------*/

#define TO_CON 0x01
#define TO_LST 0x02
#define TO_SUM 0x04

TSTAPI(void) tstWrite(int flag, const char *format,...);
TSTAPI(const char *) tstComment(const char *format,...);
TSTAPI(void) tstCommandLine(int argc, char *argv[]);

/*****************************************************************/
/* --- Generate special benchmark output file -------------------*/
/*****************************************************************/

TSTAPI(void) tstCSVString7(char *flavour,char *function,char *value1,
                             char *value2,  char *units2,
                           char *comments);

TSTAPI(void) tstCSVString8(char *flavour,char *function,char *value1,
                             char *value2,  char *units2,
                           char *comments,char *param1);

TSTAPI(void) tstCSVString9(char *flavour,char *function,char *value1,
                             char *value2,  char *units2,
                           char *comments,char *param1, char *param2);

TSTAPI(void) tstCSVString10(char *flavour,char *function,char *value1,
                             char *value2,  char *units2,
                           char *comments,char *param1, char *param2, char *param3);

TSTAPI(void) tstCSVString11(char *flavour,char *function,char *value1,
                             char *value2,  char *units2,
                           char *comments,char *param1, char *param2, char *param3,char *param4);
/***/

TSTAPI(char *) tstFloat (float  src);
TSTAPI(char *) tstShort (short  src);
TSTAPI(char *) tstDouble(double src);
/***/
TSTAPI(char *) tstDoublf(double src);
/***/
TSTAPI(char *) tstInt   (int    src);
TSTAPI(char *) tstScaleMode(int scaleMode);

/*---------------------------------------------------------------*/
/* --- Benchmark Timing functions -------------------------------*/
/*---------------------------------------------------------------*/

#define USECS                   1000000.0

TSTAPI(void) tst_intel_cpu_freq(int* freq);

TSTAPI(void) tstTimerStart(int TimerNo);
TSTAPI(void) tstTimerStop(int TimerNo);
/* TSTAPI(void) tstTimerContinue(int TimerNo); */

TSTAPI(double) tstTimerClock(int TimerNo);
TSTAPI(double) tstTimerSec(int TimerNo);
TSTAPI(double) tstTimerUSec(int TimerNo);

/*---------------------------------------------------------------*/
/* --- Loops control functions ----------------------------------*/
/*---------------------------------------------------------------*/

#define TST_STEP_ADD 0                   /* Additive step type */
#define TST_STEP_MPY 1                   /* Mult step type     */
#define TST_STEP_DIV 2                   /* Div step type      */

typedef struct _Scale_t {
  int start;
  int end;
  int step;
  int steptype;       /*TST_STEP_ADD or TST_STEP_MPY*/
  int current;        /* current point             */
  int init;           /* 0 - init, 1 - run         */
} Scale_t;

TSTAPI(int) tstScaleInit(int start,int end,int step,int steptype,
                         Scale_t *scale);

/* returns:
     0 - error in parameters
     1 - init OK
*/

TSTAPI(int) tstScaleNextPoint(Scale_t *scale, int *next);
/* returns:
     0 - if no more points (out of range)
     1 - next point value was returned to (*next)
*/
  
/*---------------------------------------------------------------*/
/* --- Memory Allocation functions ----------------------------- */
/*---------------------------------------------------------------*/

TSTAPI(void *) tstmAlloc(size_t size);
TSTAPI(void *) tstreAlloc(void *buf,size_t size);

TSTAPI(float  *) tstsbAllocate(int n);
TSTAPI(SCplx  *) tstcbAllocate(int n);
TSTAPI(double *) tstdbAllocate(int n);
TSTAPI(DCplx  *) tstzbAllocate(int n);

TSTAPI(short  *) tstwbAllocate(int n);
TSTAPI(WCplx  *) tstvbAllocate(int n);
TSTAPI(int    *) tstibAllocate(int n);
TSTAPI(long   *) tstlbAllocate(int n);

TSTAPI(void   *) tstFree (void * ptr);

/*---------------------------------------------------------------*/
/* --- Input functions: how to use, not actually defined ------- */
/*---------------------------------------------------------------*/

/*---------------------------------------------------------------*/
/* --- Input functions: redefine ------------------------------- */
/*---------------------------------------------------------------*/

#define tstCaseRead(dst,items,def,helps) _tstCaseRead(dst,#dst,items,def,helps)
#define tstBitRead(dst,items,def,helps) _tstBitRead(dst,#dst,items,def,helps)

#define tsttRead(dst,size,def,help) _tsttRead (dst,size,#dst,def,help)
#define tstiRead(dst,def,help)    _tstiRead (dst,#dst,def,help)
#define tstiRead2(dst,def,help)   _tstiRead2(dst,#dst,def,help)
#define tstlRead(dst,def,help)    _tstlRead (dst,#dst,def,help)

#define tstsRead(dst,def,help)    _tstsRead (dst,#dst,def,help)
#define tstdRead(dst,def,help)    _tstdRead (dst,#dst,def,help)
#define tstcRead(dst,def,help)    _tstcRead (dst,#dst,def,help)
#define tstzRead(dst,def,help)    _tstzRead (dst,#dst,def,help)

/*---------------------------------------------------------------*/
/* --- Input functions: function body -------------------------- */
/*---------------------------------------------------------------*/

TSTAPI(int) _tstCaseRead(int      *dst,char name[],char items[], char def[],
                         char helps[]);
TSTAPI(int) _tstBitRead (long int *dst,char name[],char items[], char def[],
                         char helps[]);

TSTAPI(int) _tsttRead   (char     *dst,int size,char name[],char def[],
                         char      help[]);
TSTAPI(int) _tstiRead   (int      *dst,char name[],char def[],char help[]);
TSTAPI(int) _tstiRead2  (int      *dst,char name[],char def[],char help[]);
TSTAPI(int) _tstlRead   (long int *dst,char name[],char def[],char help[]);

TSTAPI(int) _tstsRead   (float  *dst,  char name[],char def[],char help[]);
TSTAPI(int) _tstdRead   (double *dst,  char name[],char def[],char help[]);
TSTAPI(int) _tstcRead   (SCplx  *dst,  char name[],char def[],char help[]);
TSTAPI(int) _tstzRead   (DCplx  *dst,  char name[],char def[],char help[]);
/*____________________________*/
#if !defined( _H_87_AS )
#define _H_87_AS

/*
   About storing and restoring of 87's Control Word.
   Note that there are several processes (or threads) may be 
   executed on one FP device and you can suddenly restore 
   the "alien" Control Word. So the best way is to have
   common default value for 87's CW or store CW in an automatic
   variable and to use an exception handling also.

   Every function returns old 87's Control Word.
*/

/* use it if you want store old Control Word */
unsigned int getCW87( void );

/* use it if you want store and restore old Control Word */
unsigned int setCW87( unsigned int newcw );

/* enable all (6) 87's exceptions */
unsigned int enableExceptions87( void );

/* disable all (6) 87's exceptions */
unsigned int disableExceptions87( void );

/* disable "critical" Precision Exception */
unsigned int disablePrecisionException87( void );

/* set the default control word */
unsigned int setDefaultCW87( void );


/* get info about FPU87 status word into msg string (128) */
const char* strSW87( char* msg );
/* get info about FPU87 control word into msg string (128) */
const char* strCW87( char* msg );

/* use to find and to avoid the FPU exceptions */
#define HELP_FIND_FPERR    \
   tst_clear87();             \
   enableExceptions87();   \
   disablePrecisionException87()

#endif

#endif /* _TSTAPI_H */
