/*******************************************************************************
 * Vector Processor Functions (VP)                                             *
 *                                                                             *
 * This source file is the property of LTX Corporation.                        *
 *        Copyright 1986 - 1997, LTX Corporation.                              *
 *                                                                             *
 * vp_utils.h - Utility VP functions for arguments checking, etc...            *
 *                                                                             *
 * Revision History:                                                           *
 *                                                                             *
 * 05-15-2003   tyf   Created after the removal of the hardware VP code.       *
 *******************************************************************************
 */

#ifndef VP_UTILS_H
#define VP_UTILS_H

#include "include/ltx_std.h"

typedef enum
    {                                  /* VP number precision   'Cadence'   LTX 'C' */
    eVP_NUM_PREC_U16 = 0,              /*   unsigned 16 bits,   (word)      WORD    */
    eVP_NUM_PREC_S16,                  /*     signed 16 bits,   (short)     COUNT   */
    eVP_NUM_PREC_U32,                  /*   unsigned 32 bits,   (lword)     LWORD   */
    eVP_NUM_PREC_S32,                  /*     signed 32 bits,   (integer)   LCOUNT  */
    eVP_NUM_PREC_F32,                  /*     signed 32 bits,   (float)     FLOAT   */
    eVP_NUM_PREC_F64                   /*     signed 64 bits,   (double)    DOUBLE  */
    } VP_NUM_PREC;

typedef enum
    {
    eVP_NUM_TYPE_REAL = 0,            
    eVP_NUM_TYPE_COMPLEX  
    } VP_NUM_TYPE;

typedef enum
    {
    eVP_VEC_ARG1 = 0,            
    eVP_VEC_ARG2,
    eVP_VEC_ARG3,
    eVP_VEC_ARG4
    } VP_ARG_NUMBER;


typedef struct 
    {
    FLOAT re;                          /* real portion of the number */
    FLOAT im;                          /* complex portion of the number */
    } VP_COMPLEX_FLOAT;                /* Single precision complex data type */


typedef struct 
    {
    DOUBLE re;                         /* real portion of the number */
    DOUBLE im;                         /* complex portion of the number */
    } VP_COMPLEX_DOUBLE;               /* Double precision complex data type */


typedef struct vp_args
    {
    VOID          *scalar1;
    VOID          *scalar2;
    VOID          *scalar3;

    LCOUNT        extra1;
    LCOUNT        extra2;
    LCOUNT        extra3;

    VOID          *vec1;               /* vector argument 1 */
    LCOUNT        vec1_ini;            /* initial/start value 1 */
    LCOUNT        vec1_inc;            /* stride for vector arg 1 */
    LCOUNT        vec1_len;            /* requested length 1 */
    LCOUNT        vec1_byte_size;      /* size in bytes */
    LCOUNT        vec1_elem_cnt;       /* number of elements */
    LCOUNT        vec1_elem_size;      /* i.e. (byte_size / sizeof) */
    VP_NUM_PREC   vec1_num_prec;       /* i.e. double, float... */
    VP_NUM_TYPE   vec1_num_type;       /* i.e. real, complex */

    VOID          *vec2;
    LCOUNT        vec2_ini;
    LCOUNT        vec2_inc;
    LCOUNT        vec2_len; 
    LCOUNT        vec2_byte_size;
    LCOUNT        vec2_elem_cnt;
    LCOUNT        vec2_elem_size;    
    VP_NUM_PREC   vec2_num_prec;       
    VP_NUM_TYPE   vec2_num_type;       

    VOID          *vec3;
    LCOUNT        vec3_ini;
    LCOUNT        vec3_inc;
    LCOUNT        vec3_len;
    LCOUNT        vec3_byte_size;
    LCOUNT        vec3_elem_cnt;
    LCOUNT        vec3_elem_size;    
    VP_NUM_PREC   vec3_num_prec;       
    VP_NUM_TYPE   vec3_num_type;       

    VOID          *vec4;
    LCOUNT        vec4_ini;
    LCOUNT        vec4_inc;
    LCOUNT        vec4_len;
    LCOUNT        vec4_byte_size;
    LCOUNT        vec4_elem_cnt;
    LCOUNT        vec4_elem_size;    
    VP_NUM_PREC   vec4_num_prec;       
    VP_NUM_TYPE   vec4_num_type;       

    LCOUNT        bif_code;            /* bif op code */
    } VP_ARGS;

#define VP_NULL_INIT_ARGS              {NULL, NULL, NULL,                                    \
                                        0,0,0,                                               \
                                        NULL,0,0,0,0,0,0,eVP_NUM_PREC_U16,eVP_NUM_TYPE_REAL, \
                                        NULL,0,0,0,0,0,0,eVP_NUM_PREC_U16,eVP_NUM_TYPE_REAL, \
                                        NULL,0,0,0,0,0,0,eVP_NUM_PREC_U16,eVP_NUM_TYPE_REAL, \
                                        NULL,0,0,0,0,0,0,eVP_NUM_PREC_U16,eVP_NUM_TYPE_REAL, \
                                        0}

#endif /* VP_UTILS_H */

