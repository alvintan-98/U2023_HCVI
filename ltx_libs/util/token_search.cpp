/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * token_search.c  --  
 * 
 *******************************************************************************
 */

#include <string.h>
#include "include/token_search.h"

/*-h-   COUNT tok_search (tab, hi, s)
 *
 *      TOK_TAB     *tab        - the ordered list of values to match
 *      int         hi          - maximum item in tab
 *      TEXT        *s          - pointer to string to be looked up
 *
 *      Scan an ordered list for a match.  Return the type of
 *      the item found or null (NO) if nothing found
 */
COUNT tok_search ( TOK_TAB *tab, int hi, TEXT *s )
    {
    FAST int    j;
    FAST TEXT   *q;
	const char *r;
    FAST int    diff, mid, lo;
    int         size;

    size = strlen(s);
    for (lo = 0; lo < hi; )
        { 
        mid = (hi + lo) >> 1;
        r = tab[mid].name; 
        j = *r++;

        if (!(diff = j - size))
            for (j = 0, q = s; j < size; ++j)
      /* 95q4 warning: added a pair of parentheses to enclose the assignement */
                if ((diff = (*r++ - *q++)))
                    break;
        if (diff < 0)
            lo = mid + 1; 
        else if (!diff) 
            return (tab[mid].typ);
        else
            hi = mid;
        }
    return (NO);
    }
