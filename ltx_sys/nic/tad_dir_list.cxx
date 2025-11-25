/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad_dir_list.hxx - DirList class implementation
 *
 *  Revision History:                                                   
 *
 *  99-07-16    alam    Modified regex_match() to use the new functions in util.
 *                      Also added the compiler, which wasn't there before (bug).
 *  98-07-28    ll      created
 */

#define  DIR_LIST_INIT_LEN      20
#define  DIR_LIST_INC_LEN       10

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <errno.h>
#include <limits.h>
#include <include/regex.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "tad_dir_list.hxx"

static TEXT name_placeholder[PATH_MAX+1];

/*-h- VOID DirList::copy_with_filter( DirList &parent, TEXT *fltr, WORD fltr_mode, mode_t f_mode = S_IFREG )
 * parent       - object to copy from
 * fltr         - name filter
 * fltr_mode    - the mode in which the filter is applied
 * f_mode       - file mode filter
 *
 * It makes a sublist of the elements in parent by applying filters.
 */
VOID DirList::copy_with_filter(DirList &parent, const char *fltr, WORD fltr_mode, mode_t f_mode)
    {
    BOOL                use_fltr = TRUE;
    LWORD               i;
    DirListElem         *el;
    TEXT                *pattern=NULL;

    /* delete old contents of the object and initialize fields */
    clear();

    /* copy dir name */
    if( !parent.get_dir_name() )
        {
        /* bail out if no directory name given */
        return;
        }
    
    dirname = strdup( parent.get_dir_name() );
    if( ! dirname )
        return;
    
    for( i = 0; i< parent.count(); i++ )
        {
        el = parent.get_elem( i );

        if( filter_name( el->name, fltr, fltr_mode ) &&
            filter_f_mode( el->st.st_mode, f_mode ) )
            {
            add_elem( el->name, &el->st );
            }
        }
    
    /* sort new list */
    sort();
    }
/*-h- VOID DirList::move_with_filterr( DirList &list_to_move_from, TEXT *fltr=NULL, WORD fltr_mode=FM_NOFILT, mode_t f_mode = S_IFREG )
 *
 * Moves elements from list_to_move_from to the current object using filters.
 */
VOID DirList::move_with_filter( DirList &list_to_move_from, const char *fltr, WORD fltr_mode, mode_t f_mode )
    {
    LWORD           i, idx, list_len;
    DirListElem     *el;
    
    /* get rid of old data */
    clear();

    /* copy the name of the directory */
    if( !list_to_move_from.get_dir_name() )
        {
        return;
        }
    dirname = strdup( list_to_move_from.get_dir_name() );

    /* move elements */
    list_len = list_to_move_from.count();
    for( i = 0, idx = 0; i < list_len; i++ )
        {
        el = list_to_move_from.get_elem( idx );
        if( filter_name( el->name, fltr, fltr_mode ) &&
            filter_f_mode( el->st.st_mode, f_mode) )
            {
            move_elem_to_list( el->name, &el->st );
            list_to_move_from.remove_node( idx );
            }
        else idx++;
        }

    /* sort new list */
    sort();
    }

/*-h- VOID DirList::read_dir( TEXT *dir_name, TEXT *fltr, WORD fltr_mode, mode_t f_mode = S_IFREG );
 * dir_name     - the name of the directory to read from
 * fltr         - name filter
 * fltr_mode    - the way the name filter is applied
 * f_mode       - the file mode filter
 *
 * This routine reads the contents of the directory and adds those elements to the list that
 * matches both name and mode filters. if any data existed in object before that call - the
 * object is cleared.
 * If the directory cannot be opened - the dirname == NULL and error_num is set accordingly
 * to errno.
 * Returned value:
 * FALSE - if any error, TRUE otherwise
 */
