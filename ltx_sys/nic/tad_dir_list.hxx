/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad_dir_list.hxx - DirList class header file
 *
 *  Revision History:                                                   
 *
 *  99-07-16    alam    Modified signature of regex_match()
 *  98-07-28    ll      created
 */
#ifndef TAD_DIR_LIST_HXX
#define TAD_DIR_LIST_HXX

#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "include/ltx_std.h"

#define FM_NOFILT   0           /* filter mode - do not apply text filter */
#define FM_PFX      1           /* filter mode - prefix (comparison from the first character forward)  */
#define FM_SUFFIX   2           /* filter mode - suffix ( last characters  are compared ) */
#define FM_SUB      3           /* filter mode - substring */
#define FM_REGEX    4           /* filter mode - regular expression ( filter string must be prepared with regcmp() )*/

struct DirListElem
    {
    struct  stat    st;
    TEXT            *name;
    };

class DirList
    {
private:
    TEXT                *dirname;               /* the name of the directory */
    DirListElem         *list;                  /* the main list */
    DirListElem         **name_idx;             /* list by name */
    DirListElem         **time_idx;             /* list by time */
    LWORD               list_len;               /* number of elements in list */
    LWORD               list_max;               /* max actual size of the list */
    LWORD               name_idx_max;           /* max size of name index ( should == list_max ) */
    LWORD               time_idx_max;           /* max size of time index ( should == list_max ) */
    LWORD               blocks_sum;             /* number of 512 bytes blocks occupied by files in the list */
    int                 error_num;              /* error number (as returned by errno ) */
    BOOL                sorted;                 /* sorted flag */
    
public:
    /* default constructor */
             DirList() { init_fields(); }

    /* constructor with immediate call to read_dir */
             DirList( TEXT *dir_name, TEXT *fltr = NULL, WORD fltr_mode = FM_NOFILT, mode_t f_mode = S_IFREG )
        {
        init_fields();
        read_dir( dir_name, fltr, fltr_mode, f_mode );
        }

    /* copy constructor - with filters */
             DirList( DirList &parent, TEXT* fltr = NULL, WORD fltr_mode = FM_NOFILT, mode_t f_mode = S_IFREG )
        {
        copy_with_filter( parent, fltr, fltr_mode, f_mode );
        }
    
    /* destructor */
              ~DirList() { clear(); };

    /* number of blocks file occupy on the disk */
    LWORD               blocks()    { return blocks_sum; }

    /* number of files in the list */
    LWORD               count()     { return list_len; }

    /* copy with filter function */
    VOID                copy_with_filter( DirList &parent, const char *fltr = NULL, WORD fltr_mode = FM_NOFILT, mode_t f_mode = S_IFREG );

    /* move with filter */
    VOID                move_with_filter( DirList &list_to_move_from, const char *fltr = NULL, WORD fltr_mode = FM_NOFILT, mode_t f_mode = S_IFREG );

    /* returns the error number */
    int                 error()     { return error_num; }

    /* clears error number */
    VOID                clear_error() { error_num = 0; }

    /* get idx'th element sorted in time order (from oldest to newest) */
    DirListElem         *time_order_get_elem( LWORD idx );
    TEXT                *time_order_get_name( LWORD idx );
    TEXT                *time_order_get_full_name( LWORD idx );
    LCOUNT               time_order_get_master_idx( LWORD idx );
    
    /* get idx'th element sorted by name */
    DirListElem         *name_order_get_elem( LWORD idx );
    TEXT                *name_order_get_name( LWORD idx );
    
    /* get element from the list */
    DirListElem         *get_elem( LWORD idx ) { return (idx >= list_len) ? NULL : ( list + idx ); }
    TEXT                *get_name( LWORD idx );
    TEXT                *get_full_name( LWORD idx );
    struct stat         *get_stat( LWORD idx );

    /* returns index of the oldest file that might be deleted (except the newest passing dlog) */
    LCOUNT              get_oldest_to_delete();
    LCOUNT              get_newest_file(const char *fltr, WORD fltr_mode);

    /* returns the directory name */
    TEXT                *get_dir_name() { return dirname; }

    /* returns TRUE if the index lists are created and sorted */
    BOOL                is_sorted() { return sorted; }

    /* main directory reading method */
    BOOL                read_dir( TEXT *dir_name, TEXT *fltr = NULL, WORD fltr_mode = FM_NOFILT, mode_t f_mode = S_IFREG );

    /* sorting */
    VOID                sort();

    /* removing the element */
    VOID                remove_elem( LWORD idx );

    /* remove the node only without deallocating the string with the name */
    VOID                remove_node( LWORD idx );
    
private:
    VOID                init_fields()
        {
        dirname = NULL;
        list = NULL;
        name_idx = time_idx = NULL;
        name_idx_max = time_idx_max = 0;
        blocks_sum = list_len = list_max = 0;
        error_num = 0;
        sorted = FALSE;
        }
    VOID                add_elem( TEXT *name, struct stat *st );
    VOID                move_elem_to_list( TEXT *name, struct stat *st );
    VOID                clear();
    static BOOL         filter_name(TEXT *name, const char *fltr, WORD fltr_mode);
    static BOOL         filter_f_mode( mode_t file_mode, mode_t mode_fltr );
    static BOOL         pfx_match( TEXT *str, const char *fltr );
    static BOOL         suffix_match( TEXT *str, const char *fltr );
    static BOOL         sub_match( TEXT *str, const char *fltr );
    static BOOL         regex_match( TEXT *str, TEXT *pattern );
    static int          time_cmp( const void *el1, const void *el2 );
    static int          name_cmp( const void *el1, const void *el2 );
    };


#endif /* ifdef TAD_DIR_LIST_HXX */

