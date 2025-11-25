/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1985, LTX Corporation
 */

#ifndef CADENCE_SET_H
#define CADENCE_SET_H
/*********************************************************************
 *
 *  REVISION HISTORY:
 *  
 *  10-05-97    gjr     Copied tc_bifs/setfct.c to util/cadence_set.c and
 *                          began porting it so we can have a general purpose
 *                          channel set tool in the TC.  I have ifdef'ed out
 *                          all the code I don't need right now.
 *  01-27-92    FLB     Corrected ANSIfication mistakes in set_push and set_min 
 *                          that I missed previously.
 *  01-20-92    FLB     Corrected mistakes made during ANSIfication.
 *  12-04-91    HCM     ANSI Task Force
 *  11-22-91    Wendy   ANSI task force
 *  01-11-91    AMM     Changed all references that set "intp_err" to a
 *                          specific error value, to calling "gen_fault"
 *                          which does some needed cleanup. (per FLB)
 *  06-22-89    ALEX    Corrected "set_list()" to copy temporary results
 *                      backwards to avoid writing over in the case of
 *                      "list_len < set_len". Also replaced "2" with
 *                      "sizeof(WORD)" in same routine.
 *
 *  New routines introduced : 
 *
 *  2.  set_rt_rotate ()        Alex    8/8/88
 *  1.  set_lf_rotate ()        Alex    8/8/88
 *
 *  Existing routines corrected :
 *
 *  6.  set_remove ()           Alex    8/19/88
 *  5.  set_xor ()              Alex    8/17/88 
 *  4.  set_and ()              Alex    8/16/88
 *  3.  set_or ()               Alex    8/15/88
 *  2.  set_left_shift ()       Alex    8/10/88 
 *  1.  set_right_shift ()      Alex    8/10/88
 *
 */
/*********************************************************************
 *                                                                    
 *  cadence_set.c                                                          
 *        
 *  TC Built-In Set Functions :
 *
 *      &              : F_AND_SET
 *      |              : F_OR_SET
 *      %              : F_XOR_SET
 *      -              : F_REMOVE_SET
 *      ~              : F_NOT_SET
 *      >>             : F_RIGHT_SHIFT_SET
 *      <<             : F_LEFT_SHIFT_SET
 *      ->             : F_RT_ROTATE_SET
 *      <-             : F_LFT_ROTATE_SET
 *      =              : F_EQUALITY_SET
 *      in             : F_INCLUSION_SETELEM
 *      <=, >=         : F_INCLUSION_SET
 *      max (set)      : F_MAX_SET
 *      min (set)      : F_MIN_SET
 *      set (list)     : F_LIST_TO_SET
 *      set (word)     : F_WORD_TO_SET
 *      set (int)      : F_NUM_TO_SET
 *      word (set)     : F_SET_TO_WORD
 *      unsigned (set) : F_SET_TO_LWORD
 *      integer (set)  : F_SET_TO_INTEGER
 *      float (set)    : F_SET_TO_FLOAT
 *      double (set)   : F_SET_TO_DOUBLE
 *      assign         : F_S_TO_A_SET
 *      
 *********************************************************************
 */

#include "include/values.h"
#include "include/tc_bif_structs.h"

#define   MASK_EXTEND_FLAG      0x8000
#define   MASK_EXTEND_BIT       0x7FFF
#ifdef SET_NUM_WORDS
#undef SET_NUM_WORDS
#endif
#define   SET_NUM_WORDS(x)      (1+(( (x) & MASK_EXTEND_BIT )-1)/BITS(WORD))

#ifdef  _LTX_CXX
    extern "C" {
#endif
extern
    BOOL ltx_set_is_empty ( TC_STACK_SET set );
    
extern
    WORD ltx_set_words ( TC_STACK_SET set );
    
extern
    BOOL ltx_set_element ( WORD elem, TC_STACK_SET *set );
    
extern
    BOOL ltx_set_assign ( WORD allocated_set_words,
                          TC_STACK_SET *assigned_to, TC_STACK_SET copied_from );
    
    
extern 
    BOOL ltx_set_union ( WORD allocated_set_words, TC_STACK_SET *out_set, 
                         TC_STACK_SET in_set1, TC_STACK_SET in_set2 ); 

extern 
    BOOL ltx_is_subset ( TC_STACK_SET *set, TC_STACK_SET *subset );

extern
    BOOL ltx_isset_element ( TC_STACK_SET *set, INT elem ) ;

extern
    TEXT *ltx_settoa ( TEXT *str, WORD limit, TC_STACK_SET in_set );

extern
    INT ltx_chan_next_one ( INT cur_index, TC_STACK_SET in_set );

extern
    INT ltx_chan_next_zero ( INT cur_index, TC_STACK_SET in_set );

extern
    BOOL ltx_set_and ( TC_STACK_SET in_set1, TC_STACK_SET in_set2, TC_STACK_SET *in_set3 );

/* These are not converted yet */
#ifdef CADENCE_SET_FILE_TOTALLY_CONVERTED
extern
    BOOL util_set_xor ( TC_STACK_SET in_set1, TC_STACK_SET in_set2, TC_STACK_SET *in_set3 );

extern
    BOOL util_set_equal ( TC_STACK_SET in_set1, TC_STACK_SET in_set2 );

extern
    BOOL util_set_remove ( TC_STACK_SET in_set1, TC_STACK_SET in_set2, TC_STACK_SET *in_set3 );

extern
    BOOL util_set_not ( TC_STACK_SET in_set1, TC_STACK_SET *in_set2 );

extern
    BOOL util_set_right_shift ( TC_STACK_SET in_set1, TC_STACK_SET *in_set2, INT ct );

extern
    BOOL util_set_left_shift ( TC_STACK_SET in_set1, TC_STACK_SET *in_set2, INT ct );

extern VOID util_set_rt_rotate ( VOID ) ;
extern VOID util_set_lf_rotate ( VOID ) ;
extern VOID util_set_max ( VOID ) ;
extern VOID util_set_min ( VOID ) ;
extern VOID util_set_build ( VOID ) ;
extern VOID util_set_list ( VOID ) ;
extern VOID util_set_num ( VOID ) ;
extern VOID util_set_word ( VOID ) ;
extern VOID util_set_to_word ( VOID ) ;
extern VOID util_set_to_lword ( VOID ) ;
extern VOID util_set_array_assign ( VOID ) ;
extern VOID util_set_adjust_size ( VOID ) ;
#endif  /* CADENCE_SET_FILE_TOTALLY_CONVERTED */

#ifdef  _LTX_CXX
    }
#endif


#endif  /* CADENCE_SET_H */