BOOL DirList::read_dir( TEXT *dir_name, TEXT *fltr, WORD fltr_mode, mode_t f_mode )
    {
    DIR             *dir;
    struct dirent   *entry_buf;
    struct stat     stat_buf;
    BOOL            use_fltr = TRUE;
    TEXT            path[PATH_MAX+1];
    TEXT            *fn_ptr;
    TEXT            *pattern = NULL;

    /* get rid of old data */
    clear();
    
    /* exit if no directory  given (NULL or empty string) */
    if( !dir_name ) return FALSE;
    else if( *dir_name == '\0' ) return FALSE;

    /* try to open directory */
    if( !( dir = opendir( dir_name ) ) )
        {
        dirname = NULL;
        error_num = errno;
        return FALSE;
        }
        
    /* copy the directory name */
    if( !( dirname = strdup( dir_name ) ) )
        {
        closedir( dir );
        return FALSE;
        }
    
    /* prepare directory part of the pathname */
    strcpy( path, dir_name );

    /* check if '/' is added - add if it is not */
    /* fn_ptr will point at the place to which the file names will be copied */
    fn_ptr = path + strlen( path );
    if( *(fn_ptr-1) != '/' )
        {
        *fn_ptr++ = '/';
        *fn_ptr   = '\0';
        }

    while( true )
        {
        errno = 0;
        entry_buf = readdir(dir);
        if (entry_buf == NULL || errno != 0)
            break;
        /* skip '.' and '..' */
        if( !strcmp( entry_buf->d_name, "." ) || !strcmp( entry_buf->d_name, ".." ) )
            continue;
        
        if( !filter_name( entry_buf->d_name, fltr, fltr_mode ) )
            continue;

        /* prepare pathname */
        strcpy( fn_ptr, entry_buf->d_name );
        
        /* read file info - use lstat not to resolve symbolic links */
        if( lstat( path, &stat_buf ) < 0 )
            {
            closedir( dir );
            return FALSE;
            }

        if( !filter_f_mode( stat_buf.st_mode, f_mode ) )
            continue;
        
        /* at this stage file has matched both filters - add to the list */
        add_elem( entry_buf->d_name, &stat_buf );
        }
/*		if (errno != 0)
		{
			char szError[1024];
			strerror_r(errno, szError, 1024);
			fprintf(stderr, "DirList::read_dir() : readdir_r error: errno #%d, %s\n", errno, szError);
        }
*/    
    closedir( dir );
    
    /* sort the indices */
    sort();

    return TRUE;
    }
/*-h- VOID DirList::move_elem_to_list( TEXT* name, struct stat *st )
 * name - the name of the file
 * st   - the pointer to structure with the data about the file
 *
 * it fills a new element with the data supplied
 */
VOID DirList::move_elem_to_list( TEXT* name, struct stat *st )
    {
    DirListElem *new_ptr;
    
    if( !name || !st ) return;

    /* is list allocated at all ? */
    if( !list )
        {
        /* allocate the main list */
        list = (DirListElem*) calloc( DIR_LIST_INIT_LEN, sizeof( DirListElem ) );
        if( ! list ) return;
        list_max = DIR_LIST_INIT_LEN;
        }
    
    /* list full ? */
    if( list_max == list_len )
        {
        new_ptr = (DirListElem*) realloc( list, ( list_max + DIR_LIST_INC_LEN ) * sizeof( DirListElem ) );
        if( ! new_ptr ) return;
        list = new_ptr;
        list_max += DIR_LIST_INC_LEN;
        }
    
    /* move string */
    list[list_len].name = name;

    /* next copy the stat structure */
    list[list_len].st = *st;

    /* update counter */
    list_len++;

    /* set sorted flag to FALSE */
    sorted = FALSE;
    
    /* if it is not a block or character special file - add it's size */
    if( !S_ISCHR( st->st_mode ) && !S_ISBLK( st->st_mode ) )
        blocks_sum += st->st_blocks;
    }
/*-h- VOID DirList::add_elem( TEXT *name, struct stat *st )
 * adds the element to the list (makes a copy)
 */
VOID DirList::add_elem( TEXT *name, struct stat *st )
    {
    TEXT *ptr = strdup( name );
    if( ! ptr ) return;
    move_elem_to_list( ptr, st );
    }
/*-h- VOID DirList::sort()
 * sorting time and name indices
 */
