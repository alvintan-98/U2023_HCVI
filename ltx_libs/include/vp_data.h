/*
 *
 *          Copyright 1993-1994, LTX Corporation
 *
 *
 * vp_data.h    - Global Data definitions used to interface the TC to the
 *                  Vector Processor
 *
 * Revision History:
 *
 *  02-07-95    rjn     Made changes to add SC3 vp. Added accumulator structures, added field
 *                          to VP_RTNS struct, added field to VP_INTFC struct, and modified
 *                          VPF_DISPATCH macro.
 *  07-20-94    bkd     Changed ALIGN_WORD to ALIGN_BYTE for BYTE-sized data fields.
 *  03/30/94    alski   Added ALIGN_WORD to structs.
 *  02/02/94    rjn     Changed definition of VP_DATA_PRECISION and VP_DATA_TYPE. Removed
 *                          VP_PREC_TYPE. All part of change to reduce VP overhead. 
 *                          Changed VP_INTF to have w3_type&prec.
 *  12/13/93    rjn     Changed VP80_ACCUM_SIZE to 200k vectors
 *  12/09/93    bkd     Added definition VP80_ACCUM_SIZE for expanded acculator size.
 *  05/07/93    pk      move definition of VP_MIN_BIF_CODE here from
 *                          bif.h
 *  04/12/93    pk      define VP_PREC_TYPE structure
 *  04/08/93    pk      conditionally include VP_RTNS.vp_12_hdw_rtn() for AMS
 *                          BETA release
 *  04/05/93    pk      implement VP_INTFC 
 *  04/03/94    pk      created
 */                            

#ifndef VP_DATA_H
#define VP_DATA_H

#include "include/ltx_std.h"

#define MAX(x, y)   ((x) > (y) ? (x) : (y))
#define MIN(x, y)   ((x) < (y) ? (x) : (y))
#define COMP(x, y)  ((x) > (y) ? (1) : (0))
#define COMPM(x, y) ((x) >= (y) ? (1) : (0))

/*  NOTE:  The set of codes and messages between this comment and the next line
 *         of asterisks must remain ordered as it is for TC Code to work properly
 */                   
#define WAR_NOT_AVAIL   0xff        /* */
#define WARI_2K_SP      0x00        /* illegal */
#define WARI_8K_SP      0x00        /* illegal */
#define WARI_2K_SPDP    0x01        /* ucode using 2K I/O buffers */
#define WARI_8K_SPDP    0x02        /* ucode using 8K I/O buffers */
#define WARII_2K_SP     0x03        /* ucode using 2K I/O buffers */
#define WARII_8K_SP     0x04        /* ucode using 8K I/O buffers */
#define WARII_2K_SPDP   0x05        /* ucode using 2K I/O buffers */
#define WARII_8K_SPDP   0x06        /* ucode using 8K I/O buffers */
#define WAR3_8K_SPDP    0x07        /* warrior 3 */
#define WAR_SIMULATOR   0x08        /* warrior 1,2,3 simulator */
#define CSPI_8M         0x09        /* cspi sc3 vp w/8 megbytes memory */
#define CSPI_64M        0x0a        /* cspi sc3 vp w/64 megbytes memory */
    
#define VP_MIN_BIF_CODE F_VP_NOP

#define VPF_DISPATCH(opcode, arg_ptr)\
    ((VP_INTFC *)(arg_ptr))->cspi_op=vp_funcs[opcode - VP_MIN_BIF_CODE].cspi_op;\
    ((vp_funcs[opcode - VP_MIN_BIF_CODE].dispatch) (arg_ptr))
          
#define SKY_12_PRC_SP   0x5350
#define SKY_12_PRC_DP   0x4450
#define SKY_12_PRC_IN   0x494E
#define SKY_12_PRC_DI   0x4449
#define SKY_12_PRC_FR   0x4652
#define SKY_12_PRC_DF   0x4446
#define SKY_12_PRC_BY   0x4259
#define SKY_12_PRC_MM   0x4D4D
#define SKY_12_PRC_XX   0x5858
#define SKY_12_PRC_BAD  0xffff

#define SKY_12_TYP_R    0x52
#define SKY_12_TYP_C    0x43
#define SKY_12_TYP_M    0x4D
#define SKY_12_TYP_X    0x58
#define SKY_12_TYP_BAD  0xff
     
#define VP_ACC  0x0
#define VP_MAX_ACCUMULATORS    3
#define VP_2K_ACCUM_SIZE    2048    /* # of FLOATS */
#define VP_8K_ACCUM_SIZE    8192    /* # of FLOATS */
#define VP80_ACCUM_SIZE   200000    /* # of FLOATS */

