/*
 *             Copyright 1987, LTX Corporation, Westwood, MA
 *
 *  dots.h header file for microcoder asssembler
 *  header file for assembler directives
 *
 *  Revision:   
 *              95-06-01    rtp ansified and moved to dev_tools
 *              10-Aug-87   Ross Created
 */

#define     ADDR_MODE   1
#define     BEGIN       2 
#define     COM         3 
#define     CLASSES     4
#define     DEFINE      5
#define     DEFAULTS    6
#define     ELSE        7
#define     END         8
#define     ENDIF       9
#define     EXP         10 
#define     GEN         11
#define     IF          12
#define     IMP         13
#define     INCLUDE     14
#define     LST         15
#define     ADDR_OFFSET 16
#define     LOAD        17
#define     MACRO       18
#define     MAJOR       19
#define     MAX_FIELD   20
#define     MEND        21
#define     MINOR       22
#define     OBJ         23
#define     ORG         24
#define     REND        25
#define     REPT        26
#define     SLREPT      27
#define     SCONS       28
#define     SIZE        29
#define     SPEC        30  
#define     STORE       31
#define     REDEF       32
#define     XREF        33

#define MAX_DOTS XREF 

#define DOTTABLE 1

typedef struct
         {
         TEXT *name;
         LCOUNT  value;
         } DOT;

#define NOT_IN_DOTS -1
#define DOT_HASH_SIZE    139  /* size of dot hash table */   