VOID DirList::sort()
    {
    DirListElem **new_ptr;
    DirListElem *elem_ptr;
    LWORD       i;
    
    if( sorted ) return;
    if( ! list ) return;

    /* check old indices sizes and resize if they differ from list_max */
    if( name_idx_max != list_max )
        {
        new_ptr = (DirListElem**)realloc( name_idx, list_max * sizeof( DirListElem*) );
        if( ! new_ptr ) return;
        name_idx = new_ptr;
        name_idx_max = list_max;
        }
    
    if( time_idx_max != list_max )
        {
        new_ptr = (DirListElem**)realloc( time_idx, list_max * sizeof( DirListElem*) );
        if( ! new_ptr ) return;
        time_idx = new_ptr;
        time_idx_max = list_max;
        }

    /*  fill indices with the pointers to table elements */
    for( i = 0, elem_ptr = list; i< list_len; i++, elem_ptr++ )
        {
        time_idx[i] = name_idx[i] = elem_ptr;
        }

    if( list_len < 2 )
        {
        sorted = TRUE;
        return;
        }

    /* quick sort the name index */
    qsort( name_idx, list_len, sizeof( DirListElem*), name_cmp );

    /* quick sort the time index */
    qsort( time_idx, list_len, sizeof( DirListElem*), time_cmp );

    /* set the sorted flag */
    sorted = TRUE;
    }

/*-h- LCOUNT DirList::get_oldest_to_delete()
 * returns the master index of the oldest file which might be deleted
 */
LCOUNT DirList::get_oldest_to_delete()
    {
    LCOUNT  newest_passing_idx, idx, tmp;
    LCOUNT  master_idx = -1;

    newest_passing_idx = get_newest_file( ".PASS", FM_SUB );

    for( idx=0; idx<list_len; idx++ )
        {
        if( (tmp=time_order_get_master_idx(idx)) != newest_passing_idx )
            {
            master_idx = tmp;
            break;
            }
        }
    return master_idx;
    }

/*-h- LCOUNT  DirList::get_newest_file( TEXT *fltr, WORD fltr_mode )
 * returns master index to the newest file of given kind
 * -1 is returned if not found
 */
LCOUNT  DirList::get_newest_file(const char *fltr, WORD fltr_mode )
    {
    LCOUNT idx;
    
    for( idx = list_len - 1; idx >= 0; idx-- )
        {
        if( filter_name( time_order_get_name( idx ), fltr, fltr_mode ) )
            break;
        }
    return (idx == -1) ? -1 : time_order_get_master_idx(idx);
    }

/*-h- DirListElem *DirList::time_order_get_elem( LWORD idx )
 * returns idx'th element in time order
 */
DirListElem *DirList::time_order_get_elem( LWORD idx )
    {
    if( idx >= list_len )   return NULL;        /* check for illegal indices */
    if( ! sorted ) sort();                      /* sort if not sorted */
    if( ! sorted ) return NULL;                 /* any problem with sort ? */
    return time_idx[idx];
    }

/*-h- TEXT  *DirList::time_order_get_name( LWORD idx )
 * returns the name of the idx'th file in time order
 */
TEXT  *DirList::time_order_get_name( LWORD idx )
    {
    if( idx >= list_len ) return NULL;
    return time_order_get_elem(idx)->name;
    }

/*-h- TEXT *DirList::time_order_get_full_name( LWORD idx )
 *
 */
TEXT *DirList::time_order_get_full_name( LWORD idx )
    {
    TEXT *ptr = time_order_get_name( idx );
    if( !ptr ) return NULL;
    sprintf( name_placeholder, "%s/%s", dirname, ptr);
    return name_placeholder;
    }


/*-h- LCOUNT DirList::time_order_get_master_idx( LWORD idx )
 *  idx - index in the time order
 *
 * returns the master index for given index in time order
 */
LCOUNT DirList::time_order_get_master_idx( LWORD idx )
    {
    DirListElem *el;
    
    if( idx >= list_len ) return -1;
    el = time_order_get_elem( idx );
    return( el - list );
    }
    
/* get idx'th element sorted by name */
/*-h- DirListElem *DirList::name_order_get_elem( LWORD idx )
 *
 */
DirListElem *DirList::name_order_get_elem( LWORD idx )
    {
    if( idx >= list_len )   return NULL;
    if( ! sorted ) sort();
    if( ! sorted ) return NULL;
    return name_idx[idx];
    }
    
/*-h- TEXT *DirList::name_order_get_name( LWORD idx )
 *
 */
TEXT *DirList::name_order_get_name( LWORD idx )
    {
    if( idx >= list_len ) return NULL;
    return name_order_get_elem(idx)->name;
    }
 



/*-h- TEXT *DirList::get_name( LWORD idx )
 * returns the name of the file given by its master index
 */
TEXT *DirList::get_name( LWORD idx )
        {
        if( idx >= list_len ) return NULL;
        
        return get_elem( idx )->name;
        }
 
