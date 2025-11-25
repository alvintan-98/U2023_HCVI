/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990-1994, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  setlib.ch - function prototype for file ../ltx2/setlib.c
 */ 
/*  revision history : most recent first 
 *
 *  07-28-94    Ken     Added set_copy function
 *  11-May-94	bsa	Changed SET to T_SET so the gnu compiler
			would not get confused.
 *  11/07/91    Wendy   ANSI task force
 *  02/05/91    Ruth    created
 */
 
/*
 *  prototype only in ANSI C   and c++
 */
#ifndef SETLIB_H 
#define SETLIB_H 

#include <util/ltx_trans_path.h>
#include "include/ltx2.h"


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif
 
#ifdef _LTX_PROTOTYPES
 
extern     T_SET  *set_and 
	(
	T_SET *set1, 
	T_SET *set2
	);
extern     T_SET  *set_or 
	(
	T_SET *set1, 
	T_SET *set2
	);
extern     BOOL  set_equal 
	(
	T_SET *set1, 
	T_SET *set2
	);
extern     T_SET  *set_not 
	(
	T_SET *set1
	);
extern     T_SET  *set_remove 
	(
	T_SET *set1, 
	T_SET *set2
	);
extern     T_SET  *set_right_shift 
	(
	T_SET *set1, 
	WORD ct
	);
extern     T_SET  *set_left_shift 
	(
	T_SET *set1, 
	WORD ct
	);
extern     BOOL  set_subset 
	(
	T_SET *set1, 
	T_SET *set2
	);
extern     BOOL  set_element 
	(
	T_SET *set1, 
	WORD num
	);
extern     T_SET  *set_build 
	(
	WORD ct, 
	WORD *ptr
	);
extern     T_SET  *list_to_set 
	(
	LIST *list1
	);
extern     T_SET  *num_to_set 
	(
	LWORD num
	);
extern     T_SET  *set_adjust_size 
	(
	T_SET *set1, 
	WORD new_len
	);
extern     T_SET  *set_rt_rotate 
	(
	T_SET *set1, 
	WORD ct
	);
extern     T_SET  *set_lf_rotate 
	(
	T_SET *set1, 
	WORD ct
	);
extern     WORD  get_set_ones 
	(
	T_SET *set1
	);
extern     WORD  get_set_elem 
	(
	WORD n, 
	T_SET *set1
	);
 
extern     T_SET *set_copy 
    (
    T_SET *set_s, 
    T_SET *set_d
    );

#else
 
extern    T_SET  *set_and ();
extern    T_SET  *set_or ();
extern    BOOL  set_equal ();
extern    T_SET  *set_not ();
extern    T_SET  *set_remove ();
extern    T_SET  *set_right_shift ();
extern    T_SET  *set_left_shift ();
extern    BOOL  set_subset ();
extern    BOOL  set_element ();
extern    T_SET  *set_build ();
extern    T_SET  *list_to_set ();
extern    T_SET  *num_to_set ();
extern    T_SET  *set_adjust_size ();
extern    T_SET  *set_rt_rotate ();
extern    T_SET  *set_lf_rotate ();
extern    WORD  get_set_ones ();
extern    WORD  get_set_elem ();
extern    T_SET *set_copy ();

#endif

#ifdef  _LTX_CXX
    }
#endif          

#endif
