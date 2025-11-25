/* for statlist.c 
 *  21-May-02   ming    Changed SYMBOL_LIST to use LL. -- ALIGNMENT project
 *  24-Aug-94   alb     Changed return type of add_loc_to_proc from void to
 *                      SYMBOL_LIST *
 *  02/04/91    Ruth    Created for ansi and c++
*/

#ifndef STATLIST_H 
#define STATLIST_H 
/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern SYMBOL_LIST      *add_loc_to_proc (SYMBOL_LIST_LL *head, PROC_INFO *pinfo, STA_TYP *s, COUNT fw, COUNT dp, COUNT base, WORD flags, WORD um, ARRAY_INFO *arr);
extern SYMBOL_LIST      *add_stat_item (SYMBOL_LIST_HEAD *head_ptr, STA_TYP *s, COUNT fw, COUNT dp, COUNT base, WORD flags, WORD um, ARRAY_INFO *arr, LWORD tmod_id=0);
extern SYMBOL_LIST      *add_to_list (SYMBOL_LIST_LL *list, SYMBOL_LIST *new_ptr);
extern VOID              compute_array_maxes (SYMBOL_LIST *arr_item, BOOL html=0);
extern BOOL              delete_loc_var (SYMBOL_LIST_LL *head, STA_TYP *s, ARRAY_INFO *arr);
extern VOID              free_group (HEAD *head);
extern VOID              free_global_list (SYMBOL_LIST_HEAD *group);
extern VOID              free_local_list (SYMBOL_LIST_HEAD *group);
extern VOID              free_list (SYMBOL_LIST_LL *list_ptr);
extern SYMBOL_LIST_HEAD *init_stat_ptr (void);
extern SYMBOL_LIST      *member_stat_list (SYMBOL_LIST_LL *head, STA_TYP *s, ARRAY_INFO *arr, LWORD tmod_id=0);
extern VOID              zero_stat_maxes (SYMBOL_LIST_HEAD *head_ptr);
extern VOID              dump_symbol_ll(SYMBOL_LIST_LL* s, char* text, FILE* myfile = stderr);

#else /* not_LTX_PROTOTYPES */ 
extern VOID              add_loc_to_proc ();
extern SYMBOL_LIST      *add_stat_item ();
extern SYMBOL_LIST      *add_to_list ();
extern VOID              compute_array_maxes ();
extern BOOL              delete_loc_var ();
extern VOID              free_group ();
extern VOID              free_global_list ();
extern VOID              free_local_list ();
extern VOID              free_list ();
extern SYMBOL_LIST_HEAD *init_stat_ptr ();
extern SYMBOL_LIST      *member_stat_list ();
extern VOID              zero_stat_maxes ();
extern VOID              dump_symbol_ll();

#endif  
extern SYMBOL_LIST       array_item;
extern SYMBOL_LIST_HEAD  array_maxes;

#ifdef  _LTX_CXX
    }
#endif          

#endif