/*-h- TEXT *DirList::get_full_name( LWORD idx )
 * returns the full name of the file given by its master index
 */
TEXT *DirList::get_full_name( LWORD idx )
    {
    TEXT *ptr = get_name( idx );
    if( !ptr ) return NULL;
    sprintf( name_placeholder, "%s/%s", dirname, ptr);
    return name_placeholder;
    }
/*-h- struct stat *DirList::get_stat( LWORD idx )
 * returns the pointer to the stat structure
 */
struct stat *DirList::get_stat( LWORD idx )
    {
    if( idx >= list_len ) return NULL;
    return &(get_elem(idx)->st);
    }

/*-h- int DirList::time_cmp( const void *el1, const void *el2 )
 *
 * compares two DirListElem records by their time. used by qsort.
 * Returns:
 * -1   - if el1 older the el2
 *  0   - if el1 has the same time as el2
 *  1   - if el1 younger than el2
 */
int DirList::time_cmp( const void *el1, const void *el2 )
    {
    DirListElem *e1 = *(DirListElem**)el1;
    DirListElem *e2 = *(DirListElem**)el2;

    if( e1->st.st_mtime < e2->st.st_mtime )
        return -1;
    
    if( e1->st.st_mtime == e2->st.st_mtime )
        return 0;
    else
        return 1;
    }

/*-h- int DirList::name_cmp( const void *el1, const void *el2 )
 *
 * compares two DirListElem records by their name. used by qsort.
 * Returns:
 * -1   - if el1 < el2
 *  0   - if el1 has the same as el2
 *  1   - if el1 > el2
 */
int DirList:: name_cmp( const void *el1, const void *el2 )
    {
    return( strcmp( (*(DirListElem**)el1)->name, (*(DirListElem**)el2)->name ) );
    }

/*-h- VOID DirList::remove_node( LWORD idx )
 * removes idx'th node from the list.
 * Other nodes are moved up
 * and the list is reallocated if necessary.
 */
VOID DirList::remove_node( LWORD idx )
    {
    DirListElem *new_ptr;
    LWORD       i;
    
    /* check if index is valid */
    if( idx > list_len ) return;

    /* reset sorted flag */
    sorted = FALSE;
    
    /* update blocks counter */
    blocks_sum -= list[idx].st.st_blocks;
        
    /* move up remaining records */
    for( i = idx; i< list_len-1; i++ )
        {
        list[i] = list[i+1];
        }
    
    /* update list counter */
    list_len--;

    /* check if the list should be shortened */
    if( list_max - list_len > DIR_LIST_INC_LEN )
        {
        new_ptr = ( DirListElem* )realloc( list, (list_max - DIR_LIST_INC_LEN ) * sizeof( DirListElem ) );
        if( ! new_ptr ) return;
        list = new_ptr;
        list_max -= DIR_LIST_INC_LEN;
        }
    }
/*-h- VOID DirList::remove_elem( LWORD idx )
 * It removes the node as well as the element itself
 */
VOID DirList::remove_elem( LWORD idx )
    {
    DirListElem *new_ptr;
    LWORD       i;
    
    /* check if index is valid */
    if( idx > list_len ) return;

    /* reset sorted flag */
    sorted = FALSE;
    
    /* delete the string associated with the record */
    if( list[idx].name ) free ( list[idx].name );

    /* update blocks counter */
    blocks_sum -= list[idx].st.st_blocks;
        
    /* move up remaining records */
    for( i = idx; i< list_len-1; i++ )
        {
        list[i] = list[i+1];
        }
    
    /* update list counter */
    list_len--;

    /* check if the list should be shortened */
    if( list_max - list_len > DIR_LIST_INC_LEN )
        {
        new_ptr = ( DirListElem* )realloc( list, (list_max - DIR_LIST_INC_LEN ) * sizeof( DirListElem ) );
        if( ! new_ptr ) return;
        list = new_ptr;
        list_max -= DIR_LIST_INC_LEN;
        }

    }
/*-h- VOID DirList::clear()
 *
 * Mr Proper for the object
 */
VOID DirList::clear()
    {
    LWORD i;

    /* remove the list along with the associated strings */
    if( list )
        {
        for( i=0; i<list_len; i++ )
            {
            if( list[i].name )
                {
                free ( list[i].name );
                }
            }
        free( list );
        list = NULL;
        }
    
    /* remove indices */
    if( name_idx )
        {
        free( name_idx ); name_idx = NULL;
        }
    if( time_idx )
        {
        free( time_idx ); time_idx = NULL;
        }
    
    /* remove the dirname */
    if( dirname )
        {
        free( dirname );
        dirname = NULL;
        }

    /* clear all other fields */
    init_fields();
    }

