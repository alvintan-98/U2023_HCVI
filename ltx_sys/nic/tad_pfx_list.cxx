/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad_pfx_list.cxx - PfxList class implementation
 *
 *  Revision History:                                                   
 *
 *  98-07-28    ll      created
 */
#include <stdlib.h>
#include <string.h>
#include "tad_pfx_list.hxx"

#define BSEARCH_STR     0
#define BSEARCH_PFX     1

/*-h- VOID PfxList::clean( VOID )
 *
 * It deallocates all the memory and initializes all fields
 */
VOID PfxList::clean( VOID )
    {
    LCOUNT i;
    if( list )
        {
        for( i = 0; i<list_len; i++ )
            {
            if( list[i] )
                free( list[i] );
            }
        free( list );
        }
    list = NULL;
    list_len = max_len = 0;
    sorted = TRUE;
    }

/*-h- BOOL PfxList::append( TEXT *str )
 *
 * It appends the string to the end of the list
 * reallocating memory if needed.
 * Returns TRUE if everything OK.
 */
BOOL    PfxList::append( TEXT *str )
    {
    VOID *new_ptr;
    
    /* check whether the list is full */
    if( list_len == max_len )
        {
        /* check if the list was allocated at all */
        if( !list )
            {
            list = (TEXT**)calloc( PFX_LIST_INIT_LEN, sizeof( TEXT*) );
            if( list )
                {
                max_len = PFX_LIST_INIT_LEN;
                }
            else
                {
                return FALSE;
                }
            }
        else
            {
            /* realloc list */
            if( (new_ptr = realloc( list, (max_len + PFX_LIST_INC_LEN) * sizeof( TEXT* ) )) )
                {
                max_len += PFX_LIST_INC_LEN;
                list = (TEXT**)new_ptr;
                }
            else
                {
                return FALSE;
                }
            }
        
        }
    /* now add the string to the end of the list */
    new_ptr = (VOID *)strdup( str );
    if( ! new_ptr ) return FALSE;

    list[ list_len++ ] = (TEXT*)new_ptr;

    /* set flag sorted to FALSE */
    sorted = FALSE;
    
    return TRUE;
    }

/*-h- COUNT PfxList::append_uniq( TEXT *str )
 *
 * It appends the string to the end of the list
 * provided that such a string has been found
 * in the list.
 * Returns:
 * 1 - on success ( string added )
 * 0 - on failure ( string already in the table )
 * -1 - on error (e.g. memory allocation problem )
 */
COUNT    PfxList::append_uniq( TEXT *str )
    {
    COUNT ret_val;

    ret_val = search_str( str );

    /* element found ? */
    if( ret_val > -1 )
        return 0;

    sorted = FALSE;
    
    /* element not found - append to the table */
    if( append( str ) ) return 1;
    else return -1;
    }

/*-h- LCOUNT PfxList::search_str( TEXT *str )
 *
 * Searches the list for the exact match with the string
 *
 * Returns:
 * -1 - string not found
 * [0..(list_len-1)] - the index of the element that matched str
 */
LCOUNT   PfxList::search_str(const char *str)
    {
    if( ! list_len ) return -1;
    if( ! sorted ) sort();
    return binsearch( str, BSEARCH_STR );
    }

/*-h- LCOUNT PfxList::search_pfx( TEXT *str )
 *
 * Searches the list for the prefix match with the string
 *
 * Returns:
 * -1 - string not found
 * [0..(list_len-1)] - the index of the element that matched str
 */
LCOUNT   PfxList::search_pfx(const char *str)
    {
    if( ! list_len ) return -1;
    if( ! sorted ) sort();
    return binsearch( str, BSEARCH_PFX );
    }

/*-h- LCOUNT PfxList::binsearch( TEXT *str, COUNT mode )
 *
 * It performs binary search of the list looking for
 * the exact ( mode == BSEARCH_STR) or prefix ( mode == BSEARCH_PFX )
 * match with the string given by str.
 *
 * Returns:
 * -1 - string not found
 * [0..(list_len-1)] - the index of the element that matched str
 */
LCOUNT   PfxList::binsearch(const char *str, COUNT mode )
    {
    LCOUNT  left_idx, right_idx, idx;
    BOOL    found = FALSE;
    COUNT   cmp;
    
    if( !list_len ) return -1;
    left_idx = 0;
    right_idx = list_len - 1;
    
    for(;;)
        {
        idx = ( left_idx + right_idx ) / 2;
        
        switch( mode )
            {
            case BSEARCH_STR:
                cmp = strcmp( list[idx], str );
                break;

            case BSEARCH_PFX:
                cmp = strncmp( list[idx], str, strlen( list[idx]) );
                break;
            }
        
        if( !cmp )
            {
            found = TRUE;
            break;
            }
        
        if( left_idx >= right_idx ) break;
            
        if( cmp < 0 )  
            {
            /* list[idx] < str */
            left_idx = idx+1;
            }
        else           
            {
            /* list[idx] > str */
            right_idx = idx-1;
            }
        }
    if( found ) return idx;
    else return -1;
    }

/*-h- VOID PfxList::sort()
 *
 * It sorts the internal table using qsort algorithm
 */
VOID    PfxList::sort()
    {
    sorted = TRUE;
    if( list_len < 2 ) return;
    qsort( list, list_len, sizeof( TEXT*), cmp_pfx );
    }

/*-h- int PfxList::cmp_pfx( const void* pfx1, const void* pfx2 )
 *
 * Compares two prefixes - used by the qsort function
 */
int PfxList::cmp_pfx( const void* pfx1, const void* pfx2 )
    {
    TEXT *str1 = *(TEXT**)pfx1;
    TEXT *str2 = *(TEXT**)pfx2;
    return strcmp( str1, str2 );
    }


