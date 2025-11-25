/* for sets.c
 *  11/15/91    Ruth    TASK FORCE ANSI
 *  02/04/91    Ruth    created for ansi and c++
*/


#ifndef SETS_H 
#define SETS_H 
/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern  VOID check_msm_deletion (WORD mem, SET_TYPE_T *set);
extern  SET_TYPE_T *new_set (WORD max_size, BOOL make_empty);
extern  BOOL add_set_member (WORD mem, SET_TYPE_T *set);
extern  BOOL del_set_member (WORD mem, SET_TYPE_T *set);
extern  BOOL alter_set_membership (WORD from_mem, WORD to_mem, SET_TYPE_T *set, BOOL add_members);
extern  VOID conv_set_to_cad_min (SET_TYPE_T *set, WORD *cad_set);

#else /* not_LTX_PROTOTYPES */ 
extern  VOID check_msm_deletion ();
extern  SET_TYPE_T *new_set ();
extern  BOOL add_set_member ();
extern  BOOL del_set_member ();
extern  BOOL alter_set_membership ();
extern  VOID conv_set_to_cad_min ();

#endif  

#ifdef  _LTX_CXX
    }
#endif          

#endif