/*-h- BOOL DirList::filter_name( TEXT *name, TEXT *fltr, WORD fltr_mode )
 * 
 * Returns TRUE if the name matches the filter in the proper filtering mode
 */
BOOL DirList::filter_name(TEXT *name, const char *fltr, WORD fltr_mode)
    {
    TEXT *pattern=NULL;
    
    if( ! name ) return FALSE;
    if( !fltr ) return TRUE;
    if( *fltr == '\0' ) return TRUE;
    if( FM_NOFILT ) return TRUE;

    switch( fltr_mode )
        {
        case FM_PFX:
            if( pfx_match( name, fltr )) return TRUE;
            break;
            
        case FM_SUFFIX:
            if( suffix_match( name, fltr)) return TRUE;
            break;
            
        case FM_SUB:
            if( sub_match( name, fltr )) return TRUE;
            break;
            
        case FM_REGEX:
	    //pattern is compiled inside regex_match()
            if( regex_match( name, pattern) ) return TRUE;
            break;
        }
    return FALSE;
    }

/*-h- BOOL DirList::filter_f_mode( mode_t file_mode, mode_t mode_filter )
 *
 * Returns TRUE if the file mode matches the mode filter.
 * The matching is done in two stages - in the first the actual and the desired file types are compared
 * then (second stage) it is checked if the bits set in the mode_filter are also set in the file mode.
 */
BOOL DirList::filter_f_mode( mode_t file_mode, mode_t mode_filter )
    {
    if( (file_mode & 0xF000 ) != ( mode_filter & 0xF000 ) ) return FALSE;
    if( (file_mode & 0x0FFF & mode_filter ) != ( mode_filter & 0x0FFF ) ) return FALSE;
    return TRUE;
    }

/*-h- BOOL DirList::pfx_match( TEXT *str, TEXT *fltr )
 *
 *  Returns TRUE if fltr is a prefix of str.
 */
BOOL DirList::pfx_match(TEXT *str, const char *fltr)
    {
    if( !str || !fltr ) return FALSE;
    return strncmp( str, fltr, strlen(fltr))? FALSE : TRUE;
    }

/*-h- BOOL DirList::suffix_match( TEXT *str, TEXT *fltr )
 *
 */
BOOL DirList::suffix_match(TEXT *str, const char *fltr)
    {
    WORD s_len, f_len;
    TEXT *ptr;
    
    if( !str || ! fltr ) return FALSE;
    if( (s_len = strlen(str)) < (f_len = strlen(fltr)) ) return FALSE;

    ptr = str + ( s_len - f_len );
    return strncmp( ptr, fltr, f_len) ? FALSE : TRUE;
    }

/*-h- BOOL DirList::sub_match( TEXT *str, TEXT *fltr )
 *
 * Returns TRUE if fltr is a substring of str.
 */
BOOL DirList::sub_match(TEXT *str, const char *fltr)
    {
    WORD    f_len, s_len;
    TEXT    *ptr;
    WORD    i;

    /* check if strings specified */
    if( !str || !fltr ) return FALSE;

    /* check if the filter is not longer than string */
    if( (f_len = strlen( fltr )) > (s_len = strlen( str )) ) return FALSE;

    for( i = 0, ptr = str; i<= (s_len - f_len); i++, ptr++ )
        {
        /* continue if first characters differ */
        if( *ptr != *fltr ) continue;

        /* try to match the rest of the substring */
        if( !strncmp( ptr, fltr, f_len ) ) return TRUE;
        }
    
    return FALSE;
    }

/*-h- BOOL DirList::regex_match( TEXT *str, TEXT *pattern )
 *
 *  returns TRUE if str matched the pattern
 */
BOOL DirList::regex_match( TEXT *str, TEXT *pattern )
    {
    char *comp_result=NULL;
    int ret=0;
    
    if( !str || !pattern ) return FALSE;
    
    comp_result = re_comp(pattern);

    if (comp_result)
	return FALSE;
    
    ret = re_exec( str );
    return (ret==0) ? FALSE : TRUE;
    }