#define I_BYTE		    0x001		/* real byte precison */
#define I_INTEGER	    0x002		/* int 16 bit precison */
#define I_DINTEGER	    0x003		/* int 32 bit precison */
#define I_FRACTION	    0x004		/* int 16 bit precison */
#define I_DFRACTION	    0x005		/* int 32 bit precison */
#define I_REAL		    0x006		/* real single precison */
#define I_DREAL		    0x007		/* real double precison */
#define I_COMPLEX_INT	0x008		/* complex 16x2 bit prec */
#define I_DCOMPLEX_INT	0x009		/* complex 32x2 bit prec */
#define I_COMPLEX_FRAC	0x00a		/* complex 16x2 bit prec */
#define I_COMPLEX_REAL	0x00b		/* complex 32x2 bit prec */
#define I_COMPLEX_DREAL	0x00c		/* complex 64x2 bit prec */
#define I_COMPLEX_DFRAC	0x00d		/* complex 32x2 bit prec */
#define I_REAL_MIXED	0x00e		/* mixed data, single prec */
#define I_CMPLX_MIXED	0x00f		/* mixed data, single prec */
#define I_MIXED_SINGLE	0x010		/* mixed data, single prec */
#define I_MIXED_DOUBLE	0x011		/* mixed data, single prec */

#define MAX_TEST_SIZE	4096		/* maximum size tested */
#define MAX_VEC_SIZE	1024*8		/* maximum array size */

/* Since 'C' has no complex data types built into the language, structures
 * must be defined to allow the use of these data types.
 */


/* This is the structure for complex double integer data types */

typedef struct {
	    INT re ;		    /* The real portion of the number */
	    INT im ;		    /* The complex portion of the number */
	} COMPLEX_INT;	    /* New data type name */


/* This is the structure for complex fraction data types */

typedef struct {
	    COUNT re ;		/* The real portion of the number */
	    COUNT im ;		/* The complex portion of the number */
	} COMPLEX_FRAC;		/* New data type name */


/* This is the structure for complex double fraction data types */

typedef struct {
	    INT re ;		    /* The real portion of the number */
	    INT im ;	        /* The complex portion of the number */
	} COMPLEX_DFRAC;    /* New data type name */


/* This is the structure for single precision complex data types */


typedef struct {
	    FLOAT re ;		/* The real portion of the number */
	    FLOAT im ;		/* The complex portion of the number */
	} COMPLEX_FLOAT;	/* New data type name */


/* This is the structure for double precision complex data types*/


typedef struct {
	    DOUBLE re ;		/* The real portion of the number */
	    DOUBLE im ;		/* The complex portion of the number */
	} COMPLEX_DOUBLE;	/* New data type name */




typedef struct vp_data_precision
    {
    LCOUNT prec_size ;
    COUNT  w3_prec ;
    LCOUNT shift ; 
    WORD   w12_prec ;
    } VP_DATA_PRECISION;



typedef struct vp_data_type
    {
    BYTE  w3_type ;
    BYTE  w12_type ;
    } VP_DATA_TYPE;


              

typedef struct vp_accum
    {
    VOID *accum_ptr ;
    LCOUNT size ;
    } VP_ACCUM;

    

typedef struct vp_globals
    {
    LWORD vp_type ;      /* SKY 1, 2, 3 or SIM */
    BOOL vp_avail ;
    VP_ACCUM accums[VP_MAX_ACCUMULATORS + 1] ;   /* used to simulate VP accumulators */
    } VP_GLOBALS;



typedef struct vp_intfc
    {
    VOID *v1 ;
    signed int *i1 ;
    signed int *n1 ;

    VOID *v2 ;
    signed int *i2 ;
    signed int *n2 ;

    VOID *v3 ;
    signed int *i3 ;
    signed int *n3 ;

    signed int *nel ;

    VOID *scal ;
    VOID *scal2 ;

    COUNT cspi_op ;

    COUNT w3_type ;
    COUNT type_index ;

    COUNT w3_prec ;
    COUNT prec_index ;

    LWORD opcode ;       /* required in some vpi_?*() routines */
    WORD w12_prec ;
    BYTE w12_type ;
    } VP_INTFC, *VP_INTFC_PTR;


/* the following structure defines the VP dispatch table, which allows
 *      easily upgradable support for multiple VP hardware/simulator
 *      configurations
 *
 *  NOTE:   the function pointer arguments should be 'VOID (*dispatch)(...);',
 *              but, due to a bug,  the Microtec compiler requires at least 1
 *              argument before the '...' declaration!!
 *          This complicates the calls to any of the VP routines which take
 *              no arguments (such as vpi_wait(), vp_nop()); you must pass at
 *              least '(VOID *)0' to these routines
 *          
 */

typedef struct
        {
        /* dispatch is a pointer to a function of type VOID that has 1 VP_INTFC argument */

        VOID (*dispatch)(VP_INTFC *p) ;     /* installed address for correct VP function */
        VOID (*vp_sim_rtn)(VP_INTFC *p) ;      /* correct address for VP/80 SIM function */
        VOID (*vp_hdw_rtn)(VP_INTFC *p) ;   /* correct address for VP/15, VP/25 function */
        VOID (*vp_12_hdw_rtn)(VP_INTFC *p) ;   /* correct address for VP/15, VP/25 function */
        COUNT bif_no ;           /* where in "func_tab" the new address goes */
        COUNT cspi_op ;

        } VP_RTNS;

             
#define MAX_ACCUMS 128

typedef struct
    {
    VOID *  start[MAX_ACCUMS];
    LWORD  size[MAX_ACCUMS];
    LWORD  link_index[MAX_ACCUMS];
    }VP_ACC_TBL;

typedef struct
    {
    VOID *  start[MAX_ACCUMS];
    LWORD  size[MAX_ACCUMS];
    LWORD  acc_num[MAX_ACCUMS];
    }VP_ACC_LINK;
#endif
