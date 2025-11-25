/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad_pfx_list.hxx - PfxList class header file
 *
 *  Revision History:                                                   
 *
 *  98-07-28    ll      created
 */
#ifndef TAD_PFX_LIST_HXX
#define TAD_PFX_LIST_HXX

#include "include/ltx_std.h"

#define PFX_LIST_INIT_LEN   20
#define PFX_LIST_INC_LEN    10

/* class PfxList is a simple class for storing the prefixes of the dlog files
   which are to be archived by the TA feature */

class PfxList
    {
private:
    TEXT            **list;
    LCOUNT          max_len;
    LCOUNT          list_len;
    BOOL            sorted;

public:
         PfxList()
        {
        list = NULL;
        max_len = list_len = 0;
        sorted = TRUE;
        }
    
          ~PfxList() { clean(); }
    
    LCOUNT          length() { return list_len; }
    TEXT            *elem( LCOUNT idx )
        {
        return ( idx>=0 && idx < list_len ) ?
               list[idx] :
               NULL;
        }
    BOOL            append( TEXT *str );
    COUNT           append_uniq( TEXT *ptr );
    LCOUNT          search_pfx(const char *ptr);
    LCOUNT          search_str(const char *ptr);
    VOID            sort();
    VOID            clean( VOID );
    
private:    
    LCOUNT          binsearch(const char *str, COUNT mode);
    static int      cmp_pfx( const void *pfx1, const void *pfx2 );
    };

#endif /* ifndef TAD_PFX_LIST_HXX */
