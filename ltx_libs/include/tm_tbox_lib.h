/*
 *  tm_tbox_lib.h -- Header file for tbox.dir
 *
 *  98-06-01    wfs    created
 *
 */

#ifndef TM_TBOX_LIB_H
#define TM_TBOX_LIB_H

/*  NOTE: The following comments are made regarding the standard usage of each
 *    of the structures elements.  Sometimes, the elements are used differently
 *    (i.e. *scal actually holds a pointer to an array) and is dependant upon
 *    the tm_vp functions that implements it.  (Please see each tm_vp function
 *    located in ../tm_tbox/tmvp.dir for more information.
 */

#include "include/ltx_std.h"


typedef struct tm_vp_intfc {
    VOID *v1 ALIGN_WORD;     /*Holds pointer to 1st array*/
    LCOUNT *i1 ALIGN_WORD;   /*Holds pointer to 1st array 1st increment*/
    LCOUNT *j1 ALIGN_WORD;   /*Holds pointer to 1st array 2nd increment*/
    LCOUNT *n1 ALIGN_WORD;   /*Holds pointer to 1st array variable?*/
    LCOUNT *size1 ALIGN_WORD;/*Holds pointer to size of 1st array (in bytes)*/
    
    VOID *v2 ALIGN_WORD;     /*Holds pointer to 2nd array*/
    LCOUNT *i2 ALIGN_WORD;   /*Holds pointer to 2nd array 1st increment*/
    LCOUNT *j2 ALIGN_WORD;   /*Holds pointer to 2nd array 2nd increment*/
    LCOUNT *n2 ALIGN_WORD;   /*Holds pointer to 2nd array variable?*/
    LCOUNT *size2 ALIGN_WORD;/*Holds pointer to size of 2nd array (in bytes)*/

    VOID *v3 ALIGN_WORD;     /*Holds pointer to 3rd array*/
    LCOUNT *i3 ALIGN_WORD;   /*Holds pointer to 3rd array 1st increment*/
    LCOUNT *j3 ALIGN_WORD;   /*Holds pointer to 3rd array 2nd increment*/
    LCOUNT *n3 ALIGN_WORD;   /*Holds pointer to 3rd array variable?*/
    LCOUNT *size3 ALIGN_WORD;/*Holds pointer to size of 3rd array (in bytes*/

    VOID *v4 ALIGN_WORD;     /*Holds pointer to 4th array*/
    LCOUNT *i4 ALIGN_WORD;   /*Holds pointer to 4th array 1st increment*/
    LCOUNT *j4 ALIGN_WORD;   /*Holds pointer to 4th array 2nd increment*/
    LCOUNT *n4 ALIGN_WORD;   /*Holds pointer to 4th array variable?*/
    LCOUNT *size4 ALIGN_WORD;/*Holds pointer to size of 4th array (in bytes*/

    LCOUNT *nel ALIGN_WORD;  /*Holds pointer to the # of times the tm_vp oper-
                              *ation is to be performed (usually the size of the
                              *array divided by the sizeof the element type di-
                              *vided by the increment being used.
                              */

    VOID *scal ALIGN_WORD;   /*Holds pointer to 1st scalar value*/
    VOID *scal2 ALIGN_WORD;  /*Holds pointer to 2nd scalar value*/

    COUNT type_index ALIGN_WORD; /*Holds the index of the element type*/
    COUNT prec_index ALIGN_WORD; /*Holds the index of the element precision*/
} TM_VP_INTFC, *TM_VP_INTFC_PTR;



#endif


